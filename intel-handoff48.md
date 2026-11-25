# Intel descriptor-backed user-client transport — 2026-11-15

Continues `intel-handoff47.md`. Current NVIDIA work: `3050-handoff47.md`.

## Fixed a real transport mismatch

Apple's client library sends structures larger than 4096 bytes out-of-line.
XNU exposes those buffers as memory descriptors, independently for input and
output. Our fixed COPY request is 65552 bytes and its response 65536 bytes;
FILL has a 20-byte request and 65536-byte response. The old client rejected
every descriptor-backed request, making normal large COPY/FILL calls unusable.

`IntelGtBlitTransport.hpp` now validates each selector's exact fixed ABI sizes
and inline/descriptor representation before allocation. Length comparisons stay
64-bit; mixed nonempty representations, missing buffers, oversized descriptors
and inconsistent output capacities are rejected atomically.

`IntelGtBlitUserClient::externalMethod()` prepares borrowed descriptors in their
proper directions, copies input into owned CPU staging, runs the existing fixed
ABI dispatcher, and copies descriptor output back only after successful dispatch.
It checks exact transfer counts and completes each successful prepare once on
all paths. It never releases descriptors owned by XNU or passes them to the GPU.
Administrator authorization, selector numbers and wire layouts are unchanged.

Pinned Apple source links and line evidence are in
`reference/apple-iokit-transport/PROVENANCE.md`. The descriptor shim gained the
verified base-class methods and direction constants moved to the base header.

The prepare-balance checker now understands this narrow, call-local borrowing
contract. It verifies local false initialization, same-function cleanup, no
early exit after prepare, correct per-descriptor guards, and no release of XNU's
objects. Other local allocations retain the original ownership requirements.
Nine controls were added; its module passes **61 tests** and the tree check
passes **167 checks**. The ABI/transport C++ suite passes **113 checks** under g++.

## Native build availability

VMware reports zero running VMs. Its inventory still names the old Sonoma VM,
but that registered directory is absent. The preserved QEMU disk exists, but
`QEMU-LOWSTORAGE.md` records that its existing boot setup returns to EFI before
macOS starts. No VM disk or configuration was changed. A current/restored macOS
build VM is needed to resume native compilation.

## Verification status

Integrated MSVC/CMake/ctest: **105/105 suites passed**. Fresh direct MSVC
results: ABI/transport **113 checks**, SEC2 sequence **1560 checks**, zero
failures. Kext Clang shim syntax gate passed. Register check: **404/404**,
zero failures/skips. Documented-path and source-citation modules passed.

The first full Python run reported 1576 tests, one import error, and 31 skips:
the older SEC2 shape gate prohibited register constants anywhere in the planner.
The indexed plan intentionally carries those constants as data. That gate now
allows staged constants while rejecting hardware I/O calls and runtime-write
authorization, with controls separating data expressions from real calls and
comments. Its targeted run and all 16 count/provenance checks pass. Final full
Python validation: **1575 tests, OK (31 skipped)**, exit 0, in 517.825 seconds.
All **105** C++ suites, the kext syntax gate, and **404/404** register checks
are green. No native build or hardware execution occurred.

## Payload

Rebuilt with no VM process running and verified **150** shipped files against
the working tree, byte-for-byte. Tar: **2263040 bytes**, MD5
`36c685d5f61e4986c7faf2eb8df79158`. ISO: **2340864 bytes**, MD5
`9edc3754a0d381158033e68e26f99f76`. Full SHA-256 values are in
`OPERATOR-ACTION-step7-build.md`. This includes both the Intel transport and
NVIDIA SEC2 plan changes; the native build remains pending.

Follow-on Intel MMIO-semantics integration and the callback-driven SEC2 runner
were started in separate background worktrees. They are not part of this
validated snapshot. Main-checkout integration remains uncommitted alongside
the pre-existing edits.
