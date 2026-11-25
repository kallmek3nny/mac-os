# Peripheral bundle assembled; exact Tahoe KDK — 2026-11-16

Continues `intel-handoff63.md`. The user is still working through slow Setup
Assistant and asked us to keep preparing drivers. **No new peripheral EFI has
been installed on the laptop yet.** All preparation workers and host jobs below
are finished. Development PC Mullvad remains required.

## Ready transfer bundle

**C:\Users\Kentl\Downloads\Windowsnt-Peripherals-20261116.zip**

- Size: **56998585 bytes**.
- SHA-256: **ffd80d063a28da13adc0856deb43362d1f6978281129bbfdb57b29709b06ff67**.
- Private source folder: `Windowsnt-Peripherals-20261116` under the established
  host `intel-laptop-20261115` workspace.
- Complete candidate: **21 enabled Kernel/Add entries**, **73 EFI files**.
- Candidate config SHA-256:
  `0047ef845a861f0f9bd9e38f4dc534785c393d308a7ba5c8abd67dc8e8c0a7ae`.
- Expected working config SHA-256:
  `de02efc6d3f3a96e7ba65b6fe84e9ac4b7d5a2eb12afec066cded0174598526e`.
- Archive CRCs and all EFI/additional-file hashes verified. OpenCore **1.0.7
  ocvalidate**, enabled dependency order, x86_64 checks and exactly one enabled
  VoodooInput all pass.

Configured additions/updates in this candidate:

1. AX201 **itlwm 2.3.0**, with **HeliPort 1.5.0** supplied separately.
2. Source-matched Tiger Lake **VoodooI2C 0271bbd** HID stack and I2C0-scoped
   GPIO bypass/polling property. The actual mode must still be observed.
3. Native **IntelBluetoothFirmware + IntelBTPatcher 2.5.0**, plus official
   **BlueToolFixup 2.7.2** and its two documented Bluetooth NVRAM values.
4. Matched **VirtualSMC / SMCProcessor / SMCSuperIO / SMCBatteryManager 1.3.8**.
5. **BrightnessKeys 1.0.3** for ACPI hotkey handling. It does not provide the
   missing graphics/backlight implementation by itself.

The working CPU/USB/PS2 boot configuration is carried forward. AppleALC's
existing layout remains 21 until a codec is measured. **Optional/Audio** holds
AppleALC 1.9.8 and SimpleHDA 1.0.1, not enabled in the candidate. Optional EC/USB
and power helpers are separate archives rather than blindly activated entries.

## Bluetooth build completed

Worker **ses_e1e385845ffe4AxgA4FnlvvBYX** compiled the matched pair from official
development source **a414375505fa3b014be32f8fca31b5bbfdf9f10f** using Apple clang
17/CLT in a private VM directory. No full Xcode installation was required.

- Private `wireless-20261116/staged/bluetooth/Kexts` contains the final three
  Bluetooth bundles.
- Standalone kit SHA-256:
  `d2a160341bbb610f536d88a8c82010df1d5804c1cd23e4031dbd566847d51b53`.
- Logs/provenance: `wireless-20261116/vm-build/native-evidence/attempt-03`.
- Native startup metadata admits Darwin 25, and the current USB descriptor
  prepare/complete fix is present. The paired source firmware uploader matches
  USB **8087:0026**. Wi-Fi files were verified unchanged.
- Actual firmware upload, pairing, BLE and sleep/wake remain untested.

## Installer and user tools prepared

Private **install-peripheral-candidate.ps1** takes a package path and exact
archive SHA-256. It binds to the verified MSI computer/disk/OpenCore GUID,
checks every working baseline and candidate file, stages a new EFI, retains the
old EFI, and restores it on swap/post-swap verification failure. It also copies
the user tools/app image into a new RecoveryTools subdirectory. It does not
reboot. Its five executable filesystem tests passed:

- successful transaction;
- changed live baseline preserved;
- damaged candidate refused;
- injected rename failure restores the old tree;
- injected post-move corruption restores the old tree.

Test artifacts: host OpenCode temp directory
`peripheral-installer-selftest-96709d15c60246129fc80c854c3e3ad1`.
The live baseline still needs checking when Windows deployment access is next
available. Do not overwrite unfamiliar extra EFI files if that guard fails.

The final package has `Tools/wifi.sh` to copy/open the verified HeliPort app in
the logged-in macOS user's Applications folder. Existing app copies are kept.
It checks the DMG hash and bundle ID; network credentials are entered in HeliPort.
`Tools/hardware.sh` captures current peripheral state, CPU features, power
assertions and camera profile, with a new Desktop ZIP. The original collector
passed a 17-command VM smoke test; later read-only fields were added and syntax
checks pass. The Windows codec collector is included for the exact audio ID.

## Optional power/wake packages

**C:\Users\Kentl\Downloads\Windowsnt-Power-Helpers-20261116.zip**, 52845 bytes,
SHA-256 **1b06b1c0125ea24e631289fce92f99f9deae159af9bd2682e4205e90a81d255f**.
The same archive is inside the main bundle's Optional folder.

- CPUFriend **1.3.0**, source 6a2d0124f8a102212cccdd4cfc89b7369126b627;
  release hash `37645d960f0b3c958cfd0a8a041160532267ec535c4979897123df89c7dbdcde`.
  No guessed CPUFriendDataProvider was generated.
- CpuTscSync **1.1.2**, source 92f2ee5fb063b822962fbe6a1288b9dbcd070e99;
  release hash `bc289f780c52015ae788827b3db8e6c2ab9f512992b3a157a4a5c15df1eb4ed3`.
  Prepared for a measured TSC/wake issue, not enabled by default.
- HibernationFixup **1.5.4**, source 99c056dc92690f49f458ded1d1ccec51d6ee97c9;
  release hash `89f50c5118e664d981d36b8f2b61e02c91ee6f33a7dfb089be890a4231e3b8ae`.
  Hibernate/resume settings have not been changed.

All three have x86_64 binaries and upstream macOS 26 support in their release
notes. Hardware use still needs a suitable power profile / specific symptom.
The earlier general extras archive from handoff63 remains available too.

## Exact installed-build KDK and symbol checks

The **26.7.3 / 25G342** KDK was obtained from the source-indexed Dortania mirror.
Its **1181028172-byte** DMG matches SHA-256
`219f27c7e039b6ab3426496e0d5852d55a31d00b3d3984d855cba04377c5dba0`.
`hdiutil` checksums passed and `pkgutil --check-signature` reports **signed Apple
Software**, chaining Software Update → Apple Software Update CA → Apple Root CA.
It is privately expanded, not installed over the build VM's system/KDK:

`/Users/kenny/nv3050-target-deps-25G342/expanded/KDK.pkg/Payload/System/Library/Extensions`

The custom native **NV3050Probe.kext** from native-20261115T232051Z passes
symbol resolution against this exact target repository (IOGraphicsFamily 600.0,
IOKit/libkern/mach KPIs 25.6). This adds target symbol evidence; it is still not
loaded on the laptop and does not establish GPU execution.

For the peripheral set, a flat repository of only enabled bundles was used,
with private x86_64 analyzer copies to avoid testing unused i386 slices.
The 24 scans (21 enabled, custom GPU bundle, two optional audio bundles) yielded
**11 direct zero-exit checks**. The other 13 report only `_RESERVED...` C++ ABI
vtable slots; Lilu additionally reports private-KPI duplicate definitions.
These include the already-used Lilu/VirtualSMC/AppleALC builds, so do not treat
raw legacy-tool exits as proof those drivers cannot load, nor as unconditional
passes. Apple XNU's kxld recognizes `_RESERVED` symbols as padding slots; actual
target loader/vtable reconciliation and device behavior remain runtime checks.
No ordinary missing API symbol was reported by the completed scans.

Raw and assessed reports are inside the delivered `Validation` directory and
private **target-symbols-20261116T005853Z-attempt-02**. Every analyzed enabled
source-binary hash was checked against the delivered candidate. The first scan
was only a tool invocation failure: kextlibs advertises `-arch` but rejects
both `-arch` and `--arch`; the corrected run used x86_64-only private copies
and supported double-dash options. Original failure logs are retained.

## Next action

Await the user finishing Setup Assistant. Use a current hardware report or one
native Windows visit to capture the real audio codec and verify the live EFI
baseline, then deploy the selected candidate with the prepared backup/rollback
installer and test actual Wi-Fi, touchpad, Bluetooth and audio behavior.
Do not confuse this ready test bundle with installed or functioning peripherals.

The existing custom GPU checkpoint remains 114 C++ suites / 1818 Python tests
(31 skipped) / 464 register checks, with native compilation and now exact
25G342 symbol compatibility. No graphics acceleration is active yet.
