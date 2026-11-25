# GSP-RM 595.84 reference recovered — 2026-11-15

The full GA10x GSP-RM image is now available as an external reference input:

`F:\nv3050-build-vm\firmware-reference\595.84\gsp_ga10x.bin`

It was extracted as data from NVIDIA's official package, without running the
installer. The binary remains outside the repository.

## Provenance

- Package: <https://download.nvidia.com/XFree86/Linux-x86_64/595.84/NVIDIA-Linux-x86_64-595.84-no-compat32.run>
- Published checksum: the same URL with `.sha256sum` appended.
- Package bytes: **316272342**.
- Package SHA-256, verified before extraction:
  `9e4f5d56e74e1ec12a05b2b0afda893c3187da71cbd8fb14c1a394bbeeeb4148`.
- Archive member: `firmware/gsp_ga10x.bin`.
- Image bytes: **72865776**, matching the size previously recorded on the laptop.
- Image SHA-256:
  `1c107d18cd63a08fd4ba78706809825c756db2b4a556c453fb5c003976839946`.
- Embedded `.fwversion`: **595.84**, followed by a NUL byte.
- License: <https://download.nvidia.com/XFree86/Linux-x86_64/595.84/license.txt>.

The package's Makeself header identifies Zstandard compression and payload
line 1018. Python read that payload directly and extracted only the named image.
The external directory also holds `provenance.json`, `rm-image-plan.txt` and
`elf-section-inspection.txt`. No hash of the laptop's original copy was recorded,
so byte identity to that earlier copy is not claimed.

## Production-parser result

A strict g++ C++17 read-only probe included the unchanged production
`NVGspRmImage.hpp` and called `nvGspPlanRmFirmwareImage` on the recovered bytes:

| Field | Result |
|---|---|
| Planner verdict | 1, `ok` |
| ELF machine | 243, RISC-V |
| ELF section count | 17 |
| `.fwimage` file offset | 64 |
| `.fwimage` bytes | 72822784 |
| Radix3 allocation bytes | 72974336 |
| Radix3 allocation pages | 17816 |
| Container / Radix3 verdicts | 1 / 1 |
| `.fwsignature_ga10x` offset / bytes | 72859755 / 4096 |

An independent Python ELF-header/section-table read reproduced the image span
and page calculation. This validates parsing and staging geometry; no GPU
mapping, authentication, boot or execution was attempted.

## Release coherence still open

The recorded inputs are from distinct releases:

- Existing bootloader and Booter Load/Unload fixtures: **570.144**.
- Recovered GSP-RM image, matching the laptop's recorded driver version: **595.84**.
- Vendored OpenRM `version.mk`: **610.57.04**.

Availability of this image does not establish a compatible firmware/RPC set.
The truncated VBIOS still prevents extracting the target's real FWSEC image.

A separate source-matched 610.57.04 reference set has since been recovered;
see `reference/recon-reports/gsp-61057-reference-set.md`. Its three boot
components are byte-identical to the older-labelled fixtures, while its RM
image is distinct. This does not make the 595.84 RM image interchangeable.

## Release-check implementation in progress

The existing container helper has been extended in isolated commit
`8641b4b40a22bc626a00680ed1555eb60c76e8ed` (t-24dd4f), now integrated into main.
`nvGspReadGa10xFwMetadata` selects the three bounded sections through the same
ELF walker. `nvGspPlanGa10xFwForRelease` checks an explicit expected version
before returning image/signature spans, mirroring OpenRM's version-first order.

On this recovered image, the helper returned:

| Expected release | Result |
|---|---|
| 595.84 | accepted |
| 570.144 | firmware-release-mismatch |
| 610.57.04 | firmware-release-mismatch |

Both mismatches preserve the caller's output. The synthetic ELF32/64 suite
passes 297 checks; the existing RM-image suite passes 45. The new header also
passes native Apple kernel-mode syntax. External probe output is saved beside
the image as `release-plan.txt` and `metadata-native-syntax.log`.
