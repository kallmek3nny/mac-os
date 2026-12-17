# Experimental Tiger Lake blitter backend

Target: 8086:9a68. The original probes remain read-only. IntelGtBringup is a separate hardware writer, included in the kext Makefile and registered through its own IOKit personality.

## Code implemented

- GT/render forcewake, exclusive provider ownership, cold-BCS0 checks and refusal to take over an existing accelerator.
- Owned DMA allocation with IODMACommand mapped-address checks; private four-level PPGTT; uncached CPU view; GGTT residency only in absent entries.
- Gen12 XCS register-state stream, owned BCS0 workaround pages (including AUX invalidation), privileged 64-bit context descriptor, BCS0 ELSQ submission and GPU-written flushing fence.
- A serialized, reusable `copySurface32` kernel API. Batches are not rewritten until the previous GPU fence and expected Gen12 context-switch-away-to-idle CSB event both arrive. Timeout disables the queue and attempts bounded BCS0-only recovery; DMA ownership is retained until a separately verified teardown.
- The host-executable CSB waiter commits its head only after an accepted acknowledgement, with 1000 polls, 10 stale retries per slot and an explicit 11000-entry cap. The IOKit adapter publishes `GTBringupCsbWait*` and `GTBringupCsbAck*` evidence.
- Bounds-checked, header-only command encoder in IntelGtBlitter.hpp. It accepts no userspace commands or physical addresses.
- Administrator-only IntelGtBlitUserClient, pointer-free fixed-size surface ABI in IntelGtBlitABI.h, and an iggt-blit macOS client. The current copy/fill ABI advertises a 64 KiB limit; kernel staging uses 4 KiB chunks. Neither path offers a CPU fallback.
- Stage-4 BGRA8 image upload through selector 7, using BCS0 to copy bounded row bands into the inherited linear BGRX8888 scanout. Live plane, original GGTT pages and private mappings are checked around submissions.

## Build status

The command encoder, then in IntelGtBlitter.cpp (now header-only IntelGtBlitter.hpp), was cross-compiled with Clang for x86_64-apple-darwin24 using -mkernel -fapple-kext, producing a Mach-O x86-64 object at artifacts/gt-build/IntelGtBlitter.o. This compiles the production command encoder, not a test replacement.

On 2026-11-15 the recreated VMware guest built and linked the CSB/firmware-plan checkpoint and userspace client with Apple clang 17 on macOS 15.7.9 (24G830). `kextlibs` against the matching 24G830 KDK reported no unresolved symbols. The client passed usage and missing-backend checks. The Windows host suites and Clang shim additionally cover the production pure helpers and source syntax. Hardware execution remains unverified. The last fully validated checkpoint is recorded in `intel-handoff54.md`; image-upload development and its pending native validation are in `intel-handoff55.md` at the repository root.

For another native build, copy the current phase0-kext sources to a writable directory in the build guest. The iggt-blit client is a host tool, so its source is `tools/iggt-blit.cpp`, outside the kext directory; `make gt-blit-tool` reads it from a `tools/` directory beside `phase0-kext/`, so copy that file into a sibling `tools/` directory as well. If using the payload helper, copy the client source after that helper recreates its work directory. Then run, inside the copied `phase0-kext/`:

```sh
make
make gt-blit-tool
```

Current source-payload fingerprints are recorded in the repository-root `OPERATOR-ACTION-step7-build.md`. The Makefile serializes the built Info.plist as canonical XML because IOCFUnserialize rejects CRLF even when plutil's syntax check succeeds. Symbol checks need the matching KDK's Extensions repository; the installed OS omits separate library executables.

## Experimental hardware enablement

Startup now records two complete read-only MCR topology snapshots after BAR/forcewake validation, before stage 1 releases wake. `GTBringupMcr*` properties report raw readings, per-read validity, stable topology and the proposed selector. The existing range table establishes GT forcewake for the fuses and always-on access for the selector. `GTBringupMcrSteeringApplied` remains false; no MCR selector write is performed.

The repository-root `OPERATOR-ACTION-intel-gt-stages.md` gives the per-stage evidence and rollback. `tools/iggt-capture.py` captures the exact target provider, running boot arguments and driver logs, reporting PASS, FAIL or INCOMPLETE without submitting work. At stage 5, `GTIrqCount` and cumulative `GTIrqObservedBits` record delivered BCS0 interrupts; `GTIrqLatchedOff` distinguishes fallback. Arming alone does not prove delivery. Publication runs in thread/work-loop context, outside the primary interrupt filter.

Only after a successful native build and installation does the `iggt-bringup` boot argument select a stage, 1 to 5 (stage table below). Without it, or with any other value, start() declines before PCI open, MMIO mapping or any hardware write (IntelGtBringup.cpp:819-821).

Example userspace operation after the hardware backend is ready:

```sh
sudo ./build/iggt-blit input.bgra output.bgra 16 16 64
```

That requires a 1024-byte BGRA input. Output is written only after the GPU operation succeeds. It is an application-accessible blit operation, not IOAccelerator or Metal support.

### User-client buffer transport

The fixed COPY and FILL response structures exceed Apple's 4096-byte inline IPC limit. The user client now supports their descriptor-backed transport, validates exact ABI lengths before allocating, prepares input/output descriptors in their respective directions, and uses owned CPU staging around the existing dispatcher. Descriptors borrowed from XNU are completed, not released. Short transfers and preparation/completion failures return errors; descriptor output is copied back only after successful dispatch. See `reference/apple-iokit-transport/PROVENANCE.md` for the pinned Apple source contract.

Release, sleep and unload after submission (updated 2026-11-15). `submitBatch()` takes a self-retain and retains all DMA ownership. `stop()` and `setPowerState(0)` disable new work, then call `releaseOwnedEngine()`. `IntelGtTeardown.hpp` permits release after an ordinary CSB retirement or a proven BCS0 reset, followed in either case by a fresh STOP_RING/MODE_IDLE/empty-ring check. Uncertain engine-register, GGTT or private-page-table restoration re-quarantines the remaining backing. The self-retain is dropped only after everything is released. The idle-sleep assertion remains held while resources are owned; demand sleep reaches the power-down path. Wake never re-enables the queue.

### BCS0 hang recovery

The ordinary `write32()` path now consults `IntelGtRegSemantics.hpp`: only exact classified 32-bit locations may be written. Plain/masked software fields receive meaningful readback checks; doorbells, write-only/W1C registers and ACK/self-clearing paths report issuance, leaving completion to their existing waits. `GTBringupWrite*` diagnostics distinguish those outcomes. The primary-interrupt writer remains separate.

`IntelGtReset.hpp::igGtrRecoverBcs0()` is used by `IntelGtBringup::recoverOwnedEngine()` after a failed doorbell, fence wait or CSB retirement. It requires exclusive engine ownership and disabled submission. The host suite executes this same callback-based sequence:

1. Assert STOP_RING and the Tiger Lake prefetch-disable workaround; verify idle.
2. Decode pending MI_FORCE_WAKE domains from both halves of MSG_IDLE_BCS and await their power-domain acknowledgements.
3. Request READY_TO_RESET with a 700 us polling budget. A timeout or CAT_ERROR refuses the reset.
4. Write only GEN11_GRDOM_BLT to GDRST twice, waiting up to 2000 us for each acknowledgement, then settle for 50 us. A pending foreign reset is refused.
5. Cancel the reset request, reassert STOP_RING/prefetch-disable, discard the private ring commands, reset its saved head/tail and clear the private HWS/fence. Rebind HWS and seed both CSB pointers to slot 11 twice.
6. Verify the stopped hardware ring is empty. Only then publish `GTResetQuiesced = true`.

`GTResetVerdictName`, `GTResetPhase`, `GTResetRegister`, `GTResetRegisterValue`, `GTResetDomainPasses`, `GTResetPendingFwMask`, `GTResetRequestCancelled` and `GTResetQueueReinitialized` report the outcome. `GTQueueFaulted` stays true. The failed operation returns an error even after a successful reset; it is never replayed or reported as CSB-retired. Backing is released only by the teardown path above. A failed reset leaves the backing quarantined. Global-GPU and display resets are never requested.

Source: Linux v6.12 `intel_engine_cs.c` stop/MI-forcewake sequence, `intel_reset.c` Gen8 preparation and Gen6 domain reset, and `intel_execlists_submission.c` CSB/HWS setup, all under `reference/i915/`. Exact citations are beside the constants and executor in `IntelGtReset.hpp`.

### BCS0 cache defaults

`IntelGtMocs.hpp` validates two stable samples of inherited UC entry 3: global MOCS at 0x400c must be 5, and the upper 16-bit L3 lane at 0xb024 must be 0x10. Stage 2 captures these values and the cold engine defaults without changing cache registers. Stages 3–5 apply masked CMD_CCTL value 0x3fff0306 through the register-semantics writer. The inherited global tables are rechecked before every dispatch.

The owned ring receives a BLIT_CCTL LRI prefix preserving unrelated bits from the cold sample. Both source-required BCS0 barriers surround the ordinary LRI; each includes the existing AUX invalidation sequence. Prefix plus private-PPGTT BB_START totals 36 dwords / 144 bytes and uses the existing bounded ring writer for wrap and capacity checks. This does not modify global MOCS/L3 tables.

Cache-register ownership is recorded before a store, with a service self-retain. Even a failure before the first submission must prove the engine stopped and empty before restoring attempted defaults. IRQ restoration comes first, then BLIT_CCTL/CMD_CCTL, then the existing resource teardown. A mismatch, including loss of sampled reserved CMD bits after reset, keeps ownership quarantined. `GTBringupMocs*` properties expose capture, programming, dispatch, prefix and restoration outcomes. The initialization audit is in `INTEL-GT-WORKAROUNDS.md`.

### BCS0 context workaround pages

`buildContext()` now calls the bounded `igGtWaBbWriteBcs0Context()` helper after composing the LRC and private PPGTT root blocks. Linux's COPY context occupies two pages including HWSP; the indirect and per-context workaround pages follow at indices 2 and 3. Both must fit the context reservation and the already-installed GGTT prefix before their pointers are exposed.

The TGL BCS0 indirect batch contains timestamp restore, scratch restore and the required eight-dword AUX-invalidation sequence: 22 dwords padded to 32. For context GGTT base `B`, slot `0x13` is `(B + 0x3000) | 5`, slot `0x15` is `(B + 0x2000) | 2`, and slot `0x17` is `0x340`. `GTBringupWaBbVerdictName`, `GTBringupWaBbPage`, `GTBringupWaBbMappedPages`, `GTBringupWaBbIndirectWords`, `GTBringupWaBbPerCtx`, `GTBringupWaBbIndirectCtx` and `GTBringupWaBbOffset` report the composition.

The source basis is recorded in `reference/i915/PROVENANCE.md`; the RCS and other-XCS raw emitters remain partial rehearsals. Only the source-backed BCS0 wrapper is wired into this backend.

### Stages

| `iggt-bringup` | start() at this stage | Runtime interface |
| --- | --- | --- |
| 1 | Opens the 8086:9a68 provider only if no accelerator is attached, maps BAR0 and acquires GT and render forcewake (IntelGtBringup.cpp:827-849), then releases forcewake and registers (IntelGtBringup.cpp:854). The PCI open and BAR map are kept until stop(). | None. |
| 2 | Stage 1 with forcewake kept, then claims BCS0, allocates the owned DMA pool, stages the persistent surface, installs the GGTT entries and builds the context (IntelGtBringup.cpp:855-858). cleanup() then restores all of it, or quarantines at a PPGTT restore it cannot prove (IntelGtBringup.cpp:775-788), and the service registers with `GTMemorySetupCompleted` (IntelGtBringup.cpp:859). Nothing is submitted. | None. |
| 3 | Stage 2 without the cleanup, then one 32x32 self-test copy that must fence, retire through the CSB and match (IntelGtBringup.cpp:507-532, :873). A failure before the first submission cleans up and declines (IntelGtBringup.cpp:874). After a submission the service stays registered, even on failure (IntelGtBringup.cpp:883-886). | Stage 3 only, after the self-test completed: the user client (IntelGtBringup.cpp:656), copySurface32 (IntelGtBringup.cpp:684), the IntelGtFill.cpp entry point (:38) and the persistent-surface calls (IntelGtPersistentSurfaces.cpp:83, :127, :164, :201). |
| 4 | Stage 3 with mapScanout() before the first submit. A refusal submits nothing, cleans up and stays registered. After the self-test retires, one 128x128 white fill goes into the inherited scanout. See Stage 4 below. | Administrator-only user client: selector 6 fills a rectangle; selector 7 uploads BGRA8 pixels to a compatible scanout. Offscreen copy/persistent-surface operations retain their stage-3 gates. Selectors 8-11 add GPU scroll and the shadow back buffer (present path section below); they change nothing at boot. |
| 5 | Stage 3 plus the BCS0 interrupt (GT-2, t-b13634). armInterrupt() runs after buildContext() and before the first submit (IntelGtBringup.cpp:199-262, :864). It unmasks only the BCS0 user and context-switch bits (IntelGtBringup.cpp:56-58, :225-243) and sets the GT master enable only if it was off (IntelGtBringup.cpp:250-256). The self-test batch adds MI_USER_INTERRUPT after the fence store (IntelGtBringup.cpp:499-501). The fence and CSB waits sleep until the interrupt or 1 ms and keep their 1000-step bounds (IntelGtBringup.cpp:306-317, :539-579, :635-642). If arming fails, `GTIrqArmed` is false and the waits are the stage 3 IOSleep(1) polls (IntelGtBringup.cpp:307, :864). While quarantined the interrupt stays armed: restoreInterruptMasks() is release step 0 and runs only after cleanup()'s quarantine check (IntelGtBringup.cpp:758-763). | None. Every runtime entry point requires stage 3 or 4. |

## Stage 4 present path: GPU scroll and a shadow back buffer (2026-12-03)

Added without hardware access; cross-compiled against real XNU headers and host-tested only. Nothing here runs at boot: `start()` is unchanged at every stage, and every operation below happens only when an administrator client calls a selector at `iggt-bringup=4`.

Selector 7 is not a present path. It stages 4 KiB of pixels per batch, so a 1920x1080 frame is 2032 synchronous submissions. The four new selectors make one batch move a whole rectangle:

| Selector | Name | What one call does |
| --- | --- | --- |
| 8 | `IGGT_SCANOUT_SCROLL32_SELECTOR` | One `XY_SRC_COPY_BLT` copying a rectangle of the inherited scanout to another place on it. No pixel crosses the user/kernel boundary. |
| 9 | `IGGT_BACKBUFFER_OPEN_SELECTOR` | Allocates a driver-owned BGRX8888 buffer with the scanout's exact width, height and pitch, maps it for the device, and hangs fresh leaf tables from private `pd[33..]` (the scanout window is `pd[1..32]`). Returns the geometry. The caller maps it with `IOConnectMapMemory64(IGGT_BACKBUFFER_MEMORY_TYPE)`. |
| 10 | `IGGT_BACKBUFFER_FLUSH32_SELECTOR` | CLFLUSHes the rectangle, then one batch copies it from the back buffer to the same rectangle of the panel. A full-screen flush is one submission. |
| 11 | `IGGT_BACKBUFFER_CLOSE_SELECTOR` | Clears `pd[33..]` with read-back and frees. Closing the connection does the same. |

`IntelGtPresent.hpp` holds all of the arithmetic and is executed by `tests/test_intel_gt_present.cpp` (335 checks) against a literal-decode simulated blitter. `IntelGtPresent.cpp` is the IOKit shell; `tests/test_intel_gt_present_shape.py` pins its ordering (flush before submit, validation around every submit, PD cleared before anything is freed, ownership checks in the user client).

Rules it keeps: no display register write, no GGTT write, no MMIO in `IntelGtPresent.cpp` at all, no user-supplied GPU address, refusal instead of clipping, `validateScanoutMapping()` before and after every submission, and quarantine instead of free when a PD clear cannot be read back. `cleanup()` releases the back buffer before the scanout tables.

Unwitnessed and worth knowing before the first run:

- An **overlapping** scroll (the two rectangles share pixels, i.e. every real scroll) relies on Intel's documented `XY_SRC_COPY_BLT` behaviour: the engine picks the copy direction. Nothing in `reference/i915/` exercises that and this project has never run it. The response reports `overlapped = 1` and `GTPresentScrollOverlapped` records which form the last scroll used. A non-overlapping scroll and every flush do not depend on it.
- The back buffer's GPU leaves use the same UC PAT entry as every other surface here, and the kernel flushes the CPU cache for each rectangle before the GPU reads it. That is a conservative policy, not a measured requirement: upstream i915 documents shared-LLC platforms such as Tiger Lake as coherent for GPU access even with uncached objects (that text is not vendored here). The flush costs about 130,000 `CLFLUSH`es for a full 1080p rectangle and proportionally less for a damage rectangle. Measure `--backbuffer-demo`'s milliseconds per flush first; removing the flush is a hardware experiment, not a host edit.
- `GTPresentDeviceMapperPresent` records whether the GPU sits behind an IOMMU mapper. Both cases are handled; only one will be exercised on the laptop.

Userspace:

```sh
sudo ./build/iggt-blit --scanout-scroll 0 100 0 0 1920 980   # scroll the screen up 100 rows
sudo ./build/iggt-blit --backbuffer-demo 300                 # full paint, then a bouncing box, damage flushes only
```

The demo prints the flush count and milliseconds per flush. WindowServer keeps drawing into the same framebuffer, so the picture is a visual proof and not a stable desktop.

## Stage 4: borrowed inherited scanout (t-d0bcef)

Goal: the first BCS0-drawn pixels on the real panel. Before this change the private PPGTT mapped only the 32-page pool and the persistent arena, so no blit could reach the surface IntelFbPresentProbe presents. `iggt-bringup=4` runs stage 3 unchanged and adds one rectangle fill into that surface. Stages 1-3 behave exactly as before. The boot argument then accepted 1-4; since stage 5 (GT-2, t-b13634) it accepts 1-5 (IntelGtBringup.cpp:821).

### Source findings

Linux v6.12 i915. Unvendored paths are under `drivers/gpu/drm/i915/` at tag v6.12.

- (a) GGTT PTE layout. On Tiger Lake a GGTT PTE is `addr | GEN8_PAGE_PRESENT` (reference/i915/intel_ggtt.c:277-287, `gen8_ggtt_pte_encode`). PRESENT is bit 0 (reference/i915/intel_gtt.h:152) and the address is `GEN12_GGTT_PTE_ADDR_MASK` = `GENMASK_ULL(45, 12)` (intel_gtt.h:100). `GEN12_GGTT_PTE_LM` (intel_gtt.h:97) marks device-local memory, which integrated TGL does not have. Linux finds the inherited plane's pages the same way: it reads the GGTT PTE for PLANE_SURF and masks it (display/intel_plane_initial.c:54-71). So the scanout pages are found by reading the PTEs at BAR0+0x800000 for PLANE_SURF through PLANE_SURF+extent.
- (b) PPGTT mapping of stolen (DSM) pages: yes. i915 adopts the inherited framebuffer as an object in the stolen region (display/intel_plane_initial.c:76, :175). Stolen scatterlists carry DSM DMA addresses (gem/i915_gem_stolen.c:639). A framebuffer object can be exported as a GEM handle; only userptr objects are refused (display/intel_fb.c:1889-1902). execbuffer binds every looked-up object into the context VM, which is the PPGTT (gem/i915_gem_execbuffer.c:888-925, `i915_vma_instance(obj, eb->context->vm)`). The stolen regions' `private` flag (gem/i915_gem_stolen.c:973, :994) only blocks userspace placement at create time (gem/i915_gem_create.c:314); it does not restrict binding. `gen12_pte_encode` builds the PPGTT PTE from the address, PAT and flags only, with no stolen-memory case (gt/gen8_ppgtt.c:61-84).
- Cache selection. TGL has no eDRAM, so `HAS_WT` is false (i915_drv.h:657-659) and the adopted framebuffer gets `I915_CACHE_NONE` (display/intel_plane_initial.c:189-190). `TGL_CACHELEVEL` maps that to PAT index 3 (i915_pci.c:58), and `tgl_setup_private_ppat` programs PAT 3 as `GEN8_PPAT_UC` (gt/intel_gtt.c:547). The borrowed leaves use `fPatIndex`, the UC entry claimEngine() already selected.

### Code

- IntelGtScanoutMap.hpp is the dependency-free arithmetic: no IOKit types, no MMIO. It is registered in tests/check-kext-syntax.bat. `igGtScanoutPlanMap` turns PLANE_SURF and the extent into a GGTT index run. That run must fit inside `fGGTTEntries` and must not overlap the pool run installGGTT() reserved. `igGtScanoutGgttPage` decodes one read-back PTE and refuses entries that are not present, are LM, or name address 0. `igGtScanoutBuildLeaves` and `igGtScanoutBuildPdEntries` produce the private entries. `igGtScanoutFillRect32` turns a pixel rectangle into a `gtEncodeFill32` destination. It refuses any rectangle that is not wholly inside the visible plane rather than clipping it. The window starts at GPU 0x200000 (pd[1..32]) and holds up to 16384 pages (64 MiB, enough for 3840x2400x4). pd[0] holds the pool, guard and persistent arena and never shares a table with a borrowed page.
- IntelGtScanout.cpp holds the IntelGtBringup members.
  - `mapScanout()` runs at stage 4 only, after the engine claim, PAT discovery, PPGTT allocation and installGGTT(), and before the first submit, so no context has walked pd[1..] yet. It takes two complete pipe A plane 1 samples: CTL, STRIDE, SIZE, SURF, OFFSET, SURFLIVE and POS. They must match, the source offset must be zero, and the programmed surface must be live and unencrypted. `igPresentVerdict()` must also accept the layout, excluding tiled, compressed and rotated planes. It checks pixel size and fill geometry before allocating anything and requires pd[1..] to be zero. It then allocates contiguous leaf tables (uncached CPU view, bound through IODMACommand, 46-bit), retains the original GGTT PTEs, builds private leaves and installs PD entries with read-back. The original mapping is revalidated before reporting success.
  - `fillScanoutRect32(x, y, w, h, color)` runs under `fQueueLock`. It requires stage 4, a completed and retired self-test, no fault, and an installed mapping. It encodes with `gtEncodeFill32` and submits through `submitBatch()`, the same fence and CSB-retirement wait that fillPersistentSurface32() uses. Callers name pixels, never GPU addresses. The administrator-only user client exposes it through selector 6; `iggt-blit --scanout-fill x y width height color` uses that selector.
- start(). At stage 4 `mapScanout()` runs before `submitCopy()`. If it refuses, nothing is submitted: the driver cleans up like stage 2 and stays registered so `GTScanoutState` can be read. After the self-test copy retires, `drawScanoutProbe()` fills 128x128 at (32,32) with 0xFFFFFFFF and publishes `GTScanoutFillCompleted`. 0xFFFFFFFF is white in both XRGB8888 and XRGB2101010, so the result does not depend on the open PLANE_CTL format decode (t-a7929c).
- cleanup(). `releaseScanout()` runs first, before releasePersistentSurface() and before the PPGTT pages are released. It clears pd[1..] with read-back and frees only the driver-owned tables, never the scanout pages. If a clear cannot be proven, the tables are kept, the driver quarantines (`GTScanoutQuarantined`, `GTBringupScanoutQuarantined`) and DMA is retained.
- Unchanged: there are no display register writes and no GGTT PTE writes (the GGTT is only read), and the IntelGtProbe.cpp write bans are untouched.

### Image upload and current-mapping checks

`IntelGtScanoutUpload.hpp` is the host-executable upload coordinator used by
`copyScanoutRect32()`. It accepts at most 64 KiB, 1024x1024 input dimensions and
a pitch up to 4096 bytes in multiples of four. The input format is BGRA8 without alpha blending;
the target must be linear BGRX8888. Source and display pitches are independent.
Each row band is staged only into the existing owned source page, encoded with
`gtEncodeCopy32()`, then submitted through `submitBatch()`. The next band cannot
reuse its scratch or command storage until the previous fence and CSB retirement.

The administrator-only selector 7 uses a 65564-byte descriptor-backed request
and an 8-byte response. No user-provided GPU address or batch is accepted.
`GTScanoutCopyVerdict`, `GTScanoutCopyRows`, `GTScanoutCopyBands`,
`GTScanoutCopyBytes`, `GTScanoutCopyIOReturn` and `GTScanoutCopyCompleted` record
progress; only full successful completion publishes Completed=true.

`validateScanoutMapping()` compares fresh plane observations with the original
snapshot and checks the retained GGTT entries, private leaves and PD entries.
It runs before every upload band, after the last band, and around existing fills.
A detected change latches the mapping unusable. `GTScanoutLiveVerdictName`,
`GTScanoutLiveChecks` and `GTScanoutMappingCurrent` expose the result.
Matching samples establish observed stability, not a lock on an external display
owner. Uploads are not atomic flips: a later failure can leave earlier bands
visible, and concurrent framebuffer writers can overwrite pixels.

### Native GPU known-answer client

At stage 3, `sudo ./build/iggt-blit --self-test` performs 48 COPY/FILL calls on
one connection. It verifies every returned pixel, row gap and unused response
byte against changing known-answer patterns. Cases include padded strides,
multiple scratch bands, maximum 64 KiB surfaces and a 4096-byte pitch. The
number of submissions exceeds one full command-ring wrap. Transport failure,
short/oversized replies, stale data and incorrect padding all fail the run.
Host fake-transport tests check this client but do not execute the GPU.

At stage 4, `sudo ./build/iggt-blit --scanout-demo 32 32` uploads a fixed 128x128
color checker. `--scanout-copy image.bgra x y width height pitch` uploads a file
through the same selector. Both validate the completed response and connection
close; record the actual panel result separately from the command's return code.

### Status

The host Clang shim parses IntelGtScanout.cpp, IntelGtBringup.cpp and IntelGtPersistentSurfaces.cpp successfully, and their native Apple-SDK compilation/link passed on 2026-11-15. Hardware validation remains open. Stage 4 targets the inherited visible scanout; the recovery and teardown rules above apply to it as well as to stages 3 and 5.

## Gate results

Rerun on 2026-11-03 for t-043f32. This was a docs-only pass: no source edits and no payload rebuild.

| Gate | Exit | Result |
| --- | --- | --- |
| `tools/check-prepare-balance.py` | 0 | OK: 149 checks. Every release is guarded by a flag that tracks its acquire (4 pair kinds known). |
| `tools/check-header-coverage.py` | 1 | 2 FAIL, both outside the Intel GT work. `NVGspFwsecVbios.hpp` and `NVGspStatusQueueInit.hpp` are dependency-free, but section 1 of tests/check-kext-syntax.bat never parses them standalone. No Intel GT header is reported. |
| `tests/check-kext-syntax.bat` | 1 | `SYNTAX GATE FAILED`. The only failing step is the section 2 call to check-header-coverage.py above. The one counted section in the log reports 16/16 passed, 0 failed. No other FAIL line appears in the log. |

The syntax gate will pass once the owners of the two NVGsp headers add each one to section 1 (`"!CLANG!" %HDRFLAGS% -x c++ phase0-kext/<header>`). This pass leaves the .bat and those headers unchanged.

## Remaining acceleration work

Real Tiger Lake execution; relevant context/engine workarounds and CSB errata validation; proper retirement/reset/power management; scalable GPU-resident surface allocation; native macOS acceleration interfaces and userspace driver/compiler support. Staged small blits are not a performance claim and do not accelerate WindowServer, Metal or OpenGL.

## Source basis

Existing vendored Linux v6.12 intel_lrc.c/h, intel_lrc_reg.h, intel_engine_regs.h, intel_gpu_commands.h, intel_execlists_submission.c, intel_ggtt.c and intel_gtt.h provide register/state/descriptor/command/CSB references. Those references do not prove that this macOS port executes correctly.
