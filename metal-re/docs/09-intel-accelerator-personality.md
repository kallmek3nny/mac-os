# How the Intel iGPU stack is wired: the accelerator personality

Before any of the ABIs in this workspace matter, macOS has to load the right driver and hand it
the right user-space bundle. That wiring is a kext `Info.plist` personality plus a pair of
IORegistry property names, and both are readable without running anything.

Source: `AppleIntelICLGraphics.kext/Contents/Info.plist` (version 23.0.7) and
`AppleIntelICLGraphicsMTLDriver.bundle/Contents/Info.plist` (23.7.4), both from the 24G830
extraction, and `Metal.framework` in the cache for the other end.

## The handshake

```
IOPCIDevice (Intel GPU, class 0x030000)
  └─ AppleIntelICLGraphics.kext, personality "Gen7"
        IOClass           = IntelAccelerator
        IOMatchCategory   = IOAccelerator
        MetalPluginName   = AppleIntelICLGraphicsMTLDriver     ← looked up by Metal.framework
        MetalPluginClassName = … (absent here; Metal falls back to the bundle's own class)
  └─ Metal.framework reads "MetalPluginName" / "MetalPluginClassName" from that node,
     loads /System/Library/Extensions/<MetalPluginName>.bundle and instantiates the driver
```

Both property names occur in `Metal.framework`'s `__TEXT`. The older
Sequoia capture establishes the property names but does not establish bundle
search order or the instantiation call.

### Live Tahoe discovery check

On Intel Tahoe 26.7.3 (25G342), the standalone program in
[`tools/trace-metal-discovery.m`](../tools/trace-metal-discovery.m) logged an
actual `MTLCopyAllDevices()` call. Metal called
`IOServiceMatching("IOAccelerator")`, then registered a matching notification
with `IOProviderClass = IOAccelerator`. Our compute service publishes
`IntelGtBringup`, and that boot returned zero Metal devices. The trace reached
the matching stage only. A real accelerator service and its plugin are needed
to measure the remainder of the handshake.

With our `IntelGtAcceleratorBridge` loaded, the same trace reached an
accelerator property lookup for `MetalPluginName`. On that boot, the bridge
routed three userspace connections and nine GPU jobs to `IntelGtBringup`.
All 576 values matched and the driver released its hardware state. The bridge
does not yet supply a plugin, and Metal still returned zero devices. This
confirms the next property the loader requests while leaving bundle search
order and factory invocation to be measured.

### Live Tahoe plugin entry point

The later [standalone loader probe](../tools/probe-plugin-entry.sh) substituted
the plugin properties only for our bridge and only inside its own process.
With a missing plugin, Metal checked
`/Library/GPUBundles/IntelGtMetalProbe.bundle` before
`/System/Library/Extensions/IntelGtMetalProbe.bundle`. With a local fixture,
Metal loaded the bundle and looked up its explicit `MetalPluginClassName`.
It sent `+bundleForClass` to that class, initialized an accelerator descriptor
and service, and called `-initWithAcceleratorPort:` with an IOKit port whose
class was `IntelGtAcceleratorBridge`. Both `_MTLDevice` and
`MTLIOAccelDevice` worked as superclasses through that call.

The fixture exits at initializer entry. The next contract to implement is
device construction and teardown, including connection lifetime and capability
queries. Userspace signing and loading in an unmodified Metal process still
need their own checks because this trace redirected bundle lookup locally.

### Device enumeration in a process-local probe

The [prototype device](../plugin/IntelGtMetalDevice.m) now survives Metal
registration on 25G342. Metal checks both `MTLDevice` and `MTLDeviceSPI`
and requests `featureProfile` and `maxBufferLength` while initializing
limits. The [probe](../plugin/probe-device.sh) verified that
`MTLCreateSystemDefaultDevice()` returned a prototype whose registry ID
matched the live bridge. The same executable without process-local bundle
redirection did not enumerate it.

The prototype retains the actual registry service. The later compute probe
used a bounded command queue, shared buffers, and one precompiled shader. Three
processes completed 576 correct squares on the physical GPU with process-local
Metal bundle discovery. See [the physical compute handoff](../../intel-handoff70.md).

The system-wide discovery experiment published both plugin properties in the
bridge personality and targeted `/Library/GPUBundles`. On 25G342 the updated
kext required approval and a restart.
After approval, Metal loaded the ad hoc-signed bundle from `/Library/GPUBundles`
and an ordinary process matched device ID `0x100000b63` to the bridge. A later
boot completed all 576 known-answer GPU computations through the installed
plugin. Wallpaper services repeatedly crashed with the plugin loaded, and the
operator reported display instability. See [the discovery and recovery
handoff](../../intel-handoff71.md).

The current [bridge personality](../adapter/Info.plist) leaves the plugin keys
unpublished. The [isolated runner](../plugin/probe-local.sh) supplies them only
inside each opted-in test process. See [the crash fixes and isolated compute
handoff](../../intel-handoff72.md).

## Matching

| key | value |
|---|---|
| `IOProviderClass` | `IOPCIDevice` |
| `IOPCIClassMatch` | `0x03000000&0xff000000` (display class) |
| `IOPCIPrimaryMatch` | `0xff028086 0xff058086 0x8A508086 0x8A518086 0x8A5c8086 0x8A5d8086 0x8A528086 0x8A538086 0x8A5a8086 0x8A5b8086 0x8A708086 0x8A718086` |
| `IOProbeScore` | 1000 |

Note what is **not** there: this kext's ID list is Ice Lake (`0x8A50`–`0x8A5D`, `0x8A70`,
`0x8A71`). The Tiger Lake parts this project's Intel track targets (`0x9A68` and friends) are
absent, so on that laptop this kext never matches and a different accelerator kext
(`AppleIntelTGLGraphics`) owns the GPU. Anything below describes the Ice Lake driver.

## What actually ships for which generation

Listing the 24G830 kernel collection's entries settles a question the ID list only hints at:

```
com.apple.driver.AppleIntelCFLGraphics               (Coffee Lake)
com.apple.driver.AppleIntelCFLGraphicsFramebuffer
com.apple.driver.AppleIntelICLGraphics               (Ice Lake, Gen11)  <- this document
com.apple.driver.AppleIntelICLLPGraphicsFramebuffer
com.apple.driver.AppleIntelKBLGraphics               (Kaby Lake, Gen9)
com.apple.driver.AppleIntelKBLGraphicsFramebuffer
```

and the dyld cache carries exactly four Intel user-space driver images: the ICL and KBL
`GLDriver` and `MTLDriver` bundles. **There is no Tiger Lake accelerator kext and no
`AppleIntelTGLGraphicsMTLDriver`** — macOS 15.7.9 has no Intel driver for `0x9A68`-class
parts at all.

That has a direct consequence for a from-scratch TGL driver on this OS: nothing Apple ships
will match the GPU, so the work cannot be "port the ICL driver" and cannot lean on
`MetalPluginName` pointing at an existing bundle. The kext has to publish its own personality
and its own Metal plugin bundle, and that plugin has to implement the `MTL*SPI` protocols
enumerated in `docs/01` — which is exactly why that interface was worth dumping in full.

## The shipped configuration, as values

The personality carries a `Development` dictionary — the driver's default tunables, written
down rather than compiled in. These are measured configuration, not documentation:

| key | shipped value | what it configures |
|---|---:|---|
| `RingSizeKB` | 32 | command ring size |
| `PPGTT` | 1 | per-process graphics page tables enabled |
| `PageTableMode` | 64 | page-table mode |
| `AddressMode` | 64 | address mode |
| `AddressSpaceEnableMask` | 3 | |
| `SeparateAddressSpace` | 1 | |
| `EnablePreemption` | 1 | mid-batch preemption on |
| `PreemptionTimerIntervalUS` | 2000 | preemption quantum |
| `PreemptionDelayIntervalUS` | 160 | |
| `GraphicsSchedulerSelect` | 0 | GuC/hardware scheduler selection |
| `SchedulerFallbackOnFirmwareFail` | 0 | does **not** fall back if firmware fails |
| `SemaphoreWaitPoll` | 1 | semaphore waits by polling |
| `WaitForComplete` | 0 | |
| `MetalCoalesce` | 1 | |
| `HwCtxCacheUpdate` | 1 | |
| `MultiForceWakeSelect` | 1 | forcewake behaviour |
| `SignalStampsPrimary` / `SignalStampRange` | 0 / 1 | timestamp source |
| `DisplaySurfaceInEDRAM` | 1 | |
| `AllowIOSurfaceRenderCompression` | 1 | |
| `PanicOnGPUHang` | 0 | |
| `TelemetryDisable` | 0 | |

For the parent project's Intel track, three of these are directly comparable to things it had
to derive: the **32 KB ring**, **PPGTT on with 64-bit page-table mode**, and
**`SchedulerFallbackOnFirmwareFail = 0`** (i.e. the shipped driver does not quietly fall back
to a non-GuC path when firmware submission fails — it does not submit).

## The subsystem map

The same personality's `Debug` block lists every log category the driver has, which is a
compact map of the driver's internals:

```
ACCEL AUB BLIT BRIDGE CHANNEL CL CTX_2D DISPLAY EVENT FB FENCE FORCEWAKE GC GCOBJ GST
GST_PER_CONTEXT GUC GUCLOG GUCQ HWCS HWCTXT LAYOUT LOCK MAPPING MEM OAPATCHING PATCH
QUEUE RC RESLIST RESOURCE RING SCHED SEMQ SHAREDUSER SURFACE SYSCTL TASK TELEMETRY
TELEMETRY_CONFIG TELEMETRY_KTRACE TELEMETRY_MEMORY TELEMETRY_REPORT TELEMETRY_USAGE
TELEMETRY_WRITE_STATISTICS TEXTURE UTIL
```

`FORCEWAKE`, `RING`, `PPGTT`-adjacent `MAPPING`, `GUC`/`GUCQ`/`GUCLOG`, `SEMQ`, `HWCS`
(hardware context switch) and `TASK` are the same subsystems the parent project's
`IntelGt*` headers cover one at a time, in Apple's own vocabulary.

## Companion bundles

The personality also names the rest of the stack, all by bundle name, all resolved through the
same convention:

| key | value |
|---|---|
| `MetalPluginName` | `AppleIntelICLGraphicsMTLDriver` |
| `IOGLBundleName` | `AppleIntelICLGraphicsGLDriver` |
| `IODVDBundleName` | `AppleIntelICLGraphicsVADriver` (video decode/encode) |
| `GPURawCounterBundleName` | `AppleIntelICLGraphicsMTLDriver` |
| `GPURawCounterPluginClassName` | `IGGPURawCounterSourceGroup` |
| `IOCFPlugInTypes` | `ACCF0000-…-000a2789904e → IOAccelerator2D.plugin` |
| `IOAccelDisplayPipeCapabilities` | `{DisplayPipeSupported: true, TransactionsSupported: true}` |

The last two are the older CFPlugIn route (2D acceleration) and the display-pipe capability
advertisement; the `GPURawCounterPluginClassName` is the exact class the raw-counter framework
instantiates, which is why `IGGPURawCounterSourceGroup` appears both here and in the
`AppleIntelICLGraphicsMTLDriver` class dump (`docs/03`).

## What this establishes

* the discovery mechanism (property names on the accelerator node, bundle-name convention),
  verified from both ends;
* the identity and probe order of the accelerator, and the fact that this kext is Ice Lake only;
* the driver's own default tunables as data, including ring size and preemption policy;
* the subsystem vocabulary to cross-reference against the kernel-side vtables.

It does **not** establish anything about behaviour under a given workload: these are defaults,
and the driver edits them at runtime (the `MTLIGAccelDevice` capability block in `docs/03` is
where several of them land).
