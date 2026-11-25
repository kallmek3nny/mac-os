# GSP container metadata and release identity — 2026-11-15

Continues `3050-handoff50.md`. Current combined baseline: `intel-handoff52.md`.

Integrated isolated commit `8641b4b40a22bc626a00680ed1555eb60c76e8ed`
(t-24dd4f), preserving the main checkout's other driver changes.

## Implementation

`NVGspFwContainer.hpp` now has one bounded named-section walker shared by the
legacy `.fwimage` API and the metadata helpers. The image-only rehearsal keeps
its original API and result codes; it does not imply a release check.

- `nvGspReadGa10xFwMetadata` selects `.fwversion`, `.fwimage` and
  `.fwsignature_ga10x`, validating types, spans and uniqueness.
- `nvGspPlanGa10xFwForRelease` compares an explicit expected release by exact
  size and bytes before selecting image/signature payloads, following OpenRM's
  version-first order. It performs no version normalization.
- The source's less-than-64-byte version bound is enforced. Additional local
  policy rejects embedded NUL/control/non-ASCII bytes, overlapping critical
  sections and output/input aliasing. Refusals preserve caller output.
- Signature bytes remain opaque. Presence and version equality do not prove
  authentication or compatibility of a complete Booter/RPC firmware set.

## Verification before integration

- Strict g++ container suite: **297 checks, 0 failures**.
- Existing RM-image suite: **45 checks, 0 failures**.
- Native Apple kernel-mode header parsing: passed.
- Real external 595.84 image: version and all three spans accepted; expected
  595.84 succeeds, while 570.144 and 610.57.04 return release mismatch with
  unchanged output. Details: `reference/recon-reports/gsp-rm-59584-reference.md`.

## Main integration results

- **109/109 MSVC C++ suites pass**, including the expanded container suite.
- Full kext syntax gate passes.
- Count/provenance checks: **34 passed**; source-citation checks: **5 passed**;
  documented paths: **33 passed**.
- Native kext/client compilation, linking and exact-build KDK symbols pass.
  Log: `step7-results/native-build-fw-metadata-20261115-190911.log`.
- The refreshed payload verifies **155 files**. Tar SHA-256:
  `75cce3d0bd09edbd75de39b2586d8c9c3010935f1b8310d04a61696c8a53a28c`.
  ISO SHA-256: `04a1201f7067442afa26ca4993b6e4ba36b9dd67fdc3c5e79b1cd442f0855cf2`.
- Retrieved build: `artifacts/gt-build/native-20261115T190910Z.tar.gz`.
  Archive SHA-256: `2163e573a3affad8287aaf3a66a6f6f9d042737cec9c3dd55e2f3231fba4ef97`.
  Its `step7-results/native-manifest-20261115T190910Z.json` records **156 source
  hashes** verified against the guest, plus verified artifact hashes.

The Intel topology/steering plan is now integrated. Its combined checkpoint
passes 110 C++ suites, syntax, 464 register checks and native builds; full Python
regression passed **1687 tests with 31 skipped**. See `intel-handoff53.md`.

## Next boot-path continuation

At the user's next continue request, t-579d56 was started in the existing
NVIDIA worktree. It connects the actual FWSEC call, the missing source-backed
GSP reset-to-RISC-V/LibOS stage, and the existing SEC2 runner. The current
five-write list is not sufficient for execution: reset must preserve unrelated
ENGINE bits and include the reference's waits and propagation reads.

The coordinator must stop on the first failed stage, preflight shared inputs,
use fresh facts and bounded timing, and retain mappings conservatively from
their earliest possible publication. Its endpoint is observed SEC2 Booter
completion, not RM initialization or GPU boot. This work remains isolated and
is not included in the native artifact above. Intel topology work continues
independently as t-d3fc58.
