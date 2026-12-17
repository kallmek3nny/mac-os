# Loader root cause found and fixed; GT-only bundle; Linux compile gate — 2026-12-03

Continues `intel-handoff66.md`. Written from a cloud Linux session with NO
access to the laptop, the macOS VM or the Windows host. Nothing in this file is
hardware evidence. Everything marked MEASURED was measured on files in this
checkout.

Follow-up from the laptop bring-up session: [Experimental Tiger Lake cache bootstrap](INTEL-GT-EXPERIMENTAL-CACHE.md)
records the measured stage 2 blocker, the opt-in implementation, and the
conditions for a hardware test.

## 1. Why OpenCore said "Invalid Parameter" (MEASURED)

`artifacts/gt-build/native-20261115T232051Z.tar.gz` is the bundle handoff66
tried to boot. Its executable contains **no `_kmod_info`, no `__start`, no
`__stop`, no `__realmain`, no `__antimain`**:

```
llvm-nm NV3050Probe.kext/Contents/MacOS/NV3050Probe | grep -iE "kmod|__start|__stop|realmain|antimain"
(no output)
```

A kext without a kmod_info record cannot be started by any loader. OpenCore's
injector looks the symbol up before it links anything and answers
EFI_INVALID_PARAMETER, which is exactly "Invalid Parameter, before any
local-relocation line". The relinked GT-only bundle failed identically because
it was linked from the same objects with the same missing record. It was never
a relocation problem and only the FIRST failure was about IOGraphicsFamily.

The Makefile linked `-lkmod` and its comment said that library "supplies the
kmod_info start/stop glue". libkmod.a supplies `_start`/`_stop` only. The record
is the kext's own translation unit (Xcode generates it as `<Product>_info.c`).
With no record nothing referenced `_start`, so ld pulled zero members out of the
archive and still exited 0. `tests/test_kext_makefile.py` asserted `-lkmod` was
on the link line, which was true the whole time.

## 2. What changed

| File | Change |
|---|---|
| `phase0-kext/NV3050Probe_info.c` | NEW. The kmod_info record (`KMOD_EXPLICIT_DECL`), `_realmain`, `_antimain`, `_kext_apple_cc`. Identity overridable with `-DKEXT_BUNDLE_ID` / `-DKEXT_BUNDLE_VERSION`. |
| `phase0-kext/Makefile` | Compiles the record (`C_SOURCES`, `CC`, `CFLAGS`, `%.c` rule), links it, and runs `check-loadable` after every link: `nm` must show an external `_kmod_info` plus `__start` and `__stop` or the build FAILS and deletes the output. New target `make gt-kext`. |
| `phase0-kext/IntelGtAccel-Info.plist` | NEW. Plist of the GT-only bundle: no IOGraphicsFamily, one personality (`IntelGtBringup`). |
| `tools/check-kext-macho.py` | NEW. Pure-Python Mach-O reader. Run it on the host against a built bundle BEFORE rebooting the laptop. |
| `tests/test_kext_kmod_glue.py` | NEW, 25 tests. |
| `tests/test_kext_gt_bundle.py` | NEW, 31 tests. |
| `tests/test_check_kext_macho.py` | NEW, 28 tests, including the real refused bundle read out of the archive in memory. |

## 3. The GT-only bundle

`make gt-kext` produces `build/IntelGtAccel.kext` from seven translation units:
`IntelGtBringup.cpp`, `IntelGtBringupSurface.cpp`, `IntelGtPersistentSurfaces.cpp`,
`IntelGtFill.cpp`, `IntelGtBlitUserClient.cpp`, `IntelGtScanout.cpp` and (new, section 6)
`IntelGtPresent.cpp`.

MEASURED (llvm-nm over a cross-compile of every shell): those seven reference
each other and no other project object, and `IntelFbPresentProbe.cpp` is the
only object in the tree with IOGraphicsFamily symbols (91 of them). So the
bundle depends on IOPCIFamily and the KPIs only and OpenCore can inject it.

Do not enable `IntelGtAccel.kext` and `NV3050Probe.kext` in the same boot: both
register `IntelGtBringup` and `IntelGtBlitUserClient`.

## 4. Operator steps for the next laptop attempt

In the build VM, in a copy of `phase0-kext/` (with `tools/` beside it):

```sh
make clean
make gt-kext
make gt-blit-tool
```

The link line must end with
`loadable: build/IntelGtAccel.kext/Contents/MacOS/IntelGtAccel carries _kmod_info, __start, __stop`.
If `make` instead prints `no __start -- libkmod.a contributed nothing`, add
`-lkmodc++` to `LDFLAGS` directly before `-lkmod` and rebuild.

Copy the bundle to the host and check it before touching the EFI:

```sh
python tools/check-kext-macho.py path/to/IntelGtAccel.kext --opencore
```

Only a `VERDICT: PASS` bundle goes into `EFI/OC/Kexts`. Add it to
`Kernel/Add` (ExecutablePath `Contents/MacOS/IntelGtAccel`, PlistPath
`Contents/Info.plist`), keep every other custom GPU kext disabled, and boot
with `iggt-bringup=1` first. The stage ladder and its evidence are unchanged:
`OPERATOR-ACTION-intel-gt-stages.md`.

## 5. A real compile gate on Linux (new capability)

`acidanthera/MacKernelSDK` (public, real XNU/IOKit headers) plus stock clang 18
cross-compiles every kext translation unit on Linux:

```sh
clang++ -target x86_64-apple-macos10.15 -mkernel -fapple-kext -fno-builtin \
  -fno-common -fno-exceptions -fno-rtti -fno-stack-protector -nostdinc \
  -nostdinc++ -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE -DAPPLE -DNeXT \
  -I MacKernelSDK/Headers -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter \
  -c phase0-kext/IntelGtBringup.cpp -o IntelGtBringup.o
```

MEASURED 2026-12-03: all 21 `.cpp` shells (including the new
`IntelGtPresent.cpp`) and `NV3050Probe_info.c` compile with `-Werror`. This is a COMPILE against Apple's real declarations, not a link
(no ld64 here) and not the `tests/kextshim/` parse. It catches wrong IOKit
signatures without the VM. It does not replace the guest build.

## 6. Stage 4 present path (new code, selectors 8-11)

Stage 4 could fill a rectangle and upload 64 KiB of pixels per call (one GPU
batch per 4 KiB). That is not a present path: a 1080p frame is 2032 synchronous
submissions. Added:

| File | Contents |
|---|---|
| `phase0-kext/IntelGtPresent.hpp` | Pure logic. Back-buffer window plan (private `pd[33..64]`, GPU base `0x04200000`), DMA-segment flattening, leaf and PD entry builders, and the two 16-dword batches: SCROLL (scanout to scanout) and FLUSH (back buffer to scanout), both `XY_SRC_COPY_BLT` through the existing `igGtbWriteCopyBlit()` plus the fence tail `gtEncodeCopy32()` already uses. |
| `phase0-kext/IntelGtPresent.cpp` | IOKit shell: `scrollScanoutRect32`, `openBackbuffer32`, `flushBackbufferRect32`, `closeBackbuffer`, `copyBackbufferMemory`. No MMIO. In `SOURCES` and `GT_SOURCES`. |
| `phase0-kext/IntelGtBlitABI.h` | Selectors 8-11, their request/response structs, `IGGT_BACKBUFFER_MEMORY_TYPE`. |
| `phase0-kext/IntelGtBlitUserClient.cpp` | Dispatch for 8-11, `clientMemoryForType()`, per-connection ownership, close on `clientClose()`/`free()`. |
| `phase0-kext/IntelGtBringup.cpp` / `.hpp` / `IntelGtScanout.cpp` | `fPresentRuntime`, `cleanup()` releases the back buffer first, `scanoutPresentTarget()` accessor. |
| `tools/iggt-blit.cpp` | `--scanout-scroll sx sy dx dy w h`, `--backbuffer-demo frames`. |
| `tests/test_intel_gt_present.cpp` | 335 checks; literal-decode simulated blitter; 6 planted mutations all reddened. Registered in CMake, the count floor and the last-line rosters. |
| `tests/test_intel_gt_present_shape.py` | 22 tests, 20 negative controls over the shell. |
| `tests/test_iggt_blit_present.py` + `tests/fixtures/iggt_blit/` | 20 tests; the real tool against a fake plane and back buffer, final picture compared with an independent Python model. Found one defect in the tool before it shipped (a short mapping was not unmapped). |

Design choices worth knowing:

- Both batches pass the page-aligned surface base and real (x, y), not a rebased
  address at (0, 0). An overlapping copy is only documented for one base and two
  coordinate pairs.
- The overlapping scroll is UNWITNESSED (Intel documentation only). It is
  reported per call (`overlapped`) and in `GTPresentScrollOverlapped`.
- The back buffer is plain system memory with the scanout's exact geometry. Its
  GPU leaves use the UC PAT entry and the kernel CLFLUSHes each rectangle before
  the GPU reads it, so correctness does not depend on the client's mapping mode.
  That flush is CONSERVATIVE POLICY: i915 documents shared-LLC platforms (TGL) as
  coherent for GPU access even to uncached objects, in a header that is not
  vendored here. It may be pure cost (about 130,000 CLFLUSHes per full 1080p
  flush). Do not remove it from the host; measure it on hardware first.
- A refused or faulted close leaves everything installed for `cleanup()`, which
  runs behind the stopped-engine proof. Nothing is freed while a PD entry may
  still name it.

Operator, once stage 4's existing evidence passes:

```sh
sudo ./build/iggt-blit --scanout-scroll 0 0 960 540 960 540   # non-overlapping first
sudo ./build/iggt-blit --scanout-scroll 0 100 0 0 1920 980    # then an overlapping one; look at the panel
sudo ./build/iggt-blit --backbuffer-demo 300
ioreg -r -c IntelGtBringup -w0 | grep GTPresent
```

## 7. Pre-hardware audit: six defects fixed before the first stage-2..4 boot

An adversarial review of the Intel GT path against `reference/i915/` (one
reviewer per subsystem, then an independent verifier told to refute each
finding) ran on 2026-12-03. Everything below was confirmed by a verifier, or by
me against the vendored source, and is fixed. None of it had been observable:
the code had never run, and each defect was consistent with every host gate.

| # | Defect | Would have shown as | Fix |
|---|---|---|---|
| 1 | **PLANE_STRIDE decoded with the Tile-Y unit (128 bytes) for every plane.** Stage 4 accepts only LINEAR planes, whose unit is 64. The firmware's linear 1080p plane (field 120) decoded to 15360 bytes/row. | Stage 4: doubled BLT pitch, doubled row offsets, twice the pages borrowed. Either `ggtt-pte-refused`, or the probe drawn as alternate scanlines 64 rows low while reporting success. | `igFbStrideUnit(ctl)`; `igFbStrideBytes(ctl, stride)` and `igFbSurfaceBytes(ctl, stride, size)` take PLANE_CTL. Nine call sites. `IntelFramebuffer.hpp`, `IntelFbPresent.hpp`, `IntelDisplayProbe.cpp`, `IntelPlaneLiveObserve.hpp`, `IntelSinkRehearse.hpp`. |
| 2 | **The 29th submission split a command across the ring end.** Each `submitBatch()` appended 144 bytes at the carried tail of a 4096-byte ring; the writer wraps dword by dword. | After 28 good submissions: parser hang or an LRI assembled from two places, then `fFaulted` until reboot. `--backbuffer-demo` or a 28-row upload reaches it at once. | Every submission composed at ring offset 0; RING_HEAD and RING_TAIL rewound in the saved context image (FORCE_RESTORE was already set). `IG_GTD_SUBMIT_RING_START_POLICY_0`, `igGtdPacketContiguous()`. |
| 3 | **Context descriptor named engine class 1** (the uAPI number; hardware class 1 is video decode). COPY is hardware class 3. | Probably tolerated, possibly not; an untested deviation on the first submission. | `IG_GTLRC_BCS_CLASS_I915_3`. |
| 4 | **Every copy was XY_FAST_COPY_BLT outside its envelope.** That command needs a 16-byte-multiple pitch and 64-byte-aligned bases; the staging copy accepted pitch 4 (the tool's first self-test case). | `iggt-blit --self-test` wrong pixels or a blitter hang. | `gtEncodeFastCopy32` (envelope enforced; boot self-test only, byte-identical batch) and `gtEncodeCopy32` (XY_SRC_COPY_BLT, optional destination coordinates) for every runtime copy. |
| 5 | **Scanout fill and upload passed a pixel address as the BLT base.** Gen8+ wants a linear base cacheline aligned; `gpuBase + y*stride + x*4` is aligned only when x is a multiple of 16. | Rectangles up to 15 pixels off, or undefined output, with success reported. | Both now pass the page-aligned window base and real (x, y). |
| 6 | **`start()` returned false on refusals after the provider was opened.** IOKit then frees the instance and every published verdict. | A failed stage 2-5 boot left one generic log line; a second boot was needed to learn which step refused. | `refusedStart()`: report, `cleanup()`, stay registered. `GTBringupRefusedStep` names the step; `GTBringupStartRefused` flags the case. `tools/iggt-capture.py` already fails any stage carrying `GTBringupError`. |

New or changed gates: `tests/test_intel_gt_ring_start_shape.py` (9),
`tests/test_intel_gt_blit_base_shape.py` (8), and re-measured C++ suites
`test_intel_framebuffer` 143, `test_intel_fb_present` 154,
`test_intel_plane_program` 95, `test_intel_gt_lrc` 76, `test_intel_gt_mocs` 361,
`test_intel_gt_fill` 121, `test_intel_gt_scanout` 1597,
`test_intel_gt_surface_handle_abi` 204. `tools/check-registers.py`: 464/464.

Two things in that table were PINNED AS CORRECT by existing tests, which is why
they survived: `tests/test_intel_plane_program.cpp` asserted "tiled decoder
reads a linear field as DOUBLE the stride" as a warning to callers, and
`tests/test_intel_gt_mocs.cpp` asserts the ring writer splits a packet across
the wrap at start 4088. Both were accurate descriptions of a helper. Neither
asked what the live caller did with it.

Reviewed and found correct (no change): the Gen12 XCS context image and LRI
headers, CTX_CONTEXT_CONTROL values, descriptor low dword, the ELSQ write order,
CSB parsing, XY_COLOR_BLT and the fence, and the whole user-client transport
(sizes, descriptor directions, prepare/complete balance, privilege check).

## 8. OPEN, read before any stage 2+ boot: the DMA address space

One audit finding arrived as the session ended and its verifier never ran. It
is recorded here as UNVERIFIED and handled in its safe direction.

Claim: every device address this driver programs (pool, GGTT PTEs, PPGTT
tables, LRC root, scanout tables, back buffer) comes from `IODMACommand` with
`kMapped` and the default mapper, `IOMapper::gSystem`. With no system mapper
those are host-physical and correct. With AppleVTD active they are IOVAs, and
macOS by default leaves the integrated GPU's DMAR unit untranslated, so the
engine would use an IOVA as a physical address: hang or silent memory
corruption at stage 3.

What was done: `IntelGtBringup::dmaAddressSpaceProven()` refuses stage 2 and up
when an `AppleVTD` service exists, publishes `GTBringupSystemMapperPresent`,
and reports `GTBringupRefusedStep = dmaAddressSpace`. Refusing wrongly costs one
boot; proceeding wrongly corrupts memory.

Operator, before a stage 2+ boot: OpenCore `Kernel -> Quirks -> DisableIoMapper`
must be `true`. Check from macOS:

```sh
ioreg -l | grep -c AppleVTD      # must print 0
```

Open work, in order:

1. Make the addressing explicitly host-physical (`kIOMemoryMapperNone` on the
   buffers, `IODMACommand::kUnmapped`) in `allocateMemory()`,
   `IntelGtScanout.cpp`, `IntelGtPresent.cpp` and `IntelGtBringupSurface.cpp`,
   then drop the refusal. That is right with and without AppleVTD for an
   untranslated iGPU. It touches every allocation and was not attempted in the
   time left.
2. `IntelGtBringupSurface.cpp:135` refuses when `IOMapper::copyMapperForDevice()`
   returns NULL, which is the normal case for a built-in PCI function. So
   `iggt-surface-install=1` currently refuses every stage 2-5 start
   (`GTBringupRefusedStep = stagePersistentSurface`). Do not set that boot
   argument until item 1 lands; the stage ladder and the present path do not
   need it. UNVERIFIED, same reviewer.
3. Three audit reviews were stopped unfinished and produced nothing: forcewake
   and register semantics, reset/interrupt/teardown, and the second-opinion
   review of this session's own new code. Stage 1 exercises forcewake; stage 5
   exercises the interrupt path. Neither was audited.
4. The verifier for the ring-wrap and engine-class findings (section 7, rows 2
   and 3) was also stopped. Both were checked against `reference/i915/` by hand
   (`intel_engine_types.h:34`, `intel_execlists_submission.c:3585-3586`,
   `intel_lrc.c:1544-1545` and `:1569`) and are kept.

## 9. NVIDIA track this session

`3050-handoff54.md` is its own handoff. In short: `phase0-kext/NVVbiosAcquire.hpp`
(pure logic, 759 host checks), `phase0-kext/NVVbiosCaptureService.cpp` (IOKit
service gated by `nvvbios-capture=1`, ACPI `_ROM` first, no write path) to get
the FULL VBIOS with FWSEC off the laptop, which is what blocks row 1 of
`3050-gsp-boot-gap.md`. It is registered in `SOURCES`, `Info.plist`, CMake, the
syntax gate, the count table and runbook section 7.10. It was written by a
sub-agent that was stopped before its final report; its host suite and
cross-compile were re-run here and pass, but its code was NOT independently
reviewed. It is in the full bundle only, not in `IntelGtAccel.kext`. The live
GSP boot owner (binding the boot runners to real MMIO) was not started.

## 10. Not established

- The fix has not been linked by Apple's ld. `check-loadable` is the guard.
- None of section 6 has run on hardware. It compiles against real XNU headers
  and its logic is host-tested; that is all.
- No boot has been attempted with it.
- Python gate on Linux with these changes: 1818 pre-existing tests, the same
  redaction-caused failures as `.pygate-baseline.log` (missing `build-payload/`
  images, `cmd.exe`, `tests/build/`), none in the kext/Makefile/bundle modules.
- `build-payload/` was NOT rebuilt (its images are absent from this checkout).
  Rebuild it on the Windows host before using the CD delivery path.
