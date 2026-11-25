# Acknowledged CSB retirement and hardware capture — 2026-11-15

Continues `intel-handoff50.md`. NVIDIA continuation: `3050-handoff49.md`.

## Driver changes

Reviewed and selectively integrated isolated commit
`1b2c8a9e80d264d08ed923fd81efa6c0d7eca7d4` (t-39b7db).

- `igGtCsbWaitBcs0()` executes the bounded read/parse/ACK/commit sequence through
  callbacks, using the existing sole TGL decoder and stale-entry helper.
- A failed ACK leaves the previous accepted head and consumed count intact.
  Only accepted acknowledgement of the submitted context's complete switch to
  idle marks retirement. Caller-owned fault/reset handling remains in place.
- Natural ring wrap is supported. The wait retains 1000 polls and 10 stale
  retries per slot, plus an explicit 11000-entry cap derived from ring geometry.
- `IntelGtBringup::waitForRetirement()` is now the thin live adapter and publishes
  wait, accepted-head and ACK diagnostics. Isolated C++: **602 checks**; integrated
  adapter Python: **11 passed**. Full combined results follow below.

Stage-5 diagnostics also gained `GTIrqCount`, `GTIrqObservedBits` and
`GTIrqLatchedOff`. The filter only accumulates the existing classified BCS0 bits
atomically. Work-loop/start/restore contexts publish them. Cumulative bits stay
separate from the pending mask consumed by waits; arming is not delivery proof.

## Capture and runbook

`tools/iggt-capture.py` and `OPERATOR-ACTION-intel-gt-stages.md` prepare real
8086:9a68 testing (t-7c7000). The tool reads IORegistry, current boot arguments,
macOS version and narrow driver logs into a new directory. It does not change
boot configuration or execute a GPU request.

The assessment requires one exact target provider and one direct driver child.
Missing, ambiguous or ill-typed evidence is INCOMPLETE; recorded errors or
quarantine override older success flags. Stage 5 requires actual observed user
and context-switch interrupt bits as well as arming and CSB completion.

**23 host tests pass**, covering mixed-provider evidence, duplicates, missing
flags, type confusion, false completion, IRQ fallback and collection failures.
The tool also ran natively in the restored VM and correctly returned INCOMPLETE
because the VM has no target GPU. Log: `step7-results/native-iggt-capture-20261115.log`.

Real hardware execution remains open. Native build success for the preceding
checkpoint is in `intel-handoff50.md`; the combined rebuild follows integration.

## Combined validation

The combined source passed native kext and client compilation/link plus
exact-build KDK symbol resolution, all exit 0. Log:
`step7-results/native-build-csb-fwsec-20261115-174724.log`.
Guest work directory: `/Users/kenny/nv3050-native-20261115T174738Z`.

The Clang kext syntax gate passes. Register validation is **407/407**, zero
failures/skips. Documented paths: **33 tests passed**. All **107 MSVC C++ suites
passed**. Direct runs reproduce CSB **602 checks** and FWSEC-FRTS **932 checks**,
both with zero failures. Full Python regression passed: **1636 tests run,
31 skipped, no failures**. Durable log:
`step7-results/host-regression-csb-fwsec-20261115.log`.
The native no-target capture was retrieved under
`igpu-results/iggt-vm-no-target-20261115`; all four read-only commands exited 0,
and the assessment correctly records zero matching target providers.

The payload now verifies **152 files** byte-for-byte against the checkout.
Tar SHA-256: `9b0f8e483c98f02299a52a62f9c44b5b5df1afe4454661ae0d5d32dbc3c2ccd7`.
ISO SHA-256: `c07f66d3f9f730aa29057c1e15b00ce0064096e7067eb73800db93c0e6cf9091`.

Native artifact: `artifacts/gt-build/native-20261115T174738Z.tar.gz`.
Archive SHA-256: `396ae5bf0afffe70c8843f5e99595a30016af7049fd17a0109c9673a2ad17e1e`.
`step7-results/native-manifest-20261115T174738Z.json` records **153 source-file
hashes** (152 payload files plus the client), verified against both checkout
and guest. Retrieved executable/plist hashes match that manifest.

The unused FWSEC plan and SEC2 runner also parse together in a native Apple
kernel-mode translation unit with warnings as errors. Log:
`step7-results/native-pure-headers-tu-20261115.log`. Directly treating each
header as a primary source first reported only unused-static-function warnings;
the include-based translation unit models their intended library use.

## Following continuation in progress

The user requested further development while the combined Python gate ran.
Follow-on status:

- **t-dc7e41, now integrated:** validate TGL's inherited uncached MOCS entry and configure
  source-backed BCS0 command/blitter defaults, preserving engine-state teardown.
  The prior backend has no MOCS/CCTL setup; a UC PPGTT PAT index is a separate
  setting. Integration and current results are in `intel-handoff52.md`.
- **t-ac0e59, now integrated:** bounded callback FWSEC-FRTS execution over the
  indexed V3 plan, with fresh facts, guarded GSP writes and ordered scratch/WPR
  result evidence. Targeted integration checks pass; see `3050-handoff50.md`.

The follow-ons are not part of the complete checkpoint above. The read-only TGL
initialization audit (t-5cde2d) is now in `phase0-kext/INTEL-GT-WORKAROUNDS.md`.
Unmodified v6.12 `intel_workarounds.c` and `intel_mocs.c` are now also in the
main reference tree, with SHA-256 values respectively
`e2737b65e822b96593b0470e210da7543a77092da7580702c1a8d85ede19cb35` and
`3acdcf03928a6f765e34d66f1f7cf74b496f19baf7bbff4261131c87239ed7c2`.

A data-only download/extraction of NVIDIA's official **595.84** GSP-RM image
completed outside the repository under the VM's `firmware-reference`
directory. The production RM-image parser accepts the 72865776-byte image and
plans 17816 staging pages; independent ELF parsing corroborates the geometry.
Provenance: `reference/recon-reports/gsp-rm-59584-reference.md`.
The recorded laptop image is 595.84, the existing bootloader/booters
are 570.144, and the vendored OpenRM source's `version.mk` says **610.57.04**.
These are distinct releases; image availability alone will not establish a
compatible firmware/RPC set.

After the harness server restarted, the Intel worker was resumed from its
saved uncommitted MOCS changes atop `1b2c8a9`; no completed driver code or tests
were recreated. The pending combined check still follows that integration.
