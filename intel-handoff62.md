# Installer success proven from APFS logs — 2026-11-16

Continues `intel-handoff61.md`. User reported verbose white text followed by a
return to Windows and requested logs. **The last installer boot succeeded.**
The next OpenCore choice is **Windowsn't**, not the removed installer entry.
The first normal macOS boot reached template migration. User-facing Setup
Assistant / desktop is still awaiting confirmation.

## Subsequent normal boot reached template migration

The user selected Windowsn't and returned to Windows again. The new 220-file
capture `capture-20261116T052448083Z.zip` is verified, SHA-256
`e0aa49ffe34d6e2e52e56116e4bc424819e9ecf5c7bc1c3faea0d6c6679dd6f4`.
OpenCore's `opencore-2026-11-16-002146.txt` confirms it selected **Windowsn't**
and loaded the normal CoreServices bootloader, kernel cache, and root hash.
No saved panic was found. The NVRAM boot order is still Windows first.

The read-only APFS bridge was rerun successfully using its revised exclusive
listener/token shutdown. New archive `installer-logs-20261116T002510Z.tar.gz`,
SHA-256 `45a411b6277dd693e90f114de6d5e099f1f3adf6e9e7a42ef748186b1fb36ab8`,
contains nine verified files (646554 bytes). Data now has the normal system
directory layout and `/private/var/log/install.log`. That log explicitly says:

- 00:23:45: **Done with Phase "Template Migration"**.
- 00:23:45: **Triggering reboot**, then **Waiting for reboot**.
- The matching shutdown log records SIGTERM and all buffers flushed.

Thus the first normal boot reached user-space template migration and requested
another planned restart. It was not the same failed boot repeating. User-facing
Setup Assistant/desktop is still unobserved. All five diagnostic mounts were
unmounted, the VM image ejected, and the Windows loopback listener was absent at
explicit readback, validating the new graceful collector cleanup.

Selected only the one-time UEFI OS bootsequence again (normal Windows-first
order was retained), verified it, and Windows accepted another scheduled restart.
The user is instructed to choose **Windowsn't** again for remaining setup.

## What the logs establish

Pulled and verified all 219 files in private archive
`capture-20261116T051635157Z.zip`, SHA-256
`55ea79ee21e40365f2568f95782a2e989a7c949d5076493a48922df6310ca81c`.

The new OpenCore logs are `opencore-2026-11-16-000215.txt` and
`opencore-2026-11-16-001334.txt`. Both correctly select macOS Installer and
load the kernel cache / injected kexts successfully. The second uses Preboot's
`com.apple.installer` path, beyond the earlier Locked Files staging path.
They end at EXITBS as expected for firmware-level logging. The root-hash
not-found lines there did not establish the failure the user suspected.

Selected Apple NVRAM variables were read without modification. No panic-info
record was present. The saved Apple boot target points to the normal loader in
Preboot, volume UUID **65EE3369-CE88-4437-BC26-DC6E476CE983**, beneath volume-group
directory **14616309-935B-4CE9-A4CA-7921902A57B4**. Snapshot:
private `installer-nvram-20261116T051731930385Z`.

## Direct, read-only APFS log retrieval while laptop stayed in Windows

The private collector opened **only read access** to the verified APFS partition
on PhysicalDrive0 (offset 367991455744, bytes 101407784960). It verifies primary
GPT CRC, exact partition GUID/type/range, NXSB size and container UUID before
serving bounded ranges on localhost. Two pinned SSH connections carried those
ranges to the build VM; no LAN listener or firewall/VPN change was needed.

The VM attached the raw HTTP image with `hdiutil -readonly -nomount`, matched
container UUID **F81D7630-B018-4F1A-A715-EBEF32854A08**, and mounted only its
Data/Preboot/Recovery/System/Update volumes read-only. Saved volume-info plists
all explicitly report **Writable = false**. All five unmounted successfully
and the temporary disk image was ejected.

Seven files (605809 bytes) were retrieved and individually hash-verified:
private `installer-logs-20261116T001927Z.tar.gz`, SHA-256
`8fe7285cfcf6b38d59862df78a37500bc03113322c33327a9975a9374fef3c18`.
The expanded files and collection metadata are in the same-named private folder.

Key evidence:

- `install-log-latest.log` ends at 00:11:35 with **Install Succeeded**.
- `patchd-1794788022.log` validates the system root hash, seals the system volume
  (exit 0), creates the root snapshot (result 0), and reports **Bless returned
  success** at 00:15:20.
- It then records **ota-result = success**, followed by
  **CHECKPOINT FINISHED-ENGINES:(SUCCESS)** at 00:15:25. Windows booted about
  28 seconds later. This is a successful installer transition, not evidence of
  a kernel crash.
- Preboot now contains the normal CoreServices `boot.efi` (723512 bytes) and
  `usr/standalone/OS.dmg.root_hash` (229 bytes). The earlier
  `com.apple.installer/boot.efi` and its kernel cache are absent after cleanup.
- Installed SystemVersion.plist is **macOS 26.7.3 / 25G342**. The original
  Recovery image is still 26.6.2; internet installation selected a newer OS.
- System APFS UUID is **D6442BA2-E17A-4BA2-87AC-DF31366EA6BA**; Data UUID is
  **14616309-935B-4CE9-A4CA-7921902A57B4**. Both remain in the known container.

Private helper sources: `serve-apfs-readonly.py`, `inspect-apfs-over-ssh.py`,
`collect-mapped-install-logs.py`, and `read-installer-nvram.py` under the host
`intel-laptop-20261115` work directory. The first HTTP-server revision survived
SSH termination; both exact script-owned listener PIDs (17552, 10524) were
explicitly stopped after the VM had ejected the image, and port 18765 was
verified free before reboot. The private source now adds exclusive Windows
binding and per-run token shutdown, with scoped PID cleanup fallback. Those
cleanup revisions are syntax-checked, not yet re-executed on a live APFS read.

## Boot order and next user action

Despite the earlier temporary change, firmware BootOrder was again **0003,0004**
(Windows first, UEFI OS second). The source of that reordering is not isolated.
The OpenCore config hash remains the RHUB version; no boot quirk/kext change was
needed to explain this installer transition.

After diagnostic cleanup, reselected UEFI OS
`{10908a5e-e176-11f1-8f5d-806e6f6e6963}` first and as the one-time bootsequence;
BCDEdit readback passed. Windows accepted another scheduled restart. The user
was told to choose **Windowsn't** for normal first boot and remaining setup.
Do not promise that installer success already proves Setup Assistant/desktop
works. If another Windows detour occurs, F11 → UEFI OS → Windowsn't is the
manual continuation; preserve the original Windows-order backup from handoff61.

Custom Intel/NVIDIA drivers remain disabled in laptop EFI. Latest development
checkpoint stays the fully verified native-20261115T232051Z artifact from
`intel-handoff60.md`: 114 C++ suites, 1818 Python tests (31 skips), 464 register
checks, syntax, native build and matching 24G830 KDK symbols. No GPU acceleration
or custom-driver execution on this laptop has been demonstrated.
