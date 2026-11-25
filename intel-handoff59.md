# Working USB/tethering and prepared 100 GB target — 2026-11-15

Continues `intel-handoff58.md`. **Keep the development PC's Mullvad connected.**
Windows SSH/key/host pinning and the private work directory remain as recorded
in `intel-handoff56.md`. No background worker is active.

## Hardware progress

The RHUB workaround worked in the user's test: the mouse now moves in Recovery.
The saved PCI capture confirms PCH XHCI power state **3**, I/O count **2576**;
the unused TXHC remains off. TetherKit obtained **10.101.130.131 on feth0**, and
the user reported an immediate **HTTP 200** from `https://www.apple.com`.

Verified 147-file capture is private `capture-20261116T030333287Z.zip`, SHA-256
`0155b6db0e1024a4d9a5e10a404bb00c723bca486a34cd00f629d31561d777ea`.
Windows/macOS timestamps have shifted during dual boot; identify artifacts by
their paths/hashes rather than assuming their wall clocks are synchronized.

Recovery and USB/network operation are now demonstrated. **The custom GPU kext
is not loaded and accelerated Intel rendering is still untested.**

## User-approved disk allocation completed

The user explicitly selected **100 GB** for macOS and returned to Windows.
Windows reported C: minimum supported size **265442177024 bytes**. Native
Resize-Partition shrank C: from **467227639808** to **367227043840 bytes**.
C: remains healthy NTFS, with about **168473169920 bytes free** at verification.
The other original partition GUIDs, offsets and sizes were independently checked.

New target:

- Label **MACOSTARGET** (11 characters), healthy **exFAT** temporarily.
- Size **100000595968 bytes**: requested decimal 100 GB rounded to MiB alignment.
- Start offset **367991455744**.
- GPT partition GUID **ab972194-199a-4f41-b0d2-d9ba49717944**.
- Temporary Windows M: mount point was removed after labelling/verification.
- A small `MACOS-TARGET.txt` marker describes its intended use.
- APFS formatting and macOS installation have **not** happened yet.

The initial Format-Volume completed but returned a blank label after the longer
MACOS-TARGET name. Set-Volume applied MACOSTARGET successfully. No resize or
format was repeated to fix that label; the first failure journal is preserved.

### Important partition-number change

Windows sorted the on-disk GPT entries after inserting the new partition.
**The running Windows session still reports cached partition numbers.** Raw
primary/backup GPT CRCs and all nine entries were checked independently:

| Purpose | On-disk GPT slot / expected next macOS identifier |
|---|---|
| Windows SYSTEM / D: | 3 / disk0s3 |
| Windows C: | 5 / disk0s5 |
| **MACOSTARGET** | **6 / disk0s6** |
| First Windows recovery | 7 / disk0s7 |
| **OPENCORE tools/EFI** | **8 / disk0s8** |
| Last Windows recovery | 9 / disk0s9 |

Current Windows may still call the new target partition 9 and OpenCore partition
7. **Use GUID lookups**, not those cached numbers. The remote
`capture-opencore.ps1` has been updated and uploaded to find the OpenCore GUID.
The tools volume now needs **`diskutil mount disk0s8`** in the next Recovery boot.

## Backups and independent checks

Remote work remains `C:\Users\kenny\Downloads\intel-opencore-repair-20261115T202550Z`.
Disk plan/journal/backups are under its **disk-100gb-20261115-v2** subdirectory.

- Before-operation archive SHA-256:
  `6690819b145acd09dea6e74023da9540527dfe7e9e20e5078055585209e4858c`.
- Completed archive SHA-256:
  `5c932ca26d830f3ededa011538a8d9a454f68bc6132adc6fb6f1503f5b98bb50`.
- Both exist in the private host work directory. Additional host Downloads
  copies: **intel-disk-layout-backup-20261115.zip** and
  **intel-macos-target-complete-20261115.zip**.
- Primary and backup GPT header/entry-array CRCs passed both before and after.
  All original GUIDs remain; only C:'s length and the new target differ.
- Before-operation Windows BCD export succeeded.
- Raw GPT files are forensic backups; restoring a table alone would not undo
  the NTFS filesystem resize.

The first size query timed out; the compact query then returned the limits.
The first raw-GPT backup hit FileStream read-ahead beyond the last sector;
buffer size 1 fixed the reader, and the successful v2 backups were validated.
These were pre-write checks, not disk corruption findings.

## OpenCore firmware entry repaired for GPT slot 8

The verified EFI load option **Boot0002 / UEFI OS** still referenced partition
number 7 after the GPT reorder. The Windows option is Boot0003, partition 3.
An exact, backed-up change updated only Boot0002's hard-drive-node partition
number **7 → 8**, keeping its GUID, start LBA 916795392, size 4194304 sectors,
EFI path, variable attributes and every other byte intact.

- Readback and independent host byte comparison passed.
- Boot0003 and BootOrder are byte-identical to their snapshots.
- Updated Boot0002 SHA-256:
  `4f0a954e3e46217c3c9d9b4a7c64ecc95e52108539d41d16006b5ee9d2efdbc0`.
- Before/after variables: private host `uefi-boot-check` / `uefi-boot-apply`,
  also in the remote disk-plan directory.
- Host Downloads backup: **intel-opencore-boot-options-backup-20261115.zip**.
- Script: private `repair-opencore-boot-index.py`. It verifies the exact target
  GUID/range/path and only permits that partition-number field to change.
- Laptop Python is **3.13.14**. `py.exe` is absent in SSH. Its verified executable
  is `C:\Program Files\WindowsApps\PythonSoftwareFoundation.Python.3.13_3.13.3824.0_x64__qbz5n2kfra8p0\python3.13.exe`.

No reboot or new BootNext selection has been issued. Use F11 → UEFI OS.

## Next user step

Boot **F11 → UEFI OS → macOS 26.6.2 Recovery**. Restart phone networking with:

```sh
diskutil mount disk0s8
sh /Volumes/OPENCORE/phone.sh
```

Keep the tethering Terminal open. In Disk Utility, choose **MACOSTARGET (~100 GB)**
and format that target as **APFS**, name **Macintosh HD**. Then use Reinstall
macOS and select Macintosh HD. On installer reboots, re-enter OpenCore via F11
and select the macOS Installer entry while present, then Macintosh HD.

Current validated EFI config remains the RHUB version, SHA-256
`de02efc6d3f3a96e7ba65b6fe84e9ac4b7d5a2eb12afec066cded0174598526e`.
Driver-source checkpoint remains **112 C++ suites / 1799 Python tests (31 skips) /
464 register checks**, native artifact **native-20261115T200656Z**. Main repository
changes remain uncommitted. Crew repair card is **t-5ab4f6**.
