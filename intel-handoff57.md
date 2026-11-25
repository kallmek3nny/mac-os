# First diagnostic boot selected Windows — 2026-11-15

Continues `intel-handoff56.md`. Preserve its Windows SSH identity/known-host
options and the requirement that **the development PC's Mullvad stays on**.

## What actually happened

The user saw scrolling text for several minutes, then Windows Boot Manager,
and returned to Windows for log collection. Verified capture:

- Laptop archive: repair directory `capture-20261115T205622839Z.zip`.
- Private host copy/extraction: `intel-laptop-20261115/capture-20261115T205622839Z`
  under the approved OpenCode temporary directory.
- Archive SHA-256:
  `5e18d5a25e73fb2502ddc50e92cdfb463567eba11c9d04b098f4ced3660a8c03`.
- **77 copied files verified**, none omitted; active config still matched
  the installed diagnostic `f99ebc0c...` hash.

Fresh log `opencore-2026-11-15-155336.txt` proves this was **not a macOS boot**:

- `52:116 OCB: Showing menu...`
- Approximately 8.4 seconds in the picker.
- `61:671 OCB: Should boot from 1. Windows ...`
- `61:676 OCB: Perform boot Windows ... \EFI\Microsoft\Boot\bootmgfw.efi`

The default Windows entry won the 8-second timeout. Recovery was discovered,
but its label was also **OPENCORE**, alongside a duplicate bootstrap entry.
No current macOS kernel failure can be inferred from this attempt.

The fresh SysReport now contains the real firmware ACPI tables, CPU, GOP,
PCI and driver reports. CPU is 6-core/12-thread TGL-H, native signature
0x000806D1; CstConfigLock is reported 1. OpenCore reports **MAT support = 1**.
These reports remain private. CPU emulation applies later, so the raw signature
in this early report is not evidence that the configured emulation failed.

## Menu corrections installed and verified

Generated `menu-fix-20261115/config.plist` in private host work. Matching
OpenCore 1.0.7 ocvalidate passes. Only three config properties changed:

- `Misc/Boot/Timeout = 0`: wait for selection rather than auto-boot Windows.
- `Misc/Debug/Target = 65`: file logging without OpenCore console spam.
- `Misc/Debug/SysReport = false`: the full firmware report has been captured.

CPU, Booter, ACPI, NVRAM, SMBIOS and kext settings are retained from the
diagnostic candidate. New config SHA-256:
`c5cea97294be294315678d2db2a8deefaba3fa2cb1c2c2e8cd5f7afed7b9926f`.
The prior config remains as `EFI/OC/config.plist.before-menu-20261115` and in
the remote menu staging directory.

Two small text metadata files were added, with exact readback/hash checks:

- `com.apple.recovery.boot/.contentDetails`: **macOS 26.6.2 Recovery**.
- `EFI/BOOT/.contentVisibility`: **Disabled**, hiding the recursive bootstrap
  only from OpenCore's picker; firmware can still load its BOOTX64.EFI.

The pinned OpenCore 1.0.7 `BootEntryInfo.c` and `Configuration.tex` establish
these metadata paths, logging bits and timeout semantics. The Apple recovery
DMG/chunklist were not modified. All phone/capture tools from handoff56 remain.
Private `prepare-menu-fix.py` and `apply-menu-fix.ps1` preserve the operations.

## Next boot requires the firmware picker

After Windows was chainloaded through OpenCore, BCDEdit reports that the system
store cannot be identified because multiple indistinguishable devices match.
Windows now reports Acidanthera/MacBookPro16,1 SMBIOS, consistent with that boot.
The exact cause of BCDEdit's ambiguity is not established.

D: was re-verified as disk 0 partition 3, original SYSTEM volume GUID, with the
Windows BCD and bootmgfw files present. The documented temporary selector
`bcdedit /sysstore D:` was attempted but returned "parameter is incorrect".
No BCD import, deletion, repartitioning or permanent boot-order edit was done.
**The second one-time OpenCore boot could not be scheduled.**

Have the user restart and tap **F11**, choose **UEFI OS**, then select
**macOS 26.6.2 Recovery** in OpenCore. The menu now waits indefinitely.
Obtain a photo of the actual Recovery screen or failure, then collect new logs
if Windows is re-entered. The first attempt did not exercise macOS or either GPU
driver. Crew repair card remains **t-5ab4f6**; no coding worker is active.
