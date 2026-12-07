# Metal on macOS 26 and 27

The [execution follow-up](13-macos-26-27-execution.md) traces AIR lowering through the AGX
assembler, compares the M1 host and firmware queues, and records live Intel layout checks.

## Builds and sources

| macOS | Build | Architecture | Source |
|---|---|---|---|
| Tahoe 26.6.2 | `25G83` | arm64e | Apple Universal Mac restore image, `Macmini9,1` identity (`j274ap`) |
| Golden Gate 27.2.1 | `26B131` | arm64e | Apple Universal Mac restore image, same Mac mini identity |
| Tahoe 26.7.3 | `25G342` | x86_64h | Installed Tahoe on the project laptop, confirmed with `sw_vers` |

The Apple Silicon pair uses the same M1 Mac mini identity to hold the GPU generation constant.
Tahoe 26.6.2 was chosen for the published Apple Silicon restore image. Native Intel Tahoe uses the
newer build already installed on the laptop. Golden Gate supplies a separate RosettaOS cryptex for
translated x86 software. The native graphics driver comparison below uses arm64e on both sides.

- [Apple restore image for 25G83](https://updates.cdn-apple.com/2026SummerFCS/fullrestores/140-75212/A2A24B94-1FC1-45A3-93F7-C51B02AF1F4D/UniversalMac_26.6.2_25G83_Restore.ipsw)
- [Apple restore image for 26B131](https://updates.cdn-apple.com/2026FallFCS/c202a724-db7e-4d56-917b-110aa0226507/UniversalMac_27.2.1_26B131_Restore.ipsw)

The restore URLs supplied the build manifests and individual members through HTTP range
reads. The retained local IPSW files are partial downloads. The extracted cache, kernel
and firmware files are the inputs to the surveys.

## M1 kernel graphics stack

The two boot kernel collections contain the same seven entries selected by the graphics survey.
Capstone 5.0.6 decoded their instruction-marked sections at the original unslid addresses.
The listings label retained symbols and preserve the original bytes, including any undecoded bytes.

| Entry | 25G83 instruction-section bytes | 26B131 instruction-section bytes |
|---|---:|---:|
| `com.apple.AGXG13G` | 764,208 | 769,472 |
| `com.apple.iokit.IOGPUFamily` | 289,688 | 307,148 |
| `com.apple.iokit.IOGraphicsFamily` | 218,056 | 223,396 |
| `com.apple.iokit.IOMobileGraphicsFamily` | 139,252 | 146,764 |
| `com.apple.iokit.IOMobileGraphicsFamily-DCP` | 150,000 | 183,680 |
| `com.apple.AGXFirmwareKextG13GRTBuddy` | 9,872 | 10,788 |
| `com.apple.AGXFirmwareKextRTBuddy64` | 72 | 72 |

The IOGPUFamily image UUID changes from `1859F9C2-097A-301E-B9EC-4710E6B60908` to
`D0326869-380C-3B31-89CD-77321899417E`. Its named-symbol inventory gains 88 names and loses 38.
These are retained Mach-O names, which include data and compiler-generated symbols. Every entry
has a changed instruction-section hash. PC-relative instructions contribute to those changes.

### IOGPU dispatch and queue behavior

The decoder found eight named dispatch tables per build, six in IOGPUFamily and two in AGXG13G.
All decoded nonempty rows retain the same handler names and argument counts between the two
builds. Both the regular and restricted `IOGPUDeviceUserClient` tables have 60 slots with 57
nonempty entries. The queue ABI below is measured from those tables and the handler bodies.

| Selector | Handler | Scalar input | Structure input | Scalar output | Structure output |
|---:|---|---:|---:|---:|---:|
| 7 | `s_new_command_queue` | 0 | Variable in table | 0 | 16 bytes |
| 9 | `s_new_resource` | 0 | Variable | 0 | Variable |
| 28 | `s_set_notification_queue` | 2 | 0 | 0 | 0 |
| 29 | `s_submit_command_buffers` | 4 | Variable | 1 | 0 |

On both builds queue creation requires an input of at least `0x408` bytes that also equals the
device's configured size. On success, the two output qwords carry the assigned queue ID and
the value loaded from queue offset `0x550`. Userspace preserves this second word and supplies
it on both submit paths.
Submit reads the queue ID from the low 32 bits of scalar slot 0, and uses slots 2 and 3 for the
record count and record size. The handler checks the aggregate byte size and checks the record
size against the queue's device configuration before forwarding the request.

IDA 9.4 and Hex-Rays recovered all three handler bodies on each build. Golden Gate adds `bti c`
at the queue-create and submit entry points. ARM assembly and decompiler output agree on the
input and output fields above. Hex-Rays displays an extra pseudo-argument in the static handler
signatures. The dispatch prototypes from the retained mangled names and the AArch64 register
usage establish the actual three-argument signatures.

### Matching IOGPU userspace callers

On both releases `IOGPUCommandQueueCreate` calls selector 7 and requests 16 output bytes.
It stores the response in its queue wrapper at offsets `0x18` and `0x20`, creates a
notification queue, then calls selector 28 with the first response word and the notification
queue ID. `IOGPUCommandQueueSubmitCommandBuffers` uses the second response word for its
submission handle. If there is one record of at most 64 bytes it uses IOKit trap 0 through
`IOConnectTrap4`. Otherwise it calls selector 29 with four scalars and the record array.
Golden Gate's relocated authenticated stubs resolve to `IOConnectCallMethod` and
`IOConnectTrap4` in the same build's IOKit image.

`IOGPUResourceCreate` also agrees with the kernel table. Both native callers use selector 9
with zero scalars and request `88 + device_extension_size` output bytes. They copy the
device-specific tail starting at byte 88 into the resource wrapper. `IOGPUDeviceCreateWithOptions`
opens the service with connection type `(options << 16) | 5` on both builds.

### Apple Silicon board coverage

| Measurement | 25G83 | 26B131 |
|---|---:|---:|
| Boot kernel collections | 13 | 14 |
| Graphics fileset entries disassembled | 88 | 95 |
| Instruction-section bytes | 20,500,272 | 23,261,012 |
| IOGPUFamily and AGX dispatch tables decoded | 102 | 110 |
| Dispatch rows with decode failures | 0 | 0 |

The 13 matched pairs share the same selected fileset entry IDs within each pair. All 102
matched dispatch tables retain their handler names and argument counts. The comparison ignores
load addresses. Twelve pairs match by collection filename suffix. The `AGXG17X` pair matches
the `Mac17,6_7_8_9` group with the expanded `Mac17,6_7_8_9_14_15_16` group. The firmware
wrapper on that pair gains build, version and firmware section records for `g17d_a0` cores
0 and 1. `VirtualMac2,1` contains `AppleParavirtGPUIOGPUFamily` on both builds. The additional
Golden Gate `Mac18,5` collection contains `AGXG18G` and `AGXFirmwareKextG18GRTBuddy`.
Golden Gate also ships `AGXMetalG19P` in its userspace caches. The surveyed restore images
contain no G19P kernel collection.

## Native userspace disassembly and ABI

| Measurement | 25G83 | 26B131 |
|---|---:|---:|
| Cache files, including the main file | 13 | 82 |
| Images in the cache | 3,649 | 4,115 |
| Metal-related images surveyed | 49 | 65 |
| Images with assembly | 48 | 64 |
| Instruction-section bytes surveyed | 86,923,332 | 259,862,508 |
| `Metal.framework` classes | 422 | 430 |
| `Metal.framework` method entries | 9,975 | 10,202 |
| `Metal.framework` protocols | 144 | 146 |
| `Metal.framework` ivars | 2,236 | 2,274 |

The framework and compiler surveys cover Metal, MetalTools, MetalFX, MPS, IOGPU,
IOAccelerator, MTLCompiler, GPUCompiler and AGXCompilerCore. Metal's class, method,
protocol and ivar dumps report zero decoding failures on both builds. The Metal UUIDs are
`493E76D9-74D4-333B-A3B2-E5F9BC86429D` and `4309245A-A57C-32FE-A6F9-54918647F25D`.

Golden Gate adds `MTLTensorAuxiliaryPlane` and `MTLTensorAuxiliaryPlaneSPI`, and
`_MTLDevice` gains `newTensorWithDescriptor:attachments:error:` and
`supportsMultiPlaneTensors`. `MTL4CommandQueueDescriptor` grows from 32 to 40 bytes, with
the new `uint64_t` `_qosLevel` at offset `0x20` and the corresponding getter and setter.
`_MTLDevice` remains 712 bytes and gains 12 instance-method entries.

`IOGPUMetal4CommandQueue` now reads `qosLevel` from a nonnull descriptor and stores its low
32 bits in the queue create arguments at `0x400`. The Tahoe initializer always writes `2`
there, and Golden Gate still defaults to `2` when the descriptor is absent. The wrapper grows
from 208 to 224 bytes and initializes new `_priority` and `_backgroundPriority` fields to `1`
and `2`, respectively.

### Device discovery and driver loading

Both builds retain `MTLCreateSystemDefaultDevice`, `MTLCopyAllDevices`, and
`getMetalPluginClassForService`. The plugin helper reads `MetalPluginName` and
`MetalPluginClassName` from I/O Registry properties, resolves `classNamed:` or
`principalClass`, and checks the resulting class with `isSubclassOfClass:`. On 26B131 the
bundle path lookup resolves to `libsystem_sandbox`'s `gpu_bundle_find_trusted` at
`0x18fe661dc`. The helper reaches that call through the authenticated stub at `0x198111240`.
In both builds the default-device API looks up `CGSCreateDefaultMetalDevice` in CoreGraphics.

### Cache placement

Apple's arm64e dyld maps list 47 shared Metal-related paths, two Tahoe-only paths, and 18
Golden Gate-only paths under the survey's path filter. Golden Gate's additional paths include
16 `AGXMetal*.bundle` executables, `MetalMetrics` and `CompositorServices_MetalBinaryArchive`.
These counts describe the two SystemOS cache maps. The Tahoe restore filesystem separately
contains standalone universal AGX driver binaries, including the M1 `AGXMetal13_3` bundle.
Their arm64e slices preserve symbols and use standalone Mach-O chained fixups. In Golden Gate
the equivalent M1 executable is present in the arm64e cache and in the Rosetta x86_64 cache.

### M1 AGX driver and compiler

The M1 driver has 70 classes, 3,568 method entries and 198 ivars in Tahoe, and 76 classes,
3,764 method entries and 237 ivars in Golden Gate. Its new `AGXG13GFamilyTensorAuxiliaryPlane`
class exposes the backing buffer, buffer offset, plane type, data type, and block factors.
This is the driver-side implementation corresponding to Metal's new tensor plane surface.
The M1 queue factory and the synchronous compute pipeline entry points were decompiled from
both builds.

The `32024` compiler was disassembled and three corresponding functions were decompiled on
both builds. `serializeModuleToBufferAsMetallib` serializes an LLVM module,
`extractFunctionsFromMetallib` walks the library's function records, and `storeToBinaryArchive`
combines the pipeline script, backend output and framework pass data. In Golden Gate, the
archive writer reads the pipeline script offset and size at request offsets `0xc4` and `0xc8`,
checks `AIRP` at byte 4 of the script, and uses that script to derive the required-stage mask.

The retained symbols connect three other changes to the same pipeline. Both `MTLCompiler`
versions change `tensorDataTypeFromString` to take a vector of `long long` values and a vector
of `AuxiliaryPlaneReflectionData`. The `32024` build also gains
`createMTLTensorResidencyCheckPass` and `MTLTensorCheckPass::getOrCreatePlaneValidationFunction`.
`libGPUCompilerImpl` gains named AIR pipeline-script jobs for compute, render, mesh and tile
descriptors. `libGPUCompiler` gains `MTLGPUArchiverAddReflection`. The named jobs are now
paired with the AIR records and the LLVM pass-manager and Mach-O assembler traces in the
[execution follow-up](13-macos-26-27-execution.md). The exact pass sequence and newly
emitted AGX instruction selection remain unverified.

The decompiled `32024` parser writes one unsigned rank in Tahoe. Golden Gate returns extents
through a vector of `long long` values. It handles `dextents` by filling one `-1` entry per
dimension and calls `parseExtentsArray` for explicit extents. The new `tensor_blockwise`
branch reads a plane element type and block extents, and the `tensor_plane_scales` case
appends an `AuxiliaryPlaneReflectionData` entry to the output vector.

### Metallib serialization calls

On both builds, the calls in `serializeModuleToBufferAsMetallib` resolve through
authenticated stubs. The function gets the LLVM module's target triple, creates a
metallib executable for that triple, wraps the input as a shared module, creates and inserts
one named Metal function, then writes the executable to a memory buffer and releases the
shared module wrapper.

| 25G83 stub | 26B131 stub | Resolved symbol |
|---|---|---|
| `0x258457ed4` | `0x228034ca0` | `LLVMGetTarget` |
| `0x258458324` | `0x2280350f0` | `MTLMetalLibCreateExecutableWithTriple` |
| `0x258457ea4` | `0x228034c70` | `LLVMExtraMakeSharedModule` |
| `0x2584582e4` | `0x2280350b0` | `MTLMetalFunctionCreate` |
| `0x2584583d4` | `0x2280351a0` | `MTLMetalLibInsertFunction` |
| `0x258458474` | `0x228035240` | `MTLWriteMetalLibToMemoryBuffer` |
| `0x258457e94` | `0x228034c60` | `LLVMExtraDisposeSharedModule` |

In Golden Gate, `MTLWriteMetalLibToMemoryBuffer` constructs a `MetalLibObjectWriter`
and calls its `write` method in `libGPUCompilerImpl`. It returns null on the error path
and copies the resulting bytes into an LLVM `MemoryBuffer` on success. The new
`MTLGPUArchiverAddReflection` resolves the architecture from a CPU type and subtype,
then forwards the reflection buffer and an output stream to `metalfe::GPUArchiver::addReflection`.
These resolutions follow the instructions and decoded target slots. Some caches leave zeros
in parts of the indirect symbol table. The survey filters those entries when they point to
a defined symbol.

## AGX coprocessor firmware

The restore manifests list 19 Tahoe and 21 Golden Gate GPU firmware payloads under `GFX`
and `Ap,GFX1Firmware`. Each recovered IM4P matches its manifest SHA-384 digest. Each payload
has an `rkosftab` directory with tagged ARM64e Mach-O images. The disassembler preserves
the firmware VM addresses, payload offsets, retained Mach-O symbols, and instruction-section
hashes.

| Measurement | 25G83 | 26B131 |
|---|---:|---:|
| Verified IM4Ps | 19 | 21 |
| Embedded Mach-O images disassembled | 48 | 54 |
| Instruction-section bytes | 14,187,944 | 16,488,348 |
| `__rtk_version_string` | `RTKit-3255.160.4.release` | `RTKit_armv8_lightning_Oz_flto_pac-3514.41.1.release` |

All 48 matching firmware images have changed instruction-section hashes. Golden Gate adds
tag `a020` to both G17X payloads and introduces four G18G images across the primary and
secondary payloads. The M1 payload `armfw_g13g.im4p` retains tags `a000`, `b000` and `b100`.
All three gain retained `__rtk_ior` and `_gCrashLog` symbols. In the `a000` image,
`_gCrashLog` is in the new `__DATA_SHARED_RO,_RTK_EXT_SHD_DTA` section, which spans 32 KiB.
The entry point stays at
`0xffffff8000000000` and branches to `0xffffff8000000294` on both builds. The
[execution follow-up](13-macos-26-27-execution.md) now covers the control-ring consumer,
88-byte scheduler records, compute data-master callback slots, stamp retirement and host
firmware-ring draining. Full engine register programming, opcode meanings and live
Apple Silicon completion remain unverified.

## Intel and Rosetta

The native 25G342 Tahoe system collection has UUID `93336203-88E3-AA73-08FC-7C9F4D7B21E0`.
The survey captured 40 kernel images and 46,852,429 instruction-section bytes, including
IOGPUFamily, IOAcceleratorFamily2, Ice Lake and Kaby Lake accelerator code, and AMD Radeon
drivers. Dispatch reports contain six IOGPUFamily and fourteen IOAcceleratorFamily2 tables.
The native Intel IOGPUFamily device table has the same argument counts as the M1 table for
selectors 7, 9, 28 and 29.
Both Intel kernel collections match the SHA-256 digests measured on the laptop. The boot
collection has no entries matching the graphics survey filter.

The native Intel userspace cache has seven files and 3,625 images. The survey captured
53 Metal-related images and produced 52 assembly listings covering 105,003,717 instruction
bytes. The capture includes the Ice Lake and Kaby Lake Metal bundles and AMD Bronze,
Radeon X5000 and Radeon X6000 drivers. Metal has 422 classes and 9,975 method entries with
zero decode failures. Its 16,342 Objective-C ABI keys and their recorded values match
the Tahoe Rosetta Metal dump.

An interrupted transfer corrupted 81 of 693 cache chunks. After replacement, every chunk
matched the laptop's SHA-256 digest. The valid dyld optimization header points to the selector
buffer at `0x7ff822b0c8f0`. The buffer starts with dyld's reserved selector marker and
the decoded names and implementation addresses agree with all 702 overlapping `_MTLDevice`
symbols. [Apple dyld cache builder](https://github.com/apple-oss-distributions/dyld/blob/main/cache_builder/NewSharedCacheBuilder.cpp)

The native Intel `IOAccelCommandQueueCreateWithQoS` opens the accelerator service with
connection type `8`. On that connection it calls selector `5` with a `0x404`-byte structure,
writes QoS at offset `0x400`, and requests an eight-byte response. The submit wrapper uses
`IOConnectCallMethod` selector `1` with a structure of `8 + 24 × count` bytes and no scalar
arguments. These calls match the `IOAccelCommandQueue` kernel dispatch rows for
`s_set_get_info` and `s_submit_command_buffers`. The stubs resolve to the IOKit functions
in the verified native Intel cache.

### Rosetta userspace

The `x86_64` captures come from Tahoe's Apple Silicon SystemOS image and Golden Gate's
RosettaOS cryptex. Each cache has seven files. The comparison found 46 shared paths,
two Tahoe-only paths and 18 Golden Gate-only paths. The new paths include 16 AGX bundles,
`MetalMetrics` and `CompositorServices_MetalBinaryArchive`.

| Measurement | 25G83 | 26B131 |
|---|---:|---:|
| Images in the cache | 3,609 | 3,945 |
| Metal-related images surveyed | 48 | 64 |
| Instruction-section bytes | 94,526,313 | 299,702,626 |
| `Metal.framework` classes | 422 | 430 |
| `Metal.framework` method entries | 9,975 | 10,202 |

Metal has zero Objective-C decode failures on both builds. The translated cache diff shows
the same tensor auxiliary-plane types and queue descriptor `qosLevel` accessor additions as
the native arm64e diff.

The survey also disassembled the `x86_64` slices of Tahoe's 14 standalone AGX bundles,
covering 143,375,340 instruction-section bytes. All 14 match Golden Gate Rosetta cache paths.
The M1 driver has 70 classes and 3,569 method entries in Tahoe, compared with 76 classes
and 3,765 method entries in Golden Gate. Both Objective-C dumps have zero decode failures.

## Artifacts and reproduction

Large binary inputs and disassembly are under [the scratch directory](<D:/metalre-scratch/macos-26-27/>).
Each `kernel-survey` directory contains labeled assembly, symbols, and `inventory.json`.
The adjacent `dispatch.json` and `dispatch.md` contain the decoded tables, and
`iogpu-queue-decompiled.md` contains the three bodies for that build. The kernel comparison is
in `kernel-comparison-arm64e.json` at the scratch directory root.
Board-level assembly, inventories and dispatch reports are under each arm64e build's
`kernel-variants/survey` directory. `kernel-variants-comparison-arm64e/summary.json` indexes
all 27 collections and their per-pair diffs. The M1 rows point to the original `kernel-survey`
directories, which use byte-identical collection files.

Each `userspace-survey` directory contains the framework disassembly, symbol maps, Objective-C
metadata and `inventory.json`. `userspace-comparison-arm64e.json` contains the native framework
diff. The per-build `metal-discovery-decompiled.md`, `iogpu-userspace-decompiled.md` and
`agx-m1-decompiled.md` files contain the manually selected decompilations.
`iogpu-resource-device-decompiled.md` covers resource creation and device opening.
`iogpu-metal4-queue-descriptor-decompiled.md` covers the queue QoS initialization on both builds.
`mtlcompiler-32024-decompiled.md` covers the three compiler functions.
`mtlcompiler-tensor-reflection-decompiled.md` covers tensor type and extent parsing.
`gpucompiler-metallib-decompiled.md` covers the executable constructor, function insertion,
the memory-buffer writer and, on Golden Gate, reflection archiving.
`agx-comparison-arm64e.json` compares the 14 standalone Tahoe drivers with the 16 cached
Golden Gate drivers by full image path. `AGXMetalG18G` and `AGXMetalG19P` are the two
Golden Gate additions in that comparison.
`userspace-comparison-rosetta.json` links the Tahoe `25G83-rosetta/userspace-survey`
inventory with the Golden Gate inventory and assembly in
[`26B131-rosetta-survey`](<F:/metalre-26-27-archive/26B131-rosetta-survey/>).
`agx-comparison-x86_64.json` compares those Golden Gate drivers with the
[`25G83-agx-x86_64-survey`](<F:/metalre-26-27-archive/25G83-agx-x86_64-survey/>) inventory.
The verified Intel cache inventory, `cache-chunks.sha256` and `ioaccel-queue-decompiled.md`
are under `25G342-x86_64h`.
The original IM4Ps, unpacked payloads, `provenance.json` and `survey/inventory.json` are
under `agx-firmware` in each arm64e build directory. `agx-firmware-comparison-arm64e.json`
lists the matched firmware images and symbol differences.

Use `tools/metal_survey.py capture` with the cache directory or kernel collection, build,
version, and architecture. `--disassemble` requires Capstone 5. The tool writes an image
inventory with UUIDs, instruction-section hashes, symbol and import tables and, for userspace
images with ObjC metadata, ABI dumps. `tools/metal_survey.py compare` accepts two matching
architecture inventories and reports path, symbol, type-encoding and instruction-byte changes.
Use `--bundles` with the extracted filesystem root to survey standalone GPU executables. Use
`--stem` when a directory contains more than one cache architecture.
Use `--firmware` with the directory of `.bin` payloads extracted by `ipsw img4 im4p extract`.
Use `tools/kext_abi.py` with `--collection-level 0` for the surveyed Apple Silicon boot collections.

The disassembly covers the instruction-marked sections of the inventoried binaries. The
decompilation and ABI cross-checks cover selected entry points. The execution follow-up
records the remaining gaps in per-operation lowering, firmware behavior and live testing.
