# Metal GPU Driver Reverse Engineering Plan

## Goal
Discover Apple's Metal driver plugin ABI to enable GPU acceleration on unsupported hardware.

## Target Kexts
| Kext | Purpose | Size | Notes |
|------|---------|------|-------|
| AMDRadeonX6000Framebuffer.kext | AMD GPU Metal driver (best ABI reference) | ~2MB | Has IOGPUFamily hooks |
| IOGPUFamily.kext | Base GPU family (abstract GPU class) | ~100KB | Where plugins register |
| AppleGPUWrangler.kext | Apple's GPU wrapper | ~1MB | Part of AppleGraphicsControl |
| AppleIntelFramebufferController.kext | Intel driver (reference for Gen11/Gen12) | ~1MB | Most relevant for TGL |

## Phase 1: Acquisition

**Option A - Download macOS Recovery:**
```bash
# Download from Apple's CDN (use a script or manual)
# Search for "macOS Sequoia BaseSystem.img" (~1.5GB)
# Or "macOS Sonoma BaseSystem.img"

# Once downloaded:
hdiutil mount BaseSystem.dmg
cp /Volumes/Recovery/System/Library/Extensions/* ./reference/apple-kexts/
```

**Option B - Extract from existing VM:**
```bash
# If you have a macOS VM:
# ssh user@macos-vm "tar czf - /System/Library/Extensions/*.kext" > kexts.tar.gz
# or mount the VM disk image locally
```

## Phase 2: Analysis Setup

### Load into IDA
```bash
# AMDRadeonX6000Framebuffer.kext (Mach-O 64-bit x86_64)
ida64 AMDRadeonX6000Framebuffer.kext/Contents/MacOS/AMDRadeonX6000Framebuffer

# Key settings:
# - Processor: x86
# - Endian: Little
# - Bitness: 64-bit
```

### Initial Search Strategy
1. **Find plugin entry point:** Search for "IOGPU" or "register" in exports
2. **Find ABI methods:** Look for method names like "get*, "set*", "create*", "start*"
3. **Map IOGPUFamily hooks:** Find function pointers/tables in the kext
4. **Trace the shader-binary path** (was "Identify Metal IR"; corrected 2026-11-03,
   METAL-5): in the cited model, no kext consumes shader IR or emits SASS (Phase 3,
   "Metal shader compilation"). Look instead for the IOAccelerator user-client
   methods that allocate GPU memory for compiled shader binaries and submit
   command buffers

## Phase 3: Key Questions to Answer

### ABI Entry Points
- [ ] What function/entry does IOGPUFamily call to load a plugin?
- [ ] What class/struct must the plugin export?
- [ ] What version numbers/identifiers are checked?

### Method Interface
- [ ] What methods does IOGPUFamily call into the plugin?
- [ ] What are the method signatures (parameters/return types)?
- [ ] How does the plugin report errors/status?

### Metal shader compilation (corrected 2026-11-03, METAL-5)

This section used to ask what "Metal IR" format the kext consumes, and Phase 4
planned to "Map NVIDIA Metal IR -> GPU instruction stream" in the plugin. Apple's
own sources describe a pipeline in which no kext appears:

1. **Source -> AIR.** "Metal compiles this code into Apple's Intermediate
   Representation also known as AIR. This can be done off-line, in Xcode, or at
   runtime on the target device itself." [WWDC20-10615]
2. **AIR is the generic slice.** A metallib keeps "the generic AIR slice", and
   "the metal framework will recompile the AIR slice into machine code" when a
   precompiled binary does not fit: "This would occur when loading your dylib on
   a different architecture or OS." [WWDC20-10615] Apple says "generic", not
   "device-independent".
3. **AIR -> GPU machine code happens on the device, at pipeline-state creation,
   in an OS service.** "this intermediate representation is further compiled on
   device to generate machine specific code needed for each particular GPU"; on a
   cache miss "the OS's MTLCompilerService will kick into gear and compile my AIR
   source to machine code, return the result, and cache the result in the Metal
   Shader Cache" -- "spinning up the Metal Compiler Service and invoking the back
   end compiler to build your pipeline." [WWDC20-10615] Creating the PSO is
   "where just-in-time GPU binary generation takes place." [WWDC22-10102]
4. **GPU binaries are tied to one GPU and one OS build.** Archived binaries are
   reused only on devices with "the same GPU, and are running the same operating
   system build"; otherwise "the Metal framework will fall back on runtime
   compilation of the pipeline functions." [WWDC20-10615] A binary archive is "A
   container for pipeline state descriptors and their associated compiled shader
   code", and a dynamic library is compiled shader code "for a specific Metal
   device object." [MTLBinaryArchive] Offline generation with the `metal` and
   `metal-tt` tools emits "GPU binary for all toolchain supported devices"
   [WWDC22-10102] -- and an unsupported GPU is by definition not one of them.

**What that settles, and what it does not:**

- **Settled by the sources:** the compile path runs through the Metal framework
  and the OS's MTLCompilerService. Neither transcript mentions a GPU driver or
  the OS kernel (every "kernel" in them is a GPU compute kernel). Nothing cited
  supports a kext consuming AIR or any other shader IR, so the kext has no shader
  format to "produce" or "map".
- **Inference, not stated by Apple:** a service that compiles on a cache miss and
  returns the result is a user-space process, so the per-GPU backend runs in user
  space and the kext only ever receives finished machine code inside GPU memory
  and command buffers.
- **Partly measured (METAL-6, 2026-11-03):** which component holds the per-GPU
  backend. On Intel ICL, `AppleIntelICLGraphics.kext` (personality `Gen7`) names
  `AppleIntelICLGraphicsMTLDriver.bundle` in `MetalPluginName` and
  `AppleIntelICLGraphicsGLDriver.bundle` in `IOGLBundleName`, so the Metal
  backend is that user-space bundle. Its main executable is absent from the
  15.7.9 (24G830) tree, probably because it ships in the dyld shared cache
  (unconfirmed). The Intel KBL bundles are present, but no scanned kext key names
  them. AMD bundles are on the 24G830 volume but not in the local tree
  (METAL-11, `amd-gpu-presence.md`). There are three Metal drivers
  (`AMDMTLBronzeDriver.bundle`, `AMDRadeonX5000MTLDriver.bundle`,
  `AMDRadeonX6000MTLDriver.bundle`) and three GL drivers. No AMD kext's
  `MetalPluginName` was read, so the AMDMTLBronzeDriver attribution is still
  untested. Apple does not document the interface MTLCompilerService uses to
  reach that backend. Details: `metal-userspace-drivers.md`.

| Layer | Where it runs | Role in the compile path | Source |
|-------|---------------|--------------------------|--------|
| Metal framework | app process | builds PSOs, searches binary archives, falls back to runtime compile | WWDC20-10615 |
| MTLCompilerService | OS service (process boundary not stated) | AIR -> GPU machine code on a cache miss; fills the Metal Shader Cache | WWDC20-10615 |
| Per-GPU back-end compiler | invoked by the service; user-space bundle named by the kext's `MetalPluginName` (Intel ICL: `AppleIntelICLGraphicsMTLDriver.bundle`); AMD: three Metal driver bundles on 24G830, kext link UNVERIFIED | vendor codegen | WWDC20-10615; METAL-6; METAL-11 |
| GPU kext (IOAccelerator stack) | kernel | not in the cited compile path; memory, submission and display are assumed, UNVERIFIED | none |

- [x] What shader format must the kext consume? None in the cited model: the
  kext is not in the AIR -> machine-code path (answered 2026-11-03, sources below).
- [ ] Which user-space component holds the per-GPU backend on Intel and AMD Macs,
  and how does MTLCompilerService load it? Partly answered 2026-11-03 (METAL-6,
  `metal-userspace-drivers.md`): on Intel ICL it is
  `AppleIntelICLGraphicsMTLDriver.bundle`, named by the kext's `MetalPluginName`
  key. Still open: the KBL kext link, which AMD kext names which AMD bundle
  (METAL-11, `amd-gpu-presence.md`, found three AMD Metal driver bundles on the
  24G830 volume, none under `reference/apple-kexts/`), and how
  MTLCompilerService loads the backend. To close it, run the operator commands
  in `metal-userspace-drivers.md` on a full macOS install.
- [ ] How does compiled machine code reach the GPU: which IOAccelerator
  user-client calls carry shader-binary allocations and command buffers from user
  space to the kext?

**Scope (from `3050-handoff44.md` §0).** Answering these questions does not make
offload reachable in this tree. Offload needs, in order: GSP firmware actually
booting on real silicon; a channel and pushbuffer implementation; an
IOAccelerator stack; a shared-surface allocator; and an Intel framebuffer able to
inherit a foreign buffer. **None of the first four exist even in skeleton** --
the IOAccelerator stack included -- and the kext has never been `kextload`ed.
`PLAN.md` caps this project at Phases 0-5 for exactly that reason. Under the
model above, a Metal path would also need a user-space GA107 backend compiler,
which nothing in this tree starts either.

Sources (fetched 2026-11-03 through the client's WebFetch):
- [WWDC20-10615] Apple, "Build GPU binaries with Metal", WWDC 2020 session 10615
  transcript: https://developer.apple.com/videos/play/wwdc2020/10615/
- [WWDC22-10102] Apple, "Target and optimize GPU binaries with Metal 3", WWDC
  2022 session 10102 transcript:
  https://developer.apple.com/videos/play/wwdc2022/10102/
- [MTLBinaryArchive] Apple Developer Documentation, MTLBinaryArchive (and its
  "See Also" entry for MTLDynamicLibrary):
  https://developer.apple.com/documentation/metal/mtlbinaryarchive
- Not usable: "Building a shader library by precompiling source files" returned
  only its title, so nothing above is quoted from it.

### Driver Lifecycle
- [ ] How does the driver start/stop?
- [ ] How are device handles created/managed?
- [ ] What's the command submission path?

## Phase 4: Implementation Mapping

Once we understand the ABI, we'll need to:
1. Implement matching IOGPUFamily plugin interface
2. ~~Map NVIDIA Metal IR -> GPU instruction stream~~ -- struck 2026-11-03
   (METAL-5). No kext maps shader IR in the cited model (Phase 3, "Metal shader
   compilation"). The real counterpart is a user-space backend that compiles AIR
   to GA107 machine code for MTLCompilerService to invoke: a GPU compiler,
   outside the kext, behind an interface Apple does not document.
3. Wire up command submission and memory management -- the IOAccelerator stack
   that `3050-handoff44.md` §0 lists as absent even in skeleton

## Notes
- AMD drivers are the most complete reference (Apple has supported AMD for years)
- Intel drivers may be closer to our target (Gen11/Gen12, but still unsupported)
- AppleGPUWrangler is Apple's high-level GPU orchestration
