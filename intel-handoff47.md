# Intel BCS0 workarounds and scanout access — 2026-11-15

Continues `intel-handoff46.md`; current NVIDIA work is in `3050-handoff46.md`.

## Integrated work

Reviewed and integrated isolated commit
`4222070898ccd69309c83df8065539ac6d07ae10` (t-bb1812), plus the stage-4
user-client correction from `fc00fb3` (t-ca015d). The earlier BCS0 reset and
teardown changes in the main working tree were preserved.

- `IntelGtBringup::buildContext()` composes the actual BCS0 workaround pages
  after its LRC and private PPGTT blocks, using `IntelGtWaBb.hpp`.
- COPY context size is two pages including HWSP. The indirect and per-context
  workaround pages therefore occupy pages 2 and 3, within the reserved first
  sixteen pool pages. Both CPU bounds and installed GGTT residency are checked
  before publishing the three context pointers.
- TGL BCS0 needs AUX invalidation. Its eight-dword suffix makes the indirect
  batch 22 dwords, padded to 32. At context GGTT base B, the slot values are
  `(B + 0x3000) | 5`, `(B + 0x2000) | 2`, and `0x340`.
- Six unmodified Linux v6.12 reference files establish context sizing, AUX
  applicability and encoding, cacheline units and TGL feature predicates.
  Their origins and SHA-256 hashes are in `reference/i915/PROVENANCE.md`.
- `GTBringupWaBb*` properties report composition and refusal diagnostics.

The existing stage-4 scanout selector could never be reached from userspace:
`newUserClient()` accepted only stage 3. It now accepts exactly stages 3 and 4
after the existing completion/fault/type checks. Administrator authorization
is retained. The scanout readiness gate and tool help require exactly stage 4;
stage 5 remains the interrupt-only experiment.

## Verification

Integrated register check: **403/403 passed**, zero failures or skips.
Workaround source module: **14 tests passed**. Main-checkout MSVC/CMake/ctest:
**105/105 suites passed**. Main kext Clang shim syntax gate: **passed**.
Fresh direct MSVC counts: workaround **461**, reset **305**, GSP boot **443**,
FWSEC-FRTS **660**, all with zero failures.

Final combined Python gate: **1566 tests, OK (31 skipped)**, exit 0, in
399.530 seconds. This run used a separate temporary directory and began after
the code, source payload and build card were settled. `git diff --check` passed.

The preceding NVIDIA-only Python run was superseded when this integration
began. Its result does not validate this combined snapshot.
It subsequently finished at 1552 tests, OK (31 skipped); the 1566-test run above
is the result for the final combined tree.

## Payload

Rebuilt the combined source payload after confirming no VMware or QEMU VM
process was running. All **149** files matched the current working tree.

| File | Bytes | MD5 |
| --- | ---: | --- |
| `build-payload/kext-src.tar` | 2222080 | `75e4ce5b6a82bacc464ed753beb26b68` |
| `build-payload/step7-payload.iso` | 2299904 | `46a686cbc5d12d92e65dbe9ab99adc1c` |

SHA-256 values are in `OPERATOR-ACTION-step7-build.md`. The client tool still
requires copying `tools/iggt-blit.cpp` separately, as documented in the build
instructions.

## Remaining

Native Apple-SDK build and real Tiger Lake execution remain unverified. RCS
and other-XCS raw workaround emitters remain partial rehearsals; only the
BCS0-specific wrapper is enabled here. No hardware submission was performed by
this development session.

The main checkout contains these integrated changes as uncommitted work,
alongside the pre-existing user edits. The isolated implementation commits are
retained in their worktrees for reference; they were merged selectively to
preserve main-checkout changes.
