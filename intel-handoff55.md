# Intel image upload and target access — 2026-11-15

Continues `intel-handoff54.md`. The user requested completed Intel acceleration,
then clarified that the target laptop currently runs **Windows with a broken
OpenCore installation** and asked for guided remote setup. Its old SSH address,
192.168.0.180, timed out. The development host's Wi-Fi address is 192.168.0.237.
Windows OpenSSH setup is the next target-access step; no laptop EFI was changed.

The user **requires Mullvad to stay on the development PC**. Verified with the
installed Mullvad CLI: connected, LAN sharing allowed, lockdown mode enabled.
No VPN setting was changed. Laptop Mullvad may be on or off at the user's
discretion; off is simplest for the initial LAN SSH setup. Preserve the PC VPN
connection during all subsequent access/repair work.

## Implemented in the main working tree

- New pointer-free selector 7 uploads BGRA8 pixels into the inherited scanout.
  `IntelGtScanoutUpload.hpp` uses the existing 4 KiB source scratch, independent
  source/display strides, bounded row bands, and the real fence/CSB submit path.
  Only a linear BGRX8888 target is accepted. Failed multi-band uploads can leave
  earlier bands changed; they never report full completion.
- `IntelGtScanoutLive.hpp` checks complete matching plane samples, including
  PLANE_OFFSET and PLANE_SURFLIVE. Nonzero source offsets and encrypted planes
  are refused. The adapter retains original GGTT entries and rechecks them,
  private leaves, PD entries and plane state before every upload band and after
  completion. Detected changes latch the borrowed mapping unusable.
- Existing scanout fills now revalidate the mapping before and after submission.
  `GTScanoutLive*`, `GTScanoutMappingCurrent` and `GTScanoutCopy*` publish the
  outcomes. The capture tool requires current-mapping evidence at stage 4.
- The approved native known-answer client from isolated commit
  `cc92f9d88b4926cb582c5b78279b8bc567182899` is integrated. `iggt-blit --self-test`
  performs 48 COPY/FILL calls through one connection, checks all pixel/padding
  bytes and covers enough submissions to wrap the command ring. Pitch support
  now reaches the kernel's 4096-byte limit.

## Current checks

- **112/112 MSVC C++ suites passed**. Host temporary log:
  `drivers-intel-upload-msvc.log`.
- Full syntax gate passed in `drivers-intel-upload-syntax.log`; register/source
  checks remain **464/464 passed**.
- New production scanout/upload suite: **1190 checks, zero failures** under
  g++ with warnings as errors except the pre-existing IntelDisplay.hpp multiline
  comment warning. Extended ABI/transport suite: **123 checks, zero failures**.
- New IOKit adapter/source controls: **8 passed**; register-semantics tests:
  **36 passed**; stage capture tests: **24 passed**.
- Both new headers and all three affected IOKit adapters pass Clang parsing with
  warnings as errors. Prepare-balance check: **167 passed**.
- Integrated client executable tests: **37 passed**, no skips. Their fake IOKit
  transport is host-test-only, not hardware evidence.

Native kext/client build, link and exact-build KDK symbol checks passed. Log:
`step7-results/native-build-intel-upload-20261115-200656.log`. Native client
usage, missing-backend self-test/demo, and overflowing demo-coordinate checks
also passed: `step7-results/native-client-smoke-20261115T200656Z.json`.
The first full Python regression found three test-integration issues: the new
suite used an unrecognized `check()` helper name, two measured counts lacked
machine-readable provenance comments, and the persistent-ABI gate matched
`pte` inside the word `accepted` in an unrelated scanout comment. The latter
gate now scopes actual persistent structure fields and rejects raw pointers,
with four executable mutation controls. The count checks and ABI controls pass;
the renamed C++ suite rebuilt with MSVC and still reports 1190 checks.
The original failing log is retained as
`step7-results/host-python-intel-upload-integration-failure-20261115.log`.
The retry ran **1791 tests** and cleared those failures. Its only two failures
observed the new progress-checker launcher between creation and CRLF packaging.
The delivered launcher already has CRLF; the entire line-ending module now
passes **9/9**. That live-edit log is retained as
`step7-results/host-python-intel-upload-live-edit-20261115.log`.
The final combined run, including the progress checker, passed **1799 tests,
31 skipped**. Archived log: `step7-results/host-python-intel-upload-20261115.log`.
Shipping driver sources did not change during these test-only fixes, so the
native artifact and payload hashes below remain current. Live laptop access and
OpenCore repair continue in `intel-handoff56.md`.

The refreshed payload verifies **160 files** byte-identical to the checkout.
Tar: 2488320 bytes, MD5 `ab4120926acbf0dc987eba300722db90`, SHA-256
`dfee2011da889439057bd7e6b2555d8d4bfe69c2cdeb37dd4bfa70dc8315dc2c`.
ISO: 2566144 bytes, MD5 `6240be71ef6d089c2faaa45814405ca3`, SHA-256
`de8b67dcef136fba54ec4229a32be4611295802a0f75a35914bc547e91dbada1`.

Retrieved and verified artifact: `artifacts/gt-build/native-20261115T200656Z.tar.gz`.
Archive SHA-256: `05e639da75928f2c04a865f70aba206c4a1505cbde0b566bcb9ba8713f7ec790`.
`step7-results/native-manifest-20261115T200656Z.json` records **161 source hashes**
(160 payload files plus the client), checked against the guest, and artifact
hashes checked again after retrieval. Host MSVC/syntax logs are archived as
`step7-results/host-msvc-intel-upload-20261115.log` and
`step7-results/host-syntax-intel-upload-20261115.log`.

## Client work completed

The client worker (session `ses_e1f36afa5ffeVzRdXjTlNCsBER`) completed
`--scanout-copy` and a bounded `--scanout-demo` through selector 7, including
executable transport tests. Its changes are integrated in main; it is no longer
editing files. The parent owns crew card t-326ce0.

## Requested Windows setup script

The user prefers a Python script to typing setup commands. Delivered source:
`tools/setup-intel-laptop.py`; launcher: `tools/start-intel-laptop-setup.cmd`;
instructions: `tools/INTEL-LAPTOP-SETUP.txt`. The portable bundle is
`artifacts/intel-laptop-setup.zip`, SHA-256
`1da5d71762b8a6ce4c53fc76c6ab36c24c508d977128f787744147aceec6ccb6`.

It elevates with Windows UAC, installs/starts OpenSSH, reads the effective sshd
configuration, preserves existing authorized keys while adding the dedicated
build-PC public key, applies key-file ACLs, creates a LAN SSH rule, and writes
a local diagnostic ZIP. The report includes Windows/GPU/disk/partition/boot and
network facts. No laptop EFI contents have been changed. The user should return
the report ZIP before the connection/OpenCore repair step.

Setup tests: **24 passed**, including PowerShell parsing and failed-setup report
retention. The inventory-only PowerShell block ran successfully on the
development host; SSH installation was not invoked there. Dedicated build-PC
key fingerprint: `SHA256:EdcUg6G+XmFcW9obRW30cn93RgDfQCPDYIQmwFAAvHs`.

### Laptop inventory and slow optional-feature installation

The user returned `windows-inventory.log` from Downloads. A private working
copy is under the host OpenCode temporary directory in `intel-laptop-20261115`.
It confirms MSI **GF63 Thin 11UC**, i5-11400H, Intel **8086:9a68**, NVIDIA
**10de:25a2**, Windows 11 Home **26300**, Wi-Fi **192.168.0.180**, and account
`kenny`. Secure Boot is reported false. The 512 GB Micron NVMe has several
EFI/system partitions, including a 2 GiB FAT32 volume labelled **OPENCORE**;
Windows reports its current system volume as D:. Inspect the actual contents
and boot entries before choosing a partition for repair.

The setup stalled visibly at the silent optional-feature installation step.
The user requested an immediate progress checker rather than waiting for its
20-minute timeout. Delivered `tools/check-openssh-progress.py` and its launcher
in `artifacts/openssh-progress-check.zip`, also copied into the PC's Downloads.
Archive SHA-256:
`9e78bc962f5be5d435e5311ee43b6a2903f7464798842247a5bf45e9d2f10e21`.
It takes two read-only servicing/process/log snapshots five seconds apart,
checks SSH file/service/listener milestones and reads Mullvad status/allow-LAN.
It starts no extra DISM capability query and changes neither installer nor VPN.
The checker has **8 passing tests**; its PowerShell status query also ran on the
development host. Await its `openssh-progress-...zip` report.

The user then reported that the original installer finished while downloading
the checker. Their console transcript `iujyhnt.txt` in the PC's Downloads shows
**LOCAL_SSH_READY**, user `kenny`, port 22. The actual report remains on the
laptop as `intel-laptop-report-20261115T201055157095Z.zip` beside the setup script.
SSH now reaches 192.168.0.180, but the saved earlier ECDSA identity differs from
the new Windows ED25519 key offered as
`SHA256:Sdpr8x9j/vx+bLRYyyeQr5TngqNko6E7EjB+FkEo4Fk`.
No known-host entry was replaced. Obtain the full setup report ZIP and compare
its recorded host-key fingerprints before updating the saved laptop identity.

Main changes remain uncommitted. Real GPU execution, physical display visibility
and macOS desktop/Metal integration remain unverified or unfinished.
