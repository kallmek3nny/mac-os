# Read-only first-write report for the normal GA107 boot prefix — 2026-12-07

Continues `3050-handoff56.md`. NVIDIA 3050 track only. The laptop was not
available for this work, and no code here has run against NVIDIA hardware.

## Implemented

`phase0-kext/NVGspBootPrefixRunner.hpp` now reports the first FWSEC write that
the disabled prefix would issue. The report is carried in
`NVGspBootPrefixResult` as `firstPlannedFwsecWriteIndex` and
`firstPlannedFwsecWrite`.

The disabled path reuses `nvFwsecFrtsExecutionStep()` over the already validated
invocation-local plan. It performs no callback, time sample, delay, register
read, register write or mapping action. It stops at the first WRITE or RMW
operation that can be described from the plan. A fresh RMW sample is still
required to compose the final register word, so the report carries the field
replacement and mask rather than pretending to know that sampled word.

The current real normal-boot fixture reports FWSEC step 1, the GSP ENGINE reset
assert RMW at BAR0 `0x001103c0`, with mask `0x1` and replacement `0x1`.
The production dry path remains `writes-disabled`, with zero callbacks and no
retention or quarantine evidence. The test then runs the synthetic enabled
prefix and checks that the first callback-visible store is the corresponding
fresh-read RMW result.

`phase0-kext/NVGa107BootInputs.hpp` now supplies the next owner boundary. It
joins one selected complete VBIOS acquisition result, GA107 boot facts, the
observed FWSEC fuse, WPR metadata and caller-supplied DMA mapping facts into
the immutable `NVFwsecFrtsInput`, `NVFwsecFrtsExecInput` and
`NVGspBooterSec2Inputs` records. It refuses an unconfirmed target, unreadable
Falcon capacities, a fuse version absent from the descriptor mask, a partial or
inconsistent VBIOS outcome, an undersized or unaligned mapping, and a target
identity mismatch. `tests/test_nv_ga107_boot_inputs.cpp` covers those joins and
refusals with **26 checks**.

## Host validation

- Strict g++ C++17 with `-Wall -Wextra -Wpedantic -Werror`
  `tests/test_nv_gsp_boot_prefix.cpp`: **206 checks, 0 failures**. This includes
  the admitted FWSEC/SEC2 plan-builder path and its private-image refusal.
- The same strict host flags for `tests/test_nv_ga107_boot_inputs.cpp`:
  **26 checks, 0 failures**.
- The same strict host build and run of `tests/test_nv_gsp_boot_completion.cpp`:
  **1039 checks, 0 failures**.
- `tests/test_check_count_last_line.py`: all checks pass except the existing
  unlisted `test_intel_gt_compute_request.cpp` failure, which is outside this
  track.
- The new admission header is included in the standalone header section of
  `tests/check-kext-syntax.bat`.
- `tests/test_check_count_floor.py` correctly identifies the existing stale
  `tests/build` binaries and missing build outputs. Its source/provenance
  checks also identify the existing unregistered Intel compute-request suite.
- The direct MSVC target rebuild is currently blocked by the environment's
  MSVC include configuration. `cl.exe` fails on the standard `<vector>` header
  before compiling the test source. This is a toolchain setup failure, not a
  source diagnostic.
- `git diff --check` passes for the 3050 files edited in this session.

## Limits

This report describes the first planned callback operation. It does not prove
that a live card accepts the write, that the current VBIOS selects this path,
or that the later FWSEC, GSP preparation and SEC2 callbacks can complete. The
prefix still needs one live owner with verified mappings, Falcon capacities,
FWSEC facts, a complete target VBIOS and the existing write gate decision.

## Next 3050 work

The next host-verifiable owner step is to feed the admitted records into the
existing FWSEC and SEC2 plan builders with the separately staged private image,
then retain the first-write report beside the resulting prefix plan. The
bridge still does not authenticate DMA ownership or execute any callback.
