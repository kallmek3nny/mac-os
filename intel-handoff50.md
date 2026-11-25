# Native macOS build restored — 2026-11-15

Continues `intel-handoff49.md`. The recreated VM at `F:\nv3050-build-vm`
boots macOS 15.7.9 (24G830); host-key SSH works on localhost port 2222.

## Native results

- Apple clang 17.0.0 (clang-1700.0.13.5), Command Line Tools SDK.
- Kext compiled and linked as an x86_64 Mach-O kext bundle.
- `make gt-blit-tool` built the x86_64 userspace executable.
- `kextlibs --undef-symbols --unsupported --repository` against the matching
  24G830 KDK reports **no unresolved symbols**, exit 0.
- Native client smoke checks: usage exits 2; a fill request without a registered
  backend exits 1 and creates no output file.

Logs:

- `step7-results/native-build-verified-20261115-173158.log`: complete corrected
  workflow from the refreshed uploaded payload; kext, client and KDK symbol
  checks all exit 0. Guest directory: `/Users/kenny/nv3050-native-20261115T173158Z`.
- `step7-results/native-build-restore-20261115-171233.log`: full native compile
  and client build, followed by the original metadata parse failure.
- `step7-results/native-packaging-build-20261115.log`: corrected plist recipe
  and warning-free client rebuild, exit 0.
- `step7-results/native-kextlibs-kdk-24G830-20261115.log`: successful symbols.
- `step7-results/native-client-smoke-20261115.log`: plist equivalence, client
  behavior, executable sizes and SHA-256 fingerprints.
- `step7-results/kdk-prepare-24G830-20261115.log`: matching KDK retrieval and
  checksum verification.

The guest work directory for these results is
`/Users/kenny/nv3050-native-20261115T171233Z`.

Retrieved bundle/client: `artifacts/gt-build/native-20261115T171233Z.tar.gz`.
`step7-results/native-manifest-20261115T171233Z.json` records **152 source-file
hashes** verified against the guest before the later runbook edits, plus the
built executable/plist hashes. The archive carries that same manifest.

## Fixes found by native execution

1. The local combined build helper copied `iggt-blit.cpp` before the existing
   kext builder recreated its work directory. It now copies the source after
   extraction/build. Corrected helpers are uploaded under the guest's
   `nv3050-build-tools-20261115` directory, defaulting to the current uploaded
   payload under `nv3050-build-input/PAYLOAD`; the original mounted GTCLIENT
   disc remains a frozen earlier version.
2. `plutil -lint` accepted the source's CRLF XML, but IOCFUnserialize rejected
   it at line 1. Replacing only CRLF with LF made it readable. The Makefile now
   serializes the built dictionary using `plutil -convert xml1`, retaining the
   same parsed keys and values. Changes to the recipe also regenerate it.
3. The installed system lacks the separate library executables required by
   legacy `kextlibs`. The exact-build KDK supplies them without installing or
   loading a driver. It is expanded privately under the guest's
   `nv3050-native-deps/kdk-expanded-24G830` directory.
4. `iggt-blit.cpp` now uses `kIOMainPortDefault`, removing its SDK deprecation
   warning. Existing kernel-header deprecation warnings are still emitted.

The KDK is version 15.7.9, build 24G830, 925417944 bytes; SHA-256
`9e2bb18ed726b805ffc009db30bc4bfe7539ed138746165600b0fd5a77562ed4`.
Its kernel version matches the running guest exactly. Download metadata came
from the Dortania KdkSupportPkg manifest; the archive passed that checksum.

The restored guest's en0 address is **192.168.255.129**, reached through the
existing localhost:2222 forwarding rule.

## Host validation and source payload

The integrated driver checkpoint passed **107 C++ suites**, **1602 Python tests
with 31 skipped**, **404/404 register checks**, and the kext syntax gate (see
`intel-handoff49.md`). After the native-only packaging/client changes, the
Makefile suite passed **39 tests**, documented paths passed, and payload
freshness passed. `git diff --check` is clean.

The refreshed payload verifies **151 shipped files** against the checkout.
ISO SHA-256: `147512fa2220ffb6ef17477b6bffd2255a92e7311787af7e88a70d69678b620e`.
Tar SHA-256: `3efb2d3b783b001184bc7be7ef037171e5ce35d0032bfe600672c5c2bdbe91f6`.
The mounted VM ISO remains its separate frozen checkpoint. The output path was
checked against the running VM's attached media before rebuilding.

## Continuing work

Background workers are implementing a host-executable Intel CSB retirement
sequence (t-39b7db) and source-backed FWSEC-FRTS run planning (t-f1d3e4).
These results are not part of the native checkpoint above until integrated.
Hardware execution and accelerated macOS graphics remain unverified.
