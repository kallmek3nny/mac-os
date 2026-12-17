# OPERATOR ACTION: one RTX 3050 kext load, maximum evidence

Task t-90b950 (NV-KEXTLOAD-RUNBOOK). Origin: `3050-handoff44.md` section 7 item 5 -- one kextload on a machine with the card is the single highest-value action left, blocked on hardware and SIP.

Sections 1–7 describe the combined bundle procedure. A physical RTX 3050 boot is pending for both procedures.

## Standalone VBIOS capture on OpenCore

Build `NVVbiosCapture.kext` when collecting the full GA107 VBIOS for FWSEC.
The bundle contains only the capture service, matches `10de:25a2`, and
depends on IOPCIFamily and kernel KPIs. It can be staged alongside
`IntelGtAccel.kext`. Enable only one of `NVVbiosCapture.kext` and
`NV3050Probe.kext` per boot because both register `NVVbiosCaptureService`.

From the repository root on the macOS build host, run:

```sh
make -C phase0-kext nv-vbios-kext
python3 tools/check-kext-macho.py phase0-kext/build/NVVbiosCapture.kext --opencore
```

The source is at version 0.1.2. The archived 0.1.1 build was produced on
macOS 15.7.9 (24G830). Its Mach-O check
passed and `kextlibs` resolved the imports against the laptop's 25G342 KDK.
Its SHA-256 is `829b7a29a94ef86b5b8a5bffa7065ff2f2abe6470a16ebe9c18d372a531f7bdc`.
[Download the verified 0.1.1 build](artifacts/nv-vbios-20261206/NVVbiosCapture-0.1.1.kext.tar.gz).

Use the dGPU-visible OpenCore configuration and append these arguments to
its existing boot arguments.

```text
nvvbios-capture=1 nvvbios-capture-prom=1 nvvbios-boot-facts=1
```

ACPI `_ROM` is the first source when the build includes the ACPI header.
PROM and boot-fact observation require PCI memory decoding to be enabled by
the platform. The boot-fact option samples GSP and SEC2 Falcon memory sizes,
the GSP RISC-V capability, and the debug-mode fuse. A full image with an
FWSEC V3 descriptor then supplies the ucode ID for the version-fuse read.
These are BAR0 reads. Version 0.1.2 also records PCI configuration and the
assigned BAR resources under the same boot argument. After boot, save the result.

```sh
ioreg -r -c NVVbiosCaptureService -a > nvvbios-capture.plist
```

Read `NVVbiosCaptureState` and `NVVbiosVerdictName` first. Section 7.10 lists
the results and `3050-handoff54.md` gives the extraction and validation steps
for `NVVbiosImage`.

## 1. What gets loaded

- Bundle `NV3050Probe.kext`, bundle id `local.nv3050.NV3050Probe` (`phase0-kext/Makefile:9-11`).
- Built by a plain `make` inside `phase0-kext`; the bundle lands in its `build` directory (`phase0-kext/Makefile:12`, `phase0-kext/Makefile:160-163`).
- `-arch x86_64` only (`phase0-kext/Makefile:73`): this binary cannot load on Apple Silicon.
- Install directory: `/Library/Extensions` (`phase0-kext/Makefile:15`).

## 2. Build flavour: stock build only

Build with plain `make`. Do not pass either opt-in flag for this action:

- `PHASE4_ALLOW_WRITES` enables GSP MMIO stores. In the stock build `NV3050Probe::regWrite32()` refuses them and Phase 4 stops at `ERR_WRITES_DISABLED`. `NV3050Probe::start()` still enables PCI memory decoding and bus mastering.
- `PANIC_TEST`: the kext faults deliberately in `start()` (`phase0-kext/Makefile:139-142`, `phase0-kext/Makefile:164-166`).

If the link reports undefined C++ runtime symbols, add `-lkmodc++` above `-lcc_kext` and re-run (`phase0-kext/Makefile:128-137`).

## 3. NVIDIA boot-arg gates

Each gate below returns false unless its boot-arg parses and equals `1`, so with no boot-arg that service stays inert. Gate lines are the `PE_parse_boot_argn` call sites in the NVIDIA service sources under `phase0-kext`.

| Boot-arg | Gate (file:line) | What setting it permits |
|---|---|---|
| `nvgsp-queue-observe=1` | `phase0-kext/NVGspQueueObserver.cpp:99` | Reads only the four PGSP RM queue pointer registers. No PCI command change, no queue-memory write, no GPU MMIO write (`phase0-kext/Makefile:33-35`). |
| `nvgsp-wpr-facts-observe=1` | `phase0-kext/NVGspWprFactsObserver.cpp:188` | Reads only the GA107 usable-FB, display-fuse and VGA-workspace registers. Never opens the PCI device (`phase0-kext/Makefile:36-38`). |
| `nvgsp-queue-memory=1` | `phase0-kext/NVGspQueueBackingService.cpp:134` | Allocates and DMA-maps new sysmem and writes only that memory to rehearse the page table and command-queue header. No GSP cached args, no PGSP HEAD/TAIL publish, no GPU/MMIO write (`phase0-kext/Makefile:39-42`). |
| `nvgsp-bootargs-memory=1` | `phase0-kext/NVGspBootArgsRehearsalService.cpp:144` | Private RMARGS/LibOS-list pages mapped through the GA107 device mapper; publishes the would-be mailbox values. No BAR0 mapping, no mailbox/MMIO write path (`phase0-kext/Makefile:43-47`). |
| `nvgsp-rm-image-stage=1` | `phase0-kext/NVGspRmImageStageService.cpp:92` (macro `NV_GSP_RM_STAGE_BOOT_ARG`) | Consumes the `NVGspRmFirmware` property, builds the Radix3 image in private noncontiguous sysmem and publishes its GA107-domain root address. No WPR, Booter, BAR0 or MMIO write path (`phase0-kext/Makefile:48-51`). |
| `nvgsp-wpr-boot-ucode-stage=1` | `phase0-kext/NVGspWprBootUcodeStageService.cpp:88` (macro `NV_GSP_WPR_BOOT_STAGE_BOOT_ARG`) | Consumes the `NVGspFirmware` nvfw container, stages the WPR boot-ucode payload in private cached sysmem and requires one contiguous GA107-domain IOVA. Does not write WPR or execute Booter (`phase0-kext/Makefile:52-56`). |
| `nvgsp-wpr-meta-stage=1` | `phase0-kext/NVGspWprMetaStageService.cpp:104` (macro `NV_GSP_WPR_META_STAGE_BOOT_ARG`) | Snapshots the Radix3, boot-ucode and runtime-fact stages and composes the 256-byte cold-boot metadata into a fresh GA107-mapped sysmem page. Stops before WPR, Booter, mailbox or any device write (`phase0-kext/Makefile:57-60`). |
| `igsink-peer-map=1` | `phase0-kext/NVPeerMapperProbe.cpp:61` | NVPeerMapperProbe stays read-only and only proves the RTX 3050 provider's IOMapper exists. The same boot-arg also lets IntelSinkCandidateService map its backing through that mapper, layered on `igsink-candidate` and `igsink-ggtt-map`, which this action does not need (`phase0-kext/Makefile:28-32`). |

The three macro-gated strings match their definitions: `phase0-kext/NVGspRmImage.hpp:16` (`nvgsp-rm-image-stage`), `phase0-kext/NVGspWprBootUcodeStageService.hpp:14` (`nvgsp-wpr-boot-ucode-stage`) and `phase0-kext/NVGspWprMetaStageService.hpp:13` (`nvgsp-wpr-meta-stage`). `phase0-kext/NVGspWprFactsObserver.cpp:194` reads one more gate, `NV_GSP_BOOTER_PATCH_STAGE_BOOT_ARG`, defined as `nvgsp-booter-patch-stage` (`phase0-kext/NVGspWprFactsObserver.hpp:13`). The Makefile notes don't say what it permits, so leave it unset for this action.

Dependencies stated in the notes: `nvgsp-wpr-meta-stage` consumes the Radix3, boot-ucode and runtime-fact stages (`phase0-kext/Makefile:58`), so it needs `nvgsp-rm-image-stage` and `nvgsp-wpr-boot-ucode-stage` as well. The notes do not say which gate supplies the runtime facts, but the source does: the meta stage waits for `NVGspWprFactsObserver` (`phase0-kext/NVGspWprMetaStageService.cpp:145`) and reads its `NVGspWprFactsUsableFbMbRaw`, `NVGspWprFactsDisplayFuseRaw` and `NVGspWprFactsVgaWorkspaceRaw` (`phase0-kext/NVGspWprMetaStageService.cpp:178-180`), so it also needs `nvgsp-wpr-facts-observe`. In the same way, `nvgsp-bootargs-memory` looks up `NVGspQueueBackingService` (`phase0-kext/NVGspBootArgsRehearsalService.cpp:163`) and reads its `NVGspQueueBacking*` results (`phase0-kext/NVGspBootArgsRehearsalService.cpp:176-186`), so it needs `nvgsp-queue-memory`. The two firmware stages need `NVGspRmFirmware` and `NVGspFirmware` present before load (`phase0-kext/Makefile:49`, `phase0-kext/Makefile:53`). Those names are defined at `phase0-kext/NVGspRmImage.hpp:14-15`, and `NV3050Probe` has its own definition of `NVGspFirmware` (`phase0-kext/NV3050Probe.hpp:41`).

Do not set any `iggt-*` boot-arg for this action. `iggt-bringup` and `iggt-surface-install` enable Tiger Lake hardware writes (`phase0-kext/Makefile:18-23`). None of the NVIDIA gates above submit GPU work or program the display plane (`phase0-kext/Makefile:61`).

## 4. SIP state and boot-args

This section is based on `SETUP.md` Step 2 (`SETUP.md:36-57`) and `phase0-kext/README.md:59`. Two web searches to re-check current SIP and `kmutil` behaviour failed because the search service was unavailable. Items marked *unverified* come from general knowledge, not from a source.

1. Boot to Recovery, open Terminal and run both commands from `SETUP.md:41-42`:

```sh
csrutil disable
csrutil authenticated-root disable
```

   *Unverified:* the `/Library/Extensions` route in section 5 needs only the first command. The Boot KC route checks for both (`SETUP.md:196`). Running both, as Step 2 does, keeps one procedure that covers both routes.

2. Back in macOS, set every boot-arg in one command. `nvram` replaces the whole string, so each gate you want has to be in it.

   For maximum evidence, use the base flags from `SETUP.md:48` plus every NVIDIA gate from section 3 except `nvgsp-booter-patch-stage`:

```sh
sudo nvram boot-args="-v keepsyms=1 debug=0x144 kext-dev-mode=1 nvgsp-queue-observe=1 nvgsp-wpr-facts-observe=1 igsink-peer-map=1 nvgsp-queue-memory=1 nvgsp-bootargs-memory=1 nvgsp-rm-image-stage=1 nvgsp-wpr-boot-ucode-stage=1 nvgsp-wpr-meta-stage=1"
sudo reboot
```

   Each NVIDIA service is its own personality with its own match category (`phase0-kext/Info.plist:102`, `:117`, `:132`, `:147`, `:162`, `:177`, `:192`, `:207`). A stage that refuses, for example because its firmware property is missing, still publishes how far it got and does not stop the other services from starting. Only a panic loses the whole run.

   If that boot panics, fall back to the three observers. They only read registers and allocate no system memory (section 3):

```sh
sudo nvram boot-args="-v keepsyms=1 debug=0x144 kext-dev-mode=1 nvgsp-queue-observe=1 nvgsp-wpr-facts-observe=1 igsink-peer-map=1"
```

   What the base flags do (`SETUP.md:52-55`): `-v` gives a verbose boot, `keepsyms=1` keeps panic backtraces readable, and `debug=0x144` waits for a debugger on panic instead of rebooting. With no debugger attached, the machine stays on the panic screen, so photograph it before you power-cycle. `kext-dev-mode=1` comes from `SETUP.md:48` and `phase0-kext/README.md:59`. *Unverified:* macOS has ignored it since OS X 10.11, where SIP replaced it. It does nothing, but it is harmless.

3. Check both settings before loading (`SETUP.md:57`):

```sh
csrutil status
nvram boot-args
```

   `csrutil status` must report disabled, and `nvram boot-args` must show the whole string from step 2.

   Bootloader caveat (*unverified* for this laptop): no Mac ships with a Tiger Lake IGPU (`8086:9a68`, `phase0-kext/Info.plist:45`) or an RTX 3050 (`10de:25a2`, `phase0-kext/Info.plist:86`), so macOS on this machine boots through a third-party loader. If that loader is OpenCore, its `config.plist` can set SIP (`csr-active-config`) and `boot-args` on every boot, overwriting what `csrutil` and `nvram` wrote. If the two checks above don't show your values, set them there. Also remove anything in that EFI that disables the discrete GPU for this boot. If the dGPU is disabled, there is no `10de:25a2` device for the kext to match.

4. Power the laptop fully off before this boot instead of restarting from Linux. *Unverified:* a warm restart can leave the Linux driver's GPU state behind. If that happens, the queue and GFW readings in section 7 describe Linux's session instead of a fresh power-on.

5. Before loading anything, confirm macOS can see the card. In the registry, `vendor-id` and `device-id` are stored as little-endian data:

```sh
ioreg -w0 -l | grep -e '"vendor-id" = <de100000>' -e '"device-id" = <a2250000>'
```

   If no `device-id` line appears, stop. No NVIDIA personality can match, and the load would prove nothing about the card.

## 5. Load

Build and install the stock build from section 2 (`SETUP.md:174-176`):

```sh
cd phase0-kext
make
sudo make install
```

The gates are read with `PE_parse_boot_argn` (section 3), which sees the boot-args of the current boot. Set them (section 4) and reboot before you load. An `nvram` change made after boot only takes effect on the next boot.

Load (`SETUP.md:177`):

```sh
sudo kmutil load -p /Library/Extensions/NV3050Probe.kext
```

*Unverified:* macOS may refuse the first load until the kext is approved under System Settings > Privacy & Security, followed by a restart. If it asks, approve it, restart, and check `kmutil showloaded` (section 6) before you load again. A kext in `/Library/Extensions` sits in the auxiliary collection and can come up when kernelmanagerd checks in (`SETUP.md:186`).

The Boot KC route (`SETUP.md` Step 7b) exists for `IntelFbPresentProbe`'s framebuffer slot (`SETUP.md:186`). The NVIDIA services don't need it.

The same bundle also carries the Intel personalities (`phase0-kext/Info.plist:43`, `:52`, `:217`, `:270`, `:285`), and those match the IGPU. Section 3 keeps their write gates (`iggt-*`) unset. This file doesn't cover their properties, but the full dump in section 6 records them.

## 6. Capture

Run these right after the load, or after the boot if the kext came up from the auxiliary collection by itself. All of them are read-only.

```sh
kmutil showloaded 2>&1 | grep -i local.nv3050
for c in NV3050Probe NVPeerMapperProbe NVGspQueueObserver NVGspWprFactsObserver \
         NVGspQueueBackingService NVGspBootArgsRehearsalService NVGspRmImageStageService \
         NVGspWprBootUcodeStageService NVGspWprMetaStageService; do
  echo "=== $c"
  ioreg -x -w0 -l -r -c "$c"
done > ~/nv3050-ioreg.txt 2>&1
ioreg -x -w0 -l > ~/nv3050-ioreg-full.txt
log show --last boot --style syslog 2>/dev/null | grep -i -e nv3050 -e nvgsp -e nvpeer > ~/nv3050-log.txt
ls -l /Library/Logs/DiagnosticReports/ | grep -i panic
```

- `kmutil showloaded` (as in `SETUP.md:224`) shows whether bundle `local.nv3050.NV3050Probe` (`phase0-kext/Info.plist:9-10`) is loaded.
- `ioreg -r -c <class>` prints each attached instance of that class with its properties. `-x` prints numbers in hex, which makes the register values in section 7 easy to compare, and `-w0` turns off line truncation. If a class prints nothing, it didn't match or didn't stay attached.
- `ioreg` prints booleans as `Yes` and `No`.
- If the boot panicked, keep the photo of the panic screen. After the next boot, also keep any panic report in `/Library/Logs/DiagnosticReports`.

Bring back the three `~/nv3050-*.txt` files and the output of `kmutil showloaded`, `csrutil status`, `nvram boot-args` and `sw_vers`.

## 7. NV* registry properties

Every key below is published by a `setProperty("NV…", …)` call in `phase0-kext`. The line numbers are those publishing calls. No NVIDIA service publishes a key through a named constant: in `phase0-kext`, the only `setProperty(<identifier>, …)` calls are in `IntelDisplayProbe.cpp`. The string-literal grep also hits NV* names that are not publications: `removeProperty` resets at start, lookups of other services, reads of other services' keys, and input-property names defined in headers (for example `NV3050Probe.hpp:41` and `NVGspRmImage.hpp:14-15`).

*Constant* marks a key that the source only ever writes with one value. Any other value means the loaded binary was not built from this source. When a key is written on several paths, the last write in the run wins. Every path is listed so a value can be traced back to its branch.

### 7.1 NV3050Probe (no gate)

Section 3 lists no boot-arg for this service. It runs whenever its personality matches `0x25a210de` (`phase0-kext/Info.plist:63`, `:86`).

| Key | `phase0-kext/NV3050Probe.cpp` | What the value proves or refutes |
|---|---|---|
| `NVVendorID`, `NVDeviceID` | `:1258-1259` (identity read), `:1308-1309` (identity failed) | PCI config-space IDs of the function the probe attached to. `0x10de` / `0x25a2` proves it matched the intended device. Any other value refutes the match. |
| `NVSubsystem` | `:1260` | 32-bit subsystem dword from config space, which identifies the laptop board. Published on the identity-read path. |
| `NVIdentityReadable`, `NVIdentityUnreadableReason` | `:1264` (Yes), `:1289` (No); `:1299` | Yes proves BAR0 is live and the identity registers answered. No refutes that. In that case, read `NVIdentityUnreadableReason` and expect `NVPhase` = `3 - identity read FAILED, aperture not live` (`:1312`). |
| `NV_PMC_BOOT_0` | `:1142`, `:1288` | Raw PMC_BOOT_0. It is published on both paths, so a failed read still shows what came back. |
| `NVBoot42Readable`, `NV_PMC_BOOT_42`, `NVBoot42UnreadableReason` | `:1164`, `:1297` (No); `:1198`; `:1200` | Whether PMC_BOOT_42 could be read, its raw value, and the reason if it couldn't. |
| `NVChipVerdict`, `NVChipIsTarget`, `NVChipSiblingNote`, `NVChipIdExpected` | `:1186`, `:1187`, `:1190`, `:1255` / `:1305` | `NVChipIsTarget` = Yes proves the silicon is GA107, which `NVChipIdExpected` (`NV_CHIP_ID_GA107`) names. No refutes the GA107 assumption that every other service is built on. `NVChipVerdict` and `NVChipSiblingNote` say what was found instead. |
| `NVPartVerdict`, `NVPartIsTarget`, `NVArchitecture`, `NVImplementation`, `NVPartRetargetNote` | `:1232`, `:1233`, `:1235`, `:1245`, `:1248` | The same question at part level, with architecture and Ampere implementation names. `NVPartIsTarget` = No refutes the part assumption, and `NVPartRetargetNote` records what to retarget. |
| `NVGfwBootVerdict`, `NVGfwBootProgressRead`, `NVGfwBootOk`, `NVGfwBootProgress` | `:1324`, `:1325`, `:1333`, `:1344` | Whether the GPU's own firmware boot (GFW) had finished before the probe looked. `NVGfwBootOk` = Yes proves it had. No with `NVGfwBootProgressRead` = Yes means progress was read and was not complete. `NVGfwBootProgressRead` = No means the progress value could not be read. Compare with `NVGspWprFactsGfwProgress` (7.4). |
| `NVUsableFramebufferVerdict`, `NVUsableFramebufferMeasured`, `NVUsableFramebufferMB` | `:1352`, `:1353`, `:1362` | VRAM size as this probe decodes it. `NVUsableFramebufferMeasured` = Yes proves the size decoded. Compare `NVUsableFramebufferMB` with `NVGspWprFactsUsableFbBytes` (7.4), which another service decodes separately. If they disagree, one decoder is wrong. |
| `NVGspUnreadableReason` | `:1128` | Why the GSP engine could not be inspected. |
| `NVGspBootResult`, `NVGspBootState` | `:1609`, `:1610` | Where the GSP boot state machine stopped. On the stock build, `regWrite32()` refuses every store, so expect the writes-disabled stop described in section 2. A result implying that a store landed refutes the read-only build. |
| `NVGspBootWrites`, `NVGspBootScrubPolls`, `NVGspBootActivePolls`, `NVGspBootReadMask` | `:1612`, `:1613`, `:1614`, `:1631` | The state machine's counters (`writeCount`, `scrubPolls`, `activePolls`) and its read mask. Read them with `NVGspBootResult`: together they show how far the machine got. |
| `NVGspBootDmaPending`, `NVGspBootChunksDone` | `:1615`, `:1616` | Outstanding Falcon transfer and count of chunks confirmed idle when the attempt ended. |
| `NVGspBootCpuctl`, `NVGspBootHwcfg2`, `NVGspBootRiscvCpuctl`, `NVGspBootPrivErrStat`, `NVGspBootHubErrStat`, `NVGspBootErrVerdict`, `NVGspBootFaultingOffset` | `:1634`, `:1636`, `:1638`, `:1640`, `:1642`, `:1661`, `:1665` | Raw GSP control, config and error-status registers. `NVGspBootErrVerdict` and `NVGspBootFaultingOffset` decode the error registers. |
| `NVGspBootMailbox0` | `:1644` | Raw GSP Falcon MAILBOX0 sampled alongside RISCV_CPUCTL in the active-wait phase. Bit `0x20` in `NVGspBootReadMask` qualifies this sample. Bit 31 indicates processor-suspended, except that an all-ones word is unreadable. No mailbox write is performed for this observation. |
| `NVGspBootRiscvStarted` | `:1678` | Startup evidence from ACTIVE_STAT or MAILBOX0's processor-suspended bit (`kernel_gsp_tu102.c:592-601`). A readable positive half proves startup; `not started (inactive and not suspended)` requires both halves readable. `not evaluated` means neither was sampled, and `unknown (...)` distinguishes incomplete or unreadable evidence. Suspended proves startup, not active execution: the boot state machine still waits for ACTIVE_STAT and can time out while this diagnostic reports suspended. |
| `NVGspWritesAllowed` | `:1681` | Whether this run let the GSP boot path write (`fAllowGspWrites`). Section 2's stock build exists to make this No. Yes would need explaining before anything else in the run is trusted. |
| `NVGspStageVerdict`, `NVGspStageOk`, `NVGspStageUcodeEvaluated`, `NVGspStageUcode` | `:1751`, `:1752`, `:1755` / `:1760`, `:1756` / `:1761` | Result of the GSP staging plan. `NVGspStageUcode` = `not evaluated` (`:1756`) with `NVGspStageUcodeEvaluated` = No means the ucode step was skipped in this run. |
| `NVGspStageFalconOs` | `:1834`, `:1899` | Bootloader appVersion staged for FALCON_OS, with its ucode verdict. `not evaluated` means no descriptor was checked; `not staged (...)` means validation refused it; `withheld (...)` reports disagreement between the helper and stage plan. A hexadecimal value with `(well-formed)` proves decoding only, not that the register was written. |
| `NVPhase` | `:1098`, `:1263`, `:1312`, `:1364`, `:1683` | Furthest phase reached, as a string, where the last write wins. The two Phase 3 outcomes are `:1263` (`3 - register reads only, no GPU initialisation`) and `:1312` (`3 - identity read FAILED, aperture not live`). The later values are `:1098` (`3.75 - GSP engine inspected and bootable, …`), `:1364` (depends on the GFW verdict) and `:1683` (depends on `fAllowGspWrites`). |

### 7.2 NVPeerMapperProbe (`igsink-peer-map=1`)

| Key | `phase0-kext/NVPeerMapperProbe.cpp` | What the value proves or refutes |
|---|---|---|
| `NVPeerMapperRequested` | `:86` | Yes proves the gate parsed. If the entry or this key is missing, the boot-arg wasn't seen. |
| `NVPeerMapperTargetVendor`, `NVPeerMapperTargetDevice` | `:87`, `:88` | *Constant* `0x10de` / `0x25a2`: the provider the probe expects. |
| `NVPeerMapperIommuParentProperty` | `:89` | Whether the provider `IOPCIDevice` has an `iommu-parent` property. Yes means the platform tied this device to an IOMMU in the registry. |
| `NVPeerMapperAvailable`, `NVPeerMapperState` | `:111`, `:112` | Yes / `device-mapper-available` proves an IOMapper exists for the RTX 3050. Each memory stage in section 3 publishes a GA107-domain address that only means something if this is Yes. No / `device-mapper-unavailable` refutes that for this boot. *Unverified:* an OpenCore `DisableIoMapper` quirk, which such laptops often enable, would produce this result. |
| `NVPeerMapperCopyPublicationPeerValidated` | `:113` | Whether the copy-publication peer check passed (`publicationPeerValidated`). |
| `NVPeerMapperCopyPublicationRuntimeWriteAuthorized`, `NVPeerMapperChannelRuntimeWriteAuthorized` | `:114`, `:176`; `:128`, `:175` | *Constant* No on every path. |
| `NVPeerMapperChannelRuntimeSealed` | `:125` | *Constant* No. |
| `NVPeerMapperCopyPublicationLifetimePinned` | `:115` (No), `:165` (Yes), `:183` (No) | Whether the copy-publication lifetime is pinned. Only `:165` writes Yes. |
| `NVPeerMapperChannelOwnershipUncertain`, `NVPeerMapperCopyPublicationOwnershipUncertain` | `:126`, `:159`; `:127`, `:161` (Yes) | `:126-127` write No. Yes means the branch at `:159-161` ran. |
| `NVPeerMapperCopyPublicationState`, `NVPeerMapperChannelRuntimeState` | `:116`, `:167`; `:129`, `:171` | State strings for the copy-publication and channel-runtime contracts. `:167` and `:171` are the values written on the `:159-176` branch. |

### 7.3 NVGspQueueObserver (`nvgsp-queue-observe=1`)

| Key | `phase0-kext/NVGspQueueObserver.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspQueueObserverRequested` | `:36` (No), `:117` (Yes) | Yes proves the gate parsed and the observer ran. No together with `NVGspQueueObserverVerdictName` = `not-attempted` (`:43`) means it stayed inert. |
| `NVGspQueueObserverWritesPossible` | `:118` | *Constant* No. |
| `NVGspQueueObserverState` | `:90` | The latest state string. Read it first if anything below is missing. |
| `NVGspQueueObserverQueueIndex` | `:119` | *Constant* `NV_GSP_RM_QUEUE_INDEX`: the RM queue whose pointer registers are read. |
| `NVGspQueueObserverPciCommand`, `NVGspQueueObserverMemoryEnabled` | `:133`; `:38` (No), `:134` | The PCI command register and its memory-enable bit, as found. The observer doesn't change them (section 3). If memory is disabled, BAR0 reads can't reach the GPU this boot, so don't trust any register value below. |
| `NVGspQueueObserverBarMapped`, `NVGspQueueObserverBarLength`, `NVGspQueueObserverRequiredBarOffset` | `:37` (No), `:161`; `:162`; `:176` | The BAR0 mapping, its length, and the highest offset the observer needs. `NVGspQueueObserverBarLength` must be larger than `NVGspQueueObserverRequiredBarOffset`. |
| `NVGspQueueObserverVerdict`, `NVGspQueueObserverVerdictName` | `:42`, `:201`; `:43`, `:202` | The overall verdict, as a number and a name. |
| `NVGspQueueObserverSampledTwiceUnchanged` | `:39` (No), `:203` | Yes means two reads returned the same pointers, so the snapshot is stable and wasn't taken mid-update. |
| `NVGspQueueCommandHead`, `NVGspQueueCommandTail`, `NVGspQueueMessageHead`, `NVGspQueueMessageTail` | `:244`, `:245`, `:246`, `:247` | Raw queue pointers from the second sample. |
| `NVGspQueueCommandHeadRegister`, `NVGspQueueCommandTailRegister`, `NVGspQueueMessageHeadRegister`, `NVGspQueueMessageTailRegister` | `:248`, `:249`, `:250`, `:251` | The register offsets the pointers came from, so the readings can be checked against the reference headers. |
| `NVGspQueueMessageCount`, `NVGspQueueCommandUsed`, `NVGspQueueStatusAvailable` | `:255`, `:256`, `:257` | Counts derived from the pointers. |
| `NVGspQueueSnapshotAllZero`, `NVGspQueueTrafficEvidence`, `NVGspQueueCountersPlausibleWithoutHistory` | `:258`; `:40` (No), `:259`; `:41` (No), `:260` | The question this observer exists to answer. An all-zero snapshot with no traffic is consistent with GSP-RM never having run in this power cycle. `NVGspQueueTrafficEvidence` = Yes refutes that: something ran GSP before macOS (see the cold-boot note in section 4). |

### 7.4 NVGspWprFactsObserver (`nvgsp-wpr-facts-observe=1`)

This service publishes three groups. The WPR facts and the Booter fuse observer run under this gate. The Booter patch stage runs only with `nvgsp-booter-patch-stage` (read at `phase0-kext/NVGspWprFactsObserver.cpp:194`), which this action leaves unset.

WPR facts:

| Key | `phase0-kext/NVGspWprFactsObserver.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspWprFactsObserverState` | `:60` | The latest state string. |
| `NVGspWprFactsObserverRequested`, `NVGspWprFactsObserverWritesPossible`, `NVGspWprFactsObserverMmuLockReadRequired` | `:198`, `:199`, `:200` | Requested = Yes proves the gate parsed. The other two are *constant* No. |
| `NVGspWprFactsPciCommand`, `NVGspWprFactsMemoryEnabled` | `:228`, `:229` | Same meaning as the queue observer's pair (7.3). The two services should agree. |
| `NVGspWprFactsBarMapped`, `NVGspWprFactsBarLength`, `NVGspWprFactsRequiredBarOffset` | `:260`, `:261`, `:353` | The BAR0 mapping. Its length must be larger than the required offset. |
| `NVGspWprFactsGfwProgress` | `:369` | GFW boot progress as this service reads it. Compare with `NVGfwBootProgress` (7.1). |
| `NVGspWprFactsUsableFbMbRegister`, `NVGspWprFactsDisplayFuseRegister`, `NVGspWprFactsVgaWorkspaceRegister` | `:382`, `:383`, `:384` | *Constant* offsets of the three registers read. |
| `NVGspWprFactsUsableFbMbRaw`, `NVGspWprFactsDisplayFuseRaw`, `NVGspWprFactsVgaWorkspaceRaw` | `:385`, `:386`, `:387` | Raw register values. `NVGspWprMetaStageService` consumes these three (`phase0-kext/NVGspWprMetaStageService.cpp:178-180`), so this run gives the cold-boot metadata its first real inputs. |
| `NVGspWprFactsVerdict`, `NVGspWprFactsVerdictName` | `:391`, `:392` | Whether the raw values decode into usable facts. |
| `NVGspWprFactsUsableFbBytes`, `NVGspWprFactsDisplaySupported` | `:395`, `:396` | The decoded VRAM size, and whether the display fuse reports a display engine. Compare the size with `NVUsableFramebufferMB` (7.1). |
| `NVGspWprFactsVgaWorkspaceRegisterValid`, `NVGspWprFactsVgaWorkspaceRegisterOffset`, `NVGspWprFactsVgaWorkspacePolicyOffset`, `NVGspWprFactsVbiosReservedOffset`, `NVGspWprFactsVgaWorkspaceBytes` | `:397`, `:398`, `:399`, `:400`, `:401` | Where the VGA workspace and VBIOS-reserved area start. `:400` publishes the same field as `:399` (`facts.vgaWorkspacePolicyOffset`), so those two values must be equal. `:401` is `NVGspWprFactsUsableFbBytes` minus that offset. `NVGspWprFactsVgaWorkspaceRegisterValid` says whether the register gave a usable offset. |
| `NVGspWprFactsMmuLockValid`, `NVGspWprFactsMmuLockLo` | `:402`, `:403` | The low bound of the MMU lock range, and whether it is valid. |
| `NVGspWprFactsAddressKind` | `:404` | *Constant* `framebuffer-byte-offset-read-only-not-installed`: these are framebuffer offsets that were read, not addresses that were programmed. |

Booter fuse observer:

| Key | `phase0-kext/NVGspWprFactsObserver.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspBooterFuseObserverRequested`, `NVGspBooterFuseObserverWritesPossible` | `:201`, `:202` | Requested is Yes whenever the facts gate is set. WritesPossible is *constant* No. |
| `NVGspBooterFuseObserved` | `:203` (No), `:320` (Yes) | Yes proves the Booter fuse register was read on silicon. |
| `NVGspBooterFuseObserverState` | `:231` `pci-memory-disabled`, `:239` `bar0-unavailable`, `:247` `bar0-map-failed`, `:254` `bar0-null-address`, `:270` `identity-bar-too-short`, `:289`, `:298` `fuse-bar-too-short`, `:321` `observed`, `:330` | Where the fuse read stopped. The success value is `observed`. |
| `NVGspBooterFusePciVendor`, `NVGspBooterFusePciDevice` | `:220`, `:221` | The IDs as this service reads them. They must be `0x10de` / `0x25a2`. |
| `NVGspBooterFusePlanVerdict`, `NVGspBooterFusePlanVerdictName` | `:271`, `:284`; `:273`, `:285` | Whether a fuse-read plan exists for this chip. |
| `NVGspBooterFuseUcodeId`, `NVGspBooterFuseRegister` | `:293`, `:294` | The Booter ucode id and fuse register that the plan picked. |
| `NVGspBooterFuseVerdict`, `NVGspBooterFuseVerdictName` | `:299`, `:311`; `:301`, `:312` | Whether the raw fuse value decoded. |
| `NVGspBooterFuseRaw`, `NVGspBooterFuseVersion` | `:318`, `:319` | The raw fuse word and the decoded fuse version. The patch stage records this version as `NVGspBooterPatchStageObservedFuseVersion` (`:118`) when it picks a signature. It has never been measured on this card before. |

Booter patch stage (gate unset for this action):

| Key | `phase0-kext/NVGspWprFactsObserver.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspBooterPatchStageRequested` | `:204` | Should be No for this action. Yes means `nvgsp-booter-patch-stage` was set. |
| `NVGspBooterPatchStagePrepared`, `NVGspBooterPatchStageDeviceWritesPossible` | `:66`, `:205`, `:171` (Yes); `:67`, `:206` | Expect No. Prepared = Yes comes only from `:171`. DeviceWritesPossible is *constant* No. |
| `NVGspBooterPatchStageDmaMapped`, `NVGspBooterPatchStageWprWritten`, `NVGspBooterPatchStageMailboxWritten`, `NVGspBooterPatchStageBooterExecuted`, `NVGspBooterPatchStageGspExecuted`, `NVGspBooterPatchStageSourceWritten`, `NVGspBooterPatchStagePrivateAddressPublished` | `:68`, `:69`, `:70`, `:71`, `:72`, `:73`, `:74` | *Constant* No. |
| `NVGspBooterPatchStageState` | `:83`, `:90`, `:100`, `:112`, `:130`, `:139`, `:146`, `:162`, `:173`, `:207`, `:344` | With the gate unset, expect the value written at `:207`. The other lines are the patch path's stop points: `booter-load-firmware-unavailable` (`:83`), `booter-load-firmware-wrong-type` (`:90`), `booter-load-firmware-policy-refused` (`:100`), `observed-fuse-patch-policy-refused` (`:112`), `private-image-size-refused` (`:130`), `private-image-allocation-failed` (`:139`), `private-image-cpu-map-failed` (`:146`), `private-image-build-refused` (`:162`), `fuse-observation-unavailable` (`:344`), and success `private-image-patched-not-installed` (`:173`). |
| `NVGspBooterPatchStageInputProperty`, `NVGspBooterPatchStageContainerPolicyMaxBytes`, `NVGspBooterPatchStageContainerBytes`, `NVGspBooterPatchStagePolicyVerdict`, `NVGspBooterPatchStagePolicyVerdictName`, `NVGspBooterPatchStageObservedUcodeId`, `NVGspBooterPatchStageObservedFuseVersion`, `NVGspBooterPatchStageParsedUcodeId`, `NVGspBooterPatchStageSignatureIndex`, `NVGspBooterPatchStageSignatureBytes`, `NVGspBooterPatchStagePatchOffset`, `NVGspBooterPatchStageFirmwareBytes`, `NVGspBooterPatchStageBuildVerdict`, `NVGspBooterPatchStageBuildVerdictName`, `NVGspBooterPatchStagePrivateImageTransient` | `:75`, `:76`, `:96`, `:108`, `:109`, `:117`, `:118`, `:120`, `:121`, `:122`, `:123`, `:125`, `:157`, `:158`, `:172` | Details of the patch path. They only mean something when the patch gate is set. `NVGspBooterPatchStageInputProperty` names the firmware property it reads (`NV_GSP_BOOTER_LOAD_FIRMWARE_PROPERTY`, defined as `"NVGspBooterLoadFirmware"` at `phase0-kext/NVGspWprFactsObserver.hpp:14`). `:79` reads it from this service, and `:80-81` fall back to the PCI provider. Nothing in this repository sets `NVGspBooterLoadFirmware`. So if the gate is set and nothing outside the repo supplies that property, expect the patch path to stop at `booter-load-firmware-unavailable` (`:83`). |

### 7.5 NVGspQueueBackingService (`nvgsp-queue-memory=1`)

`:31-40` write the defaults and `:48-91` clear the result keys with `removeProperty`. The clears are not publications. The gate is read at `:134`.

| Key | `phase0-kext/NVGspQueueBackingService.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspQueueBackingState` | `:125` | The latest state string. Read it first if anything below is missing. |
| `NVGspQueueBackingRequested` | `:31` (No), `:155` (Yes) | Yes proves the gate parsed. |
| `NVGspQueueBackingDeviceWritesPossible`, `NVGspQueueBackingGspNotified`, `NVGspQueueBackingPgspPointersWritten`, `NVGspQueueBackingCachedArgsInstalled`, `NVGspQueueBackingStatusQueueInitializedByHost` | `:36-40`, `:165-169` | *Constant* No. These are the section 3 limits: no device write, no GSP cached args, no PGSP HEAD/TAIL publish. |
| `NVGspQueueBackingLayoutVerdict` | `:177` | Whether the queue layout plan was accepted. |
| `NVGspQueueBackingSharedBytes`, `NVGspQueueBackingPageCount`, `NVGspQueueBackingPageTableBytes`, `NVGspQueueBackingCommandOffset`, `NVGspQueueBackingStatusOffset` | `:188`, `:189`, `:190`, `:191`, `:192` | The planned layout (`layout.*`): shared-region size, page-table entry count and bytes, and the command and status queue offsets. These come from the plan, not from the GPU. |
| `NVGspQueueBackingAllocated`, `NVGspQueueBackingCapacity` | `:35`, `:164` (No), `:211` (Yes); `:212` | Yes proves the new sysmem backing was allocated. Capacity is its size (`fBacking->getCapacity()`). |
| `NVGspQueueBackingDeviceMapperResolved` | `:34`, `:163` (No), `:234` (Yes) | Yes proves this service resolved the GA107 device mapper. Read it together with `NVPeerMapperAvailable` (7.2). |
| `NVGspQueueBackingDmaBound` | `:33`, `:162` (No), `:263` (Yes) | Yes proves the backing was bound for DMA. |
| `NVGspQueueBackingDmaSegmentIOReturn`, `NVGspQueueBackingDmaSegmentCount`, `NVGspQueueBackingDmaConsumedBytes` | `:293`, `:294`, `:295` | The IOReturn of segment generation, the number of segments and the bytes they cover. A nonzero IOReturn is the failure code. |
| `NVGspQueueBackingDmaVerdict`, `NVGspQueueBackingDmaVerdictName` | `:315`, `:316` | Whether the DMA segments were accepted. |
| `NVGspQueueBackingMappedBytes`, `NVGspQueueBackingSingleDmaSegment` | `:330`, `:331` | Bytes the DMA plan mapped (`dmaPlan.mappedBytes`), and whether they came out as one segment. |
| `NVGspQueueBackingMemoryVerdict`, `NVGspQueueBackingMemoryVerdictName` | `:345`, `:346` | Whether the memory plan was accepted. |
| `NVGspQueueBackingPageTableVerdict`, `NVGspQueueBackingPageTableEntriesWritten` | `:366`, `:367` | Result of writing the page table into the new sysmem, and how many entries were written. Compare the count with `NVGspQueueBackingPageCount` (`:189`). |
| `NVGspQueueBackingTxHeaderVerdict` | `:371` | Result of the command-queue header rehearsal. |
| `NVGspQueueBackingDmaSynchronizeIOReturn` | `:392` | IOReturn of the DMA synchronise after those writes. |
| `NVGspQueueBackingInitFlags`, `NVGspQueueBackingInitCommandOffset`, `NVGspQueueBackingInitStatusOffset`, `NVGspQueueBackingInitElementHeaderBytes`, `NVGspQueueBackingInitElementMinBytes`, `NVGspQueueBackingInitElementMaxBytes`, `NVGspQueueBackingInitHeaderAlign`, `NVGspQueueBackingInitElementAlignShift`, `NVGspQueueBackingInitPageTableEntryCount` | `:428`, `:429`, `:430`, `:431`, `:432`, `:433`, `:434`, `:435`, `:436` | The would-be queue init arguments (`memoryPlan.initArgs`). `NVGspBootArgsRehearsalService` reads all nine (`phase0-kext/NVGspBootArgsRehearsalService.cpp:178-186`). |
| `NVGspQueueBackingAddressKind` | `:437` | *Constant* `ga107-device-iovm-candidate-not-installed`. |
| `NVGspQueueBackingPrepared` | `:32`, `:161` (No), `:438` (Yes) | Yes proves the whole rehearsal was published. The bootargs stage checks it first (`phase0-kext/NVGspBootArgsRehearsalService.cpp:176`). |

Source gap: `phase0-kext/NVGspBootArgsRehearsalService.cpp:177` also requires `NVGspQueueBackingCandidateSharedMemGpuAddress` from this service, but no file outside `reference/` publishes that key. A repository-wide search finds only that read and `tests/test_nv_gsp_queue_backing_evidence_shape.py:19`. Built from this source, the bootargs queue check at `:176-186` should fail (7.6). If the key does appear in the dump, the loaded binary was not built from this source.

### 7.6 NVGspBootArgsRehearsalService (`nvgsp-bootargs-memory=1`)

The gate is read at `:144`. The service looks up `NVGspQueueBackingService` at `:163` and needs its results at `:176-186` (7.5).

| Key | `phase0-kext/NVGspBootArgsRehearsalService.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspBootArgsState` | `:138` | The latest state string. Read it first. If the queue check fails (7.5), this is where the stop shows. |
| `NVGspBootArgsRequested` | `:148` | Yes proves the gate parsed. |
| `NVGspBootArgsDeviceWritesPossible`, `NVGspBootArgsMailboxWritten`, `NVGspBootArgsGspNotified`, `NVGspBootArgsBootReady` | `:149`, `:150`, `:151`, `:152` | *Constant* No. |
| `NVGspBootArgsSyntheticOptionalFieldsZero` | `:153` | *Constant* Yes. |
| `NVGspBootArgsRmArgsOverlayVerdict`, `NVGspBootArgsRmArgsOverlayVerdictName` | `:288`, `:289` | Whether the RMARGS (cached args) overlay was built. |
| `NVGspBootArgsLibosListVerdict`, `NVGspBootArgsLibosListVerdictName` | `:302`, `:303` | Whether the LibOS init list was built. |
| `NVGspBootArgsRmArgsSyncIOReturn`, `NVGspBootArgsLibosSyncIOReturn` | `:313`, `:314` | IOReturn of the DMA synchronise for each of the two pages. |
| `NVGspBootArgsMailboxPlanVerdict`, `NVGspBootArgsMailboxPlanVerdictName` | `:324`, `:325` | Whether a mailbox plan was produced. |
| `NVGspBootArgsRmArgsGpuAddress`, `NVGspBootArgsLibosListGpuAddress` | `:333`, `:334` | GA107-domain addresses of the two private pages. |
| `NVGspBootArgsRmArgsBytes`, `NVGspBootArgsLibosListBytes` | `:335`, `:336` | *Constant* `NV_GSP_CACHED_ARGS_PAGE_BYTES` and `NV_GSP_LIBOS_INIT_LIST_BYTES`. |
| `NVGspBootArgsRmArgsIndex`, `NVGspBootArgsTerminatorIndex` | `:337`, `:338` | Positions in the LibOS list (`listPlan.rmArgsIndex`, `listPlan.terminatorIndex`). |
| `NVGspBootArgsMailbox0Register`, `NVGspBootArgsMailbox0Value`, `NVGspBootArgsMailbox1Register`, `NVGspBootArgsMailbox1Value` | `:339`, `:340`, `:341`, `:342` | The two mailbox writes the plan would issue, as register and value. They are published, not written: `NVGspBootArgsMailboxWritten` stays No. |
| `NVGspBootArgsQueueSharedMemGpuAddress` | `:343` | The queue shared-memory address taken from the queue backing (read at `:177`). |
| `NVGspBootArgsMemoryPrepared` | `:344` | Yes only at the end of the successful path. There is no No write, so a missing key means the stage stopped earlier. |
| `NVGspBootArgsAddressKind` | `:345` | *Constant* `ga107-device-iovm-rehearsal-not-installed`. |

If the stage stops at the queue check, expect only `:138` and `:148-153` in its entry. That still proves the gate parsed and the dependency lookup ran.

### 7.7 NVGspRmImageStageService (`nvgsp-rm-image-stage=1`)

The gate is read at `:98`. The input is read from this service's own entry at `:40`, then from the PCI provider at `:42`.

| Key | `phase0-kext/NVGspRmImageStageService.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspRmImageStageState` | `:92` | The latest state string. Read it first. |
| `NVGspRmImageStageRequested` | `:102` | Yes proves the gate parsed. |
| `NVGspRmImageStageDeviceWritesPossible`, `NVGspRmImageStageWprWritten`, `NVGspRmImageStageBooterExecuted`, `NVGspRmImageStageMailboxWritten`, `NVGspRmImageStageGspNotified` | `:103`, `:104`, `:105`, `:106`, `:107` | *Constant* No. |
| `NVGspRmImageStageContainerPolicyMaxBytes`, `NVGspRmImageStageAllocationPolicyMaxBytes` | `:108`, `:109` | *Constant* `kContainerPolicyMaxBytes` and `kStagePolicyMaxBytes`: the size limits. |
| `NVGspRmImageStageInputProperty` | `:110` | *Constant* `NVGspRmFirmware` (`NV_GSP_RM_FIRMWARE_PROPERTY_NAME`, `phase0-kext/NVGspRmImage.hpp:15`). |
| `NVGspRmImageStageContainerBytes` | `:129` | Size of the firmware container the stage received. |
| `NVGspRmImageStagePlanVerdict`, `NVGspRmImageStagePlanVerdictName` | `:143`, `:144` | Whether the container parsed into an image plan. |
| `NVGspRmImageStageColdReleaseVerdict` | `:156` | Cold-boot firmware release check. |
| `NVGspRmImageStageElfClass`, `NVGspRmImageStageSectionIndex`, `NVGspRmImageStageFwImageOffset`, `NVGspRmImageStageFwImageBytes` | `:161`, `:162`, `:163`, `:164` | The ELF section that holds the firmware image (`plan.imageSection`). The meta stage reads `NVGspRmImageStageFwImageBytes` (`phase0-kext/NVGspWprMetaStageService.cpp:171`). |
| `NVGspRmImageStageAllocationBytes`, `NVGspRmImageStageAllocationPages`, `NVGspRmImageStageTableBytes`, `NVGspRmImageStageTablePages`, `NVGspRmImageStageDataPages`, `NVGspRmImageStageNoncontiguous`, `NVGspRmImageStageCached` | `:165`, `:166`, `:167`, `:168`, `:169`, `:170`, `:171` | The planned Radix3 staging: allocation size, table and data pages, and whether the stage memory is noncontiguous and cached. Section 3 says the image goes into noncontiguous sysmem, so `NVGspRmImageStageNoncontiguous` = No contradicts the Makefile notes. |
| `NVGspRmImageStageBackingAllocated`, `NVGspRmImageStageBackingCapacity` | `:194`, `:195` | Yes proves the private sysmem was allocated. Capacity is its size. |
| `NVGspRmImageStageDeviceMapperResolved` | `:212` | Yes proves this service resolved the GA107 device mapper. |
| `NVGspRmImageStageDmaSegmentIOReturn`, `NVGspRmImageStageDmaSegmentCount`, `NVGspRmImageStageDmaConsumedBytes` | `:254`, `:255`, `:256` | The IOReturn of segment generation, the segment count and the bytes covered. |
| `NVGspRmImageStageBuildVerdict`, `NVGspRmImageStageBuildVerdictName`, `NVGspRmImageStageImageBytesWritten` | `:300`, `:301`, `:302` | The Radix3 build result, and the bytes written into private sysmem. |
| `NVGspRmImageStageDmaSynchronizeIOReturn` | `:315` | IOReturn of the DMA synchronise after the build. |
| `NVGspRmImageStageSignatureIOReturn`, `NVGspRmImageStageSignatureGpuAddress`, `NVGspRmImageStageSignatureBytes` | `:346`, `:348`, `:349` | Signature staging result. The address and size describe the held mapping on success. |
| `NVGspRmImageStageRootGpuAddress` | `:354` | GA107-domain address of the Radix3 root. The meta stage reads it (`phase0-kext/NVGspWprMetaStageService.cpp:170`). |
| `NVGspRmImageStageAddressKind` | `:355` | *Constant* `ga107-device-iovm-radix3-root-not-installed`. |
| `NVGspRmImageStagePrepared` | `:356` | Yes only on success. There is no No write. The meta stage requires it (`phase0-kext/NVGspWprMetaStageService.cpp:169`). |

Firmware inputs: nothing in this repository sets `NVGspRmFirmware` or `NVGspFirmware`. A search of every `.cpp`, `.hpp`, `.h`, `.plist`, `.py` and `.sh` file finds only their definitions, the tests and the reads (`phase0-kext/NVGspRmImageStageService.cpp:37-39`, `phase0-kext/NVGspWprBootUcodeStageService.cpp:33-35`, `phase0-kext/NV3050Probe.cpp:1632`). `phase0-kext/Info.plist` has neither. This action does not supply them, so expect both firmware stages (7.7, 7.8) to stop at the input step. Their `State`, `Requested` and constant keys still prove the gate parsed and the lookup ran.

### 7.8 NVGspWprBootUcodeStageService (`nvgsp-wpr-boot-ucode-stage=1`)

The gate is read at `:88`. The input is read from this service's own entry at `:33`, then from the PCI provider at `:35`.

| Key | `phase0-kext/NVGspWprBootUcodeStageService.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspWprBootUcodeStageState` | `:82` | The latest state string. Read it first. |
| `NVGspWprBootUcodeStageRequested` | `:92` | Yes proves the gate parsed. |
| `NVGspWprBootUcodeStageDeviceWritesPossible`, `NVGspWprBootUcodeStageWprWritten`, `NVGspWprBootUcodeStageBooterExecuted`, `NVGspWprBootUcodeStageMailboxWritten`, `NVGspWprBootUcodeStageGspNotified` | `:93`, `:94`, `:95`, `:96`, `:97` | *Constant* No. |
| `NVGspWprBootUcodeStageInputProperty` | `:98` | *Constant* `NVGspFirmware` (`NV_GSP_WPR_BOOT_STAGE_PROPERTY`, `phase0-kext/NVGspWprBootUcodeStageService.hpp:15`). |
| `NVGspWprBootUcodeStageContainerPolicyMaxBytes`, `NVGspWprBootUcodeStageAllocationPolicyMaxBytes` | `:99`, `:100` | *Constant* `kContainerPolicyMaxBytes` and `kAllocationPolicyMaxBytes`. |
| `NVGspWprBootUcodeStageContainerBytes` | `:119` | Size of the nvfw container the stage received. |
| `NVGspWprBootUcodeStagePlanVerdict`, `NVGspWprBootUcodeStagePlanVerdictName` | `:134`, `:135` | Whether the container parsed into a boot-ucode plan. |
| `NVGspWprBootUcodeStageSourceOffset`, `NVGspWprBootUcodeStageSourceBytes`, `NVGspWprBootUcodeStageAllocationBytes`, `NVGspWprBootUcodeStageMonitorCodeOffset`, `NVGspWprBootUcodeStageMonitorDataOffset`, `NVGspWprBootUcodeStageManifestOffset` | `:142`, `:143`, `:144`, `:145`, `:146`, `:147` | Where the payload sits in the container, the planned allocation, and the monitor code, monitor data and manifest offsets (`plan.*`). |
| `NVGspWprBootUcodeStageBackingAllocated`, `NVGspWprBootUcodeStageBackingCapacity` | `:168`, `:169` | Yes proves the private cached sysmem was allocated. Capacity is its size. |
| `NVGspWprBootUcodeStageDeviceMapperResolved` | `:192` | Yes proves this service resolved the GA107 device mapper. |
| `NVGspWprBootUcodeStageDmaSegmentIOReturn`, `NVGspWprBootUcodeStageDmaSegmentCount`, `NVGspWprBootUcodeStageDmaConsumedBytes` | `:217`, `:218`, `:219` | The IOReturn of segment generation, the segment count and the bytes covered. |
| `NVGspWprBootUcodeStageDmaVerdict`, `NVGspWprBootUcodeStageDmaVerdictName` | `:235`, `:236` | Whether the mapping met the stage's requirement of one contiguous GA107-domain IOVA (section 3). |
| `NVGspWprBootUcodeStageDmaSynchronizeIOReturn` | `:245` | IOReturn of the DMA synchronise. |
| `NVGspWprBootUcodeStageGpuAddress` | `:253` | GA107-domain address of the staged payload. The meta stage reads it (`phase0-kext/NVGspWprMetaStageService.cpp:173`). |
| `NVGspWprBootUcodeStageWprSizeOfBootloader`, `NVGspWprBootUcodeStageWprBootloaderCodeOffset`, `NVGspWprBootUcodeStageWprBootloaderDataOffset`, `NVGspWprBootUcodeStageWprBootloaderManifestOffset` | `:254`, `:255`, `:256`, `:257` | The meta stage reads all four (`phase0-kext/NVGspWprMetaStageService.cpp:174-177`). The three offsets republish `plan.monitorCodeOffset`, `plan.monitorDataOffset` and `plan.manifestOffset`, so each must equal its `:145-147` counterpart. The size is `dmaPlan.sourceBytes`. Compare it with `NVGspWprBootUcodeStageSourceBytes` (`:143`). |
| `NVGspWprBootUcodeStageAddressKind` | `:258` | *Constant* `ga107-device-iovm-wpr-boot-ucode-not-installed`. |
| `NVGspWprBootUcodeStagePrepared` | `:259` | Yes only on success. There is no No write. The meta stage requires it (`phase0-kext/NVGspWprMetaStageService.cpp:172`). |

### 7.9 NVGspWprMetaStageService (`nvgsp-wpr-meta-stage=1`)

The gate is read at `:104`. The stage waits for `NVGspRmImageStageService` (`:132`), `NVGspWprBootUcodeStageService` (`:138`) and `NVGspWprFactsObserver` (`:145`). It then needs all twelve inputs at `:169-180`: both firmware stages prepared, with their addresses and sizes, plus the three raw WPR facts.

| Key | `phase0-kext/NVGspWprMetaStageService.cpp` | What the value proves or refutes |
|---|---|---|
| `NVGspWprMetaStageState` | `:98` | The latest state string. Read it first. |
| `NVGspWprMetaStageRequested` | `:108` | Yes proves the gate parsed. |
| `NVGspWprMetaStageDeviceWritesPossible`, `NVGspWprMetaStageWprWritten`, `NVGspWprMetaStageBooterExecuted`, `NVGspWprMetaStageMailboxWritten`, `NVGspWprMetaStageGspNotified` | `:109`, `:110`, `:111`, `:112`, `:113` | *Constant* No. |
| `NVGspWprMetaStageMetadataVerified` | `:114` | *Constant* No. The stage never claims the metadata was verified. Compare `NVGspWprMetaStageVerifiedValue` (`:326`), the field value it composed. |
| `NVGspWprMetaStageBackingBytes`, `NVGspWprMetaStageDependencyWaitNs` | `:115`, `:116` | *Constant* `NV_GSP_WPR_META_STAGE_PAGE_BYTES` and `NV_GSP_WPR_META_STAGE_WAIT_NS`: the page size, and how long it waits for the three services. |
| `NVGspWprMetaStageOptionalSignatureZero`, `NVGspWprMetaStageOptionalCrashQueueZero`, `NVGspWprMetaStageOptionalFlagsZero` | `:117`, `:118`, `:119` | *Constant* Yes. |
| `NVGspWprMetaStageSysmemVerdict`, `NVGspWprMetaStageSysmemVerdictName` | `:206`, `:207` | Whether the sysmem inputs from the two firmware stages were accepted. |
| `NVGspWprMetaStageFactsVerdict`, `NVGspWprMetaStageFactsVerdictName` | `:220`, `:221` | Whether the three raw WPR facts from 7.4 decode for GA107. This is the first time silicon readings reach this check. |
| `NVGspWprMetaStageCandidateVerdict`, `NVGspWprMetaStageCandidateVerdictName` | `:244`, `:245` | Whether the cold-boot metadata could be composed. |
| `NVGspWprMetaStageDmaSegmentIOReturn`, `NVGspWprMetaStageDmaSynchronizeIOReturn` | `:300`, `:313` | IOReturn of segment generation and of the DMA synchronise for the metadata page. |
| `NVGspWprMetaStageGpuAddress` | `:321` | GA107-domain address of the metadata page (`segment.fIOVMAddr`). |
| `NVGspWprMetaStageMetadataBytes` | `:322` | `sizeof(candidate.metadata)`. Section 3 says the metadata is 256 bytes, so expect `0x100`. Any other value contradicts the Makefile notes. |
| `NVGspWprMetaStageFramebufferBytes` | `:323` | `facts.fbSizeBytes`. Compare with `NVGspWprFactsUsableFbBytes` (7.4) and `NVUsableFramebufferMB` (7.1). |
| `NVGspWprMetaStageWprStart`, `NVGspWprMetaStageWprEnd` | `:324`, `:325` | The WPR range this metadata describes (`gspFwWprStart`, `gspFwWprEnd`). Expect start below end, and both below `NVGspWprMetaStageFramebufferBytes`. |
| `NVGspWprMetaStageVerifiedValue` | `:326` | The `verified` field written into the composed metadata. |
| `NVGspWprMetaStageAddressKind` | `:327` | *Constant* `ga107-device-iovm-wpr-metadata-not-installed`. |
| `NVGspWprMetaStagePrepared` | `:328` | Yes only on success. There is no No write. |

Without the firmware inputs (7.7), neither firmware stage reaches `Prepared`, so the check at `:169-180` cannot pass. In that case expect only `:98` and `:108-119` in this entry. The raw WPR facts it would have consumed are still captured directly in 7.4.

### 7.10 NVVbiosCaptureService (`nvvbios-capture=1`)

The gate is read at `:436` (macro `NV_VBIOS_CAPTURE_BOOT_ARG`). ACPI `_ROM` is tried first. The `nvvbios-capture-prom` argument enables the PROM fallback. `nvvbios-boot-facts=1` additionally enables the capability and fuse reads and, since 0.1.2, the PCI snapshot.

| Key | `phase0-kext/NVVbiosCaptureService.cpp` | What the value proves or refutes |
|---|---|---|
| `NVVbiosCaptureState` | `:171` | The latest state string. Read it first. |
| `NVVbiosCaptureRequested` | `:464` | Yes proves the gate parsed and `start()` ran. |
| `NVVbiosCaptureDeviceWritesPossible` | `:466` | *Constant* No. The service installs only read callbacks. |
| `NVVbiosCaptureAcpiCompiled` | `:467` | Yes when the binary was built with the ACPI header present. |
| `NVVbiosCaptureAcpiDeviceResolved` | `:489` | Yes when the PCI nub led to an ACPI device that has a `_ROM` method. |
| `NVVbiosCaptureAcpiRomMethodPresent` | `:241` | Published when an ACPI device was found and indicates whether it carries `_ROM`. |
| `NVVbiosCapturePromArgument` | `:468` | The parsed `nvvbios-capture-prom` value. |
| `NVVbiosCapturePciCommand` | `:307` | The PCI command word as found when PROM or boot facts were requested. |
| `NVVbiosCapturePromSkipped` | `:494` | Reason a requested PROM read was unavailable, such as memory decoding off or an insufficient BAR window. |
| `NVVbiosCaptureBarLength` | `:320` | The BAR0 mapping length. It must reach `0x400000` for the PROM window. |
| `NVVbiosCapturePromMapped` | `:495` | Yes when BAR0 was available for PROM reads. |
| `NVVbiosCaptureAttempt0` | `:533` | Dictionary for the first source tried with verdict, chain verdict, bytes, image count, `_ROM` calls, register reads and writes, and FWSEC lookup verdict. |
| `NVVbiosCaptureAttempt1` | `:540` | The same dictionary for the second source, present only when two were tried. |
| `NVVbiosCaptureGateRehearsal` | `:563` | Present only with `nvvbios-capture-prom=2` or `3` after a failed capture. `RegisterWrites` inside it must be 0. |
| `NVVbiosCaptureRefusedReads` | `:570` | Count of BAR0 reads the service refused. |
| `NVVbiosCaptureFirstRefusedReadOffset` | `:572` | The first refused BAR0 offset, present only when the count above is nonzero. |
| `NVVbiosVerdict` | `:386` | The reader's verdict. 0 indicates a complete image with FWSEC was read. Check `NVVbiosCaptureState` for publication and `NVVbiosImageComplete` before extracting it. |
| `NVVbiosVerdictName` | `:387` | The verdict as text. The 65,024-byte dump reports `truncated: falcon data pointer beyond image`. |
| `NVVbiosImageComplete` | `:425`, `:469` | Yes only when the chain is complete, FWSEC and its ucode are inside it, and `NVVbiosImage` was stored. |
| `NVVbiosFwsecPresent` | `:426`, `:470` | Same condition as `NVVbiosImageComplete`. |
| `NVVbiosCaptureAttemptCount` | `:393` | How many sources were tried, from 0 to 2. |
| `NVVbiosCaptureSelectedAttempt` | `:407` | Which attempt supplied the published image. |
| `NVVbiosSource` | `:408` | The selected source by name. |
| `NVVbiosImageBytes` | `:409` | Length of the published image in bytes. |
| `NVVbiosImageFnv1a32` | `:410` | FNV-1a 32 of the published image, for comparing the saved file. |
| `NVVbiosImageByteSum8` | `:411` | Byte sum modulo 256 of the published image. |
| `NVVbiosExpansionRomOffset` | `:413` | The offset `nvFwsecLookup()` must be given for this image. |
| `NVVbiosFwsecVerdictName` | `:415` | The FWSEC lookup verdict over the published bytes. |
| `NVVbiosRequiredBytesLowerBound` | `:417` | Where the Falcon ucode table header ends. A lower bound when no extension image was reached. |
| `NVVbiosFwsecDescOffset` | `:419` | File offset of the FWSEC descriptor. Published only on success. |
| `NVVbiosFwsecDescVersion` | `:420` | Descriptor version, 2 or 3. Published only on success. |
| `NVVbiosFwsecDescSize` | `:421` | Declared descriptor size. Published only on success. |
| `NVVbiosFwsecAppId` | `:422` | Application ID of the entry found. Published only on success. |
| `NVVbiosImage` | `:401` | The complete image with FWSEC. |
| `NVVbiosPartialImage` | `:402` | The bytes of the completed ROM images from a reader attempt that returned a failure verdict. |
| `NVVbiosBootFacts` | `:583` | Optional dictionary with the BAR0 or identity outcome, raw capability words, capacities in bytes, debug fuse, FWSEC V3 fuse evidence, and PCI facts. |

Save the registry entry with `ioreg -r -c NVVbiosCaptureService -a` redirected to a file. `3050-handoff54.md` has the steps for extracting the image from it and checking it against `NVVbiosImageFnv1a32`.

In `NVVbiosBootFacts`, a zero memory capacity is unusable. The raw register
is retained to distinguish a zero field from an unreadable word. The FWSEC
fuse fields require a readable GSP debug fuse and a complete V3 descriptor.
`FwsecSignatureVersionPresent` means the descriptor's signature-version mask
has the bit for the measured fuse version. A future loader still has to check
the selected signature's bounds and authentication result.

On 0.1.2, `PciId`, `PciSubsystem`, and `PciClassRevision` are the raw PCI
configuration dwords. `PciBus`, `PciDevice`, and `PciFunction` identify the
function in its PCI segment. `Bar0Physical`, `Bar1Physical`, and `Bar3Physical`
are CPU physical addresses, paired with `Bar0Bytes`, `Bar1Bytes`, and `Bar3Bytes`
when the provider exposes a contiguous resource. `PcieDeviceCapabilities`
and `PcieLinkCapabilities` come from the PCIe capability, and `FlrSupported`
decodes the device word when readable. `Bar0Supports64Bit` decodes the
NVIDIA-specific `Bar0WidthRaw` BAR0 read. `BehindBridge` is present when the
provider chain reaches a PCIe root port. It distinguishes a direct root-port
attachment from a path through an additional upstream port.

The Linux trace gives cross-checks of `PciSubsystem=0x132e1462`,
`PcieDeviceCapabilities=0x112c8de1`, `PcieLinkCapabilities=0x00454d04`,
and `Bar0WidthRaw=0x0116ffff`. The macOS boot's BAR assignments come from its
own PCI provider. PCI segment, host address-space limits, and timer offset
are still inputs for the GSP system-info owner. [Linux trace](mmio-boot.log#L78-L92)
