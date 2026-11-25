# Recovery boots; USB hub enumeration attempt — 2026-11-15

Continues `intel-handoff57.md`. Keep the development PC's **Mullvad connected**.
Use the verified Windows SSH key and private work directory described in
`intel-handoff56.md`; no VPN setting has been changed.

## Real recovery boot reached

The corrected picker visibly showed **macOS 26.6.2 Recovery (dmg)**. The user
selected it and reached the Recovery utilities window. The built-in PS/2
keyboard works for Tab and text entry; the USB mouse pointer does not move.
Ctrl-F2/Fn-Ctrl-F2 did not open the menu bar.

**Windows key + Shift + T opens Terminal directly.** This was verified from the
actual recovery image's Recovery Springboard `Utilities.plist` (Terminal key
equivalent T, Command+Shift mask), then worked on the laptop. The user confirmed
Terminal input. `diskutil list` confirmed OPENCORE at **disk0s7**. Commands used:

```sh
diskutil mount disk0s7
sh /Volumes/OPENCORE/phone.sh
```

TetherKit ran in Recovery, passed its platform/feth/BPF/sysctl preflight and
reported no RNDIS device. The phone showed a charging-connection warning.
`ioreg -p IOUSB -w0` showed only the XHCI/TXHC controllers, with no USB devices.
This is not GPU acceleration evidence; the custom GPU kext is still not loaded.

## Captured macOS and Windows evidence

The user returned via **F11 → Windows Boot Manager**. Windows again reports
the real MSI model (rather than the SMBIOS spoof from chainloading Windows).

Private capture: `capture-20261115T212542160Z.zip` under the host work directory.
SHA-256: `2a5e307920cbc5ba5de5dc1ed5bb71162acc97d9660b9c3413534b60b0240a56`.
**104 files verified, none omitted.** Its RecoveryTools/results folder contains
the macOS collector output and phone-launcher logs. The separately requested
root `usb.txt` was empty; the reason is unconfirmed. The existing PCI plist
nevertheless includes both USB controllers and driver properties:

- 8086:43ed, **0:20:0**, `IOACPIPlane:/_SB/PC00@0/XHCI@140000`.
- 8086:9a17, **0:13:0**, `IOACPIPlane:/_SB/PC00@0/TXHC@d0000`.
- Both match Apple's generic AppleUSBXHCIPCI. Each reports power state 0,
  zero I/O count, and 100% time in the off state during the capture.
- The 128 KiB dmesg buffer contains late Skywalk traffic rather than USB startup.
  The unified-log command returned 65 in Recovery.

Windows sees the working **Logitech 046d:c52f** receiver on PCH port **1**,
webcam **5986:211b** on port **10**, and Bluetooth **8087:0026** on port **14**.
The parent/root-hub paths tie all three to **PC00.XHCI.RHUB**, not TXHC.
No Samsung phone was present in the Windows snapshots. The user was asked to
keep it connected to the laptop and unlocked; that remains a separate fact to
verify rather than assuming every cable/phone path is healthy.

## Windows native USB dump

Read-only collector prepared in private `usb-review/` by worker
`ses_e1ee48946ffeFM19l0sC7pOTR9`. Its original native `usbdump.exe` is extracted
from official USBToolBox 0.2; SHA-256
`f5a601ddd1e6ecf54684f038ddbfb84d3e8cb7abfc9a038e9e46d183e2a2ac7e`.
Source review found query/GET operations, with no reset or device configuration.

Laptop capture is private `usb-review/laptop-capture.zip`, SHA-256
`6f427b117f3e420ef64e2bee80f9eef3bc688f4d79199706fbc6e136cbee006e`.
Native/WMI both exited 0. **Read raw `usbdump.json`**, not its v1 wrapper's
`capture.json.usbdump`: a PowerShell array bug wrapped two controllers together
and misreported their combined counts. The worker has now fixed this in v2 using
saved-file replay only; it did not access the laptop or modify EFI.

Corrected replay: private `usb-review/laptop-capture-v2-replay/capture.json`.
V2 archive: `usb-review/usb-collector-v2.zip`, 212719 bytes, SHA-256
`966b2039a2db54dca6aba0085dfa8d6b0ca064d92d80f09e764cebe9fae9affd`.
Windows PowerShell 5.1 passed five zero/one/two-controller/nested-array cases.
The corrected report retains only the genuine multi-companion limitations on
ports 5/21, so its exit is still 2. Original captures and v1 package are intact.
V2 has not yet been deployed for another laptop capture; no worker remains active.

Raw facts:

- PCH: **24/24 logical ports captured**. 1↔17, 4↔20 and 8↔24 are reported
  USB2/USB3 companion pairs; 5↔21 is Type-C with multiple companions flagged.
- TXHC: **5/5 ports captured**, no attached device in this snapshot.
- Stock backend captures companion index 0 only; Type-C's remaining companion
  relationship is unmeasured. Connector flags are not a physical port audit.
- No complete USB port-map kext has been generated or installed.

## ACPI analysis and installed workaround

The real DSDT/SSDTs were decompiled in the build VM using MaciASL 1.6.5's
iasl-stable **20200925**, downloaded from Acidanthera. Private `acpi-analysis`
contains provenance and decompiled tables. Combined namespace disassembly hit
duplicate-name errors; individual decompilation of all **11 tables passed**.

The DSDT defines **\_SB.PC00.XHCI.RHUB** without an `_STA`. SSDT-7 defines port
capabilities. The TXHC hub is separately declared in SSDT-4. The selected fix is
the documented Dortania **SSDT-RHUB** enumeration workaround, scoped only to the
PCH hub used by the receiver/webcam/Bluetooth. It returns 0 for Darwin and 0x0F
for other OS names. It performs no direct register or power-resource writes.

Reference: `https://dortania.github.io/OpenCore-Post-Install/usb/manual/manual.html`
and its linked Getting-Started-With-ACPI SSDT-RHUB source. This is a focused
hardware test candidate, not proof that RHUB was the sole cause of the off state.

**Installed and hash-verified at 21:33:33 UTC**:

- `EFI/OC/ACPI/SSDT-RHUB-TGL.aml`, **108 bytes**, compiler/decompiler checks passed
  with zero warnings; ACPI length/checksum verified. SHA-256:
  `21efc2242d5ae73ca5d13fd74160a0b695c49e5bd8e599d98d6a4238fc6a1fc4`.
- Config adds that ACPI entry and `msgbuf=1048576` for a larger diagnostic ring.
  Matching ocvalidate passes; kernel/Booter/device-property settings retained.
  New config SHA-256:
  `de02efc6d3f3a96e7ba65b6fe84e9ac4b7d5a2eb12afec066cded0174598526e`.
- `collect-recovery.sh` now also captures the full USB plane, USB controller
  properties, and loaded kexts. SHA-256:
  `92ef51955bc32f9fe3f4d5267036be45e50ff573d85464b48d657b078fd3f38c`.
- `phone.sh` invokes the collector before tether setup, retaining earlier USB
  evidence. SHA-256:
  `4461ebf2ef669d51a43e0d5d46ec31379f37a5a93003214a94bf64b528083e45`.
- Both changed shell scripts pass native macOS shell syntax checks.

Private `prepare-usb-rhub.py` / `apply-usb-rhub.ps1` record preparation/deployment.
Backups are in the laptop repair directory's `usb-rhub-20261115/before`, with an
additional `EFI/OC/config.plist.before-rhub-20261115`. Menu timeout remains 0;
the recovery label and hidden recursive bootstrap remain as in handoff57.

Next: have the user boot **F11 → UEFI OS → macOS 26.6.2 Recovery**, test the mouse
first, then the phone. No new reboot/BootNext command has been issued in this
USB attempt. Crew repair card remains **t-5ab4f6**.
