# Bounded SEC2 execution runner — 2026-11-15

Continues `3050-handoff47.md`. Current Intel/VM work: `intel-handoff49.md`.

Reviewed and integrated isolated commit
`507d4922f0aa9f6023e402d1a1bbd42e1f586433` (t-a18bdb).

`phase0-kext/NVGspBooterSec2Runner.hpp` interprets the existing indexed SEC2
plan through the existing `NVGspBootIo` callback ABI. It does not add an IOKit
binding or free any backing allocation.

- One store boundary checks SEC2 aperture, alignment and allowWrites before
  invoking the callback. It also rejects nonzero SEC2 BCR writes and invalid
  CPU-start values. A valid dry run makes zero callbacks.
- Plan, I/O and budget inputs are copied before execution; late register facts
  are fresh per invocation and captured only at the named sequence points.
- Polls and delays are bounded by both monotonic time and iteration limits.
  Failed or backwards clocks fail closed. Requested delay is not treated as
  proof that time elapsed.
- Nonfatal RESET_READY timeout continues. A failed halt still performs the
  planned mailbox reads, but zero mailbox status cannot turn it into success.
- Issued DMA/start requests and observed idle/halt/readback predicates remain
  distinct. Existing recovery/success/lifetime planners supply retention
  evidence; uncertain failures keep conservative quarantine state.

Targeted runner-boundary controls: **16 passed**, with the stock write-ban gate
unchanged. The isolated C++ suite measured **1543 checks, 0 failures** against
the real read-only Booter fixture and simulated registers/time. Integrated
MSVC reproduces **1543 checks, 0 failures**; all **107** C++ suites and the
kext syntax gate pass. Final combined validation is in `intel-handoff49.md`.

The bounds assume callbacks return normally. Callback-observed completion is
not proof of hardware execution. A validated IOKit binding, complete firmware
and real-card bring-up remain open.
