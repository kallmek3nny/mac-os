# Tiger Lake topology and default steering plan — 2026-11-15

Continues `intel-handoff52.md`. NVIDIA release metadata: `3050-handoff51.md`.

Reviewed and integrated isolated commit
`88c94f8ca72bc6f947730b83755406cfa4809815` (t-d3fc58).

`IntelGtMcr.hpp` validates read facts for exactly 8086:9a68, including full
register addresses, 32-bit widths, explicit readability and all-ones refusal.
It decodes the single-slice/six-DSS TGL layout: geometry DSS enables are
active-high, while the four L3-bank disable fuses are active-low.

The plan selects slice zero and the **lowest enabled DSS**. A higher DSS with
L3 overlap must not replace that choice: minconfig forcewake may power only
the lowest instance. Separate L3BANK steering is reported when required,
including that class's lowest enabled bank. This does not classify every
register whose name contains L3.

The selector RMW mask is **0x7f000000**, preserving bit 31 and bits 23:0.
The old value is a supplied observation, not a current hardware guarantee.
Linux's inconsistent-slice/empty-L3 warnings become refusals here. EU
availability, live power, freshness and exclusive selector ownership remain
outside the plan. There is no physical consumer or new writable MCR row.

## Validation so far

- Strict main g++: **349 checks, 0 failures**.
- Source and plan-only boundary controls: **16 passed**.
- Three new v6.12 source hashes verified; provenance is in
  `reference/i915/PROVENANCE.md`.

## Combined checkpoint

- **110/110 MSVC C++ suites passed**.
- Full kext syntax gate passed.
- **464/464 register/source checks passed**, no skips.
- Documented paths: **33 passed**.
- Full Python regression passed: **1687 tests run, 31 skipped, no failures**.
  Durable log: `step7-results/host-regression-mcr-metadata-20261115.log`.
- Native kext/client build, link and exact-build KDK symbols passed, exit 0.
  Log: `step7-results/native-build-mcr-metadata-20261115-191807.log`.
- MCR and firmware-metadata headers also pass native kernel-mode parsing
  together with warnings as errors. Log:
  `step7-results/native-mcr-metadata-headers-20261115-191807.log`.

The payload verifies **156 files**. Tar: 2416640 bytes, MD5
`56fcbbf29e7eeef1f01eaec3ee576a93`, SHA-256
`338ae9344819c8046473d6adfbac23820a2245b95ed84950e6f2bdd0d839c84d`.
ISO: 2494464 bytes, MD5 `af4fc12dd021827208721ee1d8ef4618`, SHA-256
`ad0f51fc15264a9fa3b319fb71d42f90bce3b5730b19ec5adb3f02c552dd9b57`.

Retrieved build: `artifacts/gt-build/native-20261115T191806Z.tar.gz`.
Archive SHA-256: `ebb0a65aa06736b59023c97961c980443e1519d6752adcb62af8af8727a293e0`.
The matching `step7-results/native-manifest-20261115T191806Z.json` records
**157 source hashes** (156 payload files and the client), checked against
the guest, plus verified binary/plist hashes. Guest build directory:
`/Users/kenny/nv3050-native-20261115T191806Z`.

## Still in flight

The NVIDIA worker is composing the normal-boot prefix (t-579d56): FWSEC,
source-backed GSP reset/LibOS preparation, then the existing SEC2 runner.
It remains isolated and is not part of this checkpoint. Real GPU execution
is unverified; main-checkout changes remain uncommitted.

The user subsequently requested another continuation. Intel read-only MCR
startup observation is now being developed in the Intel worktree (t-b25210),
feeding the pure planner and publishing observed/planned values without a
selector store. The NVIDIA coordinator continues independently.

A source-matched 610.57.04 RM/boot-component reference set was also recovered
outside the repository. All three boot components match the existing fixtures
byte-for-byte; the new RM image passes the current release/layout helpers.
Details: `reference/recon-reports/gsp-61057-reference-set.md`.
