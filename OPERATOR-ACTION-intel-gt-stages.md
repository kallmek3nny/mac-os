# Intel Tiger Lake hardware-stage capture

Target: **8086:9a68**. The last complete native build and exact-build KDK symbol
checkpoint is in `intel-handoff60.md`. Image-upload work is in
`intel-handoff55.md`; the current native archive also includes scoped surface
sessions and the one-command evidence runner. Hardware validation is still open.


## Before any boot: the bundle must be loadable (added 2026-12-03)

Every native bundle built before 2026-12-03 had no `kmod_info` record and could
not be started by any loader; that is what OpenCore's "Invalid Parameter" was
(`intel-handoff67.md` section 1). Rebuild from the current sources, and inject
the GT-only bundle, because OpenCore cannot inject the full one (it depends on
IOGraphicsFamily, which is not in the boot kernel collection):

```sh
make clean
make gt-kext          # build/IntelGtAccel.kext; the link must print "loadable: ..."
make gt-blit-tool
```

On the host, before the bundle goes anywhere near the EFI:

```sh
python tools/check-kext-macho.py path/to/IntelGtAccel.kext --opencore
```

Stage 2 and up additionally require the IOMMU mapper to be OFF (OpenCore
`Kernel -> Quirks -> DisableIoMapper = true`): `ioreg -l | grep -c AppleVTD`
must print 0. With AppleVTD present the driver refuses
(`GTBringupRefusedStep = dmaAddressSpace`), because the addresses it would
program are unproven for the iGPU; `intel-handoff67.md` section 8. Do not set
`iggt-surface-install=1` yet (same section, item 2).

`VERDICT: PASS` is the precondition for every stage below. A FAIL names the
defect (no module record, start/stop glue missing, identity mismatch, a
personality whose class is not in the binary, or a library OpenCore cannot
link). Do not enable `IntelGtAccel.kext` and `NV3050Probe.kext` in one boot.
## Capture one boot

Select one `iggt-bringup` value in the bootloader's boot arguments on a
recoverable macOS installation. Keep unrelated boot arguments. Reboot between
stages. Capture immediately after startup, before running other blit clients.

Copy `tools/iggt-capture.py` to the target Mac. In a writable directory, run:

```sh
python3 iggt-capture.py --stage 1
```

Use the stage selected for that boot. The tool creates a new timestamped
directory containing the PCI IORegistry plist, the **running** boot arguments
from `sysctl kern.bootargs`, macOS version, ten minutes of driver logs, command
exit statuses, and text/JSON assessments. It runs only read-only system commands
and writes its capture directory. Existing captures are never overwritten.

Return the capture directory under `igpu-results/`. Command exit codes are:

- **0 / PASS:** the requested stage's published evidence is present.
- **1 / FAIL:** the driver reports a failed or contradictory condition.
- **2 / INCOMPLETE:** evidence is absent, ambiguous, ill-typed or unavailable.

A PASS is a report of driver evidence. It does not independently prove pixels,
performance or Metal support. The tool requires exactly one target PCI provider
and one direct `IntelGtBringup` child; it never combines different services.
Failed collection and a VM with no target GPU cannot pass.

## Expected evidence by stage

Every stage requires `GTBringupStage` and the running boot argument to equal
the requested stage. Reported errors, quarantine flags or a faulted queue fail
the assessment even if earlier completion flags remain true.


Since 2026-12-03 a start that refuses after identifying the device stays
registered instead of vanishing: `GTBringupStartRefused = true`,
`GTBringupError` carries the reason and, for a memory/context refusal,
`GTBringupRefusedStep` names which of `claimEngine`, `allocateMemory`,
`stagePersistentSurface`, `installGGTT` or `buildContext` refused. The capture
then reports FAIL with that evidence rather than INCOMPLETE with none.
Stages 2–5 also require `GTBringupMocsCaptureVerdict = 1` and
`GTBringupMocsSnapshotValid = true`. Stages 3–5 require the Apply, Dispatch and
Prefix MOCS verdicts to be 1 and `GTBringupMocsCommandAttempted = true`.
These are the full keys `GTBringupMocsApplyVerdict`,
`GTBringupMocsDispatchVerdict` and `GTBringupMocsPrefixVerdict`. Cache failure
overrides older successful-copy flags. Stage 2 only validates inherited cache
state; it does not program the defaults.

| Boot argument | Work at startup | Required published evidence |
|---|---|---|
| `iggt-bringup=1` | Provider/BAR access and forcewake acquisition/release | Service present; `GTBlitterCopyCompleted = false` |
| `iggt-bringup=2` | Owned DMA, private PPGTT, GGTT/context preparation, then cleanup | `GTMemorySetupCompleted = true`; copy remains false; no reported quarantine |
| `iggt-bringup=3` | 4096-byte self-test copy, fence and CSB retirement | `GTBlitterCopyCompleted = true`; CSB fields below |
| `iggt-bringup=4` | Stage-3 copy, then white 128x128 fill at (32,32) in inherited scanout | Stage-3 evidence; `GTScanoutMapped = true`, `GTScanoutMappingCurrent = true`, `GTScanoutLiveVerdict = 1`, `GTScanoutFillCompleted = true`, `GTScanoutFillIOReturn = 0` |
| `iggt-bringup=5` | Stage-3 copy using the interrupt-enabled batch and waits | Stage-3 evidence; `GTIrqArmed = true`, `GTIrqLatchedOff = false`, positive `GTIrqCount`, `GTIrqObservedBits = 0x101` |

The CSB completion fields are `GTBringupCsbRetired = true`,
`GTBringupCsbWaitVerdict = 1`, `GTBringupCsbAckAttempted = true`, and
`GTBringupCsbAckAccepted = true`. The callback runner commits the accepted head
only after the ACK succeeds. A fence alone is insufficient. These fields may be
missing on an older kext, which produces INCOMPLETE rather than a synthetic pass.

At stage 4, separately record whether the expected white rectangle appears on
the panel. The classifier does not infer visible pixels from a return code.
The current build also checks PLANE_OFFSET, PLANE_SURFLIVE and the original
GGTT/private mappings. A nonzero source offset, pending flip, encrypted plane
or changed mapping is refused; `GTScanoutLiveVerdictName` gives the reason.
Stage 5 enables interrupts; it does not include stage 4's scanout mapping. If
interrupt arming falls back to polling, a successful copy does not pass stage 5.
The cumulative IRQ bitmask retains observed user (bit 0) and context-switch
(bit 8) events after the wait consumes its separate pending mask. The publisher
runs in thread/work-loop context; no IORegistry allocation occurs in the filter.

After a successful stage-3 capture, run `sudo ./iggt-blit --self-test` with the
matching native client and save its entire output. It exercises 48 COPY/FILL
calls with changing known-answer pixels and checks response padding as well.
Only `SELF-TEST PASS cases=8/8 operations=48/48` is a successful full run.
Capture again afterwards so any later queue error is retained.

Alternatively, keep `tools/iggt-smoke.py`, `tools/iggt-capture.py` and the matching
native `iggt-blit` executable in one directory, then run:

```sh
sudo python3 iggt-smoke.py --stage 3
```

This performs the before capture, the known-answer client run, and the after
capture in one new evidence directory. It requires a complete baseline before
submitting work, checks all eight v1 test geometries and 48 operations, and
retains the after capture even when the client fails or times out. Boot UUID,
PCI/service identities and the client hash must agree across the run. Raw
outputs, command errors and file hashes are retained. Its PASS combines client
byte comparisons and driver-published evidence; it does not establish visible
pixels or Metal support. `--stage 4` checks an already-enabled stage-4 boot;
this tool does not select or advance boot stages itself. Stage 5 exposes no
user client and uses the read-only stage capture instead.

The native client's optional `--surface-session` mode opens a scoped type-1
connection, allocates two small persistent surfaces, fills/copies them, frees
one explicitly and leaves the other for close-time reclamation. It checks all
response sizes, completion fields and the close result, but does not read back
the persistent pixels. Existing one-shot surface commands retain type-0 global
handle lifetime across invocations.

After a successful stage-4 capture with `GTScanoutBgra8Supported = true`, run
`sudo ./iggt-blit --scanout-demo 32 32` to upload a 128x128 color checker. Record
whether the checker is visible and save the command output. A successful upload
publishes `GTScanoutCopyCompleted = true`, `GTScanoutCopyIOReturn = 0`, 128 copied
rows, and 65536 copied pixel bytes. Capture again to retain these properties.

## On failure and rollback

### Read-only topology observations

The JSON report also preserves `GTBringupMcr*` startup diagnostics. For a complete
stable observation, `GTBringupMcrReadCount` is 8, `GTBringupMcrReadableMask` is
0xff, and SamplesStable, DecodeValid and PlanValid are true. ObserveVerdict,
DecodeVerdict and PlanVerdict are 1. Each of SliceEnable, DssEnable, L3Fuse and
Selector has raw sample suffixes 0 and 1. LowestDss, LowestL3Bank and SeparateL3
describe the planned topology; OldSelector and PlannedSelector retain the
observed/proposed register values. All names use the `GTBringupMcr` prefix.

`GTBringupMcrSteeringApplied` is always false. These fields are diagnostics;
the primary stage verdict continues to use the execution milestones above.
Missing or unstable topology observations do not authorize a selector write.

### Failure evidence

Retain the entire capture, especially `GTBringupError`, `GTReset*`,
`GTBringupCsb*`, `GTScanoutState` and quarantine properties. A successful reset
is not a successful copy and does not justify continuing to a higher stage.
An INCOMPLETE IRQ sample can be captured again into a new directory after the
work-loop publisher runs; retain both observations.

For the next boot, remove the `iggt-bringup` argument from the same bootloader
configuration and reboot. This makes the writer decline before provider/BAR
access. Remove `iggt-surface-install=1` too if it was enabled separately. The
capture tool never changes boot arguments, loads/unloads a kext, submits work or
attempts to free quarantined DMA. If normal startup fails, use the recoverable
boot entry to make the same argument change.

## Source basis

The current implementation is in `phase0-kext/IntelGtBringup.cpp`,
`phase0-kext/IntelGtCsb.hpp` and `phase0-kext/IntelGtScanout.cpp`.
The stage descriptions are also in `phase0-kext/INTEL-GT-BRINGUP.md`.
The underlying Gen12 switch-to-idle parser and bounded stale-entry handling
follow `reference/i915/intel_execlists_submission.c` around lines 1738-1808.
Interrupt bit positions come from `reference/i915/i915_reg.h` lines 572/578;
the interrupt batch uses MI_USER_INTERRUPT from
`reference/i915/intel_gpu_commands.h` line 45. These references establish the
expected sequence, not a completed hardware test.
