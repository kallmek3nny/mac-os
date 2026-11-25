# Executable normal-boot completion tail — 2026-11-15

Continues `3050-handoff52.md`. User explicitly authorized parallel coding while
installing macOS on the MSI laptop. The new code remains callback-only, with no
live IOKit binding or experimental NVIDIA driver enabled on that laptop.

## Implemented

`phase0-kext/NVGspBootCompletionRunner.hpp` takes a successfully completed
FWSEC/GSP-preparation/SEC2 prefix, concrete immutable payloads, owned queue and
scratch backing, a one-shot attempt, bounded timing, and explicit I/O callbacks.
It validates both payloads before submitting either initial RPC, then performs:

1. GSP_SET_SYSTEM_INFO, then SET_REGISTRY.
2. Source-derived FALCON_OS publication.
3. RISC-V ACTIVE or a freshly read suspended mailbox indication.
4. Status-queue linking and bounded record reception.
5. Successful GSP_INIT_DONE validation and retirement, including health check.

Success means **callback-observed successful init-done**, not a live card boot.
Failed/short callbacks, stale/malformed records, non-monotonic time and exhausted
budgets cannot produce success. Exposed backing is retained conservatively;
the runner never frees mappings or attempts reset/recovery.

## Important source corrections in the executable path

The older passive helpers are not a compatible 610.57.04 transport by themselves:

- `message_queue_priv.h` defines a **16-byte** non-CC outer header, including
  checksum and transport sequence. Earlier plans use a 24-byte envelope.
- Async init RPC **RPC sequences are both zero**, per `kernel_gsp.c` around
  lines 402–406. The separate outer transport sequence advances for each send.
- Queue pointers are modulo shared-memory fields. Sending notifies through
  the GSP queue-head register with value zero; it does not program speculative
  MMIO queue-tail/head values from the older passive queue plans.
- GSP_INIT_DONE matches **function and zero RPC sequence**, per
  `kernel_gsp.c` around lines 1825–1826 and 6282.

The runner builds/validates the actual wire envelope, then uses a local-only
normalization for the existing response validator. That normalized prefix is
never transmitted. Its queue layout admits only the supported 610 non-CC path.
The original passive helpers remain available for their existing callers.

## Limits

- Cold NORMAL non-CC silicon queues only; no continuation RPCs or large registry
  splitting. The inherited single-message limit is eight bytes conservative.
- The required payload-validator callback must validate release-specific
  GspSystemInfo/registry contents and referenced resources. There is no default
  payload or success stub.
- The future live owner must bind the prefix, firmware release, coherent
  mappings, queue identities and retained resources. Plain C++ result structs
  do not authenticate mapping provenance or distinguish forged caller data.
- The full target VBIOS/FWSEC dump and live NVIDIA binding remain open.

## Validation

`tests/test_nv_gsp_boot_completion.cpp`: **1016 checks, 0 failures**, independently
reproduced by the parent under strict g++ C++17 with all warnings as errors.
The fixture runs the production prefix before the tail and covers raw 610 wire
records, order, each callback failure, short transfers, payload admission,
partial/wrapped queues, async events, stale sequences, clock rollback and bounds.
Callback tests are not hardware evidence. Native kext/client/KDK checks passed
in `intel-handoff60.md`, and this runner generated a separate Mach-O object
with Apple kernel flags and warnings as errors. Archive:
`artifacts/gt-build/native-20261115T232051Z.tar.gz`. Combined host regression
passed **114 C++ suites / 1818 Python tests (31 skipped)**, plus syntax and
**464 register/source checks**. The runner is not bound to live NVIDIA I/O.
