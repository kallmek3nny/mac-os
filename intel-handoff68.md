# Experimental Intel iGPU handoff — 2026-12-05

The Intel-only `IntelGtAccel.kext` ran on the physical Tiger Lake iGPU (`8086:9a68`) under macOS 26.7.3 build `25G342`. The copy engine can repeatedly copy and fill driver-owned buffers, and a separate one-shot test changed pixels on the laptop panel through the firmware framebuffer. The last experimental capture reported `MetalSupported = No`. The last verified laptop boot used the original stage 1 config and bundle, UUID `2D630B64-2E5B-388D-A09A-35F5477AB953`. [macOS version](artifacts/intel-runtime-candidate-20261204-195719/stage1-201315/system-version.txt) · [Experimental IORegistry capture](artifacts/intel-runtime-candidate-20261204-195719/stage3-201139.log) · [Stage 1 recovery verification](artifacts/intel-runtime-candidate-20261204-195719/final-stage1-verification.log)

## Physical laptop evidence

| Test | Verified result |
| --- | --- |
| Stage 2, experimental cache mode 2 | PAT and MOCS bootstrap, DMA identity, page-table and context preparation, cache restore, and forcewake release passed. [Stage 2 report](artifacts/intel-live-experimental-20261204-190734/stage2-190948/report.txt) |
| Stage 3, one-shot | The BCS0 copy engine completed a 4,096-byte copy with data verification, fence completion, context status buffer retirement, and teardown. [One-shot report](artifacts/intel-runtime-candidate-20261204-195719/stage3-200242/report.txt) |
| Stage 4, quiet boot | Independent CPU readback through the original GGTT mapping matched all 16,384 RGB values in each of the magenta and white phases. The border stayed stable, teardown passed, and the operator saw the white square. On the earlier verbose boot, the operator saw white console text cross the magenta square. The changed border stopped that run before the white phase. [Quiet capture](artifacts/intel-runtime-candidate-20261204-195719/stage4-200459/report.txt) · [Verbose capture](artifacts/intel-live-pixel-proof-20261204-194924/stage4-195216/report.txt) |
| Stage 3, 120-second runtime window | The administrator-only `iggt-blit --self-test` passed 48 of 48 copy/fill operations across eight cases. Banded operations produced 342 retired client submissions. On expiry the engine was idle, cache state was restored with zero pending restores, and forcewake was released. [Client output](artifacts/intel-runtime-candidate-20261204-195719/runtime-admin-manual.log) · [Post-expiry report](artifacts/intel-runtime-candidate-20261204-195719/stage3-201139/report.txt) |

## Next milestone toward Metal

The first new hardware milestone is a shader on the render or compute engine, writing a deterministic result into driver-owned memory. Start with the engine-specific setup and command stream. Reuse the verified DMA, private page-table, fence, and cleanup primitives where the engine's requirements match. A laptop pass should include CPU readback of the expected output, a retired fence, an idle engine, verified cleanup, and a known-good stage 1 recovery boot.

Metal integration is a separate open dependency. A normal Metal app must enumerate this iGPU and run a shader with a verified result. Keep WindowServer acceleration, runtime presentation, sustained engine ownership, and sleep/wake under load open until they have their own hardware evidence. The stage 4 test used existing firmware scanout. The two-minute runtime test used driver-owned buffers and exercised timer expiry.

## Laptop test procedure

1. Keep the original OpenCore stage 1 config and bundle together for rollback. Build the Intel-only candidate with `make -C phase0-kext gt-kext gt-blit-tool` on macOS and validate it with `python3 tools/check-kext-macho.py phase0-kext/build/IntelGtAccel.kext --opencore`. Enable only `IntelGtAccel.kext` from the two project bundles. Follow the [Intel test runbook](OPERATOR-ACTION-intel-gt-stages.md) for the tested OpenCore setup.
2. Before **every** reboot, stop and tell the laptop operator what is staged, what to look for, and what you need them to do. Resume after they confirm the reboot. For a visual rerun, remove `-v` for that boot and ask them to watch near the upper left for a brief magenta square followed by white.
3. Prepare SSH and the test command before the runtime boot. Start `sudo phase0-kext/build/iggt-blit --self-test` as soon as SSH is ready because the 120-second window starts during boot. Save client output separately from `python3 tools/iggt-capture.py --stage 3` after expiry. Confirm the running stage and bundle UUID if Wi-Fi or SSH takes time to return.
4. Restore the original config and bundle, then use the prompted recovery reboot to verify stage 1 over SSH. Save each test's boot arguments, loaded UUID, client output, and capture together.

The [experimental cache and runtime notes](INTEL-GT-EXPERIMENTAL-CACHE.md) contain the exact opt-in boot arguments and acceptance checks. The [previous Intel handoff](intel-handoff67.md) covers the loader fix, bundle split, and stage 4 presentation scaffolding.
