# Live laptop access and diagnostic OpenCore — 2026-11-15

Continues `intel-handoff55.md`. The driver checkpoint is fully validated:
**112 C++ suites, 1799 Python tests (31 skipped), 464 register/source checks**,
syntax, and native kext/client/KDK symbols. The checked native artifact remains
`artifacts/gt-build/native-20261115T200656Z.tar.gz` with its 161-source manifest.

## User goal and constraints

The user wants completed Intel acceleration and asked us to repair their broken
OpenCore setup first. They prefer runnable scripts over typed commands. They
have since reinstalled/formatted Windows and do not remember the old boot fault.
Treat old OpenCore logs as history, not a current reproduction.

**Mullvad must stay on the development PC.** Both PC and laptop are presently
connected to Mullvad with LAN sharing allowed; Windows SSH works through this
arrangement. No VPN setting has been changed. The user has a USB wireless mouse
and a Samsung **SM-S936U1 / Galaxy S25+** attached to the PC; they offer USB phone
tethering and decline running an Ethernet cable to the router.

## Verified Windows SSH

Target: `kenny@192.168.0.180`, port 22, computer **DESKTOP-BVF9KO8**. Key-based
authentication succeeds and the token is administrator. The host key was
verified against the report ZIP the user physically transferred:

`SHA256:Sdpr8x9j/vx+bLRYyyeQr5TngqNko6E7EjB+FkEo4Fk` (ED25519).

Host files:

- Identity: `C:\Users\Kentl\.ssh\intel-laptop-setup`.
- Pinned known-host file: `C:\Users\Kentl\.ssh\intel-laptop-windows.known_hosts`.
- The earlier Linux entry in the normal known_hosts file is preserved.
- Private work directory: `C:\Users\Kentl\AppData\Local\Temp\opencode\intel-laptop-20261115`.
- Its `remote.py` takes a label and a PowerShell script on stdin, runs it via
  verified SSH, and saves stdout/stderr. Long scripts exceed Windows cmd's
  encoded-command limit; upload them and invoke a short wrapper instead.
- Its `transfer-ssh.conf` contains isolated laptop/macOS-VM aliases for `scp -3`.

## Measured hardware and storage

MSI **GF63 Thin 11UC**, i5-11400H, 16 GB, Intel **8086:9a68**, NVIDIA **10de:25a2**.
Windows 11 Home 26300; Secure Boot false. AX201 Wi-Fi **8086:43f0**, Realtek
Ethernet **10ec:8168**, PS/2 keyboard **MSI0007** with compatible ID **PNP0303** at
`\_SB.PC00.LPCB.PS2K`, and an I2C HID touchpad. USB controllers: 8086:9a17/43ed.

Disk 0 is the 512 GB Micron 2400. Windows C: is partition 5, fully decrypted.
Its current boot files are on **D: / partition 3**, a 100 MB FAT32 SYSTEM volume.
The OpenCore target is **partition 7**, 2 GiB FAT32, label **OPENCORE**, GPT type
EFI system, neither Windows IsSystem nor IsBoot. Its Windows volume path is:

`\\?\Volume{37cb4b3c-8707-4643-bd84-0560461e24b0}\`

There are also other small EFI/recovery partitions. Largest unallocated extent
is **39796604928 bytes**. No partition has been resized/formatted by this session.
Firmware has an existing **UEFI OS** entry to `\EFI\BOOT\BOOTX64.EFI` on this
OpenCore volume. Windows Boot Manager remains the first/default firmware entry.

## Backups and recovery image

Original OpenCore EFI: 34 files, each copied and SHA-256 checked. Remote work:
`C:\Users\kenny\Downloads\intel-opencore-repair-20261115T202550Z`.
Its sibling ZIP includes EFI, boot logs, a successful Windows BCD export, and
the manifest. A checked copy is in the PC's Downloads as
`intel-opencore-backup-20261115T202550Z.zip`, also in the private work directory.
Archive SHA-256:
`97dd82e45085db0cb5b640d8bfb1ea711f274e3bec8e84c1fb26a43bedbfc0af`.

The immutable extracted original is in private `opencore-original/OpenCore-EFI`.
Only one old boot log has nonzero content (2026-08-20), ending at EXITBS:START.
Later logs are zero-filled. Do not print raw zero-filled logs into the session.

Current recovery is **macOS 26.6.2, build 25G83**. It was copied to the VM under
`/Users/kenny/intel-laptop-recovery-20261115` and mounted read-only for inspection,
then detached. All **92 chunk hashes** and hdiutil's image checksums passed;
the chunklist RSA signature was not independently checked. Live recovery files
were not modified. DMG: 960530321 bytes, SHA-256
`edddd0d5869caaa12e29e6996a04f11590280580976a119dbd42c24fa62fe18e`.

## Installed diagnostic EFI

The original nine EFI executables exactly match official **OpenCore 1.0.7 RELEASE**;
its config passes matching ocvalidate. The important missing compatibility
setting was CPU-model emulation. Source review and verified official RELEASE/
DEBUG downloads are in private `oc-review/REVIEW.md`.

Generated a separate candidate, validated all enabled paths, x86_64 kext code and
dependency order, then ran ocvalidate successfully. Changes:

- CPUID EAX **0x000A0655**, 16-byte data `55060A00` followed by zeros and EAX-only
  mask `FFFFFFFF` followed by zeros (Apple-recognized Comet Lake identity).
- `AppleXcpmExtraMsrs=true` for additional unsupported-CPU MSR accesses.
- Matching 1.0.7 DEBUG BOOTx64, OpenCore and OpenRuntime.
- Debug DisplayLevel **0x80000042**, `SysReport=true` for fresh logs/ACPI evidence.
- VoodooPS2Controller **2.3.7** plus its keyboard plugin, matching the measured
  PNP0303 keyboard; RealtekRTL8111 official **v3.0.0** package (bundle 3.0.4),
  matching 10ec:8168. Original eight kexts and SMBIOS identity are preserved.

The candidate ZIP SHA-256 is
`d42543200943e2b624e130e439ccf3458df5865b67994d5acab88564c4396e17`.
Private `prepare-diagnostic-efi.py` reproduces it from immutable inputs.
Private `install-diagnostic-efi.ps1` verifies the exact target, current baseline,
candidate archive and staged files before swapping directories with rollback.

**Installed successfully at 20:36:26 UTC**. All **48 live EFI files** were verified.
Previous EFI remains on the same volume as **EFI.before-20261115T202550Z**.
Remote `diagnostic-install-result.json` records the transaction. The EFI install
did not change Windows boot entries/default. A one-time OpenCore boot was
subsequently selected as described below; no OS reboot command has been sent.
The new EFI is a diagnostic compatibility attempt, not a verified successful boot.
The custom Intel/NVIDIA driver kext is not enabled in this EFI yet.

The firmware entry's `\Device\HarddiskVolume7` binding was independently checked
with QueryDosDevice against the exact OpenCore volume GUID. A read-only macOS
collector is staged as `RecoveryTools/collect-recovery.sh` on that volume; its
syntax passed the native macOS `/bin/sh`. Remote Windows work also contains
`capture-opencore.ps1`, which will zip current boot logs, SysReport, optional
RecoveryTools results and active config after returning from a diagnostic boot.
Its PowerShell syntax passed. Neither collector has produced a new hardware
boot result yet.

## Tethering bundle installed; next step is the user's test boot

Worker `ses_e1f1c4c5fffeHe4AJDCywCNmOb` completed a portable **x86_64
TetherKit v0.1.5 CLI** from pinned source
`1ded051fd243c547fd6e250a898f0164cc30561d`, using a private folder in the macOS VM.
Published upstream binaries are arm64-only. This native build is x86_64-only,
425536 bytes, macOS 13.3 minimum, statically linked to libusb. Its dynamic
dependencies are only Apple system libraries/frameworks. Normal and TSan builds
each passed **23/23 CTest entries**; native help/no-device listing passed.
The Recovery launcher passed native syntax/help and **13 mocked tests**.

Parent verified all 55 checksum-listed files and the archive, then installed
those files plus SHA256SUMS under **RecoveryTools/TetherKit** on the OpenCore
volume. No phone USB mode or PC network setting has been changed. The bundle is
private `tetherkit/TetherKit-v0.1.5-macos-x86_64-recovery.tar.gz`, SHA-256
`d3be21faaf739273f5a050e851443d46a9e0e5ae75b28e2ffff531178480eb21`.
CLI SHA-256: `836ee6ff4dfa798b821d008fd4528ce9b363f0c54b439b583df8afe32af15bbf`.

Root **phone.sh** is a short entry point: it calls the tested launcher, filters
for Samsung VID 04e8, runs from temporary writable storage, and copies logs to
RecoveryTools/results on exit. Its SHA-256 is
`44408b889208d45b91bad5096f07eea00b02e233fe78733a165f51be4f9118cc`;
native shell syntax passed. Actual Recovery/phone networking is untested.
All six source-required feth sysctls read zero in the build VM; no sysctl was
changed. If Recovery differs, the launcher reports the exact prerequisite.

The firmware **bootsequence** is now set to the existing OpenCore/UEFI OS entry
`{bdf98585-d549-11f1-81f5-d4ba6f5b72b9}` for **one boot only**, with readback
verified. Windows Boot Manager remains first in permanent displayorder. The
active config was rechecked as SHA-256
`f99ebc0ccdf943fda5a7d6a34abda17d4e3eb3e84e8a916d1dde55d6db2cfc03`.
Before/after firmware text is saved in the laptop's repair directory.
No background coding worker remains active.

Guide the user through a **fresh** OpenCore recovery boot using the USB mouse
and record the screen/result. Pull fresh DEBUG/SysReport
files after returning to Windows. Recovery network access and actual Intel GPU
execution remain unverified. Parent crew repair card: **t-5ab4f6**.
