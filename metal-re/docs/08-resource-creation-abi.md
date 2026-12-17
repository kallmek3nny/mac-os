# Resource creation ABI: `IOGPUNewResourceArgs`

Selector 10 (`s_new_resource`) is the call that backs every `MTLBuffer`, `MTLTexture` and
`MTLHeap` allocation, and the struct it takes has no header anywhere. This is what the
shipping kernel actually does with it.

## The call chain, from the selector down

| step | address | what it establishes |
|---|---|---|
| `IOGPUDeviceUserClient::s_new_resource` | `0x14998838` | rejects `structureInputSize < 0x58`, then hands off |
| → `sub_1499A2C4` | `0x1499a2c4` | takes the device lock only: `lock; create; unlock` |
| → `sub_149B07C4` | `0x149b07c4` | 13 KB of real work: parses the args, allocates, publishes handles |
| → `IOGPUResource::newResourceWithOptions` | symbol | `(IOGPU*, IOGPUDevice*, eIOGPUResType, u64, u64, u32, u64*, IOGPUNewResourceArgs*, u64&, u64&)` |

The third row is where the type names come from: the collection's own symbols name both the
structure (`IOGPUNewResourceArgs`) and the resource-type enum (`eIOGPUResType`), so the pieces
below are offsets into a struct whose name is known, read by code whose role is known.

**Minimum size: 0x58 (88) bytes.** That is a hard rejection (`0xE00002C2`) before anything
else happens, so 88 is a floor for the struct in this build, not a guess.

## Where the Intel path creates resources instead

The class hierarchy answers this at the architectural level, and it comes straight out of the driver's
own ObjC metadata (`abi/objc/IntelICLMTLDriver.json`). Of the seventeen `MTLIGAccel*` classes,
**thirteen subclass an `MTLIOAccel*` class from `IOAccelerator.framework`**, two subclass
`MTLCounterInternal`/`MTLCounterSetInternal`, and two are plain `NSObject`.

| Intel driver class | superclass (Apple's framework) |
|---|---|
| `MTLIGAccelDevice` | `MTLIOAccelDevice` |
| `MTLIGAccelBuffer` | `MTLIOAccelBuffer` |
| `MTLIGAccelTexture` | `MTLIOAccelTexture` |
| `MTLIGAccelHeap` | `MTLIOAccelHeap` |
| `MTLIGAccelCommandQueue` | `MTLIOAccelCommandQueue` |
| `MTLIGAccelCommandBuffer` | `MTLIOAccelCommandBuffer` |
| `MTLIGAccelRenderCommandEncoder` | `MTLIOAccelRenderCommandEncoder` |
| `MTLIGAccelComputeCommandEncoder` | `MTLIOAccelComputeCommandEncoder` |
| `MTLIGAccelBlitCommandEncoder` | `MTLIOAccelBlitCommandEncoder` |
| `MTLIGAccelIndirectCommandBuffer` | `MTLIOAccelIndirectCommandBuffer` |
| `MTLIGAccelVisibleFunctionTable` | `MTLIOAccelVisibleFunctionTable` |
| `MTLIGAccelIndirectArgumentEncoder` | `MTLIOAccelIndirectArgumentEncoder` |
| `MTLIGAccelCounter`, `MTLIGAccelCounterSet` | `MTLCounterInternal`, `MTLCounterSetInternal` |
| `MTLIGAccelIndirectRenderCommandEncoder`, `MTLIGAccelIndirectComputeCommandEncoder` | `NSObject` |

So the driver implements **encoders, not transport**. Allocation, the connection, the kernel call and
the resource handle all live in `IOAccelerator.framework`'s `MTLIOAccel*` classes; the Intel driver
overrides how a texture's *state* is described (its `MTLIGAccelTextureInfo` carries the `IntelResourceInfo`
and the packed `SGfxRenderSurfaceState` structures) and how commands are *encoded* into tokens, which is
the subject of `docs/11`. This is consistent with the driver's import list: it binds
`_IOAccelDeviceGetConnect`, `_IOAccelSharedGetConnect`, `_IOAccelResource*` and
`_MTLIOAccelCommandBufferStorage*` from that framework, and binds no allocation entry point of its own.

The four exceptions are worth naming because a first draft of this section said "every" and was
wrong: the two *indirect* encoders are the driver's own `NSObject` subclasses (encoding into an
indirect command buffer is entirely the vendor's token format), and the two counter classes derive
from `MTLCounterInternal`/`MTLCounterSetInternal` rather than from anything IOAccel.

### Which user space builds this structure — and which does not

For several sessions this document carried an open item: find the C++ call site in
`AppleIntelICLGraphicsMTLDriver` that builds the 88-byte structure. **That item was misdirected and
is now closed.** Decoding the driver's `LC_LOAD_DYLIB` list gives:

```
CFNetwork, CoreFoundation, IOAccelerator.framework, IOKit, IOSurface, Metal,
GPURawCounter, MetalPerformanceShaders, Foundation, libobjc, libc++, libSystem
```

`IOGPU.framework` is **not** in it. The Intel Metal driver links `IOAccelerator.framework`, whose
resource API is `IOAccelResource*` — a different structure on a different connection. So no call site
building `IOGPUNewResourceArgs` can exist in that binary, and looking for one was looking for a
structure that binary has no reason to contain. The structure below is IOGPU's, reached by IOGPU's own
clients (the callers in `IOGPU.framework` documented in `docs/05`), and the Intel path does not use it.

That distinction matters for anyone implementing a driver on the Intel side: the 88-byte structure is
not the interface to provide.

## The user-space caller, which fills that structure

The kernel side above is complete, but it left one question open: what the flags at `+20`…`+23`
*mean*, since the kernel only tests bits. The caller answers part of it. `IOGPU.framework` reaches
selector 10 from `sub_7FF9035AF577` — recovered by decompiling the function containing the
`_IOConnectCallMethod` call site at `0x7ff9035af648` — and its argument setup is:

```c
v10 = *(unsigned int *)(self + 20);        /* the connection                  */
v17 = *(unsigned int *)(self + 52) + 80;   /* structureOutputSize, per-conn    */
rc  = sub_7FF9035B8BEC(v10, 10, 0, 0, structIn, structInSize, 0, 0, &out, &v17);
```

which maps one-to-one onto `IOConnectCallMethod(connect, selector, scalarInput, scalarInputCount,
structureInput, structureInputSize, scalarOutput, scalarOutputCount, structureOutput,
structureOutputSize)` — **zero scalars in, zero scalars out, one structure each way**, with the
output size derived from a per-connection field rather than fixed.

What it reads out of the structure afterwards is the part that matters:

| expression | offset | meaning it implies |
|---|---:|---|
| `v12 = *v11` then `(v12 & 0xF) != 0` | `+0` | low nibble of the first dword: when **zero**, the handle at `+72` is used; when non-zero, the handle is taken to be null |
| `(qword *)v11 + 9` | `+72` | the resource handle itself, as a 64-bit value |
| `v11[5] & 0x40` | `+20` | **the same bit the kernel tests at `+20`** |

That third row is the useful one: the kernel's `0x40` test at `+20` and the caller's `0x40` test at
`+20` are the same flag, read on both sides of the boundary. It is still not *named* — nothing in
either binary says what the bit means — but it is no longer a kernel-side guess, because the
user-space side gates behaviour on it too:

```c
if ((v11[5] & 0x40) != 0 && v12 == 0 && (structInSize & 1) != 0 && structInSize != 0)
    sub_7FF9035B8E08(structInSize, *((_QWORD *)structIn + 9));
```

A reimplementation therefore has to set `+20` bit `0x40` for whatever that class of resource is, and
clear the low nibble at `+0`, or the caller will treat the returned handle as absent.

**What is still open, and why it stays open:** the kernel tests `0x08` at `+21` and `0x20` at `+22`,
and the caller's decompilation shows no reads at either offset — so those two remain "a bit the
kernel looks at" with no user-space counterpart to identify them by. Naming them would need a
resource class whose allocation path sets them and whose behaviour then differs, which is a
differential measurement (two pipelines, diffed) rather than a static one.

## Fields the kernel reads, in order of first use

Every row below is a literal offset in the decompiled `sub_149B07C4` (`a2` is the structure
input). The role column is what the code does with the value — the kernel itself carries no
field names, because this is C++ and not ObjC.

| offset | width | how it is used | likely role |
|---:|---|---|---|
| 4 | 1 (in a `u32`) | `(byte & 0xff) < 0x0A` — refuses anything 10 or above | `eIOGPUResType` (0…9) |
| 20–23 | 1 each | bit tests `0x40` at +20, `0x08` at +21, `0x20` at +22 | flags |
| 24 | 8 | passed as a base/offset into the allocator | address or offset |
| 32, 40 | 8 each | both passed into the size computation | sizes |
| 48 | 4 | `(x == 0) + x` — clamped to at least 1 | count |
| 52 | 4 | index/stride argument | ordinal |
| 56 | 4 | also used as an argument to a resource lookup | type or id |
| 60, 64 | 4 each | passed together into `sub_149A37F6` | per-kind parameters |
| 72 | 8 | compared against `(3 * *(u64 *)(device + 272)) >> 2` — a device-derived limit | **requested size** |
| 80 | 4 | read on the "has extra options" path | options bitfield |

The +72 comparison is the clearest of them: the request is bounded against three quarters of a
device quantity (`device + 272`), which is how a driver learns the maximum single allocation
without asking. A caller that ignores it gets refused, not clamped.

## What this does and does not establish

* **Establishes**: the struct's name, its minimum size, the exact offsets the kernel reads, and
  which of them are validated (type at +4, size at +72) versus merely forwarded.
* **Does not establish**: field *names* for most offsets — the binary keeps type names but not
  member names for C++ structs, unlike the ObjC encodings used in `docs/07`. The 88-byte floor
  also means any field past +80 is unverified: the minimum size is 88, the reads stop at +84.
* The flags at +20…+23 are the interesting unknown, because they gate real behaviour
  (`a2 + 22 & 0x20` selects the "options" allocation path). Recovering their meaning needs
  the user-space caller, which is C++ inside `AppleIntelICLGraphicsMTLDriver`.

## Next

Matching the offsets to a caller: find where `MTLIGAccelBuffer`/`MTLIGAccelTexture` fill an
88+-byte block and pass it to `IOConnectCallStructMethod` with selector 10. That direction is
tractable with `tools/macho_splice.py` + IDA because the constant 0x58 and the selector 10 are
both immediate values at the call site.
