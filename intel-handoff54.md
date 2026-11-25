# Read-only topology startup observation — 2026-11-15

Continues `intel-handoff53.md`. NVIDIA prefix: `3050-handoff52.md`.

Reviewed and selectively integrated isolated commit
`c554ad2bc4b62998195b604a434f8371a92c21d6` (t-b25210), preserving the main
checkout's IRQ diagnostics, cache ownership, reset and transport changes.

## Startup observation

`IntelGtMcrObserve.hpp` collects two complete slice/DSS/L3-fuse/selector
snapshots through a read-only callback. Before any read it validates the exact
device, stage/provider/BAR ownership and both acknowledged startup wake holds.
It queries the existing forcewake range owner: the fuses require GT; the
selector is always-on. Forcewake domain enums are not treated as bitmasks.

Every attempt starts with fresh invalid data. All eight bounded reads are
retained with truthful readability markers, including failures; only complete,
matching snapshots reach the topology decoder and plan. Success establishes
observational stability, not exclusive selector ownership or permission to write.

`IntelGtBringup::observeMcr()` runs once after validated PCI identity, BAR and
forcewake acquisition, before stage 1 releases wake. It publishes raw samples,
read masks, decode/plan verdicts, topology and observed/planned selector values.
`GTBringupMcrSteeringApplied` is always false. Observation results do not change
existing startup authorization. The capture tool already preserves these GT
properties in its JSON and raw IORegistry output.

## Checks so far

- Strict main g++: **923 MCR checks**, **188 forcewake checks**, zero failures.
- MCR source, boundary and wiring Python: **32 passed**.
- NVIDIA prefix already passed **111 C++ suites**, the syntax gate and native
  kext/client/KDK symbol checks before this observation addition.
- Native prefix code generation also passed with Apple kernel flags; its only
  undefined references are bzero/memcpy. The compiler reports a 2456-byte entry
  frame, with child runner frames 552–760 bytes. These are per-function reports,
  not a runtime callback-stack bound. Log:
  `step7-results/native-boot-prefix-codegen-20261115-193957.log`.

## Combined validation

- **111/111 MSVC C++ suites passed**.
- Full kext syntax gate passed.
- **464/464 register/source checks passed**, no skips.
- Documented paths: **33 passed**.
- Full Python regression passed: **1718 tests, 31 skipped**. Archived log:
  `step7-results/host-python-observe-prefix-20261115.log`.
- MSVC and syntax logs are archived alongside it as
  `step7-results/host-msvc-observe-prefix-20261115.log` and
  `step7-results/host-syntax-observe-prefix-20261115.log`.
- Native kext/client build, link and exact-build KDK symbol resolution passed.
  Log: `step7-results/native-build-observe-prefix-20261115-194549.log`.

The payload verifies **158 files** byte-identical to the checkout.
Tar: 2467840 bytes, MD5 `ccacafacef1bb763d45da9ee742be541`, SHA-256
`4d990f5076720814b9b5cc69bcc7fcdd8b38ea0e35977a56550f24968c3f25ad`.
ISO: 2545664 bytes, MD5 `7008523c0563d475c18049f4d49c26f4`, SHA-256
`8c3afe67cca95bcc78b648093e8b21c0228b8e59e38ced9a7645b6ede8879276`.

Retrieved build: `artifacts/gt-build/native-20261115T194548Z.tar.gz`.
Archive SHA-256: `b83bb1a6bc72b757acb5dc810194144d8db07a02236059b422594df084c3b6ac`.
The matching `step7-results/native-manifest-20261115T194548Z.json` records
**159 source hashes** (158 payload files and the client), verified against
the guest, plus checked binary/plist hashes. Guest build directory:
`/Users/kenny/nv3050-native-20261115T194548Z`.

Hardware execution remains open. Main changes remain uncommitted.
The release-matched 610.57.04 reference inputs and their exact fixture identity
are recorded in `reference/recon-reports/gsp-61057-reference-set.md`.
