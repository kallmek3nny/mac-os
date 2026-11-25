# Setup saved; peripheral EFI installed — 2026-11-16

Continues `intel-handoff64.md`. User was stuck on Setup Assistant's **Update
Mac Automatically** screen for about 15 minutes, then returned to Windows as
requested. **Their account/setup state was saved. The new peripheral EFI has
now been installed and verified, and a first hardware-test boot is scheduled.**
User must choose **Windowsn't** in OpenCore, then sign in as **kenny**.

## Setup investigation

The latest 221-file OpenCore/Recovery capture is private
`capture-20261116T060955927Z.zip`, SHA-256
`2221432f14affd81c86c166361ed3fc84f15a38da3921e4d9ad802cde2fb7568`.
Its newest log is `opencore-2026-11-16-002644.txt`: normal Windowsn't loader,
kernel cache success, no previous saved panic. OpenCore logs cannot identify
the later GUI stall on their own.

The read-only APFS bridge collected the actual installed-system logs again.
All diagnostic volumes unmounted and the image ejected. Archive retrieval via
SFTP timed out; direct SSH binary streaming then retrieved the same archive
and verified its expected hash. No APFS data was modified.

- Private archive: `installer-logs-20261116T011733Z-retry.tar.gz`.
- SHA-256: `f07f7e0c9a9ab3bfb2c6b3f3cb4528d6902d367531d0c1e2d1c82a8aec880442`.
- 17 files, 4948644 uncompressed bytes; per-file hashes checked.
- `capture/setup-state.json` records **.AppleSetupDone = true** and
  **PostMacBuddyCleanupCompleted = true**.
- `/Users/kenny` exists; its preferences record **InitialAccountOnMac=true**,
  **MiniBuddyShouldLaunchToResumeSetup=false**, last build **25G342**.
- `install.log` confirms Setup Assistant started as **UID 501** under
  `kennys-MacBook-Pro`. The last setup action is **Setting AutomaticDownload = 1**.
- Software Update also reports **not connected to the internet** during its
  scan. That is measured, but not proof it caused every minute of GUI delay.
- The actual account database directory denied the unprivileged VM reader;
  no password hashes or authentication values were copied. Account creation
  is supported by the UID/home/setup evidence, not a claim that a password was
  independently tested.

User was told the next boot should reach login/desktop without repeating the
entire wizard. Do not delete/recreate the account or manufacture a setup marker:
the marker already exists. Setup/desktop responsiveness remains to be observed.

## Windows SSH interruption resolved

The initial capture succeeded, then SSH stopped responding. LAN ARP/name lookup
still found the laptop at 192.168.0.180. User confirmed Windows awake, Wi-Fi
connected, and Mullvad LAN sharing enabled. Development-PC Mullvad stayed
connected. The user ran **Restart-Service sshd** in elevated Windows Terminal;
SSH immediately recovered. No VPN or firewall change was needed.

## Audio identity measured — ALC897, not ALC269

Private report **audio-hardware-20261116T061734819Z.json** records:

`INTELAUDIO\FUNC_01&VEN_10EC&DEV_0897&SUBSYS_1462134C&REV_1004\5&16BA8CA7&0&0001`

This establishes **Realtek ALC897**, subsystem **1462:134C**, Windows revision
**1004**. The internal digital microphone is separately enumerated as Intel SST
**8086:AE20**. A Windows registry query found no decisive pin-override verbs.

AppleALC 1.9.8's pinned ALC897 source confirms codec 0x0897 and supports layout
**21**, so the initial test retains the existing layout 21. This is a supported
layout, **not yet a measured match for the laptop's pin topology**. Do not apply
the older ALC269/GF63 layout-69 inference from handoff63 to this codec.

The installed candidate upgrades **AppleALC to 1.9.8** and adds **SimpleHDA 1.0.1**
immediately after it, with Lilu first and DisableLinkeditJettison retained true.
Speakers/headphones and jack behavior need real testing. The SST internal mic
is a separate support problem; analog HDA restoration does not establish it.

## Live EFI backup and baseline correction

Backed up and hash-verified **52 current EFI files** on both machines before
installation. Private/remote backup: **efi-before-peripherals-20261116T062304967Z.zip**,
SHA-256 **82722a5facbf59a8f51fe5ecac00aa3513daab35f4be0b37455492fbe39f21e0**.
Additional host Downloads copy: **Windowsnt-EFI-before-peripherals-20261116.zip**.

The preliminary candidate's strict baseline guard caught three files omitted
from its reconstructed 49-file baseline. All other files matched exactly:

- `BOOT/.contentVisibility`, content **Disabled**, hiding recursive bootstrap.
- `OC/config.plist.before-menu-20261115`.
- `OC/config.plist.before-rhub-20261115`.

All three were preserved byte-for-byte in the final candidate and baseline.
Nothing was deleted to make the guard pass. `build-alc897-peripheral-candidate.py`
records that explicit correction and the measured audio selection.

## Peripheral installation completed

Host/private package: **Windowsnt-Peripherals-ALC897-20261116.zip**; also copied
to **C:\Users\Kentl\Downloads**.

- Package SHA-256: **11f75e40b593a26f87e0822554e4ebb349efaae73407758049ee6267f1b69555**.
- **22 enabled Kernel/Add entries**, **78 EFI files**.
- New active config SHA-256:
  **125b972e83a931a2785d99349db846533482d34d6613abfc4f7344138d962322**.
- OpenCore 1.0.7 validation, dependency order, x86_64 checks and one enabled
  VoodooInput passed before deployment.
- Installed at **2026-11-16T06:25:28Z** using the tested backup/rollback installer.
- Original live EFI retained on OPENCORE as
  **EFI.peripherals-before-20261116T062526743Z**.
- Tools/app image staged under
  **RecoveryTools/Peripherals-20261116T062526743Z**.
- Independent subsequent readback rechecked all **78 live EFI hashes** and the
  active config. Installation succeeded; actual device functionality is still
  awaiting the first boot and tests.

Configured groups: AX201 Wi-Fi, matched Tiger Lake touchpad, Intel Bluetooth
2.5.0 pair plus BlueToolFixup, VirtualSMC/sensor/battery 1.3.8 set, BrightnessKeys,
and ALC897 audio restoration. Optional CPUFriend/TSC/hibernation/EC/USB-map helpers
are not enabled. The custom Intel/NVIDIA GPU kext is still not enabled.

Installation logs: private **peripheral-install-ALC897.stdout.txt** / `.stderr.txt`.
The JSON result is also saved on the laptop in its repair Downloads folder.

## Short post-boot helpers staged and verified

Root files on the OpenCore volume:

- **wifi.sh** → the exact installed Tools/wifi.sh, which installs/opens HeliPort
  as the logged-in user. After mounting the EFI volume:
  `sh /Volumes/OPENCORE/wifi.sh` (no sudo on this app launcher).
- **hardware.sh** → the exact installed read-only hardware collector. It saves
  a new Desktop ZIP. `sh /Volumes/OPENCORE/hardware.sh`.
- **access.sh** → explicit local maintenance-SSH setup, **not executed yet**.
  Intended command: `sudo sh /Volumes/OPENCORE/access.sh` from the new account.
  It binds to 25G342, Intel 9A68 and kenny UID 501, preserves authorized keys
  while adding the known maintenance public key, generates only missing SSH
  host keys, enables Apple's built-in SSH launchd service, and prints addresses
  plus the host-key fingerprint. The key permits LAN/loopback source addresses.

All three root helpers were hash-checked after installation and passed native
shell syntax. Their exact sources are private `wifi-launcher.sh`,
`hardware-launcher.sh`, and `macos-access.sh`. Normal macOS SSH remains
unestablished until the user invokes access.sh. Verify/pin the displayed macOS
host key in a separate known-host file; preserve the Windows host pin.

The tools volume is still raw GPT slot **7**. Normal macOS may require
`sudo diskutil mount disk0s7`. Existing **phone.sh** remains for tethering if
needed. Do not assume HeliPort has already joined a network.

## Current boot state

The diagnostic reader's port 18765 was confirmed absent. Selected the verified
UEFI OS firmware entry `{10908a5e-e176-11f1-8f5d-806e6f6e6963}` for **one boot**,
readback passed, and Windows accepted `shutdown /r /t 10`. Permanent order
remains Windows first. The user was told to choose **Windowsn't** and sign in.
Await that boot's result before calling any newly installed device working.
