# Intel continuation — 2026-11-15

Continues the working tree on `dd61faf`, including the accumulated backend work
after `intel-handoff45.md`. Crew task: t-2f4e93.

## BCS0 recovery is wired into the backend

`phase0-kext/IntelGtReset.hpp` now contains a bounded callback-based executor,
used directly by `IntelGtBringup::recoverOwnedEngine()` after doorbell or
fence/CSB failure. The host suite runs the same executor with simulated registers.

The sequence checks ownership and disabled submission, sets STOP_RING and
Tiger Lake's prefetch-disable workaround, drains pending MI_FORCE_WAKE domains,
requests READY_TO_RESET, performs two BCS0-only GDRST resets, settles, cancels
the request, re-stops the engine, resets the private ring/HWS and both CSB
pointers, and verifies an empty hardware ring.

- READY timeout, catastrophic-error bypass, unavailable registers, concurrent
  reset, failed stores, failed reconstruction and nonempty post-reset state
  cannot authorize release.
- The failed job remains failed. Recovery never replays it or reports a CSB
  retirement, and the queue stays disabled for this service's lifetime.
- A successful reset supplies `resetQuiesced` to `IntelGtTeardown.hpp`; teardown
  still needs a fresh idle check. Sleep remains refused while resources are held.
- Engine-register and GGTT restoration now require confirmed readbacks before
  DMA is released. Failed restores retain the remaining backing.
- `GTReset*` properties describe the phase, register, result and completed reset
  passes. `GTQueueFaulted` exposes the submission latch.

The reference is the already-vendored Linux v6.12 `intel_reset.c`,
`intel_engine_cs.c`, `intel_engine_regs.h` and `intel_gt_regs.h`. Every cited
reset constant and line is checked by `tools/check-registers.py`. All new writes
use locations already classified in `phase0-kext/IntelGtRegSemantics.hpp`.

## Verification

- Direct g++ reset suite: **305 checks, 0 failures**.
- Direct g++ teardown suite: **2382 checks, 0 failures**.
- GA107 WPR suite: **91 checks, 0 failures**; see `3050-handoff45.md`.
- Reset source-check module: **6 tests passed**, including wrong constants,
  changed reference values, missing reference, shifted citation and uncovered
  constant controls.
- Register checker: **380/380 passed**, zero skips.
- Fresh MSVC/CMake/ctest build: **104/104 suites passed**. The three direct
  counts above were also re-measured from the resulting MSVC binaries.
- Clang shim syntax gate: **passed** after the final source edits.
- Register-semantics suite: **21 tests passed**; persistent-surface cleanup
  shape check passed with the guarded GGTT restoration.
- Documented-path check: **167 paths accounted for**.

The first full Python run reported **1547 tests, 9 failures, 31 skips**. The
failures were count-gate registration, GSP guard/mutation assumptions and stale
runbook/path references; the targeted repairs are in `3050-handoff45.md`. Final
full-gate verification: **1552 tests, OK (31 skipped)**, exit 0, in 247.340 s.
The final MSVC rebuild also passed **104/104** suites after the count-format
repair. `git diff --check` passed. The native build remains unverified:
guest SSH at port 2222 timed out during banner exchange. No kext load or GPU
hardware execution was performed.

## Payload

Rebuilt with `tools/build-step7-payload.py` after confirming no VMware or QEMU
VM process was running. All **148** members matched the checkout byte-for-byte,
including the earlier uncommitted boot-plan work. The guest script stayed at
12677 bytes. This is a source-delivery artifact, not a linked kext.

| File | Bytes | MD5 |
| --- | ---: | --- |
| `build-payload/kext-src.tar` | 2191360 | `8322c5def03d48e961dabf44d01ed2e8` |
| `build-payload/step7-payload.iso` | 2269184 | `43f499897f694a60778ba3564cb0df73` |

Full SHA-256 values are in `OPERATOR-ACTION-step7-build.md`. The tar does not
carry `tools/iggt-blit.cpp`; copy that file to a sibling tools directory when
building the userspace client, as described in `phase0-kext/INTEL-GT-BRINGUP.md`.

## Next

Integrate the Gen12 workaround context pages, finish remaining BCS0 context
requirements, then build against the Apple SDK and validate staged hardware
execution. A future queue-resume path needs an explicit post-reset self-test and
context/workaround reconstruction; clearing `fFaulted` alone is insufficient.
