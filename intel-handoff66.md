# Live macOS access and first hardware attempts — 2026-11-16

Continues `intel-handoff65.md`. The user reached the desktop and connected
AX201 Wi-Fi through HeliPort. Native macOS maintenance SSH now works, with a
separate pinned host key. The user then gave a 15-minute window for touchpad
and Intel graphics work; desktop/Metal acceleration remains unfinished.

## Remote access and measured baseline

Private workspace remains
`C:\Users\Kentl\AppData\Local\Temp\opencode\intel-laptop-20261115`.
`mac-remote.py` uses Git's OpenSSH, the existing maintenance private key, and
`C:\Users\Kentl\.ssh\intel-laptop-macos.known_hosts` for kenny@192.168.0.180.
The displayed and pinned ED25519 fingerprint is
`SHA256:RG/zG3EYEGFd44ZagAHqU+f8RFMxl6OfrzO3vJKLEj4`.
Windows' built-in ssh-keyscan failed on the server's KEX; Git's version worked.
Keep the Windows host pin separate. Development-PC Mullvad stayed enabled.

`Intel-hardware-20261116T014308Z.zip`, SHA256
`5d2f99af8b8a4f4e31cb97dcad836b7e51f070f4bb4846ab3ac567e1579707af`,
contains the first live report: 40 file hashes verified, all 19 collection
commands succeeded. Extracted under `macos-live-20261116T014308Z`.

- Wi-Fi carries SSH and an Apple HTTPS request returned 200.
- Webcam and battery enumerate. Bluetooth reports On; pairing remains untested.
- Audio exposes a headphone output; internal speaker function unverified.
- Display remains 1920x1080, 7 MB, no graphics kext/acceleration reported.
- I2C controller and Tiger Lake GPIO driver attach, but no TPD0 child or HID
  endpoint initially exists. Touchpad is not working by user report.
- EFI is writable as kenny; noninteractive sudo is unavailable. Native Python
  is not installed (the /usr/bin/python3 stub exists). Host-side Python drives
  the read-only capture commands through pinned SSH instead.

## Touchpad diagnosis and patch attempts

Agent-produced `touchpad-bringup-20261116/SSDT-TPDIAG.aml` exposes read-only
firmware properties on TPDG. It successfully measured:

`SDS0=1`, **`I2C0.I2CN=0`**, `TPDT=5`, `TPDB=0x15`, `TPDH=1`, `TPDM=0`,
`TPDS=1`, `IM00=1`, `OSYS=1000`; all other SDS values zero. All TPD0 status
values and cached address/descriptor fields were zero. This directly proves
the intended bus selection was not copied into the cached I2CN used by _STA.

`SSDT-TPFIX.aml` (191 bytes, SHA256
`1a483ffe33bfec9046ee24dddd9876f6b091640383a615279dfed57cdffbd763`)
wraps the original I2C0.TPD0 status method: on Darwin, copy SDS0 into I2CN,
then return the renamed original XSTA. Original _INI/resources are retained.

The first rename used an OpenCore ACPI Base path. The live boot log explicitly
reports **failed to find base**. Consequently the replacement SSDT collided
with original _STA (AE_ALREADY_EXISTS) and the touchpad remained absent.

`apply-tpfix-byte-match.py` corrected this to the first exact 29-byte status
method in the measured DSDT: empty Base, Count=1, Skip=0, Limit=0, DSDT length
372912 and OEM table ID MEGABOOK. The source DSDT SHA256 is
`470c9e7dec1581c7b241c340bea08afcdf23c7ccdf9368e84dfd2c7abf2c6dc7`.
Four signatures exist; the first at 0x45b65 lies in I2C0.TPD0 and only its
underscore at 0x45b67 changes. This revision awaits a boot at this checkpoint.

## Intel loader attempts

The original verified native binary was first installed with its Info.plist
restricted to the IntelGtBringup personality, and `iggt-bringup=1` appended.
No other custom GPU personality was enabled. OpenCore rejected it because
**IOGraphicsFamily is absent from the boot collection**. Its executable is
also absent from the live system's loose kext directory.

`link-gt-only.py` relinked the six existing Intel GT object files in the VM,
omitting framebuffer code and its IOGraphicsFamily dependency. Exact 25G342
KDK symbol resolution passed. Private archive `gt-only-20261116/gt-only.tar.gz`:

- Archive SHA256: `6340e7488610e9270e721120d2da9e86a3bfa9980be4af434ca6a6de8906901e`.
- Binary SHA256: `1f03493507ae0c53050f2e7b4647dd48f094bf135dbf13d0349c8da915829080`.
- Info SHA256: `a6e36b8f1bf044bbee265359bfaf80084070a01e6e08e50b23e4e3d20146bf0b`.

The second boot still reports injection **Invalid Parameter**, before any
local-relocation line. No IntelGtBringup service is present. A focused agent
is diagnosing the native module glue/loader issue; do not call stage 1 passed.

Read-only captures `live-intel-stage1-20261116T015357Z` and
`live-intel-stage1-20261116T015732Z` both classify **INCOMPLETE**, no driver child.
`capture-live-bringup.py` reuses tools/iggt-capture.py with an SSH command runner.

## Recovery and active configuration

- Full EFI backup on laptop: `/Users/kenny/first-intel-boot-20261116/EFI-before.tar.gz`,
  SHA256 `294076d3054eb9e472a6eafe1a37e89108914313314341e0df9c29023142d233`.
- Known peripheral-only config also retained in
  `/Volumes/OPENCORE/EFI/OC/config.before-intel-stage1.plist` (SHA256 125b972e…).
- Previous whole native bundle retained as
  `/Volumes/OPENCORE/EFI/OC/Kexts/NV3050Probe.kext.full-before-gt`.
- Active config after correcting the ACPI byte match:
  `837ab4e406779f11f8185688d4a0522439551d68216ada04e546f87f4c0546ff`.
- No disk formatting or partition changes. Native stage remains 1. All
  candidate configurations passed OpenCore 1.0.7 validation and readback.
- `osascript -e 'tell application "System Events" to restart'` works through
  SSH. User selects F11 → UEFI OS → Windowsn't and reconnects HeliPort.

Other captured ACPI errors include firmware xh_thdd4 referring to absent
XHCI.RHUB.HS09, and EC/BAT1/LID operation-region handlers. These are recorded
in `acpi-full-before-bytefix.txt`; they were not changed in this attempt.
