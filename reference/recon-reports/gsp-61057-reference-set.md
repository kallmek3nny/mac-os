# Release-matched GA10x reference inputs — 2026-11-15

A **610.57.04** reference set is available outside the repository at
`F:\nv3050-build-vm\firmware-reference\610.57.04`. This matches the vendored
OpenRM `version.mk`. Production parsers accept the new RM container, and the
three extracted boot components are byte-identical to the existing fixtures.

## Inputs and hashes

| Component | Bytes | SHA-256 |
|---|---:|---|
| GSP-RM image | 84310168 | `c0156954f3e048d56011524e0c2ae2881bb6db8173b53f9b2f4eb94197f02999` |
| RISC-V bootloader | 24684 | `82428f532240727e95bb3083fbaaba9b2cc7b937314323f2d546ce7245f27fad` |
| Booter Load | 61304 | `4497e3eff7e95c774b8a569d17b27c08c9650158d10b229d2be81cdcad9a085b` |
| Booter Unload | 41080 | `8e63db5b78d7d3e349f20a2d11099c3d7109081393cb09ffc0a28133324ae009` |

RM is the file `gsp_ga10x.bin` at the external root. The boot components are
under its `boot-components/nvidia/ga102/gsp` directory, with 610.57.04 filenames.
The official extractor maps GA107 to GA102's GSP directory (lines 695–697).

## Provenance

The RM image was extracted as Zstandard/tar data from
<https://download.nvidia.com/XFree86/Linux-x86_64/610.57.04/NVIDIA-Linux-x86_64-610.57.04-no-compat32.run>.
The installer was not executed. Its **345462528 bytes** matched NVIDIA's
published SHA-256:
`83619d878211aadf4c7e1c5de3d2a865c9936fb2dfa5c1b4c3aabccc20c3f283`.

The boot components were produced by the unmodified, same-tag official
`nouveau/extract-firmware-nouveau.py`, SHA-256
`2d33eb0fc95113cf03c50cb2f884bc96b2be267921b3f30bc29cde006f7aa16e`.
Only its production GA102 Booter Load, Booter Unload and GSP bootloader data
functions were invoked. Before extraction, all three local generated C inputs
were compared against the exact 610.57.04 GitHub tag after LF normalization:

| Generated input | Upstream SHA-256 |
|---|---|
| `g_bindata_kgspGetBinArchiveBooterLoadUcode_GA102.c` | `04cd3db7f670adc4efd79d2e76217bb809fffddfbd6f1af884cde2af26dd39af` |
| `g_bindata_kgspGetBinArchiveBooterUnloadUcode_GA102.c` | `52c4880de085eafd8002170c584d5bd8e8169afb102afbab92640009169108c7` |
| `g_bindata_kgspGetBinArchiveGspRmBoot_GA102.c` | `35e5aa9075ad3898b6022ffd5820c953d809caa7dabd530cfc1a83dc2a67c5bd` |

These files are under `src/nvidia/generated` in NVIDIA's same-tag repository.
The external `matched-reference-set.json` records URLs, hashes, local raw and
normalized source hashes, output hashes and fixture comparisons. Signed binary
images remain outside this repository under their existing licensing policy.

## Production-parser observations

The current `NVGspFwContainer.hpp` and `NVGspRmImage.hpp` helpers returned:

- Embedded release **610.57.04**; exact expected release accepted.
- Expected 595.84 and 570.144 refused as release mismatches, outputs preserved.
- `.fwversion` offset **84258916**.
- `.fwimage` offset **64**, bytes **84258816**.
- `.fwsignature_ga10x` offset **84303982**, bytes **4096**.
- Radix3 staging: **84434944 bytes / 20614 pages**.

The external `release-plan.txt` captures the read-only probe, which exited 0.

The extracted bootloader, Booter Load and Booter Unload were also compared
byte-for-byte against the repository's corresponding 570.144 fixtures: all
three are identical. This identity applies only to those three files. The
595.84 and 610.57.04 RM images differ, and their RPC ABIs are not assumed
interchangeable. Original fixture names/provenance remain as recorded.

## Remaining inputs and proof

This establishes release-matched reference data, not firmware authentication
or hardware execution. The target's full VBIOS/FWSEC image, runtime fuse values,
GPU-domain mappings and live binding/boot evidence remain open.
