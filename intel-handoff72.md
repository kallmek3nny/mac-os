# Intel Metal desktop recovery and isolated compute — 2026-12-06

Stage 1 is running on the laptop. The compute prototype now requires explicit process opt-in, and the bridge personality no longer tells macOS to load it system-wide. The isolated probe supplies the plugin metadata only inside its own process. The system-wide test installer now exits with guidance to use the isolated probe.

## Crash call sites

On Tahoe 25G342, the x86-64 return addresses from the crash reports resolve to Objective-C messages in the same framework images. VideoToolbox and SafeEjectGPU were querying `location`. RenderBox was calling `newBufferWithBytes:length:options:` when `SecurityAgent` crashed. The [prototype](metal-re/plugin/IntelGtMetalDevice.m) now supplies built-in device location and a bounded shared-buffer copy initializer. The cause of the separate `CFRetain(NULL)` in the loginwindow avatar path remains open. WindowServer's platform-binary signing requirement also remains open. See [the crash and recovery timeline](intel-handoff71.md).

## Compute progress

The [encoder](metal-re/plugin/IntelGtMetalCompute.m) now accepts thread and threadgroup dispatches, 1–192 logical lanes, shared buffers up to 768 bytes, and aligned buffer offsets. It checks ranges before submission, zero-pads the fixed-size kernel request, and copies back only the requested output range. The underlying GPU job still runs the precompiled square shader over all 192 lanes. The native [device test](metal-re/plugin/test-device.m) passed, and the [mock transport test](metal-re/plugin/test-compute.m) verified a 17-lane request, zero padding, output guard words, and rejection of an oversized request before submission.

The isolated bundle and runner were built on the laptop. The extended API still needs a GPU retest. The runner expects two full dispatches and one 17-lane dispatch with buffer offsets and output guards, for 401 verified outputs. General shader compilation, graphics rendering and WindowServer acceleration remain open. The currently installed command-line tools lack `metal`.

## Next physical check

On the laptop, `sudo ~/iggt-metal-disable` moves the earlier signed prototype out of `/Library/GPUBundles` into a backup directory. The Stage 1 configuration stays active during cleanup. On an operator-approved compute boot, `sudo ~/iggt-metal-isolated` runs the new [compute runner](metal-re/plugin/run-compute.sh), which first verifies that an ordinary process sees no IntelGt Metal device, then performs the explicit local discovery and three compute runs. The runner uses the original auxiliary bridge whose personality omits plugin metadata. If macOS requests approval for that bridge, pause and inspect the active auxiliary collection. The Stage 1 profile and saved compute profile are recorded in [handoff 71](intel-handoff71.md).
