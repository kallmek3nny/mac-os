# Bounded FWSEC-FRTS runner — 2026-11-15

Continues `3050-handoff49.md`. Intel cache setup (t-dc7e41) is still being
developed in its isolated worktree; `intel-handoff51.md` holds the last complete
combined validation checkpoint.

Reviewed and selectively integrated isolated commit
`dfea444c3b9837377f1539bd39aae4fdc97b8862` (t-ac0e59).

## Implemented

`NVGspFwsecFrtsRunner.hpp` executes the existing indexed V3 plan through the
shared `NVGspBootIo` callbacks. It snapshots inputs and owns fresh late facts
for each attempt. Monotonic time and iteration budgets bound all waits.

- One GSP-only, aligned, allowWrites-checked store boundary. BCR accepts only
  Falcon selection; CPUCTL accepts only the planned start request.
- No mailbox accesses. The three external reads are exactly scratch(0x0e),
  WPR2 high, then WPR2 low, gated by this attempt's completed load and halt.
- Failed halt stops before result reads. Unreadable/backwards clocks fail;
  a stalled clock reaches the iteration limit. Delay requests are not treated
  as evidence that time elapsed.
- Issued DMA/start callbacks are distinct from observed idle/halt/result
  predicates. Uncertain DMA or failed post-start attempts retain/quarantine
  firmware. No backing is freed and no previous quarantine is retired.
- SEC2 and FWSEC now share timing types and monotonic sampling in `NVGspBoot.hpp`.
  SEC2's public type names remain aliases and its source sequence is unchanged.

There is no IOKit/live-GPU binding. Bounds assume callbacks return. Real FWSEC
extraction still needs the full VBIOS. The recovered public GSP-RM image is a
different component; its provenance is in
`reference/recon-reports/gsp-rm-59584-reference.md`.

## Integration checks so far

Strict main-checkout g++ C++17 builds (`-Wall -Wextra -Werror -Wpedantic`):

- FWSEC runner: **391 checks, 0 failures**.
- SEC2 regression: **1543 checks, 0 failures**.
- Both runner-boundary Python suites: **32 passed**.
- Unchanged stock write-ban: **13 passed**.

The full kext syntax gate passed after FWSEC integration. The main MSVC gate
also passed: **108/108 C++ suites**, including both callback runners.
The Intel cache setup has since been integrated; the combined **109 C++ suites**,
syntax gate and **439 register checks** pass. Final combined Python/native
status is recorded in `intel-handoff52.md`.

The combined native kext/client build and exact-build KDK symbols now pass too.
Apple's compiler also parses the FWSEC and SEC2 runners together after the
shared timing extraction. Full Python regression passed **1671 tests with
31 skipped**. `intel-handoff52.md` also records the next isolated continuation.
Logs are under the host
OpenCode temporary directory as `drivers-fwsec-runner-integration-msvc.log`
and `drivers-fwsec-runner-integration-syntax.log`. The previous complete checkpoint
passed 107 C++ suites, 1636 Python tests (31 skipped), 407 register checks and
native builds.
