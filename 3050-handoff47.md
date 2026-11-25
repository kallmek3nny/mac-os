# GA107 indexed SEC2 Booter Load sequence — 2026-11-15

Continues `3050-handoff46.md`. Current Intel work: `intel-handoff48.md`.

Integrated the background implementation from isolated commit
`2a1474b1e688bd1d0814fdc5c586507a2bb61b55` (t-03be1b).

`NVGspBooterExecSequencePlan.hpp` now provides `nvGspPlanGa107BooterSec2()` and
an indexed, constant-time step iterator over the complete SEC2 plan. The existing
image/fuse validation is reused. Required inputs explicitly describe the mapped
firmware/WPR backing, chip identity, memory capacities and late observations.

Source-backed sequence:

1. Best-effort RESET_READY wait, masked reset edges and ten propagation reads
   after each edge; scrub and conditional Falcon-core selection.
2. Falcon selection writes BCR zero when needed, never the GSP RISC-V `0x111`.
3. Physical/no-context FBIF setup, DMA-controller reset and coherent-sysmem
   translation setup.
4. Queue-space polling before bases and requests; secure IMEM followed by DMEM.
   IMEM uses the image base and app-code FBOFFS; DMEM uses image-plus-data base
   and zero initial FBOFFS.
5. PKC parameters, BOOTVEC, mailboxes, the alias-selected STARTCPU register,
   halt wait, mailbox readback and completion judgment.

Extra hold time, second scrub, per-block idle waits and local timeout budgets are
identified as policy. A halt timeout is not rescued by mailbox zero. Invalid
inputs leave output untouched, and every register step must stay in SEC2's
aperture. There is no live executor or new MMIO call site.

Parent review checked the sequence against the cited reset, Falcon switch, DMA,
Booter layout and CPU-start functions in the NVIDIA reference tree. Background
g++ result: **1560 checks, 0 failures**; the matched Load fixture produces
**1230 indexed slots**. Integrated verification is recorded in `intel-handoff48.md`.
The integrated MSVC suite also reports **1560 checks, 0 failures**, and all
**105** C++ suites pass together.
Final combined Python run: **1575 tests, OK (31 skipped)**; syntax and
**404/404** register checks passed. The follow-on execution runner is being
developed separately and is not included in this checkpoint.

The runtime must still establish the declared mappings/capacities and obtain
observations at the named points. The container cannot identify Load versus
Unload; the caller must select the correct image. Hardware boot remains open.
