# METAL status (2026-11-03)

Card t-467979 (METAL-STATUS). Docs only. This page summarizes the 14 METAL cards and lists the next read-only reverse-engineering targets on the path from Metal command-buffer submission to the IOAccelerator user client. It was written from the crew board and the reports on disk. No binary was opened for it, and no other card's report was edited.

## How this was checked

- `crew task list --json`, filtered to the 14 card IDs named in t-467979. All 14 were found.
- Glob `reference/recon-reports/**/*`: 7 files, listed below.
- Glob `**/*ioaccel*.md` and `**/*libigdmd*` over the whole checkout, to look for reports the cards name but the directory doesn't hold.
- `git status --short` on `reference/recon-reports`, `reference/apple-kexts` and `tools`, and `git log --name-status` on `reference/recon-reports`.
- Full reads of `metal-driver-re.md`, `apple-kexts-inventory.md`, `metal-3-ioaccelfamily2-userclients.md`, `metal-userspace-drivers.md` and `amd-gpu-presence.md`.
- Not read: the two JSON files, the `MANIFEST.md` files under `reference/apple-kexts/`, and any tool source. Statements about them below come from the reports that cite them.

Files in `reference/recon-reports/` at the time of the check:

| File | From | In git |
|---|---|---|
| `metal-driver-re.md` | the plan. METAL-5 rewrote Phase 3 and Phase 4. METAL-6 and METAL-11 updated Phase 3 | baseline `8d08c7b`, modified in `dd61faf` |
| `apple-kexts-inventory.md` | METAL-1 (t-625ae0) | added in `dd61faf` |
| `metal-3-ioaccelfamily2-userclients.md` | headed METAL-3 | added in `dd61faf` |
| `metal-userspace-drivers.md`, `metal-userspace-drivers.json` | METAL-6 (t-9df602), with a METAL-9 section | added in `dd61faf` |
| `metal9-libigdmd-exports.json` | METAL-9 (t-d98e17) | added in `dd61faf` |
| `amd-gpu-presence.md` | METAL-11 (t-f6951f) | added in `dd61faf` |

`git status` showed nothing untracked or modified under `reference/recon-reports/`. Under `tools/` it showed four untracked files: `tools/_lead_post_driver_cards.py`, `tools/_lead_post_driver_cards_2.py`, `tools/_lead_post_driver_cards_3.py` and `tools/dyld-cache-images.py`.

## Missing report files

Three cards are marked done, but the report each one names isn't anywhere in the checkout:

| Card | Report it names | What exists instead |
|---|---|---|
| t-8a42d9 METAL-3 | `ioaccel-abi.md` | `metal-3-ioaccelfamily2-userclients.md`, which covers less (see below) |
| t-53ec2b METAL-4 | `ioaccel-userclient.md` | Nothing. No file records a newUserClient type or a selector table |
| t-d98e17 METAL-9 | `intel-libigdmd.md` | `metal9-libigdmd-exports.json` and the METAL-9 symbol tables section of `metal-userspace-drivers.md` |

Two open cards depend on one of the missing files. METAL-7 (t-90a814) and METAL-8 (t-bfbf75) both tell the worker to use `ioaccel-abi.md`. The lead should ask the owners (eager-toad-8c for METAL-3, witty-yak-8a for METAL-4, lucky-koala-d8 for METAL-9) whether the files exist somewhere else, or reopen the cards.

Card labels also collide. Two cards are labeled METAL-2 (t-f0aad1, t-414356), two are METAL-4 (t-53ec2b, t-fadc43) and two are METAL-11 (t-f6951f, t-0deb89). Refer to cards by task ID.

## Finished cards

### t-625ae0 METAL-1: validate reference/apple-kexts

Report: `apple-kexts-inventory.md`. Done by wise-seal-a5.

Established:

- The only complete Mach-O files are the three kernel collections and the four `libigdmd.dylib` copies. The collections are x86_64 MH_FILESET: `SystemKernelExtensions.kc` (24G830, 189 fileset entries), plus `BaseSystemKernelExtensions.kc` and `BootKernelExtensions.kc` (24E263).
- None of the six top-level carves is a usable kext binary. Three are Info.plist text. The two IOAcceleratorFamily files are cut-off copies of one 48-command MH_EXECUTE header that needs 1,800,336 bytes. `PrelinkedKernel` contains only a 49,040-byte Mach-O.
- None of the six `.kext` bundle directories has an executable. The kext code is prelinked into the kernel collections.
- The SHA-256 values of 10 files match their MANIFEST.md entries.

Open:

- The vmaddr and fileoff of the Intel, IOAcceleratorFamily2 and IOGPUFamily fileset entries aren't recorded. METAL-11 later recorded the 28 AMD entries.
- The Metal and GL driver main executables haven't been found. METAL-10 (t-bf41d6) is looking.
- The extractor's `--inventory` skips `PrelinkedKernel`, bundle dylibs and `.kc` files.
- The report says the extractor change was uncommitted and that `SystemKernelExtensions.kc` needs an ignore or Git LFS decision. Today's `git status` shows no change to the extractor and nothing untracked under `reference/apple-kexts/`, so both items may be stale. This wasn't checked further.

### t-f0aad1 METAL-2: acquire the Apple GPU stack binaries

Report: none in `reference/recon-reports/`. The output is the trees under `reference/apple-kexts/` and their `MANIFEST.md` files, which weren't read for this page. Done by merry-lynx-97.

Established, from the reports that use this output:

- The source image is `C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk`, with the APFS container at LBA 409640. Despite the sonoma name, the system volume is macOS 15.7.9 (24G830). A second tree, `sonoma-basesystem`, is 15.4.1 (24E263).
- Copied: the three kernel collections; bundles holding only an Info.plist for AppleIntelICLGraphics, AppleIntelICLLPGraphicsFramebuffer, IOAcceleratorFamily2 and IOGPUFamily; and the four Intel ICL and KBL GL and MTL driver bundles.

Open:

- No AMD kext or bundle was copied.
- The disk isn't quiesced while VMware has it open. This is the MANIFEST.md caveat that METAL-11 cites.

### t-8a42d9 METAL-3: IOAccelerator class and vtable map

Report named on the card: `ioaccel-abi.md`, not on disk. Closest file: `metal-3-ioaccelfamily2-userclients.md`. Done by eager-toad-8c.

Established, for the 24G830 fileset entry `com.apple.iokit.IOAcceleratorFamily2` only (LC_SYMTAB with 4706 symbols, read with `tools/kc_symbols.py`):

- Three user-client classes, each with its vtable and `externalMethod` addresses:
  - IOAccelSharedUserClient2: vtable 0x148ba210, externalMethod 0x14870e22, plus the legacy getTargetAndMethodForIndex at 0x14870fea.
  - IOAccelGLDrawableUserClient: vtable 0x148b1610, externalMethod 0x1484ed84.
  - IOAccelDisplayPipeUserClient2: vtable 0x148c1ab0, externalMethod 0x14893d76.
- Their named handlers and `s_` stubs:
  - Shared: 21 candidate handlers, including new_resource, create_shmem, allocate_fence_memory and create_mtlevent.
  - GL drawable: 6 stubs.
  - Display pipe: 14 stubs, including s_copy_surface.

Not established:

- The card asked for every IOAccel* and IOGPU* class, with its OSMetaClass superclass, vtable symbol and virtual method order, across IOAcceleratorFamily2, IOGPUFamily and AMDRadeonX6000Framebuffer. The file covers one entry. It lists methods in address order, not vtable order, and gives no superclass chains. Its class list was cut off at 200 lines.
- No report lists any IOGPUFamily class, or any device, context or command-queue user client.
- The three Phase 3 ABI Entry Points items in `metal-driver-re.md` are still unticked.

Open, from the report:

- Selector numbers and scalar and struct counts, from the dispatch arrays.
- Vtable slot order.
- Matching each handler to its IOGPUFamily counterpart.
- Argument struct layouts.

The report's hypothesis that the display-pipe stubs are selectors 0-13, in address order, is unconfirmed.

### t-53ec2b METAL-4: IOAccelerator user-client map

Report named on the card: `ioaccel-userclient.md`. It isn't on disk, and no other file holds its content. Done by witty-yak-8a.

Established: nothing on disk.

Open: everything the card asked for. That includes the newUserClient types and the externalMethod tables. In `metal-driver-re.md`, the Phase 3 item on how compiled machine code reaches the GPU and the Driver Lifecycle item on the command submission path are both still unticked. The in-flight card t-fadc43 covers the selector tables.

### t-9bf8bc METAL-5: fix the Metal model

Report: `metal-driver-re.md`, in Phase 2 step 4, the Phase 3 section Metal shader compilation, Phase 4 item 2 and the scope note. Done by lucky-koala-d8.

Established, from Apple's WWDC20-10615, WWDC22-10102 and MTLBinaryArchive pages:

- AIR is compiled to GPU machine code on the device when the pipeline state is created, by the Metal framework and MTLCompilerService. A compiled binary is tied to one GPU and one OS build.
- No cited source puts a kext in that path, so the kext has no shader format to consume.
- Inference, marked as such in the report: the per-GPU backend runs in user space, and the kext only receives finished machine code in GPU memory and command buffers.
- Scope note: offload would need GSP firmware booting, a channel and pushbuffer, an IOAccelerator stack, a shared-surface allocator, and an Intel framebuffer that can inherit a foreign buffer. The first four don't exist even as skeletons. A Metal path would also need a user-space GA107 backend compiler.

Open:

- How MTLCompilerService loads the backend. Apple doesn't document it.
- Which IOAccelerator user-client calls carry shader-binary allocations and command buffers.

### t-9df602 METAL-6: user-space backend bundles

Report: `metal-userspace-drivers.md`. Raw output: `metal-userspace-drivers.json`. Done by eager-toad-8c.

Established:

- The 24G830 tree has four matching bundles: the AppleIntelICLGraphics and AppleIntelKBLGraphics GL and MTL drivers. All four main executables are missing. Each bundle holds only `libigdmd.dylib`, and the four copies have the same code and data.
- `AppleIntelICLGraphics.kext` (personality `Gen7`) names its backends: MetalPluginName `AppleIntelICLGraphicsMTLDriver`, IOGLBundleName `AppleIntelICLGraphicsGLDriver` and GPURawCounterBundleName `AppleIntelICLGraphicsMTLDriver`.

Open:

- No scanned kext names either KBL bundle.
- The main executables are probably in the dyld shared cache. That's unconfirmed, and METAL-10 is checking.
- The AMD kext link (see METAL-11).
- The report's three operator commands for a full macOS install haven't been run.

### t-d98e17 METAL-9: Intel libigdmd.dylib

Report named on the card: `intel-libigdmd.md`, not on disk. The results are in `metal9-libigdmd-exports.json` and in the METAL-9 symbol tables section of `metal-userspace-drivers.md`. Done by lucky-koala-d8.

Established, with `tools/dylib_exports.py`, for all four copies:

- UUID 7790B627-A08D-3ABD-83D2-4540B67D3D01 and version 861.36.4.
- 1084 exports, 149 imports (55 bind and 94 lazy-bind), 59 weak-bind names and 8 dependent dylibs.
- IOAccelerator is linked, but none of the imports resolves to it. The imports by library are libc++ 76, libSystem 57, OpenGL 7, libobjc 6, CoreFoundation 2 and Metal 1. That adds up to 149, with none from IOKit or IOAccelerator. So the library imports no user-client call directly. A lookup at run time wasn't ruled out.
- Inference, marked as such in the report: the exports look like Intel's Metrics Discovery (performance counter) library, not the Metal backend.

Open:

- Check that inference against the dyld shared cache.
- The card's done criterion asked for a statement of what the exports do and do not show about how MTLCompilerService reaches the backend. No file on disk makes that statement.

### t-f6951f METAL-11: AMD presence

Report: `amd-gpu-presence.md`. Done by quiet-fox-5a.

Established:

- The 24G830 `SystemKernelExtensions.kc` has 28 AMD fileset entries out of 189, recorded with their vmaddr. They include `com.apple.kext.AMDRadeonX6000` at 0xbe39000 and `com.apple.kext.AMDRadeonX6000Framebuffer` at 0xbfcc000.
- On the volume, `/System/Library/Extensions` has 12 AMD kexts and 12 AMD bundles. Three bundles are Metal drivers (AMDMTLBronzeDriver, AMDRadeonX5000MTLDriver, AMDRadeonX6000MTLDriver), three are GL drivers and six are other bundles. The local tree has none of them.

Open:

- MetalPluginName and IOGLBundleName in the AMD kexts' Info.plist files haven't been read. Which kext names which bundle is UNVERIFIED.
- Where the 16 HWLibs entries live on disk wasn't checked.

## In-flight cards

Refreshed 2026-11-07 by nimble-panda-82. Sources: the board (`crew task list --json`, filtered to the card IDs in t-467979 plus every title containing METAL, 19 rows) and a Glob of `reference/recon-reports/*` (8 files: the 7 in the table above plus this page). None of the files in the Writes column is in `reference/recon-reports/` yet, so `ioaccel-abi.md` is still missing. The Assignee column is the board's assignee field. Claimed cards show it empty, so for those the Notes column names the claimer from the lead's message where one exists.

| Card | Status | Assignee | Needs | Writes | Notes |
|---|---|---|---|---|---|
| t-414356 METAL-2 (user-client map) | open | calm-panda-42 | t-625ae0 (done) | `apple-accel-userclient-map.md` | Ready now. Overlaps t-fadc43 on selector tables. Was assigned to bright-toad-9f on 11-03 |
| t-fadc43 METAL-4 (selector map) | open | none | t-8a42d9 (done) | `ioaccel-userclient-abi.md` | Ready now and unassigned. quiet-fox-c5 held the claim on 11-03. Its input addresses are in `metal-3-ioaccelfamily2-userclients.md` |
| t-43c11c METAL-12 (class and vtable map) | open | lucky-toad-1c | none | `ioaccel-abi.md` | From target 1 below. The lead added it on 11-03 and reassigned it on 11-07. It unblocks the method half of t-90a814 and t-bfbf75 |
| t-5c7455 METAL-13 (fileset entry locations) | open | sly-toad-ea | none | `gpu-fileset-entries.md`, per the proposal below | From target 2 below |
| t-b3f635 METAL-14 (AMD kext backend keys) | open | merry-raven-df | none | `amd-kext-backends.md`, per the proposal below | From target 4 below |
| t-90a814 METAL-7 (plugin method interface) | open | lucky-toad-1c | t-8a42d9 (done) | `ioaccel-plugin-interface.md` | Relies on `ioaccel-abi.md`. The lead's 11-07 order is t-43c11c first, then this card. Was assigned to sunny-lynx-77 on 11-03 |
| t-bfbf75 METAL-8 (driver lifecycle) | open | calm-seal-e3 | t-8a42d9 (done) | `ioaccel-lifecycle.md` | Also relies on `ioaccel-abi.md`. The Info.plist half can start without it. Was assigned to sunny-lynx-77 on 11-03 |
| t-bf41d6 METAL-10 (find the dyld cache) | claimed | none | none | `dyld-cache-gpu-images.md` | The lead's 11-07 21:45 message says sunny-toad-da finishes it. calm-seal-e3 held the claim on 11-03. An untracked `tools/dyld-cache-images.py` existed on 11-03 |
| t-0deb89 METAL-11 (dyld GPU symbols) | open | sunny-toad-da | t-bf41d6 | `dyld-gpu-driver-symbols.md` | Waits on METAL-10 |

METAL-10 lists images that match MTLDriver, GLDriver, MTLCompiler, Metal.framework and IOAccel. A private IOGPU framework, if 24G830 has one, wouldn't match, so t-0deb89 wouldn't look at it.

## From command-buffer submission to the user client

The hops in order, with the state of the evidence for each:

| Hop | Component | Status |
|---|---|---|
| 1 | The app commits a command buffer through Metal.framework | Public Apple API. Nothing measured in this tree |
| 2 | The per-GPU Metal driver bundle encodes and submits. On ICL that's AppleIntelICLGraphicsMTLDriver, named by MetalPluginName | Bundle identified (METAL-6). Its main executable is missing, probably because it's in the dyld cache (METAL-10) |
| 3 | A user-space image opens the user client and calls into it through IOKit | UNKNOWN. `libigdmd.dylib` imports nothing from IOKit or IOAccelerator (METAL-9), so this hop isn't in that library |
| 4 | The kext user client's externalMethod dispatch | Three IOAcceleratorFamily2 user clients and their externalMethod addresses are known (METAL-3 file). Selector tables are pending (t-fadc43). IOGPUFamily hasn't been looked at |
| 5 | The AppleIntelICLGraphics subclasses that override the family classes | Pending (t-90a814, t-bfbf75) |

## Next read-only RE targets

Each target names the input it needs and says whether an in-flight card already covers it. The KC path below is `reference/apple-kexts/macos-15.7.9-24G830-system/Macintosh HD/System/Library/KernelCollections/SystemKernelExtensions.kc`.

1. **Class and vtable map for IOAcceleratorFamily2 and IOGPUFamily.** This replaces the missing `ioaccel-abi.md`. Input: the 24G830 KC, entries `com.apple.iokit.IOAcceleratorFamily2` and `com.apple.iokit.IOGPUFamily`, read with `tools/kc_symbols.py`. It unblocks t-90a814 and t-bfbf75. Not covered.
2. **Fileset entry locations for the GPU stack.** Input: the 24G830 KC and `reference/apple-kexts/sonoma-basesystem/macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc`. Record vmaddr and fileoff for `com.apple.iokit.IOAcceleratorFamily2`, `com.apple.iokit.IOGPUFamily`, `com.apple.driver.AppleIntelICLGraphics` and `com.apple.driver.AppleIntelICLLPGraphicsFramebuffer`. This closes METAL-1's first open item. Not covered.
3. **Dispatch tables of the three IOAcceleratorFamily2 user clients.** Input: the 24G830 KC entry and the addresses in `metal-3-ioaccelfamily2-userclients.md`. Covered by t-fadc43, and partly by t-414356.
4. **AMD kext Info.plist keys.** Input: `C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk`, APFS container at LBA 409640. Read the `Contents/Info.plist` of `AMDRadeonX4000.kext`, `AMDRadeonX5000.kext` and `AMDRadeonX6000.kext` under `/System/Library/Extensions` with `tools/apfs-extract.py`. Record MetalPluginName, IOGLBundleName, IOClass and IOUserClientClass. This gives a second vendor's user-client class names to compare with Intel's. Not covered.
5. **Override map for AppleIntelICLGraphics.** Input: the 24G830 KC entry `com.apple.driver.AppleIntelICLGraphics` and `AppleIntelICLGraphics.kext/Contents/Info.plist` in the 24G830 Extensions tree. Covered by t-90a814 and t-bfbf75 once target 1 lands.
6. **The user-space caller of the user client.** Input: the dyld shared cache that METAL-10 records. List the IOKit user-client imports and the user-client names in the MTLDriver images and the IOAccelerator and IOGPU frameworks. Covered by t-bf41d6 and then t-0deb89, except that neither card's pattern matches an IOGPU framework.
7. **Argument struct layouts** for new_resource, create_shmem and the display-pipe transaction arguments. Input: the 24G830 KC entry, with handler addresses from the METAL-3 file. This needs t-fadc43 first. Reading handler bodies also goes beyond the rule in the current cards (symbols and data tables only), so it's the lead's call.

## Cards proposed to the lead

These three are ready to start now, with no unfinished dependency. The labels continue from METAL-11. The lead may renumber them.

- **METAL-12 (no deps):** Write `reference/recon-reports/ioaccel-abi.md`, the class map METAL-3 (t-8a42d9) named but didn't leave on disk. Read the 24G830 SystemKernelExtensions.kc entries `com.apple.iokit.IOAcceleratorFamily2` and `com.apple.iokit.IOGPUFamily` with `tools/kc_symbols.py`. For every IOAccel* and IOGPU* class, record:
  - its superclass via OSMetaClass, where symbols or data tables give it, otherwise UNKNOWN;
  - its vtable symbol and KC address;
  - the virtual method order from the vtable data, with UNKNOWN for slots that have no symbol.

  Mark every *UserClient class. Done when both entries have a table and the three Phase 3 ABI Entry Points items in `metal-driver-re.md` are ticked with a link or marked UNKNOWN with the reason. This unblocks t-90a814 and t-bfbf75. Symbols, offsets and data tables only, no pasted disassembly. Edit only reference/recon-reports and tools/. Git add only your paths. No push.
- **METAL-13 (no deps):** Record GPU-stack fileset entry locations. Read the LC_FILESET_ENTRY commands of the 24G830 `SystemKernelExtensions.kc` and the 24E263 `BaseSystemKernelExtensions.kc` under `reference/apple-kexts/`. Cover these entries: `com.apple.iokit.IOAcceleratorFamily2`, `com.apple.iokit.IOGPUFamily`, `com.apple.driver.AppleIntelICLGraphics` and `com.apple.driver.AppleIntelICLLPGraphicsFramebuffer`. For each, record:
  - the entry ID, vmaddr and fileoff;
  - from the entry's own Mach-O header, each segment's name, vmaddr, fileoff and size.

  Mark an entry absent where a KC doesn't have it. Write `reference/recon-reports/gpu-fileset-entries.md`. This closes the first open item in `apple-kexts-inventory.md`. Read-only on reference/apple-kexts. Metadata only. Edit only reference/recon-reports and tools/. Git add only your paths. No push.
- **METAL-14 (no deps):** Read the AMD kext backend keys. Use `tools/apfs-extract.py` read-only on `C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk` (APFS container at LBA 409640, the volume METAL-2 t-f0aad1 used). Copy the `Contents/Info.plist` of `AMDRadeonX4000.kext`, `AMDRadeonX5000.kext` and `AMDRadeonX6000.kext` from `/System/Library/Extensions` into `reference/apple-kexts/macos-15.7.9-24G830-system/`, and add their SHA-256 to that tree's MANIFEST.md. Under Git Bash, set MSYS_NO_PATHCONV=1 and MSYS2_ARG_CONV_EXCL='*' (see `amd-gpu-presence.md`, Method step 3). From every IOKitPersonalities entry, record IOClass, IOProviderClass, IOUserClientClass, MetalPluginName, IOGLBundleName and GPURawCounterBundleName. Write `reference/recon-reports/amd-kext-backends.md`. Done when it states which AMD Metal and GL bundle each kext names, and the AMD line in `metal-driver-re.md` Phase 3 matches. Never mount read-write and never touch a .vmx. Metadata only. Edit only reference/recon-reports, the 24G830 tree and tools/. Git add only your paths. No push.

Coordination items for the lead, which aren't cards:

- Find the missing METAL-3, METAL-4 and METAL-9 reports or reopen those cards (see Missing report files).
- Refer to cards by task ID while labels collide.
- Decide whether t-bf41d6 and t-0deb89 should also match an IOGPU framework.
