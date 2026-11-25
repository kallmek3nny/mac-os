# Coordinated normal-boot prefix — 2026-11-15

Continues `3050-handoff51.md`. Current Intel baseline: `intel-handoff53.md`.

Reviewed and selectively integrated isolated commit
`eeca64e9a44ca4f49ee7a914f87fb9c0878c8e5a` (t-579d56). The main checkout's
existing FALCON_OS tail and test-entry-point changes were preserved.

## Prefix implementation

`NVGspBootWriteList.hpp` now owns the complete **28-operation** GSP preparation
plan. ENGINE reset values are explicit masked-field replacements, with fresh
RMW reads and ten propagation reads after each edge. The sequence includes
best-effort RESET_READY, required scrub completion, BCR 0x111, software RISC-V
mode tracking, then low/high LibOS mailboxes. Source SetRiscvMode updates
software tracking; no invented BCR-valid/ACTIVE poll or GSP IMEM load is added.

`NVGspBootPrefixRunner.hpp` invokes the existing FWSEC and SEC2 runners around
that preparation. All component plans, budgets, metadata joins and declared
mapping ranges are preflighted before callbacks. Only successful calls from
this invocation unlock the next stage. A checked clock spans child clock
scopes and stage boundaries, with iteration limits in each child.

The endpoint is **callback-observed SEC2 Booter completion**. It does not mean
RM initialization or GPU boot. LibOS/list-referenced backing remains retained
from the earliest possible BCR publication; WPR-referenced backing is retained
from SEC2 metadata publication. Child diagnostics and conservative quarantine
survive failures. Nothing is freed or used to clear an earlier quarantine.

Host types do not prove IOVA ownership/coherence, LibOS contents or Radix3
leaf/release binding. Those remain explicit requirements for a future live
owner. No IOKit binding was added.

## Targeted main-checkout checks

Strict g++ C++17 with `-Wall -Wextra -Werror -Wpedantic`:

- Prefix coordinator: **195 checks, 0 failures**.
- Write-list suite with preserved main changes: **268 checks, 0 failures**.
- FWSEC runner: **391 checks, 0 failures**.
- SEC2 runner: **1543 checks, 0 failures**.
- Prefix/child boundary controls: **47 passed**.
- Unchanged stock write-ban: **13 passed**.

The shared FWSEC fixture was extracted without changing its 391-check result.
Shared budget admission now allows coordinator preflight without executing a
child. Main MSVC validation passed **111/111 suites**, and the full syntax
gate passed. Native kext/client compilation and exact-build KDK symbol checks
also passed: `step7-results/native-build-boot-prefix-20261115-193957.log`.
The prefix itself was code-generated as a separate Mach-O object with Apple
kernel-mode flags; it was not loaded or executed. The combined checkpoint with
Intel's now-integrated observation also passes 111 C++ suites, syntax and native
builds. Full Python regression passed: **1718 tests, 31 skipped**; see
`intel-handoff54.md`.

The source-matched 610.57.04 reference set is also available externally; all
three boot components are byte-identical to the existing fixtures. See
`reference/recon-reports/gsp-61057-reference-set.md`. Actual FWSEC still needs
the full target VBIOS.
