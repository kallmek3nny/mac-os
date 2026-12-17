# GA107 boot facts in the standalone capture bundle

`NVVbiosCapture.kext` 0.1.1 can collect the VBIOS, Falcon capacities, and FWSEC
fuse evidence during one diagnostic boot. Append
`nvvbios-boot-facts=1` alongside the existing capture arguments. The new
option samples BAR0 after exact GA107 PCI and silicon identity checks. It
reports GSP and SEC2 Falcon IMEM/DMEM capacities, GSP RISC-V capability, and the
GSP debug fuse. With a complete FWSEC V3 image it reads the version fuse
selected by the actual descriptor's ucode ID. All accesses are reads. The
procedure and the bundle are in `OPERATOR-ACTION-3050-kextload.md`.

## Evidence and limits

- OpenRM selects the GA100 debug and version-fuse readers for GA107.
  `kernel_gsp_ga100.c` and `ampere/ga100/dev_fuse.h` give the debug-disable
  register at `0x82074c` and the 16 one-indexed ucode slots at `0x8241c0` with
  stride 4. `nvkm_falcon_oneinit()` in [Linux v6.12 nouveau](https://github.com/torvalds/linux/blob/v6.12/drivers/gpu/drm/nouveau/nvkm/falcon/base.c)
  decodes `HWCFG[8:0]` and `HWCFG[17:9]` as 256-byte IMEM and DMEM block counts.
- The saved Linux trace reads `0x8182074c = 0x1` (production mode), reads
  `0x818241e0 = 0x3` just before FWSEC (slot 9, version 2), then writes ucode ID
  `0x9` to `0x81111198`. These observations are at `mmio-boot.log` lines 69494,
  69511, and 70105 respectively. They corroborate the register selection and
  bitmask decoding. The trace lacks both Falcon HWCFG memory-size reads, so the
  capacity fixtures are synthetic.
- Passing the fuse check means the selected descriptor advertises the measured
  version. The existing FRTS planner still validates the signature location and
  image layout. The capture publishes no execution or authentication result.
  The existing WPR facts observer handles the separate SEC2 Booter fuse.
- The 0.1.1 bundle passed the native macOS 15.7.9 build, OpenCore Mach-O check,
  and target 25G342 KDK symbol resolution. The acquisition suite passed 808
  checks under g++ and MSVC. The FWSEC parser, FRTS planner and runner, SEC2 fuse, GSP prefix, and
  GSP completion suites passed. A physical macOS run and a complete target
  VBIOS remain pending.
