# Tiger Lake render/compute test plan

Date: 2026-12-05

This plan prepares the next experiment after the verified BCS0 copy and framebuffer tests. It does not authorize GPU submission or a reboot.

## Ready now

1. Run `run-compute-prep.ps1` with no flags. It syntax-checks the PowerShell launchers, runs the offline `GPGPU_WALKER` packet self-check and walker suite, validates the BCS0 limits matrix, and runs copy/fill readback-model tests. It has no GPU access.
2. When the laptop is back online, run `run-compute-prep.ps1 -LaptopChecks` to repeat the macOS preflight, `MTLCopyAllDevices()` enumeration, and stage-1 capture over strict SSH. The probes write temporary source and capture files under `/tmp`; they do not change driver or boot configuration. The preflight must match the saved OS build, stage, boot argument, and loaded bundle UUID. `-Target user@address` can override the saved default target. The SSH scripts continue to require the existing key and known-host file; a key mismatch must stop the run.
3. Treat Metal enumeration as a separate result. A zero-device result blocks a Metal shader test, but does not prove or disprove direct low-level GPGPU execution.
4. For a bounded extension of the proven BCS0 path, run `macos-stage3-limits.ps1 -RemoteBinary '/absolute/macOS/path/to/iggt-blit'` only during an already-open Stage-3 experimental window. It requires the saved build, new bundle UUID, Stage-3 boot arguments, and 600-second runtime state. It runs the existing self-test, 17 valid geometries around the 4 KiB and 64 KiB boundaries, then repeats max-size operations with changing copy patterns and edge fill colors. The default is a 420-second and 16,384-operation cap under the driver's 600-second expiry; lower values can be supplied. This leaves three minutes for boot/login delay and timer cleanup. It checks runtime state every 16 client operations while the driver checks its deadline before each GPU submission. A failed operation is followed by an immediate runtime-state snapshot, so an expiry-bound interruption is recorded as incomplete rather than misreported as an active-window hardware failure. It records hashes and per-operation latency/throughput, waits for timer cleanup, and captures Stage 3. Offline tests cover invalid geometry; do not send malformed or out-of-range requests to the hardware. Persistent-surface installation cannot be combined with this experimental-cache/runtime profile because the driver refuses that combination. This is separate from the future render/compute shader test.

## Hardware submission is not ready

The current experiment only encodes and checks the `GPGPU_WALKER` packet. The project has a BCS0 submission path, and a new bounded runner can push its existing 64 KiB copy/fill interface further. The render/GPGPU pipeline setup, EU kernel image, interface descriptor, render-engine ownership, and render-specific retirement and recovery path are not implemented or hardware-validated. Do not submit the walker packet by itself or reuse BCS BLT packets as a shader stream.

Before a first direct GPGPU dispatch, the implementation and offline packet audit must establish this source-backed sequence and its exact addresses and lengths:

1. Mandatory `MI_FLUSH` or `PIPE_CONTROL` synchronization.
2. `PIPELINE_SELECT` when the context does not already select the GPGPU/media pipeline.
3. `STATE_BASE_ADDRESS` before the other pipeline state commands, with bounded dynamic-state, instruction, and indirect-object regions in the driver's private PPGTT.
4. `MEDIA_VFE_STATE`, including validated URB allocation, thread limit, scratch policy, gateway, and scoreboard fields. The Tiger Lake PRM requires a stalled `PIPE_CONTROL` before this command unless only scoreboard bits change.
5. `MEDIA_STATE_FLUSH` where required before changing media state or loading descriptors, followed by `MEDIA_INTERFACE_DESCRIPTOR_LOAD` from a 64-byte-aligned descriptor array relative to the dynamic-state base. Add `MEDIA_CURBE_LOAD` only if the selected payload mode uses CURBE.
6. A `GPGPU_WALKER` with a source-verified EU kernel and minimal deterministic launch geometry. The PRM says the descriptor and CURBE/payload layout must agree with the walker dimensions and thread limits.
7. A completion path that records render-engine fence retirement, observes idle, reads the driver-owned output from the CPU, compares it with the expected value, and releases every allocated mapping and state object.

The Linux IGT example is a packet and sequencing reference only. Its GEM addresses, mappings, kernel state, execution interface, and cleanup are Linux-specific and must not be copied as if they were valid in this driver.

## Limits ladder after the first dispatch passes

Do not rerun the already-passed Stage 4 scanout proof as a substitute for compute testing. The handoff also records a Stage 3 test that completed 342 retired client submissions in its 120-second runtime window, including eight copy/fill cases and ring wrap. The newer Stage-3 runner targets transfer sizes just below, at, and above 4 KiB, exactly 64 KiB and just below it, row padding, aspect extremes, color edge cases, independent client open/close, and sustained repeated requests. Offline checks cover invalid geometry without sending malformed requests to hardware. The runner verifies payload length according to the client's last-row rule and reports operation latency and throughput. The extended profile uses a 600-second driver expiry with a 420-second/16,384-operation client cap. Use the existing and new Stage-3 results as the BCS0 baseline; the ladder below targets the render/GPGPU path once it exists.

Increase one axis at a time and stop at the first failure. Every tier compares CPU readback, records fence retirement and idle state, and verifies cleanup before continuing.

| Axis | Initial ladder | Limit evidence |
| --- | --- | --- |
| Workgroup grid | 1, 16, 256, 4,096, 16,384 groups; then 65,536 and 1,048,576 only when a one-value-per-group output buffer of matching size is provisioned and mapped | Last full pass; first timeout or mismatch; per-tier latency |
| Work per group | 1, 8, 16, 32, 64, then 128 lanes, only where the compiled kernel, SIMD mode, descriptor, and device-reported limits agree | Accepted launch dimensions and exact output count |
| Output allocation | 4 B, 64 B, 4 KiB, 16 KiB, 64 KiB; then 256 KiB, 1 MiB, 4 MiB only after the driver allocator and PPGTT mapping budget are expanded and audited | Largest fully read-back allocation without stale or out-of-range writes |
| Repeated submissions | 1, 16, 64, 256, 1,024 dispatches; fence and readback each tier | Retired count, ring wrap behavior, sequence monotonicity, idle/cleanup |
| Sustained runtime | 10 s, 60 s, 120 s, 10 min, with operator observation and temperature telemetry | Stable completion rate, no engine fault, no retained ownership, no thermal stop condition |

Do not combine maximum grid, lane count, allocation, and duration until each axis passes separately. The first stress kernel should avoid barriers, shared local memory, atomics, and long loops; each invocation writes a deterministic index-derived value only inside its assigned output slot. Do not send malformed or intentionally out-of-range packets to hardware. The offline suite now sweeps 2,048 deterministic valid packets and large walker geometry values, but those checks validate encoding only, not hardware acceptance.

## First-pass acceptance

- One small deterministic dispatch writes a fixed result into a newly allocated driver-owned output buffer.
- The output matches by independent CPU readback after a retired render-engine fence.
- The render engine is observed idle after completion; the PPGTT mapping, buffer, context state, and engine ownership are retired cleanly.
- No scanout, WindowServer, or display state is modified by the kernel.
- The capture includes the boot arguments, stage, loaded bundle UUID, OS build, command result, expected and actual output, fence and idle evidence, and cleanup evidence.
- The known-good stage-1 recovery boot is verified after a candidate configuration. Before every reboot, tell the operator exactly what is staged and what action or observation is needed, then wait for their confirmation.

## Stop conditions

Stop before submission if any command layout, length, alignment, address-space bound, kernel instruction, descriptor field, completion condition, timeout recovery, or cleanup step is based on an unchecked assumption. Stop the run if the live stage or bundle differs from the planned candidate. Do not automate reboot, host-key enrollment, VPN configuration, or recovery actions.

## Sources

- [Tiger Lake PRM, Volume 9: Render Engine](https://kiwitree.net/~lina/intel-gfx-docs/prm/tgl/intel-gfx-prm-osrc-tgl-vol-09-render-engine.pdf), especially pp. 317–323 for command order, base-relative fetches, descriptor loading, payload sizing, and VFE synchronization requirements.
- [Gen12 Mesa packet definitions](https://chromium.googlesource.com/chromiumos/third_party/mesa/+/refs/heads/firmware-corsola-15194.B-chromeos-iris/src/intel/genxml/gen12.xml) for the 15-dword walker layout.
- [Tiger Lake IGT compute example](https://chromium.googlesource.com/chromiumos/third_party/igt-gpu-tools/+/refs/heads/firmware-ec-R131-16063.2.B/lib/intel_compute.c) for a Linux reference sequence and vector, not a macOS driver implementation.
