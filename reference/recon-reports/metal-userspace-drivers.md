# METAL-6: user-space Metal and GL driver bundles

Card: t-9df602. This answers the Phase 3 item in `metal-driver-re.md`: "Which user-space component holds the per-GPU backend on Intel and AMD Macs".

Scope: metadata, symbol names and counts only. No disassembly is included.

## Method

- Tool: `tools/metal-bundle-inventory.py`, bundle-name pattern `MTL|Metal|GLDriver|Compiler` (case-insensitive)
- Command: `python tools/metal-bundle-inventory.py --json reference/recon-reports/metal-userspace-drivers.json` (exit 0)
- nm: VS2022 `llvm-nm.exe`, LLVM 19.1.5
- Root: `reference/apple-kexts`. Every match comes from `macos-15.7.9-24G830-system/Macintosh HD/System/Library/Extensions`.
- Measured: 10 bundle directories (4 `.bundle`, 6 `.kext`), 9 Info.plist files, 4 matching bundles
- Full output: `metal-userspace-drivers.json` in this directory

## Matching bundles

Paths are relative to `reference/apple-kexts/macos-15.7.9-24G830-system/Macintosh HD/System/Library/Extensions/`. All four have CFBundlePackageType `BNDL`, CFBundleShortVersionString 23.7.4 and CFBundleVersion 23.0.7, and none has IOKitPersonalities. CFBundleName is copied exactly from Info.plist.

| Bundle | CFBundleIdentifier | CFBundleExecutable | CFBundleName | Executable on disk |
| --- | --- | --- | --- | --- |
| AppleIntelICLGraphicsGLDriver.bundle | com.apple.driver.AppleIntelICLGraphicsGLDriver | AppleIntelICLGraphicsGLDriver | Intel g10 OpenGL Driver | ABSENT |
| AppleIntelICLGraphicsMTLDriver.bundle | com.apple.driver.AppleIntelICLGraphicsMTLDriver | AppleIntelICLGraphicsMTLDriver | Intel g9 Metal Driver | ABSENT |
| AppleIntelKBLGraphicsGLDriver.bundle | com.apple.driver.AppleIntelKBLGraphicsGLDriver | AppleIntelKBLGraphicsGLDriver | Intel g95 OpenGL Driver | ABSENT |
| AppleIntelKBLGraphicsMTLDriver.bundle | com.apple.driver.AppleIntelKBLGraphicsMTLDriver | AppleIntelKBLGraphicsMTLDriver | Intel g95 Metal Driver | ABSENT |

## Mach-O images on disk

None of the four main executables is on disk. The only file in each bundle's `Contents/MacOS` is `libigdmd.dylib`, a thin x86_64 MH_DYLIB of 3278272 bytes.

All four copies are the same library. The bytes from the first `__TEXT` section up to the code signature (file range `0x2fc0` to `0x315b90`) have the same SHA-256 in all four: `370f68aa57e19bd4fa62bd74fa0f5bb1b59f444bba0f04e754ea32670e2dc87b`. The copies also share the UUID `7790b627a08d3abd83d24540b67d3d01`, the segment layout, the 5700-entry symbol table, the linked dylibs and current version 861.36.4. The file hashes differ only in two places:

- **The `LC_ID_DYLIB` install name.** The MTL copies use `/System/Library/Extensions/<bundle>.bundle/Contents/MacOS/libigdmd.dylib`. The GL copies keep a build-machine path. It starts with `/AppleInternal/Library/BuildRoots/` and ends with `.../GPUDriversIntel/install/TempContent/Root/System/Library/Extensions/<bundle>.bundle/Contents/MacOS/libigdmd.dylib`. The name is 247 characters instead of 94, so the GL copies have a `sizeofcmds` of 3152 instead of 3000. The load commands after it move 152 bytes further into the header padding. In the ICL and KBL copies of the same driver type, the headers differ only in the two letters `IC` or `KB` in the bundle name.
- **The code signature.** The CodeDirectory uses identifier `com.apple.libigdmd`, SHA-256 hashes, 790 pages of 4096 bytes and a `codeLimit` of `0x315b90`. It differs only in the hash for page 0, which covers the header. The CMS signature blob differs in four ranges of 32, 32, 27 and 256 bytes.

The dylib has no code or data specific to ICL, KBL, GL or MTL, so reverse-engineering one copy covers all four. Any difference between generations has to come from somewhere else: the missing main executables, the bundles' Info.plist feature keys, or checks the library makes at run time.

| Bundle | libigdmd.dylib SHA-256 | Exported | Imported | Exported ObjC classes |
| --- | --- | --- | --- | --- |
| ICL GLDriver | 67a86425a7e0832d8fb952075be312b907647a2d0dc6f13e798b82e9993a2a8d | 1084 | 149 | 0 |
| ICL MTLDriver | 984e2a118761f206c3a8135b74064428bdf4e90cd6f857feb05056ff759632fa | 1084 | 149 | 0 |
| KBL GLDriver | 1bf741b008841f0f388eb9b309ee64c644b3d5f097db5163af4e035db7855bb5 | 1084 | 149 | 0 |
| KBL MTLDriver | 32edfdfa017f831beadd7a02d06648e0936fe7c92def70c584911897c846ba09 | 1084 | 149 | 0 |

The four copies have the same size and export count but four different hashes, so they are not byte-identical. A byte diff accounts for every difference. ICL MTL vs KBL MTL differ in 377 bytes and ICL GL vs KBL GL in 379 bytes. Those bytes are the two install-name letters, the page-0 CodeDirectory hash and the four CMS signature ranges. ICL MTL vs ICL GL differ in 1394 bytes. On top of the signature changes, that covers the `sizeofcmds` field (3000 vs 3152), the `LC_ID_DYLIB` `cmdsize` (120 vs 272) and the load commands that the longer install name pushes back. Every byte from the end of the load commands to the start of the code signature is identical. llvm-nm reported 0 undefined symbols for every copy. METAL-9 (`tools/dylib_exports.py`) contradicts that. Each copy has 149 imports. The tool found the same count two ways: from undefined symbol-table entries and from the bind and lazy-bind opcodes. The Imported column above uses the METAL-9 count. See the METAL-9 symbol tables section below.

## METAL-9 symbol tables

`tools/dylib_exports.py` read the symbol table, export trie, and bind, lazy-bind and weak-bind opcodes of all four `libigdmd.dylib` copies (`--arch x86_64`). Raw output: `reference/recon-reports/metal9-libigdmd-exports.json`.

| Measure | Each copy |
| --- | --- |
| UUID | `7790B627-A08D-3ABD-83D2-4540B67D3D01` |
| Current / compat version | 861.36.4 / 861.36.4 |
| Exports | 1084, all regular (via dyld_info) |
| Imports | 149: 149 undefined symtab entries; 55 bind + 94 lazy-bind |
| Weak-bind names | 59 |
| Dependent dylibs | 8: Foundation, OpenGL, Metal, IOAccelerator, libobjc.A.dylib, libc++.1.dylib, libSystem.B.dylib, CoreFoundation |
| Imports by library | libc++.1.dylib 76, libSystem.B.dylib 57, OpenGL 7, libobjc.A.dylib 6, CoreFoundation 2, Metal 1 |

All four copies have the same exports, imports and dependent dylibs. Each copy has 1084 exports and 149 imports, and the unions are no larger. This confirms at the symbol level that reverse-engineering one copy covers all four. Foundation and IOAccelerator are linked, but none of the 149 imports resolves to either library. Only one import comes from Metal.

Case-insensitive keyword hits (exports/imports): `MTL` 7/1, `GLD` 1/2, `IOAccel` 0/0, `IGAccel` 0/0. The `MTL` exports are `MetricsDiscoveryInternal` helpers, for example `CheckMTLDevice`, `ReleaseMTLDevice` and `GetRetainedMTLDevice`. One `GLD` hit is `_glDeletePerfQueryINTEL`. That is a substring match on `glDelete`, not a GLD driver entry point.

**Inference (not measured):** the exported names suggest that `libigdmd.dylib` is Intel's Metrics Discovery (performance-counter) library, not the Metal command backend. That would fit `GPURawCounterBundleName` naming the MTL bundle. If so, the Metal backend is the bundle's main executable, which is missing from disk. Confirm this against the dyld shared cache (operator step 3) before relying on it.

## Kext keys that name a user-space backend

The scan found 4 keys. All of them are in `AppleIntelICLGraphics.kext/Contents/Info.plist`, personality `Gen7`:

| Key | Value |
| --- | --- |
| MetalPluginName | AppleIntelICLGraphicsMTLDriver |
| IOGLBundleName | AppleIntelICLGraphicsGLDriver |
| GPURawCounterBundleName | AppleIntelICLGraphicsMTLDriver |
| Development/MetalCoalesce | 1 |

No key in the scanned tree names either KBL bundle.

## Answer

- **Intel ICL (measured):** `AppleIntelICLGraphicsMTLDriver.bundle` (`com.apple.driver.AppleIntelICLGraphicsMTLDriver`) holds the per-GPU Metal backend. The accelerator kext `AppleIntelICLGraphics.kext` picks it with `MetalPluginName` and picks the GL backend, `AppleIntelICLGraphicsGLDriver.bundle`, with `IOGLBundleName`. Its `GPURawCounterBundleName` key also points at the MTL bundle. On 15.7.9 (24G830) the bundle's main executable is missing from disk, probably because it ships in the dyld shared cache. This has not been confirmed against the cache.
- **Intel KBL:** both the GL and MTL bundles are present, but nothing in this tree links a kext to them. The link is UNKNOWN here.
- **AMD:** not in this tree, which holds 10 bundle directories in total. METAL-11 (`amd-gpu-presence.md`) found the AMD bundles on the 24G830 volume: three Metal drivers (`AMDMTLBronzeDriver.bundle`, `AMDRadeonX5000MTLDriver.bundle`, `AMDRadeonX6000MTLDriver.bundle`) and three GL drivers. No AMD kext's `MetalPluginName` was read, so the kext link is still UNVERIFIED.
- **Inference (not measured):** the ICL kext's IOKit personality names the backend bundle. If that holds in general, a non-Apple GPU driver that wants Metal would need its accelerator to publish `MetalPluginName` and `IOGLBundleName` pointing at a bundle that implements the backend. Run step 2 below on a live system to confirm this before relying on it.

## Operator commands (full macOS install)

1. List every matching bundle and kext key. `nm` needs the Xcode Command Line Tools:

```
python3 tools/metal-bundle-inventory.py --root /System/Library/Extensions --nm nm --json ~/metal-userspace-drivers-full.json
```

2. See which backend the running accelerator publishes:

```
ioreg -l -w0 | grep -E '"(MetalPluginName|IOGLBundleName|GPURawCounterBundleName)"'
```

3. Count exports for an executable that is ABSENT on disk. `dyld_info` looks up install paths in the shared cache. Check that it is available on the target build first:

```
dyld_info -exports /System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver
```

Run steps 1 and 3 for the AMD bundles too, so the AMD row can be filled in.

## Phase 3 status

- Intel ICL: answered.
- Intel KBL: bundles found; the kext link is UNKNOWN.
- AMD: bundles found on the 24G830 volume (METAL-11, `amd-gpu-presence.md`); the kext link is UNKNOWN until step 1 runs on a full install.
