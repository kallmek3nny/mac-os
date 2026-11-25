# First installer restart; resume through OpenCore — 2026-11-15

Continues `intel-handoff60.md`. User reports the installer progressed a long way,
restarted, and they booted Windows. Verified Windows SSH is reachable. The
development PC's Mullvad remains connected with LAN sharing (relay changed to
de-fra-wg-203); no VPN setting was changed.

## Collected evidence

The GUID-bound collector saved **217 files**, with no omissions. Host verified
all sizes/hashes after transfer. Private capture:
`capture-20261116T042905848Z.zip`, SHA-256
`9f33a395b604149fc9355dcce228a77061b76746e4aef6d81464a88276c5bea1`.
There are 70 new/changed files versus the preceding capture, covering the
Recovery boot and tethering. These do **not** include the final installer log
from APFS, so they do not establish that installation has completed.

The active config still hashes to
`de02efc6d3f3a96e7ba65b6fe84e9ac4b7d5a2eb12afec066cded0174598526e`.
APFS Jumpstart is enabled, ScanPolicy is zero, auxiliary entries are visible,
and the picker timeout is zero. No laptop EFI/config changes were made here.

## Fresh on-disk layout — important numbering update

Read-only metadata capture validated BOTH raw GPT CRCs and an APFS NXSB header.
The disk is still Micron 512110190592 bytes, unique ID
`eui.000000000000000100A0752341D8F1CB`.

- C: still has GUID 9024b8de-27e0-4336-ba29-84be6a89d311, offset **764411904**,
  size **367227043840**, healthy NTFS with about 168.5 GB free.
- APFS is raw GPT slot **6**, offset **367991455744**, size **101407784960**.
  Its partition GUID is now **5dcec2d4-e46a-49b4-a0de-8c1e1cd3ac09**.
  Container UUID **f81d7630-b018-4f1a-a715-ebef32854a08**, 24757760 blocks of
  4096 bytes, exactly matching the partition extent.
- **OPENCORE is now raw GPT slot 7**, with its original GUID, offset and size.
  A future Recovery tools mount uses **diskutil mount disk0s7**, superseding
  the slot-8 instructions from before macOS formatting.
- The two former Windows Recovery entries (old raw slots 7 and 9) are absent
  from the new GPT. APFS has absorbed the first one's approximately 1.4 GB extent;
  the other entry is absent after OpenCore. The operation that caused this was
  not captured. Do not restore an old partition table over the live APFS layout.
  Windows C:, its SYSTEM partition and the three original small non-recovery
  partition identities/extents are intact. No recovery-partition restoration
  has been attempted.

Private read-only snapshot: `install-state-20261116T042951509Z.zip`, SHA-256
`9adf84f3a4a28e1eb470084276c72808ef8d836eaf718bbdb0bc7d80c148aff3`.
The adjacent host `-verified.json` records all seven raw entries and APFS facts.
Script: private `capture-install-state.ps1`; it only reads the device.

## Boot selection

Firmware still lists **Windows Boot Manager first**, explaining an automatic
return to Windows after a restart. Windows Boot0003 is unchanged. The current
UEFI OS entry is now **Boot0004**, whose hard-drive node already correctly
references **slot 7** and the preserved OpenCore GUID/range/path. Its parsed
bytes were inspected read-only; **do not run the old hard-coded slot-8 repair**.
No BootNext, BootOrder or firmware variable was changed in this check.

Next user action: restart, **F11 → UEFI OS**, then choose **macOS Installer** if
present. If that entry is gone, inspect the picker for **Windowsn't**. A picker
photo is the next evidence if the expected entry is absent. Select the installer
continuation rather than starting Recovery's Reinstall workflow over again.

### Subsequent user-requested restart

The user explicitly asked to boot back into macOS and finish installation.
Reverified the disk/OpenCore GUID, slot 7, unchanged EFI config hash, and current
firmware entry `{10908a5e-e176-11f1-8f5d-806e6f6e6963}`. Native Windows BCDEdit
successfully set that entry as the firmware **one-time bootsequence**, and its
readback matched while the normal Windows-first displayorder stayed intact.
Windows then accepted `shutdown /r /t 10` to restart through OpenCore. Await the user choosing
**macOS Installer** in the picker; do not claim the continuation boot succeeded
until observed. Future restarts may need F11 → UEFI OS again because this was
a one-time selection.

### Temporary OpenCore-first order for remaining installer stages

The user reached the Apple-logo/progress-bar stage, then returned to Windows
after another restart and asked to boot OpenCore again. Reverified the same
disk/EFI identity and config hash. To avoid repeated Windows detours, moved
the verified UEFI OS firmware entry to the front using BCDEdit `/addfirst`,
and set the next one-time boot to that same entry. Readback confirms
**UEFI OS first, Windows Boot Manager second**, with the matching bootsequence.
Windows accepted another scheduled restart.

Original order backup on the laptop:
`Downloads\intel-opencore-repair-20261115T202550Z\boot-order-before-installer-20261116T051300418Z.txt`.
This is temporary for completing installation. After confirmed macOS setup,
restore Windows-first unless the user chooses to keep OpenCore as the default:
`bcdedit /set {fwbootmgr} displayorder {bootmgr} /addfirst` from native elevated
Windows, with fresh readback. OpenCore's picker timeout remains zero, so the
user still chooses **macOS Installer** while present, then **Windowsn't**.
The earlier one-time-only description is superseded by this temporary ordering.

## Parallel coding checkpoint

Both coding agents finished. Intel scoped client lifetime / legacy compatibility
and the NVIDIA 610 bootstrap tail are implemented. Current native artifact:
**native-20261115T232051Z**, with 163 source hashes verified. Full native/KDK,
syntax, 464 register checks and **114 C++ suites** passed.

The first Python run executed **1818 tests**, with 31 skips and two failures:
the old STEP 7 instruction card lacked the new tar size and ISO MD5. Those
documentation fingerprints and native links are fixed; its targeted 25-test
module passes with four skips. The final full rerun **passed all 1818 tests
with 31 skipped**, in 209.474 seconds. Log:
`step7-results/host-python-scoped-tail-final-20261115.log`. All workers and
validation jobs have finished. Details and fingerprints are in
`intel-handoff60.md` and `3050-handoff53.md`.
