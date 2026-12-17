# The kernel-side GPU driver ABI: selectors, argument sizes, handlers

A Metal driver never touches the GPU directly. It calls `IOConnectCallMethod` on a user
client opened from the accelerator kext, and the kext's dispatch table decides what each
selector means and how big its arguments must be. That table is the ABI this project's
kexts would have to serve, and unlike the ObjC layer it has no headers at all — so it was
decoded from the shipping `SystemKernelExtensions.kc` (24G830).

Method: `tools/kext_abi.py`. For each `__DATA,__const` array whose symbol name looks like a
method table, it reads `IOExternalMethodDispatch` records (24 bytes: handler pointer, scalar
in, struct in, scalar out, struct out), resolves each handler pointer through the
collection's chained fixups and refuses to print a row whose handler does not resolve to a
symbol in the same entry. A 48-byte legacy layout (`IOAccel*` command queues) is detected and
reported separately rather than misread.

Raw output: `abi/ioGPUFamily-dispatch.json`, `abi/ioaccel-intel-dispatch.json`.

## IOGPUFamily — the modern path (Metal on Intel, AMD and Apple GPUs)

`IOGPUDeviceUserClient::sDeviceMethods` at `0x149cf240`, 60 rows, 57 decoded, 0 failures.
`__DATA,__const`, stride 24. `sDeviceMethodsRestricted` is the same table against the
restricted entry point. Selected rows, exactly as measured:

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `s_get_config` | 0 | 0 | 0 | 64 |
| 1 | `s_get_name` | 0 | 0 | 0 | 64 |
| 2 | `s_get_event_machine` | 0 | 0 | 0 | 536 |
| 3 | `s_get_surface_info` | 0 | 0 | 0 | 16 |
| 5 | `s_get_device_info` | 0 | 0 | 0 | 32 |
| 7 | `s_set_api_property` | 0 | 16 | 0 | unlimited |
| 8 | `s_new_command_queue` | 0 | 1032 | 0 | 16 |
| 9 | `s_delete_command_queue` | 1 | 0 | 0 | 0 |
| 10 | `s_new_resource` | 0 | unlimited | 0 | unlimited |
| 11 | `s_delete_resource` | 1 | 0 | 0 | 0 |
| 13 | `s_set_resource_purgeable` | 2 | 0 | 1 | 0 |
| 15 | `s_create_shmem` | 2 | 0 | 0 | 16 |
| 17 | `s_create_notificationqueue` | 2 | 0 | 0 | 16 |
| 19 | `s_get_shared_info` | 0 | 0 | 0 | 8 |
| 22 | `s_create_mtlfence` | 0 | 0 | 0 | 4 |
| 24 | `s_create_mtlevent` | 1 | 0 | 0 | 24 |
| 26 | `s_get_memory_data` | 0 | 0 | 0 | 48 |
| 28 | `s_get_allocated_size` | 0 | 0 | 1 | 0 |
| 30 | `s_submit_command_buffers` | 4 | unlimited | 0 | 0 |
| 31 | `s_set_priority_and_background` | 1 | 12 | 1 | 0 |
| 33 | `s_create_mtllateevalevent` | 0 | 0 | 2 | 0 |
| 41 | `s_create_resource_iosurface` | 3 | 0 | 1 | 0 |
| 43 | `s_resource_replace_backing_bytes` | 0 | 24 | 0 | 0 |

(`unlimited` is `0xFFFFFFFF`, the kext's "struct size not checked" sentinel, and is printed
verbatim rather than translated.)

The two numbers that matter most for a reimplementation:

* **`s_new_command_queue`, selector 8, takes a 1032-byte structure** and returns 16 bytes.
  That structure is the entire command-queue creation contract — ring/queue priority,
  acceleration, shared-memory handles — and its layout lives in the kext, not in any header.
* **`s_submit_command_buffers`, selector 30, takes 4 scalars plus a variable-size struct.**
  This is the one call that actually hands work to the GPU, so the variable struct is the
  command-buffer submission description.

`IOGPUGLDrawableUserClient::sMethodDispatch` (6 rows) and `IOGPUSurfaceMTL` dispatch tables
(1 and 3 rows) cover the display/cross-process surface path; the full table is in the JSON.

## IOAcceleratorFamily2 — the older path (still what legacy GL/OpenGL drivers use)

Decoded tables (all rows resolved):

| table | layout | rows |
|---|---|---|
| `IOAccelDevice2::sDeviceMethods` | legacy 48-byte | 10 |
| `IOAccelSharedUserClient2::sSharedMethods` | legacy 48-byte | 21 |
| `IOAccelContext2::sContextMethods` | legacy 48-byte | 7 of 8 |
| `IOAccel2DContext2::s2DContextMethods` | legacy 48-byte | 3 |
| `IOAccelCommandQueue::sCommandQueueMethods` | dispatch 24-byte | 6 |
| `IOAccelGLDrawableUserClient::sMethodDispatch` | dispatch 24-byte | 6 |
| `IOAccelSurface`/`IOAccelSurfaceMTL` signal-event + surface tables | dispatch | 1 each |

`IOAccelDevice2::get_config` returns a 64-byte config, `get_event_machine` 600 bytes,
`get_surface_info` takes 1 scalar and returns 24 bytes — the same shape as the IOGPU
equivalents, which is why an IOAccel-era driver can be ported by table translation rather
than redesign.

`AppleIntelICLLPGraphicsFramebuffer` exposes `ApplePMTGraphicsInformation::sMethods`, 12
rows: the display-side controls (brightness/backlight and panel information) that a
framebuffer kext serves to user space.

`AppleIntelICLGraphics` itself produced **no** tables under this scan — its user-client
methods are not stored as a `Methods`-named array. That is a hole in this report, listed in
`STATUS.md`, not a claim that it has no user clients.

## How user space finds these selectors

The selector numbers are not in the user-space binaries as names; they appear as the
`selector` argument of `IOConnectCallMethod`/`IOConnectCallStructMethod` calls in the driver
bundle. With `tools/macho_splice.py` the ICL Metal driver can be handed to llvm-objdump or
IDA and those call sites read directly, which is how the tables above would be cross-checked
against what the driver actually calls.

## What the decompiled handler adds

`docs/decompiled-iogpu.md` holds Hex-Rays output for selectors 8 and 30, recovered from the
spliced kext. It confirms three things the table alone cannot show:

* the 1032-byte structure input is handed straight to the command queue object's `init`
  member (`vtable + 376`), so that structure *is* the queue descriptor rather than a wrapper
  around one;
* the queue object comes from the device's accelerator through `vtable + 2472`, which is the
  per-vendor seam (`IOGPUDeviceUserClient` is shared, the accelerator is not) — the same
  shape an Intel or AMD driver plugs into;
* the queue-count limit lives in two `uint32` fields at `+652` and `+656` of the accelerator
  object, and refusal returns `0xE00002C1` after logging "The number of queues (%d) exceeding
  limit (%d)…". A reimplementation that ignores those fields will diverge on the first
  over-limit test.

The exact field-by-field layout of the 1032-byte structure is still open: the code reaches it
through member calls rather than through named offsets, so it needs the accelerator's
`init` (an Intel/AMD/AGX subclass member) decompiled next.
