# Installation underway and parallel driver coding — 2026-11-15

Continues `intel-handoff59.md`. The user named the approved 100 GB installation
volume **Windowsn't** and is proceeding with macOS installation. They explicitly
authorized subagents to code during the install. Keep the development PC's
Mullvad connected. No experimental GPU kext has been enabled on the laptop.

## Recovery UI details confirmed

The user opened Disk Utility and supplied a screenshot showing the correct
100 GB exFAT **MACOSTARGET**, device **disk0s6**. They were guided through Erase,
APFS and the new name. The new APFS state is user-reported, not yet captured
remotely. The installer must target Windowsn't. Installer reboots go through
F11 → UEFI OS → macOS Installer while present, then Windowsn't.

`open` does **not** exist in this Recovery image. This was checked by mounting
the preserved Recovery DMG read-only in the build VM, with cleanup afterward.
Verified direct executables for a second Terminal window (Windows+N):

```sh
"/System/Applications/Utilities/Disk Utility.app/Contents/MacOS/Disk Utility" &
"/Install macOS Tahoe.app/Contents/MacOS/InstallAssistant" &
```

The installer app is at the filesystem root. Its bundle's default executable
is InstallAssistant_springboard; the direct InstallAssistant above is also
present. Leave the phone-tethering Terminal running during the installer
download. OPENCORE remains the verified GPT slot 8 after the Windows resize.

## Parent implementation: one-command Intel known-answer capture

New `tools/iggt-smoke.py` integrates `tools/iggt-capture.py` and the existing
native `iggt-blit --self-test`:

- Requires a complete stage-3/4 baseline before submitting the test. Stage 5
  intentionally exposes no user client and uses read-only stage capture.
- Captures before/after state and requires the same boot UUID and PCI/service
  identity, plus an unchanged client executable hash.
- Accepts only a complete v1 transcript with all eight exact geometries and
  all 48 COPY/FILL operations. Failed exit status and error markers override
  success; truncated, duplicated or mixed transcripts do not pass.
- Retains the after capture even after client failure, timeout or inability
  to execute. Saves raw outputs, command errors, text/JSON reports and a
  SHA-256 manifest. Existing output directories are rejected.
- Uses private-buffer test operations. It does not select boot stages or
  infer visible output, desktop acceleration or Metal support from success.

The invocation is documented in `OPERATOR-ACTION-intel-gt-stages.md`; keep both
Python scripts and the matching native client together:

```sh
sudo python3 iggt-smoke.py --stage 3
```

`tests/test_iggt_smoke.py`: **11 passing tests**. An additional real-client build
against the existing simulated IOKit transport confirmed the actual complete
transcript is accepted and a failed close is rejected. An initial ad-hoc fault
test used the wrong fixture name (`close`); rerunning with the existing
`close-failed` fault gave the expected FAIL. This was a test invocation error.

Native macOS VM smoke result: **INCOMPLETE / attempted=false**, correctly skipping
GPU submission because it has no 8086:9a68 provider. Evidence:
`igpu-results/iggt-vm-smoke-no-target-20261115T231420Z/`, with log
`step7-results/native-iggt-smoke-20261115T231420Z.log`.

## Coding-agent integration — combined validation pending

- Intel client lifetime (completed/reviewed): session **ses_e1e84483bffeqw5o1L8UMwttmW**. Changed the
  user-client source/header and a narrowly scoped new helper/test. Implement
  connection-owned surface tracking/cleanup and close handling. Important:
  existing type-0 one-shot CLI surface commands intentionally span connections;
  preserve that contract or provide a sound opt-in path. Parent posted this
  compatibility requirement to the crew.
- NVIDIA completion (completed/reviewed): session **ses_e1e84327affehea20XesjzIBY2**. Added
  `phase0-kext/NVGspBootCompletionRunner.hpp` and
  `tests/test_nv_gsp_boot_completion.cpp`. Implement executable, bounded normal
  non-CC bootstrap-tail coordination from successful prefix through actual
  validated init-done evidence; source-backed ordering, no live IOKit binding.
  Parent reproduced **1016 checks, zero failures**. See `3050-handoff53.md` for
  the 610.57.04 wire-header, sequence and shared-queue corrections.

Both were instructed to preserve existing dirty work, lock their paths, run
focused tests and leave shared gate/Makefile/CMake/Info.plist edits to the parent.
No commit or push requested. Parent must review their results, update shared
registrations/counts, rebuild the payload and run the required combined checks
before calling the new driver checkpoint complete.

The initial Intel result passed 110 pure lifetime checks but broke the legacy
cross-invocation CLI contract. The completed revision retains type 0's global
lifetime and makes scoped ownership explicit through connection type 1. Its
pure suite passes **201 checks**, reproduced by the parent. Both modes serialize
calls against close and reject calls after closure. Legacy global access is
deliberately not a security boundary around scoped handles.

Parent updated the provider's connection-type admission and implemented
`iggt-blit --surface-session` with executable fake-transport tests for a single
scoped connection (two allocations, fill, copy, one explicit free, remaining
cleanup on close). Combined client/capture/smoke tests pass **80 tests**.
CMake/header coverage and suite-roster entries have been added for both new
suites. The count entries are 201 and 1016. The syntax batch file is normalized
to CRLF and the complete syntax gate passed. Register/source checks passed
**464/464**. The refreshed payload contains **162 byte-identical source files**.
Combined validation is complete: **114/114 MSVC C++ suites** and **1818 Python
tests with 31 skipped**, all passing. Logs:

- `step7-results/host-msvc-scoped-tail-20261115.log`
- `step7-results/host-syntax-scoped-tail-20261115.log`
- `step7-results/host-python-scoped-tail-final-20261115.log`

The first complete Python run had only two stale STEP 7 documentation
fingerprint failures (tar size / ISO MD5). That original log is retained as
`step7-results/host-python-scoped-tail-20261115.log`. Updating the current-result
section fixed both; the targeted documentation module and final full run pass.

Native automation for this checkpoint lives in the host OpenCode temporary
directory as `run-scoped-tail-native.py` and `finish-scoped-tail-native.py`.
It uploads a fresh source payload/tools directory through pinned VM SSH,
performs the native kext/client/KDK checks, code-generates the completion runner
separately, tests missing-backend client refusal, and verifies source/artifact
hashes after downloading the archive. It does not modify the laptop EFI.

### Native macOS verification completed

Native kext/client build and matching-KDK symbol checks passed on macOS
**15.7.9 / 24G830** with Apple clang 17. The completion runner also generated
a separate Mach-O object with kernel flags and warnings as errors. Native
client self-test, scoped-session and scanout-demo modes all correctly refused
the VM's missing Intel backend. None of these checks executed real GPU work.

- Archive: `artifacts/gt-build/native-20261115T232051Z.tar.gz`
- Archive SHA-256: `415857bdfbf0bb595188610705332585f7969536f1f9a4a948cdd75be62527db`
- Manifest: `step7-results/native-manifest-20261115T232051Z.json`
- Verified **163 source hashes** (162 payload files plus the client), and
  **11 artifact hashes**, including both capture scripts.
- Build log: `step7-results/native-build-scoped-tail-20261115T232050Z.log`
- Kext executable SHA-256:
  `411f30c7989666122f2d5862f8acc911f06281c19abfebcc32a20293f0e82a4b`
- Native client SHA-256:
  `5720ea893414b949c13bb077e94510ac498f32461bd0ca9c56980d91e9e4f281`
- Payload tar: 2549760 bytes, SHA-256
  `35496de705b48160f7bc6a18fcfd48823dfceaedeefcde9a6654f1262cf14cc7`.
- Payload ISO: 2627584 bytes, SHA-256
  `156b4cadf1ece5a205cf216beeef25902ae199d723a4e062be2befcfc86e875d`.

Current fully validated driver artifact is **native-20261115T232051Z**.
Main HEAD remains dd61faf with preserved uncommitted work. Both agents and all
validation jobs have finished. There is still no real Intel GPU execution or
accelerated macOS/Metal evidence. The laptop's first installer restart and its
updated partition/boot identities are recorded in `intel-handoff61.md`.
