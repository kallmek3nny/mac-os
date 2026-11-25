# Tiger Lake BCS0 initialization audit — 2026-11-15

Card t-5cde2d. Target 8086:9a68, graphics IP 12.0, BCS0. This inventory follows
Linux v6.12 initialization dispatch, not every occurrence of the word TGL.
References are under `reference/i915/` at the repository root.

## Initialization selected for this engine

| Path | Required setting | Source and implementation at audit time |
|---|---|---|
| Context initialization, all Gen12 engines | BCS0 BLIT_CCTL source/destination uncached MOCS defaults | `intel_workarounds.c` 861–877, 905–914. Both indices are 3 on TGL; MOCS values are index shifted left one. BLIT_CCTL is BCS0+0x204, mask 0x7f7f, selected bits 0x0606 (`intel_engine_regs.h` 136–143). Missing at the audited checkpoint; implementation card t-dc7e41. |
| Engine initialization, all Gen12 engines | RING_CMD_CCTL uncached command-streamer defaults | `intel_workarounds.c` 2164–2197, 2875. BCS0+0xc4, lower mask 0x3fff, selected bits 0x0306; masked write 0x3fff0306 (`intel_engine_regs.h` 86, 147–160). Missing at the audited checkpoint; t-dc7e41. |
| Global cache tables | TGL UC index 3 resolves to LLC control 5 and L3 control 0x10 | `intel_mocs.c` 169–172, 262–275, 480–485. TGL uses global MOCS (`i915_pci.c` 634–644). The relevant addresses are GLOBAL_MOCS(3)=0x400c and the upper half of LNCFCMOCS(1)=0xb024; packing is at `intel_mocs.c` 601–626. Missing validation at the audited checkpoint. t-dc7e41 will require matching inherited entries, not overwrite global tables. |
| GT initialization | Implicit MCR read steering: slice 0, lowest enabled subslice | `intel_workarounds.c` 1237–1246, 1258–1298, 1477. GEN8_MCR_SELECTOR=0xfdc; slice mask bits 30:27, subslice 26:24 (`intel_gt_regs.h` 72–82). Bits outside those fields are preserved. No implementation; enabled topology must be read before composing the selector. |
| GT initialization, Wa_14011059788 | Set DFR_DISABLE in GEN10_DFR_RATIO_EN_AND_CHICKEN | `intel_workarounds.c` 1482–1483. MCR register 0x9550, bit 9 (`intel_gt_regs.h` 749–750). No implementation; correct steering and global ownership remain prerequisites. |
| GT initialization, Wa_14015795083 | Clear GEN12_DOP_CLOCK_GATE_RENDER_ENABLE in GEN7_MISCCPCTL | `intel_workarounds.c` 1485–1495. Register 0x9424, bit 1 (`intel_gt_regs.h` 704–706). Source deliberately supplies zero verification mask because firmware may lock the register. No implementation; generic equality readback would misrepresent this source policy. |
| Non-render userspace whitelist | Read-only access to RING_CTX_TIMESTAMP(BCS0) | `intel_workarounds.c` 1960–1967, 2029, 2109–2110. Not implemented. The current backend accepts fixed privileged kernel-generated batches, not unprivileged userspace command streams; no whitelist expansion is needed for that interface. |
| Automatic context workaround batch | Timestamp/scratch restore and BCS0 AUX invalidation | Existing `IntelGtWaBb.hpp` and buildContext implement this from `intel_lrc.c`; details are in `INTEL-GT-BRINGUP.md`. This does not initialize the separate MOCS defaults above. |
| Stop/reset sequencing | Prefetch disable, pending forcewake handling, BCS0-only reset and stopped-engine teardown | Existing `IntelGtReset.hpp` and `IntelGtTeardown.hpp`, following `intel_engine_cs.c` / `intel_reset.c`. These are not additional entries from the initialization dispatcher. |

The cache-table entries and default-selection registers are separate from the
private PPGTT PAT index. Choosing a UC PAT entry does not implement the two
command/blitter default-selection writes.

## Branches excluded by the source predicates

- Actual context workarounds after the common initialization apply only to the
  render class (`intel_workarounds.c` 913–914). TGL BCS0 does not inherit the
  render-specific gen12_ctx_workarounds_init list.
- Nested-batch mode override requires graphics IP at least 12.55 (890–891).
- xcs_engine_wa_init contains a Kaby Lake stepping workaround (2673–2678)
  and fast-color scheduling (2679–2683). The latter needs IP 12.55–12.71
  (`intel_gt.c` 1027–1030), so neither applies to TGL IP 12.0.
- General render/compute engine workarounds are attached only to the first
  render/compute engine, then RCS and CCS lists are class-selected (2877–2892).
- Wa_14011060649 is called from the common GT path, but emits settings only for
  even-numbered video-decode engines (1459–1470), not BCS0.
- GT tuning at 1631–1641 is selected for newer Xe-LPG/DG2 platforms, not TGL.
- TGL's remaining whitelist entries are render-only (2031–2063).

## Follow-up work

1. **t-dc7e41, integrated:** tested uncached BCS0 defaults, with inherited
   global-table validation, bounded ring prefix, owned-state restoration and
   exact register semantics. No global MOCS-table writes.
   The table above records the gap at audit time; `IntelGtMocs.hpp` now supplies
   the implementation. Continued validation is in the root `intel-handoff52.md`.
2. **Topology/steering plan integrated:** `IntelGtMcr.hpp` decodes supplied
   TGL fuse facts and plans the selector RMW while preserving unrelated fields.
   It selects the lowest enabled DSS, not necessarily zero, and reports when
   separate L3BANK steering is needed. `IntelGtMcrObserve.hpp` now supplies two
   read-only startup snapshots under acknowledged forcewake and publishes the
   plan. A serialized live selector owner remains open; the pure plan itself
   performs no I/O and observation applies no steering.
3. **Global GT initialization:** after steering/ownership are established,
   model DFR_DISABLE and MISCCPCTL with their distinct readback policies. These
   shared registers are outside the current engine-local cache-setup card.

All findings are source evidence. No real GPU execution was performed.

## New source provenance

Both files were downloaded unmodified from the following v6.12 URL prefix:
`https://raw.githubusercontent.com/torvalds/linux/v6.12/drivers/gpu/drm/i915/gt/`.
Their original MIT notices are retained.

- `intel_workarounds.c`: 91984 bytes, SHA-256
  `e2737b65e822b96593b0470e210da7543a77092da7580702c1a8d85ede19cb35`.
- `intel_mocs.c`: 19666 bytes, SHA-256
  `3acdcf03928a6f765e34d66f1f7cf74b496f19baf7bbff4261131c87239ed7c2`.
