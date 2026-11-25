# Intel register-aware writes and VM restoration — 2026-11-15

Continues `intel-handoff48.md`. Current NVIDIA work: `3050-handoff48.md`.

## MMIO semantics integrated

Reviewed isolated commit `14a0f49a04d301c10f9588c1bcbef836535cc976` and merged
its writer changes while retaining the main reset, workaround and user-client
work. The register table's earlier reset/prefetch comments were preserved.

`IntelGtBringup::write32()` now delegates to `igGtRegWrite32()`:

- Exact BCS0/absolute table lookup rejects unknown, unaligned, out-of-BAR and
  wrong-width locations before a store. GGTT PTE halves are not MMIO rows.
- Plain registers compare values; masked registers compare only selected
  software-owned fields. RESET_CTL excludes both READY and CAT_ERROR.
- Doorbell, write-only, W1C, forcewake and self-clearing-reset writes report
  issuance without a same-register read. Existing bounded waits still establish
  ACK, reset and submission completion.
- All-ones readbacks remain conservatively refused, including the ambiguous
  all-masked RING_IMR case.
- `GTBringupWrite*` properties separate attempted/issued/read-attempted evidence
  from the comparison result. The interrupt writer remains independent.

Integrated semantics/source/wiring tests: **32 passed**. The isolated C++
suite measured **644 checks, 0 failures**, reproduced by the integrated MSVC
binary. Main MSVC/CMake/ctest: **107/107 suites passed**. Kext Clang shim syntax
passed; the register check is **404/404**, with zero failures/skips. Full Python
validation completed: **1602 tests run, 31 skipped, no failures**.

The source payload was rebuilt and verified against all **151** shipped files.
Tar: 2304000 bytes, MD5 `79660e6282716ad5443ea6006141bb7e`. ISO: 2381824 bytes,
MD5 `a745cd5bcd5ab6350648a397e381f670`. Full SHA-256 values are in
`OPERATOR-ACTION-step7-build.md`; the restored VM has a byte-identical frozen
copy so later repository builds will not alter mounted media.

## User-approved native-build VM recreation

The user selected recreation from the preserved QCOW2 disk. A separate VM is
being prepared at `F:\nv3050-build-vm`; the original disk is unchanged.

- Conversion to a split sparse VMDK completed with exit 0.
- Destination is 100 GiB virtual, 34,868,300,288 allocated bytes.
- Full `qemu-img compare` against the source passed with **Images are identical**,
  exit 0, before first power-on. VMware started the restored VM successfully;
  its console shows the Apple logo and boot progress.
- VM configuration, a frozen source-payload disc, and a GTCLIENT disc carrying
  the userspace tool plus native-build/public-key scripts are prepared.
- The password-authenticated console is verified listening on `127.0.0.1:5902`
  and successfully captured the guest framebuffer. Credentials stay outside
  the repository. Host console scripts passed Python syntax compilation.

The restored VM reached the account login screen. Using the user-provided
credential, SSH access was recovered and the host build public key authorized.
The guest reports **macOS 15.7.9, 24G830**, with Command Line Tools installed.
Native kext/client compilation and linking subsequently passed. The initial
client attempt exposed a helper-script ordering issue; after copying its source
after payload extraction, the client built. The native symbol check exposed
CRLF XML rejected by IOCFUnserialize, then missing library executables in the
installed OS. Canonical plist serialization and the matching 24G830 KDK resolve
both: **kextlibs exits 0 with no unresolved symbols**. See `intel-handoff50.md`
for the build evidence and packaging changes. Credentials remain encrypted
locally outside the repository. Real-GPU execution remains unverified.
