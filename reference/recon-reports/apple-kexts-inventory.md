# Inventory: reference/apple-kexts

Task t-625ae0 (METAL-1). Written 2026-11-03. Every check behind this report was read-only. No file under `reference/apple-kexts/` was changed, moved or deleted. This task staged nothing in git. The index already held 10 staged files under `phase0-kext/`, `tests/` and `tools/`, and this task didn't touch them.

## How this was checked

- `python tools/extract-gpu-kexts.py --inventory reference/apple-kexts`, using the working-tree extractor. That version is modified and not committed (the last commit touching it is `8d08c7b`, 2026-09-26). Its 21 tests in the untracked `tests/test_extract_gpu_kexts.py` passed just before the run. The inventory exited 0.
- A separate one-off Python parse (not saved in the repo) of every candidate file: `.bin`, `.kext`, `.macho` and `.kc` files, anything under `Contents/MacOS/`, `PrelinkedKernel`, and any file that starts with a Mach-O or fat magic. It walks the load commands and computes how many bytes they reference: segment file ranges, relocation entries, the `LC_SYMTAB` and `LC_DYSYMTAB` tables, and linkedit data commands such as the code signature, function starts and chained fixups. When a file has no header at offset 0, it reports the first well-formed 64-bit little-endian header among the first 20 magic matches.
- The parse scanned 162 files and picked 16 candidates. SHA-256 values cover whole files.

## Summary

The only complete Mach-O binaries here are the three kernel collections and the four copies of `libigdmd.dylib`. None of the top-level files is a usable kext binary, and none of the six `.kext` bundle directories has an executable.

| Group | Count | Verdict |
|---|---:|---|
| Top-level carves (`*.bin`, flat `*.kext` files, `PrelinkedKernel`) | 6 | Not usable. Three are Info.plist text, two are cut-off copies of one 48-command x86_64 MH_EXECUTE header, and `PrelinkedKernel` holds only a 49,040-byte Mach-O |
| Kernel collections (`*.kc`) | 3 | Complete x86_64 MH_FILESET binaries |
| `libigdmd.dylib` in the Intel GL and MTL bundles | 4 | Complete x86_64 MH_DYLIB binaries |
| `.kc.bundles` and `.kc.elides` | 3 | Text lists, not Mach-O |
| `.kext` bundle directories | 6 | No executable. The Apple kext code is prelinked into the kernel collections |

## Top-level files

Per `sonoma-basesystem/MANIFEST.md`, these came from `tools/extract-kexts.py` and the old `tools/extract-gpu-kexts.py`, which copied fixed raw-image byte ranges with guessed lengths. That manifest says it doesn't cover them.

| File | Bytes | SHA-256 | Status | Detail |
|---|---:|---|---|---|
| `AMDRadeonX6000Framebuffer.bin` | 250,000 | `7b84a225aa420603b787259f9949a0ab7f5761c0f5eb603d32564e3231b567ba` | not Mach-O | Plist text. Starts with `BuildMac` (hex `4275696c644d6163`), which looks like the `BuildMachineOSBuild` key |
| `AppleGPUWrangler.bin` | 100,000 | `f928a217aee85e88c9765be70c18ece73ab159bb8b7d53eaeecc90f3d3a02763` | not Mach-O | Plist text. Starts mid-plist with `>`, a newline, three tabs and `<ke` (hex `3e0a0909093c6b65`) |
| `AmdGpuWrangler.kext` | 600,000 | `c82178443844169234cd203cd53140f8fec4cf524aaa91e2e0fb4cdff7171248` | not Mach-O | A regular file, not a bundle directory. Plist text starting mid-plist with `/string>` |
| `IOAcceleratorFamily.bin` | 250,000 | `4fa4b1dd13d1626a9937382b568120ec4e21d53fed6089a8932dbdd206480e33` | truncated | x86_64 MH_EXECUTE header (`0xFEEDFACF`, little-endian) at 0x311dd, 48 load commands, `LC_SYMTAB` present. The load commands reference 1,800,336 bytes from the header. The file holds 48,819 |
| `IOAcceleratorFamily.kext` | 400,000 | `4cb3dade249c20daf5d9847e20f8da23481b39711d022a7603c1cf148606afd1` | truncated | A regular file, not a bundle directory. Same header fields at 0x24eb1. Needs 1,800,336 bytes. The file holds 248,783 |
| `PrelinkedKernel` | 5,000,000 | `4beb8234593b641c9e87cbe44ab3480595fe46caeaaccdf1b6c65764ef620e1e` | small embedded Mach-O | First well-formed header at 0xdfea9: x86_64 MH_EXECUTE, 21 load commands, `LC_SYMTAB` present, complete at 49,040 bytes. The parse stopped there, so the rest of the file wasn't classified |

Notes:

- Both IOAcceleratorFamily files have filetype MH_EXECUTE (2). Kext executables are normally MH_KEXT_BUNDLE (0xB). The names came from the old extractor's search windows, not from the binaries, so this header may not be IOAcceleratorFamily. Whether the two files share bytes wasn't compared.
- `PrelinkedKernel` is a 5,000,000-byte window, and the only Mach-O found in it is 49,040 bytes long, so it isn't a prelinked kernel image. On macOS 11 and later, kernel collections replace the prelinked kernel.
- All three headers start at odd offsets inside their files.
- The extractor's `--inventory` agrees with the separate parse on the five top-level files it lists (status, header offset and the 1,800,336-byte need). It doesn't list `PrelinkedKernel`.

## Kext bundle directories without an executable

| Bundle | Build | Finding |
|---|---|---|
| `AMDRadeonX6000Framebuffer.kext` (top level) | not recorded | No `Contents/MacOS` binary and no `CFBundleExecutable` |
| `macos-15.7.9-24G830-system/Macintosh HD/System/Library/Extensions/AppleIntelICLGraphics.kext` | 15.7.9 (24G830) | Info.plist names `AppleIntelICLGraphics`, but `Contents/MacOS` has no file |
| `macos-15.7.9-24G830-system/Macintosh HD/System/Library/Extensions/AppleIntelICLLPGraphicsFramebuffer.kext` | 15.7.9 (24G830) | Info.plist names `AppleIntelICLLPGraphicsFramebuffer`, but `Contents/MacOS` has no file |
| `macos-15.7.9-24G830-system/Macintosh HD/System/Library/Extensions/IOAcceleratorFamily2.kext` | 15.7.9 (24G830) | Info.plist names `IOAcceleratorFamily2`, but `Contents/MacOS` has no file |
| `macos-15.7.9-24G830-system/Macintosh HD/System/Library/Extensions/IOGPUFamily.kext` | 15.7.9 (24G830) | Info.plist names `IOGPUFamily`, but `Contents/MacOS` has no file |
| `sonoma-basesystem/macOS Base System/System/Library/Extensions/IOAcceleratorFamily2.kext` | 15.4.1 (24E263) | Info.plist names `IOAcceleratorFamily2`, but `Contents/MacOS` has no file |

According to the two MANIFEST.md files, the code for the Apple bundles is prelinked into the kernel collections below.

## Complete Mach-O binaries

| File | Build | Bytes | SHA-256 | Type | Load commands | Notes |
|---|---|---:|---|---|---:|---|
| `macos-15.7.9-24G830-system/Macintosh HD/System/Library/KernelCollections/SystemKernelExtensions.kc` | 15.7.9 (24G830) | 365,887,488 | `12913116a90b3875e42f17ab42261875205e3cd5463fb7744b1a488b24df67c2` | x86_64 MH_FILESET | 755 | 189 fileset entries. Its MANIFEST.md lists `com.apple.driver.AppleIntelICLGraphics`, `com.apple.driver.AppleIntelICLLPGraphicsFramebuffer`, `com.apple.iokit.IOAcceleratorFamily2` and `com.apple.iokit.IOGPUFamily` among them. No top-level `LC_SYMTAB` |
| `sonoma-basesystem/macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc` | 15.4.1 (24E263) | 27,099,136 | `0527d16a23bc8011085e997a007926670924ed226711734c47620f34ddbfc3d9` | x86_64 MH_FILESET | 478 | 118 fileset entries. Its MANIFEST.md says IOAcceleratorFamily2 and AppleIntelICLLPGraphicsFramebuffer are prelinked here. No top-level `LC_SYMTAB` |
| `sonoma-basesystem/macOS Base System/System/Library/KernelCollections/BootKernelExtensions.kc` | 15.4.1 (24E263) | 65,978,368 | `d8b50fc25bbe4c9f6923a9344ae34e760e1c98b06b23513e4a73e494019865e1` | x86_64 MH_FILESET | 858 | 211 fileset entries, including `com.apple.kernel`. Its MANIFEST.md says none of the GPU-stack entries are in it. `LC_SYMTAB` present |
| `.../AppleIntelICLGraphicsGLDriver.bundle/Contents/MacOS/libigdmd.dylib` | 15.7.9 (24G830) | 3,278,272 | `67a86425a7e0832d8fb952075be312b907647a2d0dc6f13e798b82e9993a2a8d` | x86_64 MH_DYLIB | 21 | `LC_SYMTAB` present |
| `.../AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/libigdmd.dylib` | 15.7.9 (24G830) | 3,278,272 | `984e2a118761f206c3a8135b74064428bdf4e90cd6f857feb05056ff759632fa` | x86_64 MH_DYLIB | 21 | `LC_SYMTAB` present |
| `.../AppleIntelKBLGraphicsGLDriver.bundle/Contents/MacOS/libigdmd.dylib` | 15.7.9 (24G830) | 3,278,272 | `1bf741b008841f0f388eb9b309ee64c644b3d5f097db5163af4e035db7855bb5` | x86_64 MH_DYLIB | 21 | `LC_SYMTAB` present |
| `.../AppleIntelKBLGraphicsMTLDriver.bundle/Contents/MacOS/libigdmd.dylib` | 15.7.9 (24G830) | 3,278,272 | `32edfdfa017f831beadd7a02d06648e0936fe7c92def70c584911897c846ba09` | x86_64 MH_DYLIB | 21 | `LC_SYMTAB` present |

`...` stands for `macos-15.7.9-24G830-system/Macintosh HD/System/Library/Extensions`. For all seven files, the bytes the load commands reference equal the file size. The four `libigdmd.dylib` files are the same size but have four different hashes. Their code and data are byte-identical. The hashes differ only because of the `LC_ID_DYLIB` install name, the `sizeofcmds` that changes with it, and the code signature. See `metal-userspace-drivers.md`. The extractor's `--inventory` doesn't list the kernel collections or these dylibs.

## Kernel-collection text files

| File | Bytes | SHA-256 |
|---|---:|---|
| `sonoma-basesystem/macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc.bundles` | 4,339 | `b367caca707f38aa3a95da180082b6f9de201899caf6f2ec665d8b55912cb455` |
| `sonoma-basesystem/macOS Base System/System/Library/KernelCollections/BaseSystemKernelExtensions.kc.elides` | 702 | `e2ca1a80cfe12f048fee7e943cb9bb7c8ba78b4c7f389cfdfcdf67af71ac1a50` |
| `sonoma-basesystem/macOS Base System/System/Library/KernelCollections/BootKernelExtensions.kc.elides` | 702 | `e2ca1a80cfe12f048fee7e943cb9bb7c8ba78b4c7f389cfdfcdf67af71ac1a50` |

All three start with `com.appl` (bundle-ID text). The two `.kc.elides` files are identical.

## Manifest cross-check

Ten files above also appear in a MANIFEST.md: the 3 kernel collections, the 4 dylibs and the 3 text files. Their SHA-256 values match the ones recorded in those manifests.

## What this means for METAL-1

- Don't use the top-level carves for reverse engineering. None is a complete kext binary, and the two IOAcceleratorFamily cuts may not be IOAcceleratorFamily at all. They were left in place. Deleting or ignoring them is the user's call.
- For kext code, open a kernel collection with a loader that understands MH_FILESET and select the entry. Don't mix 24G830 and 24E263 binaries in one analysis.
- For the Intel user-space drivers, `libigdmd.dylib` is the only Mach-O on disk in the MTL and GL bundles. The main bundle executables aren't on disk.

## Open items

- The vmaddr and fileoff of the GPU fileset entries in both kernel collections haven't been recorded.
- The Metal and GL driver executables haven't been located. The 24G830 MANIFEST.md says the next read-only step is to find the dyld shared cache on the container's Preboot volume.
- The extractor's `--inventory` skips `PrelinkedKernel`, bundle dylibs and `.kc` files. This report doesn't change the extractor.
- The extractor change and its test file are still uncommitted. `SystemKernelExtensions.kc` is over GitHub's 100 MiB limit, so `reference/apple-kexts/` needs an ignore or Git LFS decision before any commit. No push.
