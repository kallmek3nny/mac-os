# Intel iGPU Metal compute handoff — 2026-12-06

## Verified on the laptop

The MSI GF63 Thin 11UC (Tiger Lake GT1, `8086:9a68`) ran compute through public Metal APIs on Tahoe 26.7.3 (`25G342`) using our `IntelGtMetalDevice` plugin, `IntelGtAcceleratorBridge`, and `IntelGtAccel`. Three separate test processes each read back 192 correct integer squares, for **576 correct results**. The driver recorded **3 client requests and 9/9 GPU jobs completed**, a completed RCS fence, context retirement, and an idle engine with its original registers restored. The 12:31 run followed the 12:29 macOS boot. This supersedes the render timeout recorded in [handoff 69](intel-handoff69.md).

[SSH capture with all three app logs and kernel counters](<C:/Users/Kentl/AppData/Local/Temp/opencode/intel-laptop-20261115/20261206T203301861355Z-own-metal-compute-physical-pass.stdout.txt>) · Remote originals: `/private/var/tmp/iggt-metal-compute.cDIVmH/run-{1,2,3}.log`.

The probe supplied the plugin metadata and bundle path inside each test process. It exercised one precompiled shader, exact dispatch dimensions, and shared input/output buffers. Ordinary app discovery, general shader compilation, graphics rendering, and WindowServer acceleration remain open.

## Reproduce and recover

- Use `kenny@192.168.0.180` with the pinned macOS SSH known-hosts file and the existing `%LOCALAPPDATA%\Temp\opencode\intel-laptop-20261115\mac-remote.py` helper. Start by checking `kern.boottime`, `GTExperimentalRuntimeState`, and the latest runner logs.
- The last staged EFI configuration at `/Volumes/OPENCORE/EFI/OC/config.plist` was the compute-queue profile, SHA-256 `933d6eaaf5f189fe1c92ca7aaaaf49132b1de968617f63acdd125a77c9cfdab8`. The recovery baseline is `config.before-whateverxe.plist` in the same directory, SHA-256 `b3693df788ed65c5e2c93dc19ec7f0ce7fe45305ffa3ae2bb5f189ac67071059`. Verify hashes before using either.
- The tested runtime ended in `compute-released`. For another physical run, explain the staged change and wait for the user to approve and perform the reboot. Once logged in, their only command is `sudo ~/iggt-metal`; run it within five minutes of driver initialization. The runner loads the already approved bridge if needed. SSH sudo requires local authorization.
- Main entry points are the [Metal compute plugin](metal-re/plugin/IntelGtMetalCompute.m), [test runner](metal-re/plugin/run-compute.sh), [IOAccelerator bridge](metal-re/adapter/IntelGtAcceleratorBridge.cpp), and [kernel queue ABI](codex-experiments/own-driver-compute-queue-20261206/inputs/phase0-kext/IntelGtBlitABI.h). Keep experiments on our driver stack.

## Next test

Use a normal, uninstrumented process to check Metal device enumeration. Wire `MetalPluginName` and `MetalPluginClassName` into the real bridge personality, then validate bundle placement and the loader's signature requirements for this Tahoe build. The milestone is for the normal process to enumerate our device, match its I/O Registry ID to the bridge, and repeat the known compute workload. Check enumeration separately from the workload, which still needs the current bounded, administrator-only queue. No reboot is needed to start that work.
