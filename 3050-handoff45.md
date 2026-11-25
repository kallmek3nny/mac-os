# GA107 continuation — 2026-11-15

Continues the working tree on `dd61faf`, including the accumulated work after
`3050-handoff44.md`. Crew task: t-2bf42a.

## Boot-memory fixes

`phase0-kext/NVGspWprGa107.hpp` now follows the default OpenRM heap calculation:

- The 88 MiB minimum is applied before the pre-scrubbed maximum. A maximum of
  88 MiB or less can therefore produce a valid nonempty heap. The former refusal
  accidentally used an assertion from the registry-override branch.
- The 280 MiB override ceiling no longer truncates the computed default formula.
- After the complete layout is placed and aligned, its reservation must fit
  inside GA107's 256 MiB pre-scrubbed window. The heap budget alone missed
  unaligned framebuffer sizes. `requires-scrubber` reports this refusal, with
  the caller's output left untouched.

Reference: `kernel_gsp.c` lines 6457–6470, 6514–6515, 6520–6526, 6549 and
4446–4457 under `reference/open-gpu-kernel-modules/`.

`tests/test_nv_gsp_wpr_ga107.cpp` covers the 89/88/87/1 MiB heap boundaries,
an empty budget, the uncapped formula, an exactly fitting reservation, fractional
overflow and valid unaligned layouts. Direct g++ run: **91 checks, 0 failures**.

## Integration repairs

The first full Python run reported 9 failures across the accumulated tree.
Three existing suites (boot write list, FWSEC VBIOS and init RPC plan) were
missing from the count-format gate. They are now registered there; the write-list
suite has one final summary on both success and missing-fixture paths. Fresh
MSVC run: **253 checks, 0 failures**. A standalone g++ run from a directory
without the fixture exits 1 with exactly one final failure-count line.

The GSP log guard checker now recognizes the evaluated branch of
`if (!plan.ucodeEvaluated) ... else ...`, including controls that reject reversed
conditions and unguarded calls. Its previous test matched only the positive
branch and incorrectly rejected FALCON_OS publication. The publication mutation
tests now move the actual call without assuming it is adjacent to the refusal.
The combined log/publication modules pass **35 tests**.

`OPERATOR-ACTION-3050-kextload.md` now cites the current publication lines and
documents `NVGspStageFalconOs`; its 8-test gate passes. The ambiguous Turing
reference directory in `3050-gsp-boot-gap.md` is qualified, and all 33 documented
path tests pass. No NVIDIA MMIO write was added by these repairs.

## Next

FWSEC-FRTS command construction and the remaining SEC2 executor sequencing are
still open in `3050-gsp-boot-gap.md`. This change supplies a correct cold-boot
memory plan; it does not establish that GSP firmware boots on the card.

Final shared verification and payload status are recorded in `intel-handoff46.md`.
The final Python gate passed **1552 tests (31 skipped)**; the final MSVC/ctest
run passed **104/104** suites. Follow-on FWSEC-FRTS implementation was started
in an isolated background worktree and is not included in these results.
