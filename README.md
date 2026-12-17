# macOS GPU Driver Engineering — Intel Tiger Lake (`8086:9a68`) Metal & NVIDIA GA107 (`10de:25a2`)

Experimental macOS kernel & Metal GPU driver engineering targeting a muxless Tiger Lake + RTX 3050 Mobile laptop running macOS Tahoe (`25G342`).

## Two Active Tracks

### 1. Intel Tiger Lake (`8086:9a68`) Native Metal & DisplayPipe (`metal-re/` + `codex-experiments/render-engine-proof-v6-20261205/` + `phase0-kext/`)
- **Stage 4 Full-Metal Kernel Runtime** (`IntelGtBringup` / `IntelGtRcsFullMetal.hpp` / `IntelGtRcsFullMetalABI.h`):
  - Per-client isolated `24 MiB` PPGTT arenas (`pd[16..27]`) supporting full `1920x1080` color, `TileY` `D32_FLOAT` depth, up to 4 textures + 4 samplers per draw, `sbeAttrs <= 16`, `vsConstGrfs <= 8`, `psConstGrfs <= 16`, programmable-blend `RT READ` synchronization, exact IEEE-754 f32 GPU clears (`IGGT_FULL_FLAG_CLEAR_F32`), unified GPGPU compute (`SIMD8`/`SIMD16`/`SIMD32`, `RAW_INDIRECT`, `TileY` 2D textures), and direct hardware scanout presentation.
- **Native Apple `MTLIGAccelDevice` Bridge** (`metal-re/adapter/native/` + `metal-re/adapter/display-link/`):
  - `IntelGtNativeTest.cpp`: Kernel `IOService` & `IOAccelIntelGtUserClient` implementing Apple's `IOAccelerator` `DisplayPipe (4)` / `Device (5)` / `Shared (6)` / `Queue (8)` ABI with zero-`surfaceKernelMap` `IOSurface`/`UserPtr` I/O (including 4 KiB-tile streamed `TileY` I/O), hardware `DisplayPipe` VBL & scanout flips, and opt-in `iggt-agdc=1` / `iggt-ws-sandbox=1` `WindowServer` gating.
  - `bridge/IntelGtNativeAccelerator.cpp`: `AuxKC` `IOAccelerator` + `AppleGraphicsDeviceControl` (`IntelGtAGDCControl`) bridge exposing Apple's platform-signed `AppleIntelICLGraphicsMTLDriver` (`MTLIGAccelDevice`) to system processes and `IOPresentment`.
  - `IntelGtGen11Translate.hpp` + `iggt-shaderd.cpp`: Real-time Gen11 (Ice Lake) → Gen12 (`12p1`, Tiger Lake) EU ISA translator via `libiga_s64` (lowering `math.fdiv`/`pow`/`invm`/`rsqrtm`, `lrp`, `mul+mach`, 32×32 `mul`, `:q`/`:uq` A64 pointer ops, programmable-blend `RT READ`, and multi-texture `smpl` remapping) with in-kernel 128-slot `ShaderCache`.
  - `IntelGtRenderPlan.hpp`, `IntelGtComputePlan.hpp`, `IntelGtBlitPlan.hpp`, `IntelGtResource.hpp`: Command-stream decoders and validators for 25G342 `AppleIntelICLGraphicsMTLDriver` 3D render, compute, and blit submissions.
- **Verified Live on Tiger Lake Silicon**:
  - `CoreImage`, `QuartzCore` (`CABackdropLayer` Liquid Glass, `CAShapeLayer`, multi-pass shadows), `SceneKit`, `RenderBox`, `VFX`, and `IOAccelDisplayPipe` (`144 Hz` VBL + hardware RCS0 `IOSurface` flips).

### 2. NVIDIA GA107 (`10de:25a2`, RTX 3050 Mobile) GSP/FWSEC Bring-Up (`phase0-kext/`)
- Dependency-free register decoding, Falcon/RISC-V ucode validation, FWSEC-FRTS / SEC2 Booter Load planning, and GSP boot state machine verified against NVIDIA `open-gpu-kernel-modules`, real GA107 firmware blobs (`reference/ga107-firmware/`), and Linux `mmiotrace` captures (`PHASE4-GSP-BRINGUP.md`, `PUBLISH-GSP-BRINGUP.md`).
- Because the target laptop is muxless (zero display paths in VBIOS DCB, `dcb-report.txt`), the GA107 track is compute/GSP engineering rather than internal-panel display output (`PLAN.md`).

## Repository Layout

| Path | Contents |
|---|---|
| `metal-re/adapter/native/` | Native Tahoe `IOAccelerator` kext (`IntelGtNativeTest.cpp`), `AuxKC` `IOAccelerator`+`AGDC` bridge, Gen11→12p1 EU translator & `iggt-shaderd`, planners, and host test suites (`test-connection.cpp`, `test-service.cpp`). |
| `metal-re/adapter/display-link/` | `IntelGtDisplayLink` kext linking `IONDRVFramebuffer` / `IntelGtPanel` to the accelerator. |
| `metal-re/abi/`, `metal-re/docs/`, `metal-re/tools/` | Reverse-engineered 25G342 Metal / `IOAccelerator` / `IOGPU` ABI docs, headers, and analysis scripts. |
| `codex-experiments/render-engine-proof-v6-20261205/` | Tiger Lake Stage 4 Full-Metal ABI, RCS0 3D/compute batch composer (`IntelGtRcsFullMetal.hpp`), verified 12p1 assembly shaders, and host tests (`rcs-full-metal-host-test.cpp`). |
| `phase0-kext/` | Core dependency-free Intel GT/Display & NVIDIA GA107 headers, IOKit shells, and macOS `Makefile`. |
| `tests/` | Windows host C++ suites (`tests/CMakeLists.txt`), clang IOKit syntax shim (`tests/kextshim/`), and Python structural/tool gates. |
| `tools/` | Register constant verifier (`tools/check-registers.py`), VBIOS/DCB parsers, kext Mach-O checker, and capture utilities. |
| `reference/` | Vendored Linux `i915` headers (`reference/i915/`) and GA107 firmware metadata (`reference/ga107-firmware/`). |

## Verification Gates

Run from the repository root:

```sh
python tools/check-registers.py        # Hardware register constants vs NVIDIA & i915 headers
tests\build-msvc.bat                   # Host C++ decode & state-machine suites (MSVC/CMake/Ninja)
tests\check-kext-syntax.bat            # Clang syntax gate over IOKit shells via tests/kextshim/
tests\run-python-tests.bat             # CPython structural & tool test suites
```

Native Stage 4 & Metal adapter host suites (`clang++ -std=c++17 -O2 -Wall -Wextra -Werror`):
- `codex-experiments/render-engine-proof-v6-20261205/tests/rcs-full-metal-host-test.cpp`
- `metal-re/adapter/native/test-connection.cpp`
- `metal-re/adapter/native/test-service.cpp`

## Project Docs & History

- `CLAUDE.md` — Architecture rules, read order, and chronological handoff index.
- `PLAN.md` — Phase definitions and termination conditions.
- `HANDOFF.md` & `intel-handoff*.md` / `3050-handoff*.md` — Chronological engineering log.
- `metal-re/README.md` & `metal-re/STATUS.md` — Metal reverse-engineering & native adapter status.
