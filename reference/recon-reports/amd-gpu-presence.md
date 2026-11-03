# METAL-11: AMD GPU presence on 24G830

Card: t-f6951f. This answers the AMD UNKNOWN in `metal-driver-re.md` Phase 3 and in `metal-userspace-drivers.md`. Metadata only: entry IDs, names, paths and counts. Nothing was copied out of the image, disassembled or staged.

## Answer

AMD is present on the macOS 15.7.9 (24G830) system volume. `SystemKernelExtensions.kc` has 28 AMD fileset entries out of 189. `/System/Library/Extensions` on the same volume has 12 AMD kexts and 12 AMD bundles. Three of the bundles are Metal drivers (`AMDMTLBronzeDriver.bundle`, `AMDRadeonX5000MTLDriver.bundle`, `AMDRadeonX6000MTLDriver.bundle`) and three are GL drivers (`AMDRadeonX4000GLDriver.bundle`, `AMDRadeonX5000GLDriver.bundle`, `AMDRadeonX6000GLDriver.bundle`).

METAL-6 found no AMD bundle because `reference/apple-kexts/` holds only what METAL-2 (t-f0aad1) copied, and METAL-2 targeted the Intel ICL and KBL stack. The volume has the AMD bundles. The local tree doesn't.

## Sources

| Field | Value |
|---|---|
| Kernel collection | `reference/apple-kexts/macos-15.7.9-24G830-system/Macintosh HD/System/Library/KernelCollections/SystemKernelExtensions.kc`, 365,887,488 bytes, SHA-256 `12913116a90b3875e42f17ab42261875205e3cd5463fb7744b1a488b24df67c2` (from its `MANIFEST.md`) |
| Image | `C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk`, APFS container at LBA 409640. This is the image METAL-2 used (`MANIFEST.md`, Source table) |
| Volume | No `--volume` or `--snapshot` was given, so `tools/apfs-gpu-stack.py` used its default volume. Its docstring describes that as the role-SYSTEM volume, `Macintosh HD`: macOS 15.7.9 Sequoia, build 24G830, despite the "sonoma" directory name |

## Method

1. **Fileset entries.** A read-only Python script opened the KC with `open(p, "rb")`, checked magic `0xfeedfacf` and filetype 12 (`MH_FILESET`), walked all 755 load commands, and read the entry ID, vmaddr and fileoff of every `LC_FILESET_ENTRY` (cmd `0x80000035`). AMD entries are the IDs matching `amd|radeon|\bati`, case-insensitive.
2. **Extensions directory.** From the repo root, under Git Bash:

   ```
   MSYS_NO_PATHCONV=1 MSYS2_ARG_CONV_EXCL='*' C:/Users/Kentl/.venvs/dissect-ro/Scripts/python.exe tools/apfs-gpu-stack.py --vmdk C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk --lba 409640 --ls /System/Library/Extensions
   ```

   Counts are `grep -c` over the `== ls` section of the output only, with one entry per line. The tool reported 0 read errors on the walked volume. Nothing was mounted and no `.vmx` was touched. The running-VM caveat in `MANIFEST.md` still applies: the disk isn't quiesced while VMware has it open.
3. **Git Bash path rewriting.** Without the two `MSYS` variables, Git Bash turns `/System/Library/Extensions` into `C:/Program Files/Git/System/Library/Extensions` and the tool prints "not present on this volume". The first run hit this. Its counts (4 `.kext` lines, 8 `.bundle` lines, 0 AMD) came from other parts of the output and are invalid.

## Measured counts

| Item | Count |
|---|---:|
| Load commands in `SystemKernelExtensions.kc` | 755 |
| `LC_FILESET_ENTRY` entries | 189 |
| AMD fileset entries | 28 |
| `.kext` entries in `/System/Library/Extensions` | 660 |
| `.bundle` entries in `/System/Library/Extensions` | 39 |
| `AMD*.kext` | 12 |
| `AMDMTL*Driver.bundle` | 1 |
| `AMD*MTLDriver.bundle` (outside the card's pattern) | 2 |
| `AMD*GLDriver.bundle` | 3 |
| Other `AMD*.bundle` | 6 |

The card's `AMDMTL*Driver.bundle` pattern matches only `AMDMTLBronzeDriver.bundle`. The X5000 and X6000 Metal drivers are named `AMDRadeonX*MTLDriver.bundle`, so they have their own row.

## AMD fileset entries in SystemKernelExtensions.kc

vmaddr and fileoff are the `LC_FILESET_ENTRY` fields, and they're equal for every entry. As `MANIFEST.md` notes, each entry's segments are spread across the KC. These values locate the entry's Mach-O header, not a byte range for the whole kext.

| Entry ID | vmaddr (= fileoff) |
|---|---|
| `com.apple.kext.AMD10000Controller` | `0x1a8000` |
| `com.apple.kext.AMD9500Controller` | `0x226000` |
| `com.apple.kext.AMDFramebuffer` | `0x29b000` |
| `com.apple.kext.AMDRadeonServiceManager` | `0x2c4000` |
| `com.apple.kext.AMDRadeonX4000` | `0x2ca000` |
| `com.apple.kext.AMDRadeonX4000HWServices` | `0x6ff000` |
| `com.apple.kext.AMDRadeonX4000HWLibs` | `0x705000` |
| `com.apple.kext.AMDRadeonX4100HWLibs` | `0x14ad000` |
| `com.apple.kext.AMDRadeonX4400HWLibs` | `0x20bd000` |
| `com.apple.kext.AMDRadeonX4700HWLibs` | `0x320a000` |
| `com.apple.kext.AMDRadeonX5000` | `0x4357000` |
| `com.apple.kext.AMDRadeonX5000HWServices` | `0x45b4000` |
| `com.apple.kext.AMDRadeonX5000HWLibs` | `0x45bb000` |
| `com.apple.kext.AMDRadeonX5100HWLibs` | `0x68fb000` |
| `com.apple.kext.AMDRadeonX5200HWLibs` | `0x7396000` |
| `com.apple.kext.AMDRadeonX5400HWLibs` | `0x8aef000` |
| `com.apple.kext.AMDRadeonX5700HWLibs` | `0xa44b000` |
| `com.apple.kext.AMDRadeonX6000` | `0xbe39000` |
| `com.apple.kext.AMDRadeonX6000Framebuffer` | `0xbfcc000` |
| `com.apple.kext.AMDRadeonX6000HWServices` | `0xc2e4000` |
| `com.apple.kext.AMDRadeonX6000HWLibs` | `0xc2eb000` |
| `com.apple.kext.AMDRadeonX6100HWLibs` | `0xddef000` |
| `com.apple.kext.AMDRadeonX6200HWLibs` | `0xed9e000` |
| `com.apple.kext.AMDRadeonX6300HWLibs` | `0x1018d000` |
| `com.apple.kext.AMDRadeonX6700HWLibs` | `0x10fc0000` |
| `com.apple.kext.AMDRadeonX6800HWLibs` | `0x12492000` |
| `com.apple.kext.AMDRadeonX6810HWLibs` | `0x130d7000` |
| `com.apple.kext.AMDSupport` | `0x13be6000` |

Each of the 12 AMD kexts in the listing has an entry whose ID is `com.apple.kext.` plus the kext's directory name. The other 16 entries are `*HWLibs`, and none of them has a top-level `.kext` in the listing. Their on-disk location (for example a kext's `Contents/PlugIns`) wasn't checked. No Info.plist was read, so no bundle ID is confirmed from Info.plist.

## AMD entries in /System/Library/Extensions

These paths are on the walked volume, and every entry is a directory. Kind comes from the name suffix only. "none" means no fileset entry has that name.

| Path | Kind | Fileset entry |
|---|---|---|
| `/System/Library/Extensions/AMD10000Controller.kext` | kext | `com.apple.kext.AMD10000Controller` |
| `/System/Library/Extensions/AMD9500Controller.kext` | kext | `com.apple.kext.AMD9500Controller` |
| `/System/Library/Extensions/AMDFramebuffer.kext` | kext | `com.apple.kext.AMDFramebuffer` |
| `/System/Library/Extensions/AMDMTLBronzeDriver.bundle` | Metal driver bundle | none |
| `/System/Library/Extensions/AMDRadeonServiceManager.kext` | kext | `com.apple.kext.AMDRadeonServiceManager` |
| `/System/Library/Extensions/AMDRadeonVADriver.bundle` | bundle | none |
| `/System/Library/Extensions/AMDRadeonVADriver2.bundle` | bundle | none |
| `/System/Library/Extensions/AMDRadeonX4000.kext` | kext | `com.apple.kext.AMDRadeonX4000` |
| `/System/Library/Extensions/AMDRadeonX4000GLDriver.bundle` | GL driver bundle | none |
| `/System/Library/Extensions/AMDRadeonX4000HWServices.kext` | kext | `com.apple.kext.AMDRadeonX4000HWServices` |
| `/System/Library/Extensions/AMDRadeonX5000.kext` | kext | `com.apple.kext.AMDRadeonX5000` |
| `/System/Library/Extensions/AMDRadeonX5000GLDriver.bundle` | GL driver bundle | none |
| `/System/Library/Extensions/AMDRadeonX5000HWServices.kext` | kext | `com.apple.kext.AMDRadeonX5000HWServices` |
| `/System/Library/Extensions/AMDRadeonX5000MTLDriver.bundle` | Metal driver bundle | none |
| `/System/Library/Extensions/AMDRadeonX5000Shared.bundle` | bundle | none |
| `/System/Library/Extensions/AMDRadeonX6000.kext` | kext | `com.apple.kext.AMDRadeonX6000` |
| `/System/Library/Extensions/AMDRadeonX6000Framebuffer.kext` | kext | `com.apple.kext.AMDRadeonX6000Framebuffer` |
| `/System/Library/Extensions/AMDRadeonX6000GLDriver.bundle` | GL driver bundle | none |
| `/System/Library/Extensions/AMDRadeonX6000HWServices.kext` | kext | `com.apple.kext.AMDRadeonX6000HWServices` |
| `/System/Library/Extensions/AMDRadeonX6000MTLDriver.bundle` | Metal driver bundle | none |
| `/System/Library/Extensions/AMDRadeonX6000Shared.bundle` | bundle | none |
| `/System/Library/Extensions/AMDRawCounterPlugin.bundle` | bundle | none |
| `/System/Library/Extensions/AMDShared.bundle` | bundle | none |
| `/System/Library/Extensions/AMDSupport.kext` | kext | `com.apple.kext.AMDSupport` |

## Effect on Phase 3

- AMD presence is now measured: AMD Metal and GL driver bundles exist on 24G830. The "no AMD bundle" findings in `metal-driver-re.md` and `metal-userspace-drivers.md` describe the local `reference/apple-kexts/` copy, not the volume.
- Still UNVERIFIED: which bundle each AMD kext names in `MetalPluginName` and `IOGLBundleName`. Until that's checked, the `AMDMTLBronzeDriver` attribution is untested. Those keys are in the AMD kexts' Info.plist files, which this card didn't read.
- Next read-only step (this needs its own card because this one is metadata only and limited to `reference/recon-reports`): copy the Info.plist files of `AMDRadeonX4000.kext`, `AMDRadeonX5000.kext` and `AMDRadeonX6000.kext` out of the image with the extractor METAL-2 used (`tools/apfs-extract.py`), then read those two keys.
