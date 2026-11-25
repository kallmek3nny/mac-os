# Setup Assistant reached; peripheral support preparation — 2026-11-16

Continues `intel-handoff62.md`. The user confirmed **Setup Assistant is running**
but at roughly 2 FPS. They are finishing local-account setup and explicitly asked
to prioritize touchpad, Wi-Fi, audio and other ordinary peripherals meanwhile.
The low frame rate is consistent with the current unaccelerated framebuffer;
custom Intel/NVIDIA kexts remain disabled and GPU acceleration is unverified.

Keep the development PC's Mullvad connected. Installed system is **26.7.3 /
25G342**, not the preserved **26.6.2 / 25G83** Recovery image. Current working EFI
config remains SHA-256
`de02efc6d3f3a96e7ba65b6fe84e9ac4b7d5a2eb12afec066cded0174598526e`.
No new peripheral kexts have been installed on the laptop yet.

## Measured hardware / existing support

- Intel AX201 Wi-Fi **8086:43F0**, subsystem **8086:0074**.
- Intel Bluetooth **8087:0026**, observed on Windows USB port 14. Do not assume
  that port number directly equals a final macOS USB-map name.
- Active I2C controller **8086:43E8**, `\_SB.PC00.I2C0`, PCI 00:15.0.
  Windows touchpad HID is **PNP0C50**. Exact vendor/active ACPI child is not yet
  captured from the installed OS.
- Audio controller **8086:43C8**, PCI 00:1f.3 / `HDAS`. The analog HDA codec is
  **not identified**. Existing config injects layout **21**, with no evidence
  yet that it is the right layout. This is not a codec ID.
- Existing EFI: Lilu 1.7.2, WhateverGreen 1.7.0, VirtualSMC/sensor/battery 1.3.7,
  AppleALC 1.9.7, NVMeFix 1.1.3, VoodooPS2Controller 2.3.7 with keyboard plugin,
  RealtekRTL8111 3.0.4. PS/2 keyboard and RHUB-fixed USB input already work.

## Private prepared packages

All paths below are inside host
`C:\Users\Kentl\AppData\Local\Temp\opencode\intel-laptop-20261115`.

### Wi-Fi / Bluetooth

Worker **ses_e1e385845ffe4AxgA4FnlvvBYX**, directory **wireless-20261116**.
Initial preparation completed; a native Bluetooth build is now active in the
same child session.

- `WiFi-AX201-Tahoe-test-kit.zip`: official standalone **itlwm 2.3.0** plus
  **HeliPort 1.5.0**, and a Darwin-25-only OpenCore merge fragment.
- 43F0 and subsystem 0074 are explicitly supported in the source. The ordinary
  itlwm path uses IOEthernet; there is no official AirportItlwm Tahoe release.
- Publisher example network profiles were removed from the staged plist;
  remaining properties / executable are verified. No credentials embedded.
- Official **IntelBluetoothFirmware 2.4.0** and **BlueToolFixup 2.7.2** staged.
- Stable **IntelBTPatcher 2.4.0 must not be used for this Tahoe setup**: the
  compiled guard stops at Darwin 23, and it lacks the newer descriptor prepare/
  complete fix. Official development source **a414375505fa3b014be32f8fca31b5bbfdf9f10f**
  admits Darwin 25 and has that fix. Worker is building it in a new private
  `/Users/kenny/intel-bluetooth-peripheral-20261116` VM directory.
- Bluetooth entries remain disabled until that build is complete. Required
  additional NVRAM data / ordering are in the worker's `INTEGRATION.md`.

### Touchpad

Parent staged official VoodooI2C **2.9.1** in **touchpad-20261116**, SHA-256
`368e5eb60794583c340764813bd7e8244e94d3d3c06ea5b67034addd539487f4`.
All binary slices were checked, but the stable core's actual IOPCIMatch lacks
43E8. Its Lake class only lists Comet/Ice Lake IDs. **Do not deploy this stable
package unchanged or blindly add/spoof the PCI ID.** Upstream master also changes
power-management code and introduces explicit later-generation personalities.

Worker **ses_e1e34fc2bffeeCq9IjXymctzRt** completed a matching build package in
**touchpad-current-20261116**, using the source-linked Dortania CI artifact for
upstream **0271bbddda610fdbb553a37a7edf061054d1ff20**, built November 10.
Its actual personality matches 43E8 and its GPIO plugin implements INT34C6 and
INT34C5. The bundled Input/Services/GPIO/core/HID dependency order and x86_64
code were checked; all release dSYMs match. No VM build was needed.

Minimal candidate archive SHA-256:
`67499dc07dce8c17c0712d242b1dbc2fd8765c4ab0040dc50628e0146ab1c428`.
Use its merge fragment, which scopes `force-polling` data to I2C0; valid APIC
interrupts can still take precedence in the driver. There must be exactly one
enabled VoodooInput, preserving the working PS/2 keyboard-only arrangement.

The complete ASL is **acpi-analysis/individual/DSDT.dsl**. The other top-level
DSDT disassembly is incomplete for this purpose. Relevant complete-ASL regions:

- I2C0 device around 20838; TPD0 around 60690; GPIO around 20294.
- TPD0 has dynamic HID/CID PNP0C50 and status gated by TPDT / I2CN.
- TPD0 `_CRS` returns only its interrupt descriptor when OSYS < 0x07DC; newer
  OSYS returns an I2C resource plus GPIO/APIC descriptor.
- `_SB.PC00._INI` around 23641 derives OSYS from Windows `_OSI` queries. No XOSI
  patch is currently installed. The newer driver can also use TPD0's TP7G `_DSM`
  resource path, so the older-OS `_CRS` branch alone does not establish that an
  XOSI override is needed. No GPIO pin or descriptor address has been guessed.

### Audio

Worker **ses_e1e383ea6ffeWJ3W2LAyKcUtMl** completed review in **audio-20261116**.
Official **AppleALC 1.9.8** is downloaded and x86_64 verified; publisher SHA-256
`d4d36cd2da7863cf7cbfcb0892d45c08457f4f4ddd065a073dd010e46bd63bcb` matched.

Tahoe dropped analog AppleHDA, so an alcid change / AppleALC alone is not the
missing stack. Source-reviewed **SimpleHDA 1.0.1** is an EFI-only candidate,
with Lilu >=1.7.1 and DisableLinkeditJettison (already true). Parent subsequently
downloaded the project's official SimpleHDA archive, verified its published
SHA-256 **f2fc55da290b2f42cfc2b6fc6415d28fdce5d95c9249d0b689470fe8f75f5982**, and
verified its x86_64 bundle / declared dependencies. It remains a candidate,
not a deployed or hardware-proven audio solution. Audit:
`audio-20261116/simplehda-parent-package-audit.json`.

SimpleHDA's payload is publisher-declared AppleHDA 600.2 from KDK **24H23**.
The genuine build-VM 24G830 KDK has the same version string but different
executables; only 94/122 listed resource/file hashes match. The live Sequoia
system has many binaries only in kernel collections (52/122 files match).
Do not substitute those bundles as byte-identical payloads. See the worker's
`SIMPLEHDA-SOURCE-REVIEW.md` and `NEXT-DATA.md` for remaining runtime questions.

If codec **10EC:0269** is measured, upstream layout **69** is a related GF63
9SEXR candidate; it is not confirmed for this 11UC. Existing layout 21 is also
unvalidated. A Windows HDAUDIO/INTELAUDIO hardware-ID collector is prepared if
macOS cannot expose the codec. The internal mic may use Intel SST/DMIC rather
than analog HDA; the captured NHLT does not settle that.

## Parent hardware collector / next deployment step

### Additional laptop helpers requested by the user

Prepared **extras-20261116** from official releases and pinned source snapshots:

- **BrightnessKeys 1.0.3**, source 36820d11327f8aee859997c19f46e24d854ddee7;
  archive SHA-256 `c9a80f6275e39c18886087a70ba0fe615ce45f83b7afa254b74335f7a92b8544`.
  This is an IOHIKeyboard service using Lilu's device API, not the old
  version-gated Bluetooth plugin case. It handles ACPI brightness events;
  actual panel brightness still depends on the display/backlight path.
- **ECEnabler 1.0.6**, source 29dcde79b51a082ab9816184eb5ccdf3c5115a97;
  archive SHA-256 `e21149519856308c6c4c06e0917aef9e3423ff3e23b6ea77989099f4f2cf0f0a`.
  Source explicitly admits Darwin 25. Wide EC/EC-WMI fields exist in the DSDT,
  but most battery fields are already byte pairs. Keep this optional until
  runtime battery/EC observations show a need.
- **USBToolBox 1.2.0**, source a22ea1ebbd7706da4eaf31b655796dad744c3ca8;
  archive SHA-256 `c315a3a5acfd496dd97d0d19b4fbd1d487103d2fd541c5651583d4c9cebcfe07`.
  Includes UTBDefault for the mapping workflow, plus official Windows tool 0.2
  (ZIP SHA-256 `b528378e4d383b1ac7aa796f22245221343a4ca9ae03443b8bce80c90eaea8af`).
  Tahoe support is marked WIP upstream; a measured UTBMap has not been made.
  The working RHUB workaround remains active and no USB port was disabled.
- **VirtualSMC 1.3.8** maintenance update, source
  b15991dd87e36a102bf159ea56490e3126245590; archive SHA-256
  `2e29a8aaf91b4eb0bcdf5913ed17e70f5cf76531122acd4132eff7813a54de8b`.
  The matched four-bundle update contains VirtualSMC, SMCProcessor,
  SMCSuperIO and SMCBatteryManager. Upstream fixes battery-percentage freezing
  with an initially full battery / weak AC adapter and excessive power-source
  notifications. The laptop still has the working 1.3.7 set; this update is
  prepared, not applied.

The existing NVMeFix 1.1.3 and VoodooPS2Controller 2.3.7 match their latest
official releases checked here. The hardware collector now includes the native
camera profile and optional-helper logs; its updated native shell syntax passes.

Transfer archive copied to host Downloads:
**C:\Users\Kentl\Downloads\Windowsnt-Extras-20261116.zip**.
Size **12025154 bytes**, SHA-256
`66e6e15c53afbd12bfc8080ee4db0cf2355e8b31d8baaa6bee1134ed580737fd`.
ZIP CRCs and all **20 payload-file hashes** passed. The optional helper merge
fragment is disabled by default; it is not a replacement EFI/config. All
executable kexts were verified to contain x86_64. No new peripheral hardware
success is claimed by those package checks.

### Hardware capture and deployment

**peripheral-bundle-20261116/hardware.sh** is a dependency-free read-only macOS
collector: full IOService/ACPI plists, codec/controller/audio nodes, kext list,
Wi-Fi/Bluetooth/USB/power profile, CPU load and relevant log, plus checksums/ZIP.
It completed in the native VM with **17/17 command exits zero** and a valid ZIP.
That smoke test describes the VM, not the laptop.

Native audit: **peripheral-native-audit-20261116T004008Z** (also tar.gz), SHA-256
`490b2685b7880c814c6d21d344c6c1c86242a0164ac8ded96ef02cecb0600520`.
This includes the separate audio collector and **applehda-comparison.json**.

Parent has built **peripheral-candidate-base-20261116** (and matching ZIP), an
offline complete EFI with Wi-Fi plus the matching touchpad stack. All existing
entries and boot/CPU/RHUB/NVRAM settings are preserved; the additions and I2C0
property are merged. It passes OpenCore 1.0.7 ocvalidate, enabled-kext dependency
order, x86_64 checks and single-VoodooInput validation: **17 enabled entries,
65 EFI files**. ZIP SHA-256:
`2ff062bbf1be533ad1edecd6f5ef2c269b8ce0f5eb9aa0442be673d10d3cb92a`.
Its manifest records both the reconstructed working baseline and candidate
hashes; a live baseline comparison is required before installation.

Await completion of the private Bluetooth build and the user reaching the
desktop. Merge only verified needed bundles into a backed-up copy of the
working EFI, preserve CPU/RHUB/keyboard boot support, check dependency order and
matching ocvalidate, then obtain real peripheral results. Existing Windows
administrator SSH remains the proven deployment route if a Windows visit is
needed; normal macOS SSH has not yet been established. The prepared peripheral
EFI candidate has not been applied or claimed working yet.

The GPU-driver code checkpoint remains the fully validated
native-20261115T232051Z artifact from `intel-handoff60.md` (114 C++ suites,
1818 Python tests with 31 skips, 464 register checks, native/KDK checks).
