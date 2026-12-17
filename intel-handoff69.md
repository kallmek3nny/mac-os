# Experimental Intel render/compute handoff — 2026-12-05

Candidate v2 booted on the physical Tiger Lake iGPU (`8086:9a68`) and submitted its one-shot RCS0 compute batch. The RCS doorbell succeeded, but the GPU fence stayed at zero and the driver quarantined the context and DMA. **There is no verified shader result.** The laptop stayed reachable over SSH. After capturing the failure, EFI was restored to the verified Stage 1 bundle and config; **that recovery boot has not happened yet**.

## Physical test result

| Evidence | Result |
| --- | --- |
| Candidate v1 | Stopped before RCS MMIO/doorbell because the exact register policy had no RCS0 rows. This was a software policy failure, not GPU execution. |
| Candidate v2 | `GTRcsComputeSubmitted=Yes`, `GTRcsComputeDoorbellSucceeded=Yes`, `GTRcsComputeFenceValue=0`, `GTRcsComputeFenceCompleted=No`, `GTRcsComputeProofPassed=No`, and `GTRcsComputeTimeoutQuarantined=Yes`. |
| Retirement/readback | The fence failure short-circuited the RCS CSB retirement wait. There is no RCS retirement property or verified output readback. The kernel may have started, but completion and correct results are unproven. |
| Cleanup | Driver reports engine ownership/restoration uncertain and retains RCS context/DMA. Do not submit more RCS work in this boot. |
| Metal | `MetalSupported=No`; this test did not create an `IOAccelerator` service or a Metal device. |

The first recovery action is to boot the now-staged Stage 1 profile, then verify `GTBringupStage=1` over SSH. The operator must explicitly confirm before that reboot. Do not retry RCS until the fence/retirement timeout is explained and a revised candidate is reviewed.

## Current EFI and running state

- EFI now contains Stage 1 bundle UUID `2D630B64-2E5B-388D-A09A-35F5477AB953`, Stage 1 boot args ending in `iggt-bringup=1`, and `DisableIoMapper=true`.
- The current running macOS session is still the candidate v2 Stage 3/RCS boot with the timed-out quarantined state. Changing EFI did not unload the live driver; a reboot is needed to load Stage 1.
- Candidate v2 is preserved in an EFI recovery copy and in a host bundle backup. Its pre-recovery EFI UUID was `BB94AD3D-E8FB-3732-AC6D-534AD0960C34`, SHA-256 `a7c2497512d557f0bd922a42cadf605406b3dd9cb6d6c1745f2cd85ec3b5373a`.
- The Stage 1 bundle and config backups are `/Users/kenny/iggt/stage1-kext-backup-3b50c96770c3408b8c32386bba86b977.kext` and `/Users/kenny/iggt/config-stage1-backup-20261205-173421.plist`.

## Candidate and offline validation

Candidate v2 added nine exact RCS0 register-policy rows for the HWS, CSB pointer, ring control, and execlist submission. Its remote macOS build and OpenCore Mach-O validation passed. Host-side checks passed 20 packet checks, 24 compute-packet checks, one modeled CSB retirement/ack check, and 41 register-policy checks. These checks validated software construction only; they did not simulate or prove the physical RCS result.

The intended one-shot kernel squares 64 deterministic floating-point inputs into driver-owned memory. A future pass requires a changing fence, RCS CSB retirement and switch-away, 64/64 matching CPU readbacks, idle RCS, and verified register restoration. The v2 timeout leaves open whether the batch stalled, failed to schedule, or completed without a visible fence store; the captured evidence does not distinguish those cases.

## Evidence and source

- [Full RCS audit](codex-experiments/render-engine-proof-20261205/RCS-AUDIT.md)
- [Candidate v2 timeout IORegistry and Metal report](codex-experiments/render-engine-proof-20261205/metal-availability-20261205-195357.log)
- [Candidate v2 EFI staging log](codex-experiments/render-engine-proof-20261205/rcs-stage-20261205-193335.log) and [staging manifest](codex-experiments/render-engine-proof-20261205/candidate-v2/staging-manifest.txt)
- [Stage 1 EFI recovery log](codex-experiments/render-engine-proof-20261205/restore-stage1-after-rcs-20261205-195947.log) and [recovery manifest](codex-experiments/render-engine-proof-20261205/restore-stage1-after-rcs-20261205-195947.manifest.txt)
- [Offline host-check output](codex-experiments/render-engine-proof-20261205/host-checks-v2-20261205.log), [macOS build log](codex-experiments/render-engine-proof-20261205/macos-build-20261205-193136.log), and [OpenCore kext validation](codex-experiments/render-engine-proof-20261205/candidate-v2/IntelGtAccel.kext)
- Isolated source: [RCS register policy](codex-experiments/render-engine-proof-20261205/inputs/phase0-kext/IntelGtRegSemantics.hpp), [compute submission](codex-experiments/render-engine-proof-20261205/inputs/phase0-kext/IntelGtRcsCompute.hpp), and [driver setup/retirement path](codex-experiments/render-engine-proof-20261205/inputs/phase0-kext/IntelGtBringup.cpp)
- [Stage 1 recovery helper](codex-experiments/render-engine-proof-20261205/restore-stage1-after-rcs-timeout.ps1)
- Earlier physical BCS and firmware-scanout evidence: [intel-handoff68.md](intel-handoff68.md)
- Recovery-stage procedure: [OPERATOR-ACTION-intel-gt-stages.md](OPERATOR-ACTION-intel-gt-stages.md)

