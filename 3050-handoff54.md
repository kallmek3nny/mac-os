# Full-VBIOS acquisition — 2026-12-03

Continues `3050-handoff53.md`. NVIDIA track only. New files only; no existing
file was edited, so nothing below is registered yet (see "Registration").
**Nothing here has run on hardware.**

## Implemented

`phase0-kext/NVVbiosAcquire.hpp` — dependency-free, callback-driven reader that
assembles the complete VBIOS and judges it by content:

1. Fetches lazily from one source at a time: ACPI `_ROM` in 4096-byte calls, or
   NV_PROM (`0x00300000`) through BAR0 in aligned 32-bit reads, or a held image.
2. Walks the PCI ROM image chain as `s_locateExpansionRoms` does
   (`kernel_gsp_vbios_tu102.c:276-416`): three ROM signatures, PCIR/NPDS/RGIS,
   NPDE sub-image length and last-image byte overriding the PCIR ones, and the
   expansion-ROM offset. PROM also skips an IFR header (`:201-273`).
3. Runs `nvFwsecLookup()` with that offset, then `nvFwsecFrtsLocateDmem()`'s
   range check, so success means the FWSEC descriptor *and* its ucode are inside
   the assembled bytes. `nvVbiosAcquire()` tries ACPI first and PROM only if
   needed, into two buffers so a failed second source cannot destroy the first.

`phase0-kext/NVVbiosCaptureService.cpp/.hpp` — IOService on the GA107 that binds
that header to `IOACPIPlatformDevice::evaluateObject("_ROM")` and a
bounds-checked BAR0 reader, and publishes the result. It has **no store path**:
the object file is byte-identical with and without `-DPHASE4_ALLOW_WRITES`.

## Source findings that change the plan

- **OpenRM reads the VBIOS for FWSEC from PROM with zero writes.** GA107 binds
  `kgspExtractVbiosFromRom_TU102` (`g_kernel_gsp_nvoc.c:1396-1398`; caller
  `kernel_gsp.c:4922`). It never touches a ROM-shadow bit and never uses `_ROM`.
  So the PROM mode implemented and wired is READ-ONLY. A nouveau-style shadow
  gate (clear, read, always restore) is implemented and tested in the header
  with the register supplied by the caller, but the shell cannot issue it.
- **No shadow register is source-backed.** `NV_PBUS_PCI_NV_20` (`0x1850`) is in
  no vendored GA10x/TU10x header. `0x88050` is at least marked valid and
  writable by `ampere/ga102/dev_nv_pcfg_xve_regmap.h`; its "ROM shadow" meaning
  is nouveau's and nouveau is not vendored. Both constants are named
  `*_UNVERIFIED`.
- **The expansion-ROM offset is not "where the ROM starts in the buffer".** It is
  (offset of the first code-type `0xE0` image) − (length of the first code-type
  `0x00` image), `kernel_gsp_vbios_tu102.c:377-412`. `NVGspFwsecVbios.hpp:43-48`
  describes it wrongly (its arithmetic is right). Consequence: "the ROM must be
  ≥ 491,389 B" in `reference/ga107-firmware/README.md` assumes offset 0 and is
  only a LOWER bound; any image between the base and extension images adds to it.
- The 65,024-byte dump's PCIR says "last image" and its NPDE says "not last".
  OpenRM believes the NPDE, so by OpenRM's rule the dump is one image of a longer
  chain. The reader reports it as `truncated: falcon data pointer beyond image`.

## Boot arguments

| Boot-arg | Effect |
|---|---|
| none | `start()` declines before touching PCI, ACPI or BAR0. |
| `nvvbios-capture=1` | ACPI `_ROM` only. No BAR0 mapping. |
| `nvvbios-capture-prom=1` | If `_ROM` gave no complete image with FWSEC, also read NV_PROM. Reads only; refused if PCI memory space is off or BAR0 is under 4 MiB. |
| `nvvbios-capture-prom=2` | As 1, then one extra read of `0x88050` and a report of the gate write it would need (`NVVbiosCaptureGateRehearsal`). |
| `nvvbios-capture-prom=3` | As 2 against `0x1850`. Not known to exist on GA107; prefer 2. |

## Operator steps

1. The dGPU must be visible and powered for this boot: no `-wegnoegpu`, no
   `disable-gpu` property, no SSDT that calls `_OFF`. `_ROM` may still answer
   with the card off; PROM will read all-ones (`PROM dead read`).
2. Boot with `nvvbios-capture=1 nvvbios-capture-prom=1`, kext loaded.
3. `ioreg -r -c NVVbiosCaptureService -a > nvvbios-capture.plist`
4. Read `NVVbiosVerdictName` first. Only verdict 0 publishes `NVVbiosImage`;
   anything else publishes `NVVbiosPartialImage` and says why in
   `NVVbiosCaptureAttempt0` / `Attempt1`.
5. Extract and check:
   `python3 -c "import plistlib,sys;d=plistlib.load(open(sys.argv[1],'rb'));d=d[0] if isinstance(d,list) else d;open(sys.argv[2],'wb').write(d['NVVbiosImage'])" nvvbios-capture.plist vbios-full.rom`
   then judge the file with the production validator (below). Keep it OUT of
   `reference/ga107-firmware/vbios-ga107.rom`: two suites pin that file at
   65,024 bytes.

**Zero-risk alternative:** dump the VBIOS from the laptop's existing Windows
install (NVIDIA's `nvflash64 --save`, or GPU-Z's BIOS save). Neither tool has
been tried on this laptop, and a muxless board may keep the image in system
firmware where `nvflash` finds no EEPROM.

**Judging any held file** (Windows dump or the image saved from the registry):

    NV_VBIOS_EXTRA_IMAGE=/path/to/vbios-full.rom ./test_nv_vbios_acquire

The suite then prints an extra "operator-supplied image" block from
`nvVbiosValidateImage()`: verdict, image count, expansion-ROM offset, FWSEC
descriptor. It adds no checks. The ROM signature must be at offset 0, so a raw
flash dump with a header in front has to be trimmed first. Do NOT rely on
`tools/parse-vbios.py` for this: it stops at the PCIR last-image bit, accepts
only `55 AA`/`PCIR`, and applies no expansion-ROM offset, so on a full dump its
falcon-table answer is not trustworthy until it is taught all three.

## Validation

- `tests/test_nv_vbios_acquire.cpp`: **759 checks, 0 failures** (g++ 13.3 and
  clang 18, `-std=c++17 -Wall -Wextra -Wpedantic -Werror`; clean under
  ASan/UBSan). **683** without `NV_FIRMWARE_DIR`, where the real-dump section
  skips. Fifteen mutations planted in a scratch copy of the header each redden
  2 to 189 checks; the repository header was never modified for them.
- Cross-compile against MacKernelSDK with the kernel flags, `-Werror`, with and
  without `-DPHASE4_ALLOW_WRITES`: zero warnings. Parses against
  `tests/kextshim/` with the gate's flags. No IOACPIFamily symbol is referenced.
- `tests/test_no_unguarded_writes.py` passes with the new files present.

## Not established

- Whether this laptop's `_ROM` exists, serves more than 64 KiB, or zero-fills.
- Whether PROM is readable under macOS with no NVIDIA driver, and how long
  262,144 reads take inside `start()`.
- Whether the real ROM has an IFR header, and its real expansion-ROM offset.
- The ACPI half was compiled only against MacKernelSDK. The Windows syntax gate
  parses the file with that half compiled out (`__has_include`).
- MSVC has not built the new suite.

## Registration (existing files, not edited here)

`phase0-kext/Makefile` SOURCES; `phase0-kext/Info.plist` personality;
`tests/CMakeLists.txt`; two lines in `tests/check-kext-syntax.bat`; a `MEASURED`
entry in `tests/test_check_count_floor.py`; two rosters in
`tests/test_check_count_last_line.py`; a section 7.10 key table in
`OPERATOR-ACTION-3050-kextload.md`. Applied to a scratch copy, these turn the
seven gates the new files redden green again.

## Live boot owner: NOT started

Step 1 was finished first as instructed, and the owner is blocked on more than
binding work:

1. **No write route.** `tests/test_no_unguarded_writes.py` permits exactly one
   MMIO store in the NV track, inside the private `NV3050Probe::regWrite32()`.
   A second service cannot write without a public hook on that class or a gate
   change. Both are edits to existing files.
2. **No dry-run report.** With `allowWrites` false the prefix runner returns
   `writes-disabled` before any callback, so "the first write it would have
   issued" has to come from a plan walk that does not exist yet.
3. **Missing fact readers.** `NVGspBooterSec2Inputs` and `NVFwsecFrtsExecInput`
   need verified IMEM/DMEM capacities, and `NVFwsecFrtsInput` the FWSEC ucode
   fuse version. No IOKit shell reads any of them (grep over `phase0-kext/*.cpp`
   finds neither field); only pure decoders exist.
4. **One owner for eight mappings.** FWSEC image, Booter, WPR metadata, LibOS
   list, bootloader, Radix3 root, signature and queues are each staged by a
   separate service today; the prefix needs them disjoint under one lifetime.
5. **No GspSystemInfo or registry payload** exists for the completion runner.
