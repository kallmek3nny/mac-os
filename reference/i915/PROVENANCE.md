# `reference/i915/` — where these headers came from

Vendored from `torvalds/linux`, tag **v6.12**, unmodified. The initial set was
fetched 2026-08-15 over HTTPS from `raw.githubusercontent.com`; later additions
and their fetch URLs are recorded below. Each file is byte-identical to its
upstream path (subject to the checkout line-ending caveat below).

| File | Upstream path in v6.12 | Bytes |
|---|---|---|
| `i915_reg.h` | `drivers/gpu/drm/i915/i915_reg.h` | 192,954 |
| `i915_reg_defs.h` | `drivers/gpu/drm/i915/i915_reg_defs.h` | 10,488 |
| `i915_pciids.h` | `include/drm/intel/i915_pciids.h` | 28,456 |
| `skl_universal_plane_regs.h` | `drivers/gpu/drm/i915/display/skl_universal_plane_regs.h` | 22,190 |
| `intel_display_reg_defs.h` | `drivers/gpu/drm/i915/display/intel_display_reg_defs.h` | 1,996 |
| `intel_display_power.h` | `drivers/gpu/drm/i915/display/intel_display_power.h` | 9,502 |
| `intel_de.h` | `drivers/gpu/drm/i915/display/intel_de.h` | 6,503 |
| `intel_display_device.c` | `drivers/gpu/drm/i915/display/intel_display_device.c` | 49,183 |
| `intel_display.c` | `drivers/gpu/drm/i915/display/intel_display.c` | 250,964 |
| `intel_lrc_reg.h` | `drivers/gpu/drm/i915/gt/intel_lrc_reg.h` | 2,746 |
| `intel_engine_regs.h` | `drivers/gpu/drm/i915/gt/intel_engine_regs.h` | 12,482 |
| `intel_gpu_commands.h` | `drivers/gpu/drm/i915/gt/intel_gpu_commands.h` | 20,303 |
| `intel_gt_regs.h` | `drivers/gpu/drm/i915/gt/intel_gt_regs.h` | 65,408 |
| `intel_gtt.h` | `drivers/gpu/drm/i915/gt/intel_gtt.h` | 21,188 |
| `intel_ggtt.c` | `drivers/gpu/drm/i915/gt/intel_ggtt.c` | 42,578 |
| `intel_uncore.h` | `drivers/gpu/drm/i915/intel_uncore.h` | 16,830 |
| `intel_uncore.c` | `drivers/gpu/drm/i915/intel_uncore.c` | 90,545 |
| `intel_execlists_submission.c` | `drivers/gpu/drm/i915/gt/intel_execlists_submission.c` | 127,198 |
| `intel_lrc.c` | `drivers/gpu/drm/i915/gt/intel_lrc.c` | 46,383 |
| `intel_engine_cs.c` | `drivers/gpu/drm/i915/gt/intel_engine_cs.c` | 71,125 |
| `intel_lrc.h` | `drivers/gpu/drm/i915/gt/intel_lrc.h` | 4,046 |
| `intel_gt_irq.c` | `drivers/gpu/drm/i915/gt/intel_gt_irq.c` | 16,983 |
| `intel_gt_irq.h` | `drivers/gpu/drm/i915/gt/intel_gt_irq.h` | 1,821 |
| `i915_irq.c` | `drivers/gpu/drm/i915/i915_irq.c` | 42,446 |
| `display/intel_pps_regs.h` | `drivers/gpu/drm/i915/display/intel_pps_regs.h` | 3,433 |
| `display/intel_backlight_regs.h` | `drivers/gpu/drm/i915/display/intel_backlight_regs.h` | 4,628 |
| `display/intel_pps.c` | `drivers/gpu/drm/i915/display/intel_pps.c` | 53,524 |
| `display/intel_backlight.c` | `drivers/gpu/drm/i915/display/intel_backlight.c` | 58,561 |
| `soc/intel_pch.h` | `drivers/gpu/drm/i915/soc/intel_pch.h` | 3,636 |
| `soc/intel_pch.c` | `drivers/gpu/drm/i915/soc/intel_pch.c` | 9,614 |
| `intel_reset.c` | `drivers/gpu/drm/i915/gt/intel_reset.c` | 45,338 |
| `gen8_engine_cs.c` | `drivers/gpu/drm/i915/gt/gen8_engine_cs.c` | 22,851 |
| `intel_engine.h` | `drivers/gpu/drm/i915/gt/intel_engine.h` | 11,985 |
| `intel_gt.h` | `drivers/gpu/drm/i915/gt/intel_gt.h` | 7,277 |
| `intel_gt.c` | `drivers/gpu/drm/i915/gt/intel_gt.c` | 26,844 |
| `i915_drv.h` | `drivers/gpu/drm/i915/i915_drv.h` | 24,898 |
| `i915_pci.c` | `drivers/gpu/drm/i915/i915_pci.c` | 26,765 |
| `intel_workarounds.c` | `drivers/gpu/drm/i915/gt/intel_workarounds.c` | 91,984 |
| `intel_mocs.c` | `drivers/gpu/drm/i915/gt/intel_mocs.c` | 19,666 |
| `intel_engine_types.h` | `drivers/gpu/drm/i915/gt/intel_engine_types.h` | 18,501 |
| `intel_sseu.c` | `drivers/gpu/drm/i915/gt/intel_sseu.c` | 24,672 |
| `intel_sseu.h` | `drivers/gpu/drm/i915/gt/intel_sseu.h` | 5,198 |
| `intel_gt_mcr.c` | `drivers/gpu/drm/i915/gt/intel_gt_mcr.c` | 27,647 |

## The three `gt/` headers, vendored 2026-08-26, and what they retire

The first nine files above are all DISPLAY. That was not an oversight at the
time and it became the single measurement shaping six sessions of GT work:
greps of this directory for `LRC`, `CTX_DESC`, `RING_BUFFER_START`,
`RING_BUFFER_CTL`, `BB_PER_CTX` and `CTX_TIMESTAMP` returned **ZERO matches**,
recorded in `intel-handoff35.md` §1 and re-measured in `intel-handoff36.md` §1.
i915 keeps the logical ring context layout under `drivers/gpu/drm/i915/gt/`,
which had never been fetched. Every number in `phase0-kext/IntelGtImage.hpp`
was therefore this project's own choice, spelled `POLICY` for that reason, and
`intel-handoff36.md` §1 is explicit that composing a context descriptor from
policy and writing it to a real execlist port is a guess submitted to silicon
rather than a bringup step.

These three close that gap. They are fetched the same way as the nine above —
HTTPS from `raw.githubusercontent.com`, tag `v6.12`, byte-identical, unmodified.
md5 at vendor time: `intel_lrc_reg.h` `c0e79db0541955adede031f9d088ce27`,
`intel_engine_regs.h` `973fcd212876db8419a5c7eb2bedc7ae`,
`intel_gpu_commands.h` `adba5434b0c0a53d24d1311c6e054d2b`.

**Read `intel_lrc_reg.h`'s slot numbering carefully, because the `+ 1` is the
whole point.** `CTX_RING_HEAD` is spelled `(0x04 + 1)`, and what that names is
the index of the **value** dword — so the OFFSET dword sits at slot `0x04` and
the pair occupies 4/5. Read that way the file gives HEAD at 4/5, TAIL at 6/7,
START at 8/9 and CTL at 10/11, which is **exactly the layout
`IntelGtImage.hpp` chose as policy**. The project's guess is corroborated by
upstream rather than corrected by it; that is a much better outcome than
agreement would have been if the layout had been read off these files in the
first place, because the two derivations are independent.

`CTX_CONTEXT_CONTROL (0x02 + 1)` is the other half. The slot 2/3 pair had no
citation in this tree at all, which is why `phase0-kext/IntelGtProbe.hpp` fills
it from a constant that was named `IG_GTP_FIRST_PAIR_UNCITED` until this
vendoring retired the name (it is `IG_GTP_FIRST_PAIR_I915_0x244` now), and why
`intel-handoff36.md` §6 item 5 calls it a hole in the design rather than a
solved problem. `intel_engine_regs.h` supplies the offset that belongs there —
`RING_CONTEXT_CONTROL(base)` at `(base) + 0x244` — which matches the value the
probe was already passing. Same shape as the ring block: guessed, then
corroborated.

`intel_gpu_commands.h` is vendored alongside them for `MI_LOAD_REGISTER_IMM`,
whose encoding `IntelGtCmd.hpp` composes from policy, and for `MI_NOOP` — the
zero word at slot 0 that the image writer emits.

The caveat below applies to these with more force than to the display files,
not less: no register in any of the three has been WITNESSED on this machine.
`igpu-results/` captured a render engine that was IDLE. A constant citable to
these headers is `I915`, never `OBSERVED`.

The two `.c` files above are `.c` rather than `.h`, vendored 2026-08-15 for two
facts that live only in code and cannot be read off a header:

- **Transcoder addressing on Gen12 is a per-platform TABLE, not arithmetic.**
  `i915_reg.h` defines `TRANS_HTOTAL()` in terms of `_MMIO_TRANS2`, which indexes
  `trans_offsets[]` — a field filled in per platform. `intel_display_device.c`'s
  `XE_D_DISPLAY` block is where Tiger Lake's actual values are:
  A `0x60000`, B `0x61000`, C `0x62000`, D `0x63000`. The uniform `0x1000`
  spacing is a property of that table, not a rule, and the same block shows
  Gen12 does NOT list `TRANSCODER_EDP` at all.
- **Every timing field is stored as value − 1.** `intel_display.c:2741-2743`
  writes `HACTIVE(crtc_hdisplay - 1) | HTOTAL(crtc_htotal - 1)`, and the readback
  at 2911 adds 1 back. `PIPESRC` at 2814 does the same with `width - 1` and
  `height - 1`. A decode that omits the `+1` is off by exactly one, which a mode
  still nearly works under — the reason it is worth pinning rather than assuming.

`TRANSCONF` is the trap those two files together expose: `i915_reg.h:1698`
defines it as `_MMIO_PIPE2`, so it lives in the PIPE block (`0x70008` + pipe
delta) while being indexed by the TRANSCODER. A single
`translate(base, offset)` helper would place it at `0x60008`, which is
`_TRANS_HSYNC_A` — a real register that reads and writes without faulting. This
is the Intel-side instance of the same hazard `nvGspFalconReg()` /
`nvGspRiscvReg()` are kept separate for.

Licence is SPDX `MIT` on the display files and `MIT` on `i915_reg.h`; the
headers carry their own notices and those are left intact.

## The eight hardware-path files, vendored 2026-10-12

The twelve files above can describe what the GT would execute; none of them
describes how to make it executable. Greps of this tree on 2026-10-12 for
`FORCEWAKE`, `GuC`, GGTT PTE writes and interrupt handling returned **zero**
matches in `phase0-kext/`, and `reference/i915/` held no file that defines a
forcewake register at all. These eight close that: power-well wake
(`intel_gt_regs.h`, `intel_uncore.[ch]`), the GGTT page-table format
(`intel_gtt.h`, `intel_ggtt.c`), and execlist submission
(`intel_execlists_submission.c`, `intel_lrc.c`, `intel_engine_cs.c`).

Same fetch as the rest: HTTPS from `raw.githubusercontent.com`, tag `v6.12`,
byte-identical, unmodified. md5 at vendor time:

- `intel_gt_regs.h` `abe340379c4cf30376e465701f01d38a`
- `intel_gtt.h` `22201b32bafdb1d5ddd4699aa91b4deb`
- `intel_ggtt.c` `5fd9e39eda585b6311d95de32aa81f04`
- `intel_uncore.h` `b222462944c10c102f0e0b4cb2c2bec8`
- `intel_uncore.c` `c288543091fdfdea71f27004a914070b`
- `intel_execlists_submission.c` `18d6a8e9be7c04a9c40450b406ca019d`
- `intel_lrc.c` `3750c37cc6cd8a5b62cce7aaea49fc2a`
- `intel_engine_cs.c` `7678f8a9805f8d474cfa0482314be84e`

First consumer: `phase0-kext/IntelGtForcewake.hpp`, whose register and bit
constants and whose 43-row copy of `__gen12_fw_ranges[]`
(`intel_uncore.c:1337-1436`) are re-derived from these files by
`tools/check-registers.py` (`intel_gt_forcewake_checks`).

The `.c` files are larger than anything vendored before, and they are here
for the PROTOCOL, not for constants: `intel_uncore.c:294-310`
(`fw_domains_get_normal`) is the acquire order this tree follows, and
`:203-248` is the fallback toggle it deliberately does not implement yet.

## `intel_lrc.h`, vendored 2026-10-12, and the two bugs it exposed

Same fetch, tag `v6.12`, byte-identical; fetched twice, md5 both times
`ceead4c4bb890316d7102dcb0008d53c`. Vendored because `intel_lrc.c:1517-1531`
(`lrc_descriptor`) uses the context-descriptor bit names but `intel_lrc.c` does
not define them -- `intel_lrc.h:90-114` does.

Checking `phase0-kext/IntelGtExec.hpp` against this file and `intel_gtt.h`
found two wrong values, both fixed the same day and both now pinned by
`tools/check-registers.py` (`intel_gt_exec_checks`):

- PTE address mask was bits 47:12; `intel_gtt.h:100` `GEN12_GGTT_PTE_ADDR_MASK`
  is `GENMASK_ULL(45, 12)`.
- the software context id sat at bit 32; Tiger Lake (IP 12.0, below 12.55)
  uses `intel_lrc.h:103` `GEN11_SW_CTX_ID_SHIFT` = 37, width 11.

Still NOT implemented and recorded as open (intel-handoff44): `lrc_descriptor`
also sets `GEN8_CTX_PRIVILEGE` (bit 8) and an addressing mode at bit 3; our
descriptor sets neither.

## The three interrupt files, vendored 2026-11-01, for GT-2

Until now this directory held the Gen11 interrupt register and bit definitions
but none of the code that programs them: `intel_gt_regs.h:1562-1615`
(`GEN11_GT_INTR_DW`, `GEN11_RENDER_COPY_INTR_ENABLE`, `GEN11_INTR_IDENTITY_REG`,
`GEN11_IIR_REG_SELECTOR`, `GEN11_BCS_RSVD_INTR_MASK`), `i915_reg.h:2599`
(`GEN11_GFX_MSTR_IRQ`), `intel_execlists_submission.c:3512-3513`
(`irq_enable_mask`, `irq_keep_mask`) and `intel_gpu_commands.h:45`
(`MI_USER_INTERRUPT`). A glob of this directory for `*irq*` matched nothing.
GT-2 needs the order and the values i915 uses, not only the offsets, so these
three are here for the PROTOCOL, like the `.c` files of 2026-10-12:
`intel_gt_irq.c` holds the Gen11 GT identity and bank handlers and
`gen11_gt_irq_reset` / `gen11_gt_irq_postinstall`, `intel_gt_irq.h` declares
them, and `i915_irq.c` is the device-level code that calls them.

Same fetch as the rest: HTTPS from `raw.githubusercontent.com`, tag `v6.12`,
byte-identical, unmodified. md5 at vendor time:

- `intel_gt_irq.c` `c12cc4e45cfbda1adfe38748a404a071`
- `intel_gt_irq.h` `59dcb3eb91495abf43b50de576e43b3c`
- `i915_irq.c` `dffffeda9e11de4252031b2c30b255e3`

These md5s are of the bytes as fetched, with LF line endings. This checkout has
`core.autocrlf=true` and no `.gitattributes`, so a working copy that git has
rewritten to CRLF will not match them; compare against the committed blob.

`intel_gt_irq.[ch]` carry SPDX `MIT`. `i915_irq.c` has no SPDX line at the top
and carries the 2003 Tungsten Graphics notice instead. All notices are left
intact.

Nothing in `phase0-kext/` cites these files yet. Take any line number from these
copies, not from a fetch summary.

## The six panel files, vendored 2026-11-01, for DISP-2

DISP-2 (t-57f258) decodes panel power sequencing and the eDP backlight into
`phase0-kext/IntelPanel.hpp`. This directory had no `PP_STATUS`, `PP_CONTROL`
or backlight PWM definitions, so the lead approved these six as q-f120d6. They
are the first files here kept in subdirectories, `display/` and `soc/` as
upstream has them; the File column above gives the path from this directory.

- `display/intel_pps_regs.h`: `PCH_PPS_BASE` and the `PP_STATUS`,
  `PP_CONTROL`, `PP_ON_DELAYS` and `PP_OFF_DELAYS` fields.
- `display/intel_backlight_regs.h`: `_BXT_BLC_PWM_CTL1`, `_BXT_BLC_PWM_FREQ1`,
  `_BXT_BLC_PWM_DUTY1`, the `BXT_BLC_PWM_*(controller)` macros and the enable
  and polarity bits.
- `display/intel_pps.c`: code, for the PPS base i915 uses (`PCH_PPS_BASE` when
  `HAS_PCH_SPLIT`) and the sequencer count (`intel_num_pps`).
- `display/intel_backlight.c`: code, for the backlight register set i915 picks.
  It selects `cnp_pwm_funcs` when `INTEL_PCH_TYPE >= PCH_CNP`, and the `cnp_*`
  paths use `BXT_BLC_PWM_*(controller)`.
- `soc/intel_pch.h`: `enum intel_pch`, where `PCH_TGP` comes after `PCH_CNP`,
  and the TGP device ID types.
- `soc/intel_pch.c`: the device ID table that maps TGP, TGP2 and MCC to
  `PCH_TGP`.

The observed words these decode are only in the final capture,
`igpu-results/tgl-final-capture-2026-08-18-201412.txt` lines 1126 and 1129
(`0xC7200`-`0xC720C` and `0xC8250`-`0xC8258`); the 2026-08-16 capture has none
of them. What these files do not settle: the laptop's PCH device ID is in
neither `HARDWARE.md` nor `igpu-results/`, so `PCH_TGP` on this machine is
inferred from i915's TGP mapping, not measured.

Same fetch as the rest: HTTPS from `raw.githubusercontent.com`, tag `v6.12`,
byte-identical, unmodified. md5 at vendor time, checked on the fetch and again
on each copy:

- `display/intel_pps_regs.h` `b0eaea0c509c33ef9bbd7cb8fd8d4cd5`
- `display/intel_backlight_regs.h` `fb236c95cde044b26d44586dd0cc5ffa`
- `display/intel_pps.c` `64c0d9b466f7a2eb5c83555bfebb8e69`
- `display/intel_backlight.c` `2cf024d39561520b6c9916b37550f501`
- `soc/intel_pch.h` `81ec09b30a53af0e46cb5df7e90df3d6`
- `soc/intel_pch.c` `3a7b1fef68cb3d64fdbb7fa2afc443dc`

The interrupt files' line-ending caveat applies: these md5s are of LF bytes,
so compare against the committed blob. Licence notices are left intact. Take
any line number from these copies, not from a fetch summary.

## Why this directory exists

The same reason `reference/open-gpu-kernel-modules/` exists. This project's one
standing rule about constants is that a value invented to make a test pass,
filed next to a value witnessed on hardware, destroys the only evidence trail
there is. For the NVIDIA half, `tools/check-registers.py` enforces that by
diffing the kext headers against NVIDIA's own shipped definitions. The Intel
half needs the same anchor, and Intel's `i915` headers are the authoritative
public source for Gen12 display register offsets.

## The one fact already settled from these files

`i915_pciids.h:623-626` defines `INTEL_TGL_GT1_IDS` as `0x9A60`, **`0x9A68`**,
`0x9A70`. The laptop's iGPU is `8086:9a68` (`HARDWARE.md`), so it is Tiger Lake
**GT1** — from Intel's own ID table rather than inferred from the CPU model.
That agrees with i915's independent runtime identification in `dmesg`:
`Found tigerlake (device ID 9a68) integrated display version 12.00 stepping D0`.

Two independent sources, same answer. That is the standard the rest of the
Intel constants have to meet.

## A caveat that will matter later

These are *Linux's* register definitions, not Intel's Programmer's Reference
Manual. They are extremely well tested — they drive the panel on this exact
laptop right now — but they are one project's reading of the hardware. Where a
value can also be checked against a live register dump
(`tools/read-igpu-mmio.py`), check it. A constant confirmed by both a header
and an observed value from the running display engine is worth far more than
either alone.

Upstream moves. Anything derived from these files should name the file and the
symbol, so a later re-vendor can be diffed rather than re-read.

## Six BCS0 workaround sources, vendored 2026-11-15

Fetched from the `torvalds/linux` mirror on `kernel.googlesource.com`, exact
tag **v6.12**, as Gitiles `format=TEXT` (base64 decoded without modifying the
file bytes). These close the COPY-engine prerequisites in
`phase0-kext/IntelGtWaBb.hpp`. SHA-256 of the LF bytes, checked again after
placing the files in this directory:

| File and exact fetch URL | SHA-256 |
|---|---|
| [`gen8_engine_cs.c`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/gen8_engine_cs.c?format=TEXT) | `46eeb6b226aef7effbaf59d4f12dcd14333f04450cf68930b58a17407128e58e` |
| [`intel_engine.h`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/intel_engine.h?format=TEXT) | `e696e0cd9096dcc11efb29d5322577bd52a21f915b24fdcc0ccb1d4444633c0b` |
| [`intel_gt.h`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/intel_gt.h?format=TEXT) | `74be24390462209952217f05d61be0793a2b2d6aad1d4867a84ee40711c3c855` |
| [`intel_gt.c`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/intel_gt.c?format=TEXT) | `09b7190f132f926c1fe96401c48aca5a1787e59ecc0ed06a6c516b9ce7e40fb1` |
| [`i915_drv.h`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/i915_drv.h?format=TEXT) | `3165a36c8cb692ff56169018937cd4c22ea5a4bc031a01c5b0436da6ae69e4b1` |
| [`i915_pci.c`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/i915_pci.c?format=TEXT) | `8bff11b525eda4fb122de182346b30c28942bc454e562d653d6792da4b9de0ad` |

The important findings are class-specific:

- **COPY needs AUX invalidation on TGL.** `gen8_engine_cs.c:173-174` selects
  `GEN12_BCS0_AUX_INV`, and `:188-205` skips only for an invalid register or
  flat CCS. `i915_drv.h:733` reads `has_flat_ccs`; TGL's initializer and its
  feature chain (`i915_pci.c:642-647`, `GEN12_FEATURES` through `G75_FEATURES`)
  leave that field zero. The eight dwords at `gen8_engine_cs.c:207-218` use
  absolute GT register `0x4248` (`intel_gt_regs.h:341`), not an engine-relative
  register. TGL has only the primary GT (`i915_pci.c:642-647`;
  `intel_gt.c:904-932`), with no extra/media GT GSI displacement.
- **COPY context size is two pages, including HWSP**, from the already-vendored
  `intel_engine_cs.c:50,269-271,335-339`. `intel_lrc.c:1076-1084` appends two
  pages after that image (and an optional Linux debug redzone, which this
  driver does not allocate). Thus INDIRECT_CTX is page **2**, PER_CTX_BB page
  **3**. `intel_lrc.c:998-1007,1443-1480,1556-1567` establishes the CPU/GGTT
  placement, padding, slot installation, and XCS emitter selection.
- **The batch is 22 dwords, padded to 32**: timestamp (10), restore-scratch
  (4), AUX invalidation (8). `intel_engine.h:33-34` establishes the 64-byte
  cacheline, so slot `0x15` carries the indirect-page GGTT address OR **2**.
  Slot `0x13` carries the following page OR **5**, and slot `0x17` is **0x340**
  (`intel_lrc.c:788-815`; `intel_lrc_reg.h:51`).
- **No fastcolor batch on TGL.** `intel_gt.h:93-95` calls
  `intel_gt_needs_wa_16018031267()`, whose range is IP 12.55..12.71
  (`intel_gt.c:1027-1031`). TGL is 12.0 (`i915_pci.c:44-46,634-647`), so
  PER_CTX_BB contains only `MI_BATCH_BUFFER_END` (`intel_lrc.c:1454-1455`).

These are source findings, not hardware evidence. The generic RCS and other
XCS rehearsal helpers still omit their AUX sequences; only the BCS0 context
writer is integrated. Licence notices in all six files are left intact.

## BCS0 cache-default sources, vendored 2026-11-15

The parent supplied unmodified Linux **v6.12** copies of
[`intel_workarounds.c`](https://raw.githubusercontent.com/torvalds/linux/v6.12/drivers/gpu/drm/i915/gt/intel_workarounds.c)
and [`intel_mocs.c`](https://raw.githubusercontent.com/torvalds/linux/v6.12/drivers/gpu/drm/i915/gt/intel_mocs.c).
Their SHA-256 values were verified before use:

- `intel_workarounds.c`: `e2737b65e822b96593b0470e210da7543a77092da7580702c1a8d85ede19cb35`
- `intel_mocs.c`: `3acdcf03928a6f765e34d66f1f7cf74b496f19baf7bbff4261131c87239ed7c2`

[`intel_engine_types.h`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/intel_engine_types.h?format=TEXT)
was fetched from the same-tag Gitiles mirror, base64 decoded without changing
the bytes. SHA-256: `a276ec98e9d0532030c0adc43a6697c169fea27926148ac533bd2de1529c2940`.
It establishes that `EMIT_BARRIER` includes both flush and invalidate
(`intel_engine_types.h:529-531`). Hashes describe LF source bytes.

`intel_workarounds.c:861-877,905-914` applies BLIT_CCTL to Gen12 COPY contexts;
`:2164-2197,2875` applies RING_CMD_CCTL defaults. TGL's UC index is **3**
(`intel_mocs.c:480-485`), whose control is **5** and L3 control **0x10**
(`:32-33,50,64,70,76,170-172,275`). The global register is `0x400c` and the L3
entry is the high half of `0xb024` (`intel_gt_regs.h:298,959`;
`intel_mocs.c:601-626`). These inherited tables are read and validated, not
initialized by this driver.

The context path uses an ordinary LRI and preserves unrelated register bits
(`intel_workarounds.c:991-1009`), bracketed by engine barriers (`:972,1026`).
The BCS0 prefix follows the TGL barrier body in `gen8_engine_cs.c:362-414`,
reusing the existing AUX invalidation emitter, and adds the leading MI_NOOP
required by `intel_gpu_commands.h:149-151`. It does not assume FORCE_POSTED is
a replacement for either barrier. All of this is source evidence, not a
hardware measurement or a claim of complete GT initialization.

## Tiger Lake MCR topology sources, vendored 2026-11-15

Fetched unmodified from the `torvalds/linux` Gitiles mirror at exact tag
**v6.12**, base64 decoded without altering source bytes. SHA-256 (LF bytes):

| File and exact fetch URL | SHA-256 |
|---|---|
| [`intel_sseu.c`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/intel_sseu.c?format=TEXT) | `28c8568f29d91bd49523bfea09832e6059c7d22cc4ce065d8590b524c35c1b33` |
| [`intel_sseu.h`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/intel_sseu.h?format=TEXT) | `0986f94c4b3cce30e07887aa8f274d224487cfd30102faf811d0e15a76d43246` |
| [`intel_gt_mcr.c`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/torvalds/linux/+/refs/tags/v6.12/drivers/gpu/drm/i915/gt/intel_gt_mcr.c?format=TEXT) | `c93a34853b25a28f1e8177c9ec6f8223d40c203da76b08b7c35eb82b0daf86e8` |

`gen12_sseu_info_init()` (`intel_sseu.c:251-290`) establishes TGL's one slice
and six DSS. Slice enable is `0x9138 & 0xff`; geometry DSS enable at `0x913c`
is active-high. `gen11_compute_sseu_info()` (`:150-165`) limits that bitmap to
six bits, independently of EU availability. `intel_sseu_get_hsw_subslices()`
(`:38-45`) returns that same slice-zero bitmap; `intel_sseu.h:59-75` describes
its storage. TGL does not use the newer Xe_HP geometry/compute bitmap union.

For graphics IP 12.0, `intel_gt_mcr.c:163-170` derives the L3 steering bitmap
as `~GEN10_MIRROR_FUSE3 & GEN10_L3BANK_MASK`, four bits without pair expansion.
The later-platform active-high MEML3 and two-banks-per-bit branches do not
describe Tiger Lake. Register offsets/masks are in `intel_gt_regs.h:577-625`.

`intel_workarounds.c:1270-1298,1477` chooses slice zero and the **lowest enabled
DSS**, because minconfig forcewake may leave higher enabled instances powered
down. Only if that selected instance overlaps the L3 mask is separate L3BANK
steering unnecessary. A different higher overlapping DSS must not replace the
minconfig choice. Otherwise `intel_gt_mcr.c:600-603` selects the lowest enabled
L3 bank for that class's accesses (`:50-53` lists its register range).

The default selector plan is a whole-register RMW using only bits 30:27 and
26:24 (`intel_gt_regs.h:72,79-82`; `intel_workarounds.c:1237-1247`). Bit 31 and
bits 23:0 are preserved. Planning proves neither live power state nor exclusive
MCR ownership. The helper refuses inconsistent/empty topology rather than
following Linux's warnings into an unusable first-set-bit selection.
