# MANIFEST: reference/apple-kexts/sonoma-basesystem

Task t-f0aad1 (METAL-2). Extracted 2026-11-03 with 7-Zip 24.09 (`7z x ... -aos`, which skips existing files). The source image was only read. Nothing here is staged in git.

## Source

| Field | Value |
|---|---|
| Image | `C:/Users/Kentl/macos-vm/sonoma/BaseSystem.img`, 3,221,110,784 bytes (SHA-256 not computed yet) |
| Container | GPT. Partition `0.disk image.hfsx`, HFS+, offset 209,735,680, size 2,877,136,896 |
| OS build | macOS 15.4.1 Sequoia, build 24E263 (from the `intel-kext-inventory.txt` header) |
| In-image root | `macOS Base System/`. The paths below are relative to this directory and match the paths inside the image |

**Version warning:** this directory is named "sonoma" because the VM directory `C:/Users/Kentl/macos-vm/sonoma/` is. The image is actually a **Sequoia 15.4.1** BaseSystem. Don't cite these binaries as Sonoma 14.x.

## Files

| Bytes | File |
|---:|---|
| 27,099,136 | `macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc` |
| 4,339 | `macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc.bundles` |
| 702 | `macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc.elides` |
| 65,978,368 | `macOS Base System/System/Library/KernelCollections/BootKernelExtensions.kc` |
| 702 | `macOS Base System/System/Library/KernelCollections/BootKernelExtensions.kc.elides` |
| 2,389 | `macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/Info.plist` |
| 539 | `macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/version.plist` |
| 213 | `macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeDirectory` |
| 84 | `macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeRequirements` |
| 2,428 | `macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeResources` |
| 4,412 | `macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeSignature` |

Total: 11 files, 93,093,312 bytes.

### SHA-256

To verify, run this from this directory: `grep -E '^[0-9a-f]{64} \*' MANIFEST.md | sha256sum -c`

0527d16a23bc8011085e997a007926670924ed226711734c47620f34ddbfc3d9 *macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc
b367caca707f38aa3a95da180082b6f9de201899caf6f2ec665d8b55912cb455 *macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc.bundles
e2ca1a80cfe12f048fee7e943cb9bb7c8ba78b4c7f389cfdfcdf67af71ac1a50 *macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc.elides
d8b50fc25bbe4c9f6923a9344ae34e760e1c98b06b23513e4a73e494019865e1 *macOS Base System/System/Library/KernelCollections/BootKernelExtensions.kc
e2ca1a80cfe12f048fee7e943cb9bb7c8ba78b4c7f389cfdfcdf67af71ac1a50 *macOS Base System/System/Library/KernelCollections/BootKernelExtensions.kc.elides
2978c2963ad956c5513e0986df1260360fa9152aeb8514f280efbd0c9b67452b *macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/Info.plist
8cc5231f58fe1e67faff017d62f90ae092dd23cb5175329e95fd8e460fd506a1 *macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/version.plist
6b4fc148618cec6eebbf191ef96d4cb8b45e9bd6ae2f6fa4ddb7ec8c661174bd *macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeDirectory
4f26196e04c0ac1fb4628696c33b8af93ca5531b357f5516ce229b71cf7c9c3e *macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeRequirements
85be4d88d96f770899a67b45d6d247f222ca2d75bd531afa0602024289634ab6 *macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeResources
1c7d756c9e49fbd9696675f9c520ecc8ec0249de11cb6516df5ebffa2c449525 *macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeSignature

## Where the code is

The `IOAcceleratorFamily2.kext` directory here contains only plists and `_CodeSignature`. It has no `Contents/MacOS/` executable. Its code and AppleIntelICLLPGraphicsFramebuffer's code are prelinked into `BaseSystemKernelExtensions.kc`. That file is an `MH_FILESET` Mach-O (filetype 0xc) with 478 load commands and 118 fileset entries. These GPU and graphics entries were found by parsing `LC_FILESET_ENTRY` (0x80000035):

| Fileset entry ID | vmaddr | fileoff | Target |
|---|---|---|---|
| `com.apple.iokit.IOAcceleratorFamily2` | 0xe50000 | 0xe50000 | yes |
| `com.apple.driver.AppleIntelICLLPGraphicsFramebuffer` | 0xa81000 | 0xa81000 | yes |
| `com.apple.driver.AppleIntelCFLGraphicsFramebuffer` | 0x9c5000 | 0x9c5000 | |
| `com.apple.driver.AppleIntelKBLGraphicsFramebuffer` | 0xb52000 | 0xb52000 | |
| `com.apple.iokit.IOGraphicsFamily` | 0xfa1000 | 0xfa1000 | |
| `com.apple.driver.AppleGraphicsControl` | 0x72d000 | 0x72d000 | |
| `com.apple.AppleGraphicsDeviceControl` | 0x745000 | 0x745000 | |
| `com.apple.driver.AppleGraphicsDevicePolicy` | 0x74e000 | 0x74e000 | |
| `com.apple.driver.AppleVirtualGraphics` | 0xda4000 | 0xda4000 | |

`BootKernelExtensions.kc` (filetype 0xc, 858 load commands, 211 entries including `com.apple.kernel`) contains none of these GPU-stack entries.

Each fileoff points to that entry's Mach-O header. The entry's segments point to other offsets in the same KC, so the entry can't be cut out as one contiguous byte range. Open the KC with a loader that understands `MH_FILESET` and select the entry.

## Not in this image (measured absences)

| Target | Result |
|---|---|
| `IOGPUFamily.kext` | No fileset entry in either KC and no inventory row |
| ICL accelerator kext | Only the ICL LP framebuffer is present. There is no other `AppleIntelICL*` path or bundle ID |
| `AppleIntel*MTLDriver.bundle`, `AppleIntel*GLDriver.bundle` | No paths. The only related item is the bundle ID `com.apple.driver.AppleIntelHD5000GraphicsMTLDriver` (inventory line 574), and no bundle path matches it |

These absences apply only to this recovery image. BaseSystem is a trimmed subset of a full install, so they say nothing about the installed system volume (see the `tools/find-kexts-in-image.py` docstring).

## Open items

- Done 2026-11-03: the four missing items were extracted read-only from the installed system volume in `C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk`. That volume is macOS 15.7.9, build 24G830, not 24E263. See `../macos-15.7.9-24G830-system/MANIFEST.md`, and don't mix those binaries with these in one analysis.
- The source image's SHA-256 hasn't been computed.

## Git

`.gitignore` ignores `reference/apple-extracted/` but not `reference/apple-kexts/`, so a plain `git add` would pick these files up. `BootKernelExtensions.kc` alone is 65,978,368 bytes, which is over GitHub's 50 MB warning size. Nothing is staged yet. The user still needs to decide whether to commit the KCs or add them to `.gitignore`. No push.

The older files one level up (`*.bin`, `AmdGpuWrangler.kext`, `IOAcceleratorFamily.kext`, `PrelinkedKernel`) came from `tools/extract-kexts.py` and `tools/extract-gpu-kexts.py`. Those scripts copy fixed raw-image byte ranges with guessed lengths, so the outputs aren't bounded Mach-O files. This manifest doesn't cover them.
