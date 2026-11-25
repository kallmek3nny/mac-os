# GA107 FWSEC-FRTS and startup observation — 2026-11-15

Continues `3050-handoff45.md`. The earlier Intel recovery/WPR checkpoint passed
104 C++ suites, 1552 Python tests (31 skipped), syntax and 380 register checks.
The changes below follow that checkpoint.

## FWSEC-FRTS command preparation

The background implementation from isolated commit
`6ba975982283c0709e9a230604a25bf81c9db063` is integrated as
`phase0-kext/NVGspFwsecFrts.hpp` and `tests/test_nv_gsp_fwsec_frts.cpp`, with
registration changes merged into the current shared gates.

- Reuses the existing BIT/FWSEC lookup and GA107 WPR metadata types.
- Builds the 48-byte x64 command ABI: 24-byte read-VBIOS descriptor, 20-byte
  FRTS region descriptor, and four deterministic zero padding bytes.
- Encodes command `0x15`, FRTS offset in 4 KiB pages, exactly 1 MiB, framebuffer
  media `2`, read flags `2`, and zero host image address/size.
- Supports V2 loader DMEM mapping and V3 HS signature selection. V3 selection
  is the population rank of the observed fuse-version bit within the sparse
  signature-version mask, not the bit number.
- Checks source/destination bounds, layout versions, patch overlap and aliasing
  before writing caller outputs. Successful output is private DMEM, not a
  complete executable image or permission to run the GPU.

Parent review checked the ABI and selection against
`kernel_gsp_frts_tu102.c` lines 64–131, 177–258 and 311–426, and DMEM mapping
against `kernel_gsp_fwsec.c` lines 747–855 and 912–1014, under
`reference/open-gpu-kernel-modules/`.

Integrated direct g++ run: **660 checks, 0 failures**. Fixtures are synthetic;
the existing truncated VBIOS cannot provide a real FWSEC image.

## MAILBOX0 startup observation

`NVGspBoot.hpp` now reads the GSP Falcon MAILBOX0 alongside RISCV_CPUCTL in
the active-wait phase. Read-mask bit `0x20` qualifies the raw
`NVGspBootMailbox0` property. It adds a read, not a mailbox write.

The shared startup verdict distinguishes active, processor-suspended, inactive,
incomplete, unreadable and not-evaluated samples. A readable positive half
establishes startup; a negative conclusion requires both halves readable.
The publisher no longer substitutes a fabricated zero for MAILBOX0.

This also fixes an existing false success: `nvRiscvIsActive(0xffffffff)` sees
the ACTIVE bit set. The boot machine now requires a readable active verdict
before reporting RUNNING. A suspended processor is reported as started but
does not complete the machine's wait for active execution.

Direct g++ boot suite: **443 checks, 0 failures**. The 21-test boot-publication
module and 8-test NVIDIA runbook gate pass. The runbook lists the new property
and current publication lines.

## Remaining

Native Apple-SDK build and real-card execution remain unverified. FWSEC-FRTS
execution, complete SEC2 boot sequencing and the full firmware artifacts remain
required for a hardware boot.

## Integrated verification

- MSVC/CMake/ctest: **105/105 suites passed**.
- Fresh MSVC binaries: boot **443 checks**, FWSEC-FRTS **660 checks**, zero failures.
- Kext Clang shim syntax gate: **passed**.
- Register gate: **380/380**, zero failures/skips.
- NVIDIA no-unguarded-writes gate: **13 tests passed**.
- Runbook **8**, documented paths **33**, line endings **9**, registration
  **15** tests passed.
- The NVIDIA-only Python rerun was superseded by Intel integration. Final
  combined validation passed **1566 tests (31 skipped)** and **105 C++ suites**;
  it is recorded in `intel-handoff47.md`.

Payload rebuilt with no VM process running; all **149** source files were
byte-identical to the checkout. Tar: **2211840 bytes**, MD5
`0f8562e0bd5ea29c54cca72a22508de3`. ISO: **2289664 bytes**, MD5
`608f086040a9cc016d323ee52fe6cf4c`. Full SHA-256 values are recorded in
`OPERATOR-ACTION-step7-build.md`. This snapshot includes the earlier Intel
recovery work, but not the still-running isolated Intel workaround-page task.
