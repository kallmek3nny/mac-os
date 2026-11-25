# GA107 FWSEC-FRTS execution planning — 2026-11-15

Continues `3050-handoff48.md`. Intel continuation: `intel-handoff51.md`.

Reviewed and selectively integrated isolated commit
`6ed3f4cf40021c4a616d51744c0018728fa1c937` (t-f1d3e4).

## Implemented

`NVGspFwsecFrtsExec.hpp` supplies a bounded indexed normal-boot plan over the
existing FWSEC lookup/command preparation. It validates the complete private
image against ROM code/padding and a shared prepared-DMEM byte projection.
The DMEM builder and execution validator now share that projection.

The plan covers GSP-Falcon reset, conditional BCR=0 core selection, coherent
DMA loading, BROM parameters, start, bounded halt and ordered result reads.
Output remains untouched on refusals. It emits data only; there is no physical
writer or IOKit binding, and it frees no backing.

## Source findings

- GA107 selects the GA102 HS executor, which rejects V2 loader images. The
  V2 preparation helper remains valid preparation; it cannot be used to bypass
  this execution constraint.
- V3 IMEM DMA base is image address minus IMEM VA, not always the image address.
- FWSEC passes null mailbox pointers. Following a successful halt, FRTS checks
  scratch error, then nonzero WPR2 high, then WPR2 low matching the FRTS offset.
  Mailbox zero is not this path's success condition.
- Nonzero DMEM-base relocation remains an explicit unsupported policy. Real
  FWSEC extraction is still blocked by the truncated VBIOS. Firmware authority
  and signature authentication remain BROM's responsibility.

Exact source citations are in the new header. `NV_PBUS_VBIOS_SCRATCH` is added
from the vendored NVIDIA header and registered in the existing register gate.

## Verification

Isolated strict g++ suite: **932 checks, 0 failures**, reproduced by the integrated
MSVC binary. Source checks: **79 passed**; write-ban controls: **13 passed**.
All **107 C++ suites**, the Clang syntax gate, **407 register checks**, and native
kext/client compile/link/KDK symbol resolution pass. The plan also parses in a
native kernel-mode translation unit. Full Python regression passed **1636 tests
with 31 skipped**; combined evidence is in `intel-handoff51.md`.

The official 595.84 full GSP-RM image has since been recovered outside the repo
and parsed successfully. Its release differs from the 570.144 booters and the
610.57.04 reference source; no cross-release compatibility is assumed. See
`reference/recon-reports/gsp-rm-59584-reference.md`.
