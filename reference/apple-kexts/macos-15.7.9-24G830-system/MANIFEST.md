# MANIFEST: reference/apple-kexts/macos-15.7.9-24G830-system

Task t-f0aad1 (METAL-2). Extracted 2026-11-03 with `tools/apfs-extract.py`, run under the Python in `C:/Users/Kentl/.venvs/dissect-ro` (dissect.apfs 1.1, dissect.hypervisor 3.21, dissect.volume 3.18). The VMDK descriptor and its extents were opened read-only (`open("rb")`) and files were copied out of the APFS volume. Nothing was mounted, `Sonoma.vmx` and every other `.vmx` were left alone, and nothing here is staged in git.

## Source

| Field | Value |
|---|---|
| Image | `C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk`, a twoGbMaxExtentSparse descriptor with 26 extents (`Sonoma-s001.vmdk` to `Sonoma-s026.vmdk`) and a 107,374,182,400-byte virtual disk. SHA-256 not computed |
| Container | GPT partition `1.apfs`. APFS container at LBA 409640 (byte offset 209,735,680), 6 volumes |
| Volume | `Macintosh HD` (role SYSTEM), live tree. The volume's one snapshot, `com.apple.os.update-2C083E7D042E96779F886D9092C61E88A0E7AB9EE4C8ACE14FD9C26E43B17C55`, was not read |
| OS build | macOS 15.7.9, build 24G830, from `/System/Library/CoreServices/SystemVersion.plist` on this volume |
| Output root | `Macintosh HD/`. The paths below are relative to this directory and match the paths inside the volume |

**Version warning:** the VM directory is named "sonoma", but this volume is **macOS 15.7.9 Sequoia, build 24G830**. It's also a different build from `../sonoma-basesystem/` (15.4.1, 24E263). Don't mix binaries from the two directories in one analysis.

**Running-VM caveat:** VMware had the VM open during the read (`Sonoma.vmdk.lck` and `Sonoma.vmx.lck` were present). The VM wasn't touched and nothing was written to the image. The system volume is mounted read-only inside the guest, but the disk wasn't quiesced. The extractor reported 0 read errors.

## Contents

| Target | Path under `Macintosh HD/` | Bundle ID | Version | Files | Bytes |
|---|---|---|---|---:|---:|
| IOAcceleratorFamily2 | `System/Library/Extensions/IOAcceleratorFamily2.kext` | `com.apple.iokit.IOAcceleratorFamily2` | 485 | 3 | 3,949 |
| IOGPUFamily | `System/Library/Extensions/IOGPUFamily.kext` | `com.apple.iokit.IOGPUFamily` | 104.6.4 | 3 | 3,901 |
| ICL accelerator kext | `System/Library/Extensions/AppleIntelICLGraphics.kext` | `com.apple.driver.AppleIntelICLGraphics` | 23.7.4 | 4 | 11,738 |
| ICL LP framebuffer | `System/Library/Extensions/AppleIntelICLLPGraphicsFramebuffer.kext` | `com.apple.driver.AppleIntelICLLPGraphicsFramebuffer` | 23.7.4 | 3 | 9,551 |
| ICL Metal driver | `System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle` | `com.apple.driver.AppleIntelICLGraphicsMTLDriver` | 23.7.4 | 61 | 4,224,908 |
| ICL GL driver | `System/Library/Extensions/AppleIntelICLGraphicsGLDriver.bundle` | `com.apple.driver.AppleIntelICLGraphicsGLDriver` | 23.7.4 | 5 | 3,280,528 |
| KBL Metal driver | `System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle` | `com.apple.driver.AppleIntelKBLGraphicsMTLDriver` | 23.7.4 | 58 | 4,238,425 |
| KBL GL driver | `System/Library/Extensions/AppleIntelKBLGraphicsGLDriver.bundle` | `com.apple.driver.AppleIntelKBLGraphicsGLDriver` | 23.7.4 | 5 | 3,280,528 |
| Kernel collection | `System/Library/KernelCollections/SystemKernelExtensions.kc` | | | 1 | 365,887,488 |

Total: 143 files, 380,941,016 bytes (copied 143, identical 0, symlink 0, errors 0). Bundle IDs and versions are the Info.plist values reported by `tools/apfs-gpu-stack.py`. The volume has exactly two `AppleIntel*MTLDriver.bundle` and two `AppleIntel*GLDriver.bundle` directories, and all four are here.

### Largest files

| Bytes | SHA-256 | File |
|---:|---|---|
| 365,887,488 | `12913116a90b3875e42f17ab42261875205e3cd5463fb7744b1a488b24df67c2` | `System/Library/KernelCollections/SystemKernelExtensions.kc` |
| 3,278,272 | `984e2a118761f206c3a8135b74064428bdf4e90cd6f857feb05056ff759632fa` | `AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/libigdmd.dylib` |
| 3,278,272 | `67a86425a7e0832d8fb952075be312b907647a2d0dc6f13e798b82e9993a2a8d` | `AppleIntelICLGraphicsGLDriver.bundle/Contents/MacOS/libigdmd.dylib` |
| 3,278,272 | `32edfdfa017f831beadd7a02d06648e0936fe7c92def70c584911897c846ba09` | `AppleIntelKBLGraphicsMTLDriver.bundle/Contents/MacOS/libigdmd.dylib` |
| 3,278,272 | `1bf741b008841f0f388eb9b309ee64c644b3d5f097db5163af4e035db7855bb5` | `AppleIntelKBLGraphicsGLDriver.bundle/Contents/MacOS/libigdmd.dylib` |
| 443,510 | `b9926382bdbfd654471db03d3159b83800a549ec0b0081698553edf40a031298` | `AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/runtime.gpuencode.split` |
| 425,494 | `244adaa8f0586999c13d34a93084d31ac9f9c50105f28a9c637fcd2c89add308` | `AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/runtime.gpuencode.split` |

All four `libigdmd.dylib` files are 3,278,272 bytes and have four different hashes, but they are the same library. Their code and data are byte-identical. The hashes differ only because of the `LC_ID_DYLIB` install name, the `sizeofcmds` that changes with it, and the code signature. Check each file against its own hash, but one copy is enough for analysis. See `reference/recon-reports/metal-userspace-drivers.md`.

## Where the code is

None of the eight bundles has its main executable on disk: `tools/apfs-gpu-stack.py` reported `Contents/MacOS/<bundle name>` as ABSENT for every one. The only Mach-O in the MTL and GL bundles is `libigdmd.dylib`.

- **Kext code** is prelinked into `SystemKernelExtensions.kc`. That file is an `MH_FILESET` Mach-O with 755 load commands and 189 fileset entries. Four target entries are in it: `com.apple.driver.AppleIntelICLGraphics`, `com.apple.driver.AppleIntelICLLPGraphicsFramebuffer`, `com.apple.iokit.IOAcceleratorFamily2` and `com.apple.iokit.IOGPUFamily`. As with the BaseSystem KC, open it with a loader that understands `MH_FILESET` and select the entry. Each entry's segments are spread across the KC, so it can't be cut out as one byte range. The vmaddr and fileoff of these entries weren't recorded.
- **`BootKernelExtensions.kc`** on this volume (66,125,824 bytes, 858 load commands, 211 fileset entries) contains none of the targets, so it wasn't copied. The two `.kc.elides` files weren't copied either.
- **Metal and GL driver executables** (`AppleIntelICLGraphicsMTLDriver` and the others) aren't in their bundles. On current macOS, system bundle executables that are missing on disk normally live only in the dyld shared cache, which macOS 13 and later keep in the OS cryptex on the Preboot volume. That hasn't been checked for this volume, and nothing was extracted from it.

## Not extracted

- `AppleIntelICLGraphicsVADriver.bundle` (8,685,579 bytes) and `AppleIntelICLLPGraphicsVAME.bundle` (40,010 bytes) matched the lister's name filter. They're video-acceleration bundles and aren't on the task's target list.
- Nothing needed the running VM, so nothing was skipped for that reason.

## SHA-256

To verify, run this from this directory: `grep -E '^[0-9a-f]{64} \*' MANIFEST.md | sha256sum -c`

On 2026-11-03, `sha256sum -c --quiet` over these 143 lines exited 0. That compares the copies against the hashes `apfs-extract.py` printed during extraction. It doesn't re-read the VMDK.

```
7aa82a7505c7e49a115ba1beda77121c290072460ce0796fbc42193174d0d98d *Macintosh HD/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/Info.plist
60b4c74d101384f5c22d515b5a9b6b6c331c5f7b166fdc285148d43285c3e104 *Macintosh HD/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/_CodeSignature/CodeResources
d4e68657ab27af0bd35d110ba1bd48ba6fa316b97c01710c0895c9f8828e4f1a *Macintosh HD/System/Library/Extensions/IOAcceleratorFamily2.kext/Contents/version.plist
4e3ea514f3b6a8e2119254a05b739b649168ecc5b7270d484b78445fc73e571d *Macintosh HD/System/Library/Extensions/IOGPUFamily.kext/Contents/Info.plist
ad06d611e3096a76c006eaa084b8faef35ba5110b94477cb34bf55ad9960cf86 *Macintosh HD/System/Library/Extensions/IOGPUFamily.kext/Contents/_CodeSignature/CodeResources
12acda9bef7ac27381de6053ce6a71d99b80a5e9991c44d539b66d25afa1b35c *Macintosh HD/System/Library/Extensions/IOGPUFamily.kext/Contents/version.plist
a41a0c6a79c6173de8d655af023b96c423a1163f10cd6edf7cb5f0ddfdf212d9 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphics.kext/Contents/Info.plist
be66ef8b18ecdc2f77913c81cfff695709dd0b441b57ca616c56a7dac31fe3ae *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphics.kext/Contents/PkgInfo
9041f2e8fd66f436cbcbee9c98f61bb19ff75a229a635ccebe2dd149890ee8e2 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphics.kext/Contents/_CodeSignature/CodeResources
516bc3d1b3ae6141bf8e6996e2685daffdf0dd409b21b70f2283226d9f416c05 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphics.kext/Contents/version.plist
73d1c66b8558883b431a3731d87b2c52da9c823de8fe845e49e816c7feac486e *Macintosh HD/System/Library/Extensions/AppleIntelICLLPGraphicsFramebuffer.kext/Contents/Info.plist
32d34cac6cdb584d0eaa68b06a2b1a0179db168852d8916d67280d769547b134 *Macintosh HD/System/Library/Extensions/AppleIntelICLLPGraphicsFramebuffer.kext/Contents/_CodeSignature/CodeResources
516bc3d1b3ae6141bf8e6996e2685daffdf0dd409b21b70f2283226d9f416c05 *Macintosh HD/System/Library/Extensions/AppleIntelICLLPGraphicsFramebuffer.kext/Contents/version.plist
fcf9f3164e8dd7774d43f86894b070ea6423308287c03a2e0bbe9f6681e55f38 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Info.plist
984e2a118761f206c3a8135b74064428bdf4e90cd6f857feb05056ff759632fa *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/libigdmd.dylib
2dd3e1e3827dc32b1cebae2ef19750f5019320fe632b9641dcad8566044926b1 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/PkgInfo
9a6d8ae29878c659782d08e0f74f36db682f8be221308eefc3ed6f13fc4e60be *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/Intel-analysis.js
652767873949ad5fd984a3188f512d1169e8ca4601aa2d065807d07eb90d8c9b *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/Intel-counters.plist
04ce1628b258cf016399c2ac448a2b6cdda9b27c00d48387b2c282e04d46aa0e *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/Intel-derived.js
497e5ae061a13d1687f656234589860eac9539e059cc2fa4e60e96d51c721456 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/MetalStatistics-analysis.js
f74b1b55a5e94b9883575cad5122559cf59b54c07d92b34a562b771bb7146fa9 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/MetalStatistics-counters.plist
22f228ed01b873b95624e31856894e69caf0aa1583056a5e236b9acc739f894c *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/MetalStatistics-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeBasic-analysis.js
5bd3f6df0bf7a895e606d3ed466e5ee041311b6dba99a20d051311915f9ef642 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeBasic-counters.plist
3eba63962923da5b6648e38211abfa34e21c547fd96c0e3ac354888fb31aed76 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeBasic-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtended-analysis.js
2d9511c237d8ef7ff11dcb912e0834a7ea60662e95c152f88d3adfa5ae67d232 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtended-counters.plist
465dc5fd7ac00e36d40ebf5b5bed0eef585ca77e254e76510fbd759c5dfcd4e2 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtended-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtra-analysis.js
203a69cad8326d45bd95d4d0df98db42133f1c7db85e20c876a098ea225bd61d *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtra-counters.plist
b685ca9f218749823fe4f3c4f2b48e4ea08e9d04b82532eaaedda95da9cfe259 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtra-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeL3Cache-analysis.js
cef3a14851a0cf1e616f4ba904406fe81efb6dd63aa7a5092463b2485f58cbb1 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeL3Cache-counters.plist
960ae6159eacf6a5f73060d7c309b6f1d33b742754e4417c7dee19425c227752 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeL3Cache-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/HDCAndSF-analysis.js
09ab6682077f740bcdb3f7a7978448483905fdb96289180b3fcc448d80c5c248 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/HDCAndSF-counters.plist
75c9b724d8c4edff2ecb19aa58b8d32964037fff8d2f3d4266859c727ae07e9b *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/HDCAndSF-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_1-analysis.js
f4911f2161a396d70a82808a7382772d86cb43c169693f83946c28997ee9d861 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_1-counters.plist
fd726e7546e1c282d52b6b33c5a70c316e205ee821139681f1b3d265ec4f0e94 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_1-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_2-analysis.js
5bb7d25957b82b99a05fbba07ce288a1ddceb352a71e726f2eab6ecdc95de34b *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_2-counters.plist
db7abf337fd2652fc547123da390d750dc66c6696c4213b73412c80a275e6591 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_2-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_3-analysis.js
e7b689c0760d86447b47795ffc97dab0c73f4a2d3a00c6ec8da2372584806585 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_3-counters.plist
4247fd3fec6a71aefd3f887c2dd54400a296f1e60bc2261bda9384b57db553b1 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_3-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryReads-analysis.js
27f86a9e64d4f1a8356468f3ef2e7941636d566855b4961fd902bb71a99ad837 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryReads-counters.plist
034c14c1cadc6b7a35f0a779500a8d3b12b6b35e94c136a63d2084bf1af3ae46 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryReads-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryWrites-analysis.js
b103902a3b0ed66b02222982f47bfb9d9b9d0de796ad7c76343bc98b320ec2e5 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryWrites-counters.plist
516abc6272f719e85a2a733427e63c2f444eade7f786286522405a58be0ccbbc *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryWrites-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RasterizerAndPixelBackend-analysis.js
8b2a82aeca01db7ef1c1f10f93ea2af1d7cd652fcfc54900f4fc6e87c4538c95 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RasterizerAndPixelBackend-counters.plist
594c929f5bbc76f081c4917abe376a2301a08851d13f557824f67b0cd7df7935 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RasterizerAndPixelBackend-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderBasic-analysis.js
9398649f76a4c594935ed2039bffa31804e201b6f06daee657eaa23b09c1b7ae *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderBasic-counters.plist
3bd58e5b0d9c2dee46ee0b4c66ac40b31307ecbc64b588b6f9a1f4082a0887ac *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderBasic-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderDX1x-analysis.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderPipeProfile-analysis.js
91d37256a81bc7b19679b3d739e94097d28cbad1398b5df6b3e4ecf7b6a19848 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderPipeProfile-counters.plist
c5fd64b6ade816803f8cfffff140fffc08579afafab02e703f6cb1a37e7b70c0 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderPipeProfile-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/Sampler-analysis.js
36539837e0152f940b8b989dc5d6aef15309c21aa3992810a0018f20ccd9e14a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/Sampler-counters.plist
26a510292b4cf37a82531cd79bf93712fbe224d6a70b68b0ebecc2e644932d61 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/Sampler-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_1-analysis.js
5b927c12ed5ce0482bab6e988c97da41b9f35455c82b0eece45e402594df962a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_1-counters.plist
71e6ab7f49a84564578236d596a35fae3b36c0c1af0b39fc1a602d3fc42f175e *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_1-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_2-analysis.js
b9fe583dbf8ca7542e5a24d7537f8fb946f3886f92184751326fe5cb40f04676 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_2-counters.plist
bca6a9d70c3b6907a6d0d1390ac6ae2e3bdaf2832cd70c19389c7d18d4a1281d *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_2-derived.js
b9926382bdbfd654471db03d3159b83800a549ec0b0081698553edf40a031298 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/Resources/runtime.gpuencode.split
54c07b4c0c0587dc53fa4b37dec98526993eb4eae392938164f42157b4e90378 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/_CodeSignature/CodeResources
516bc3d1b3ae6141bf8e6996e2685daffdf0dd409b21b70f2283226d9f416c05 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/version.plist
780c55e5fea41bc3f3a32ee997cf5d29ee2c99e6252cb6667e305d98df518bfd *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsGLDriver.bundle/Contents/Info.plist
67a86425a7e0832d8fb952075be312b907647a2d0dc6f13e798b82e9993a2a8d *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsGLDriver.bundle/Contents/MacOS/libigdmd.dylib
2dd3e1e3827dc32b1cebae2ef19750f5019320fe632b9641dcad8566044926b1 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsGLDriver.bundle/Contents/PkgInfo
54c07b4c0c0587dc53fa4b37dec98526993eb4eae392938164f42157b4e90378 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsGLDriver.bundle/Contents/_CodeSignature/CodeResources
516bc3d1b3ae6141bf8e6996e2685daffdf0dd409b21b70f2283226d9f416c05 *Macintosh HD/System/Library/Extensions/AppleIntelICLGraphicsGLDriver.bundle/Contents/version.plist
7d57c34c0e38419d80da377faf038a0ec49365e5dc7cfe45345267b477c61929 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Info.plist
32edfdfa017f831beadd7a02d06648e0936fe7c92def70c584911897c846ba09 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/MacOS/libigdmd.dylib
2dd3e1e3827dc32b1cebae2ef19750f5019320fe632b9641dcad8566044926b1 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/PkgInfo
497e5ae061a13d1687f656234589860eac9539e059cc2fa4e60e96d51c721456 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/MetalStatistics-analysis.js
37288130dcd0074f0c4225374df5c4a6b84f15cf8606f60fd4bdf07826f56532 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/MetalStatistics-counters.plist
992cb673866a02847bf5fe5950f09fa8568313080924ab3a7a93100304c187dc *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/MetalStatistics-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeBasic-analysis.js
2fd4543fee2b05b1470f3287075b87f50ded624cb85f55ed0fb14374df489d2f *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeBasic-counters.plist
3eba63962923da5b6648e38211abfa34e21c547fd96c0e3ac354888fb31aed76 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeBasic-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtended-analysis.js
df098d3f0c77b98c517a3f7ffa81319c61867a9e64a87a566a54c188543d02e6 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtended-counters.plist
465dc5fd7ac00e36d40ebf5b5bed0eef585ca77e254e76510fbd759c5dfcd4e2 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtended-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtra-analysis.js
9d120061b0be1fbc84f18b0309178855b63ac02e63f393eb57e7800203a95569 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtra-counters.plist
b685ca9f218749823fe4f3c4f2b48e4ea08e9d04b82532eaaedda95da9cfe259 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeExtra-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeL3Cache-analysis.js
dddc46f911e4ddc6ba4cbc09336f01ad02de75d88a865eaf83a3668aa08d8469 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeL3Cache-counters.plist
960ae6159eacf6a5f73060d7c309b6f1d33b742754e4417c7dee19425c227752 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/ComputeL3Cache-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/HDCAndSF-analysis.js
181e9e90bc530f4c0bdd8e9cff354e80fd0bc8faf6df178ae1feb900c7b57eb2 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/HDCAndSF-counters.plist
a2774b9ea6dd88af2cc3375e998d551a724ab462958f4d479dd3c0af32ae8b24 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/HDCAndSF-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_1-analysis.js
0fafe318592b85499d00d3191a6231edd5c8567a2847192fabd3433b3d254ba3 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_1-counters.plist
8aa49d63da57a3cd3e035cf24dba00718719dfb6603e70643d5fe4ac0e56e390 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_1-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_2-analysis.js
521cf3d47b7af17b92a72547ecf2830eaae643a3563276c5c841946798ecfb33 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_2-counters.plist
7e5973c8505c9f317adff3391f4d026ceda2d2079a59ff181c013585114f19a7 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_2-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_3-analysis.js
c7deb47291339f1fe7758c26bd328b6d56c4956adcd7716b1bebc427fb9c06d3 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_3-counters.plist
7655eaa2f7d02e01bf85af8c447741291dfe1e1427e203b07ee80f08bd758a30 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/L3_3-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryReads-analysis.js
a9c73cad5ac4913114d6ebf288c1766bfe420e1d0668e972b92e5013cbe2de06 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryReads-counters.plist
6d03c4834109509819449a008d8f530f6b455bf8be1a17b37d27bf6a18df72d9 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryReads-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryWrites-analysis.js
48336e4422cba27d721404ec63badb24ea8f7d3ef54b64ba897c43371fbeb729 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryWrites-counters.plist
27e80cf5aba2c807c9a8cadf893715a3a36d12bdb74c50daa5b767aeef0bce94 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/MemoryWrites-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RasterizerAndPixelBackend-analysis.js
b689c1d849d9c3b388ba1bc4da7b06fcaef5467e719273fb094848f401d55494 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RasterizerAndPixelBackend-counters.plist
d24714bffa3287ff716203b1836a9d977bdc0504d3ae2212b16b4e26a78b1151 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RasterizerAndPixelBackend-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderBasic-analysis.js
d672f77f7fe3ed03fd479c196f4c2dfe4a163d6ca1263d217120b6300b43f4ce *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderBasic-counters.plist
e74e2cc047ffb054ee4b734c0b7a9d433fb8c061a9e1591d95d61cc668ad4ce9 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderBasic-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderDX1x-analysis.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderPipeProfile-analysis.js
a6e66d08ab3509e3dedc17f79917cc418c2e79ff3c16e763f6c0dc3e5dcbf2c7 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderPipeProfile-counters.plist
bc0aedbe577908f291e99bb32d808595b7576ba9ad1e3bd5385536cff0490330 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/RenderPipeProfile-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/Sampler-analysis.js
4952850b44afda92318e7a4f07b40206388bbef7ddf45ec20bb57ea3e407e6ee *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/Sampler-counters.plist
56283690d1f5b91bce1ffc8f3c5405b41c1cf5dd02afad47ef8b1bb2400bc215 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/Sampler-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_1-analysis.js
2fb9e7b6e0b2ff84a489112abcabba2956574d4a470bd8eebdce30f8421a2685 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_1-counters.plist
41d8152c8bdc4036fab45b9e3f58f8267674993265558a8a8a60473d57cbd125 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_1-derived.js
dc37496e298322b88be5ef16e5dffaba0480258becf67fb2e72496da5fdd336a *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_2-analysis.js
98de8e1bf2920effba8e5d2ac5c013f8468df5206fabc0b5971038ac145960e2 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_2-counters.plist
2e4965160410af7d0968550b83ce6381fba72f29cf341415b05697cd2b04d010 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/autocorr1/TDL_2-derived.js
244adaa8f0586999c13d34a93084d31ac9f9c50105f28a9c637fcd2c89add308 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/Resources/runtime.gpuencode.split
54c07b4c0c0587dc53fa4b37dec98526993eb4eae392938164f42157b4e90378 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/_CodeSignature/CodeResources
516bc3d1b3ae6141bf8e6996e2685daffdf0dd409b21b70f2283226d9f416c05 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsMTLDriver.bundle/Contents/version.plist
e73c6b4156d2af74034d312007e64b021839a7998642535b4ea39f055821e293 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsGLDriver.bundle/Contents/Info.plist
1bf741b008841f0f388eb9b309ee64c644b3d5f097db5163af4e035db7855bb5 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsGLDriver.bundle/Contents/MacOS/libigdmd.dylib
2dd3e1e3827dc32b1cebae2ef19750f5019320fe632b9641dcad8566044926b1 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsGLDriver.bundle/Contents/PkgInfo
54c07b4c0c0587dc53fa4b37dec98526993eb4eae392938164f42157b4e90378 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsGLDriver.bundle/Contents/_CodeSignature/CodeResources
516bc3d1b3ae6141bf8e6996e2685daffdf0dd409b21b70f2283226d9f416c05 *Macintosh HD/System/Library/Extensions/AppleIntelKBLGraphicsGLDriver.bundle/Contents/version.plist
12913116a90b3875e42f17ab42261875205e3cd5463fb7744b1a488b24df67c2 *Macintosh HD/System/Library/KernelCollections/SystemKernelExtensions.kc
```

## Git

- `.gitignore` ignores `reference/apple-extracted/` (Apple binaries from the guest, marked as local reverse-engineering reference only) and `reference/open-gpu-kernel-modules/`. It doesn't ignore `reference/apple-kexts/`. `git check-ignore -v` matched neither `SystemKernelExtensions.kc` nor `IOGPUFamily.kext/Contents/Info.plist` (exit 1), and no `.gitattributes` rules were found.
- Before this manifest was written, `git status` showed 155 untracked files under `reference/apple-kexts/`: these 143 plus the 12 in `sonoma-basesystem/`.
- `SystemKernelExtensions.kc` is 365,887,488 bytes (about 349 MiB). GitHub rejects files over 100 MiB unless they use Git LFS, so a plain `git add reference/apple-kexts/` followed by a push would fail. Nothing is staged. The user still needs to choose: ignore `reference/apple-kexts/` (or `*.kc`), use LFS, or commit only the manifests and small files. No push.

## Open items

- The source VMDK's SHA-256 hasn't been computed.
- The Metal and GL driver executables haven't been found. The next read-only step is to locate the dyld shared cache on this container's Preboot volume. That doesn't need the running VM.
- The fileset-entry offsets inside `SystemKernelExtensions.kc` haven't been recorded.
