# The Intel MTL kernel-command stream

`docs/06` documents the IOGPU (Apple Silicon) command stream. This is the *other* one — the stream
the Intel driver uses, through `IOAcceleratorFamily2` rather than `IOGPUFamily`. It matters more
for this project, because the target laptop is an Intel iGPU.

Everything here comes from three functions, all decompiled from shipping binaries:

| function | image | address |
|---|---|---|
| `IOAccelCommandQueue::processSegmentKernelCommands` | IOAcceleratorFamily2 | `0x14888fec` |
| `IOAccelCommandQueue::processSegmentKernelCommand` | IOAcceleratorFamily2 | `0x14888c58` |
| `IGAccelCommandQueue::processSegmentKernelCommand` | AppleIntelICLGraphics | `0x14169b98` |
| `IntelMTLRenderFunctions::execute` | AppleIntelICLGraphics | `0x14187c5c` |
| `IntelMTLBlitFunctions::execute` | AppleIntelICLGraphics | `0x14190b64` |
| `IntelMTLComputeFunctions::execute` | AppleIntelICLGraphics | `0x141a247c` |

## The command header

```c
struct sIOAccelKernelCommand {
    u32 token;   /* +0  class tag in the high half, opcode in the low half */
    u32 size;    /* +4  total bytes of this command, header included  */
    /* payload from +8 */
};
```

`processSegmentKernelCommands` walks a segment using nothing but those two fields:

```c
while (cmd < end) {
    if (cmd + 2 > end)                          error "Insufficient space ... (%lu)";
    u32 size = cmd[1];
    u8 *next = (u8 *)cmd + size;
    if (overflow || size < 8 || next > end || (size & 3))  error "Invalid command_size";
    result = (*queue->vtable[321])(queue, resourceList, cmd, next);
    cmd = next;
}
if (error) queue->state = 10;                   /* same "failed" state value IOGPU uses */
```

So the rules are: **size ≥ 8, size a multiple of 4, and each command is self-describing**. There is
no table of lengths and no terminator — the walk ends exactly at the segment end, which makes a
wrong `size` field a hard error rather than a silent desynchronisation.

Note the contrast with IOGPU (`docs/06`): that header's second dword is *never read* by the kernel,
while here it is the only thing that advances the cursor.

## The token is class-tagged

`IGAccelCommandQueue::processSegmentKernelCommand` (`0x14169b98`) is the only place the tag is
interpreted, and it is three lines of logic:

```c
u32 token = cmd->token;
switch (token & 0xFFFF0000) {
case 0x10000: IntelMTLRenderFunctions::execute  (token, queue, list, cmd, end, …); break;
case 0x30000: IntelMTLBlitFunctions::execute    (token, queue, list, cmd, end, …); break;
case 0x40000: IntelMTLComputeFunctions::execute (token, queue, list, cmd, end, …); break;
default:      IOAccelCommandQueue::processSegmentKernelCommand(queue, list, cmd, end);
}
```

So `token = (class << 16) | opcode`, with **class 1 = render, 3 = blit, 4 = compute on Ice Lake**,
and anything without those tags is an IOAccel-level command handled by the base class. That single
fact is what makes a forty-nine-opcode space navigable: the driver dispatches by class first and
only then looks at the opcode.

**The class numbering is per-generation — do not carry it across.** Kaby Lake's kext dispatches on
different tags, verified in its own `IGAccelCommandQueue::processSegmentKernelCommand`
(`0x1435f3de`), whose switch has exactly these three cases:

| class | Kaby Lake tag | Ice Lake tag |
|---|---:|---:|
| render | `0x10000` | `0x10000` |
| blit | **`0x20000`** | **`0x30000`** |
| compute | **`0x30000`** | **`0x40000`** |

A token built for one generation is *silently the wrong class* on the other: Kaby Lake's
`0x30000` means compute, while Ice Lake's `0x30000` means blit. Nothing rejects it — the tags are
compared as class selectors, so a mismatched pair lands in the other class's dispatcher and either
finds an opcode that happens to exist there or falls through to the default arm.

There is one tag that *is* rejected outright: Kaby Lake's blit class `0x20000` matches none of Ice
Lake's three cases, so it reaches the base class's arm, whose whole-token test accepts only the
small IOAccel ids and otherwise logs `Invalid eIOAccelKernelCommands enum`. That message is the
observable symptom of a generation mismatch, and it is what a driver should expect to see in the
kernel log if it emits the wrong generation's token.

## Render tokens — `0x10000` … `0x10021` (34)

`IntelMTLRenderFunctions::execute` switches on the **full** token, so the values below include the
tag. **Sixteen of the 34 cases in this switch call a separately named `process_token_*` function**;
the other eighteen are inlined in the arm. The kext defines **74** distinct `process_token_*`
handlers in total, so the ones not called from this switch are reached from the blit/compute
dispatchers or from second-level helpers — the table below says which arm *this* switch routes to,
not which handlers exist.

| token | handler |
|---:|---|
| `0x10000` | `process_token_BindCommandBuffer` |
| `0x10001` | `process_token_CommandBufferEnd_SaveState` |
| `0x10002` | *(inline)* |
| `0x10003` | `process_token_IndirectStateBaseAddress` |
| `0x10004`, `0x10005` | *(inline)* |
| `0x10006` | `process_token_BindDepthBuffer` |
| `0x10007` | `process_token_BindIndexBuffer` |
| `0x10008` | `process_token_BindIndirectBuffer` |
| `0x10009` | *(inline)* |
| `0x1000a` | `process_token_BindStencilBuffer` |
| `0x1000b` | `process_token_BindHiZBuffer` |
| `0x1000c`, `0x1000d` | *(inline)* |
| `0x1000e` | `process_token_VisibilityQueryBegin` |
| `0x1000f` | `process_token_VisibilityQueryEnd` |
| `0x10010` | *(inline)* |
| `0x10011` | `process_token_GatherPoolAlloc` |
| `0x10012` | `process_token_BindingTablePoolAlloc` |
| `0x10013` | `process_token_BindIndirectBufferTess` |
| `0x10014` … `0x10016` | *(inline)* |
| `0x10017` | `process_token_SkipDrawIfDepthResourceCleared` |
| `0x10018` | *(inline)* |
| `0x10019` … `0x1001c` | *(inline)* |
| `0x1001d` … `0x1001f` | *(inline)* |
| `0x10020` | `process_token_ConditionalResolveHiZMulti` |
| `0x10021` | *(inline)* |

The range is **contiguous — 34 values, no holes** — which is what a compiler emits from a `switch`
over a dense enum, and it agrees with the enum type in the mangled signature:
`IntelMTLRender::eTokens`.

## Blit tokens — `0x30000` … `0x30005` (6)

Six cases, all inline in `IntelMTLBlitFunctions::execute`, no named handlers. Enum type:
`IntelMTLBlit::eTokens`.

## Compute tokens — `0x40000` … `0x40008` (9)

Nine cases; `0x40001` alone calls a named handler (`process_token_CommandBufferEnd`), the rest are
inline. Enum type: `IntelMTLCompute::eTokens`.

## IOAccel-level commands — no class tag

When the tag is none of 1/3/4 the base class handles the command. Its own arm compares the *whole*
token against small numbers, and Apple's `eIOAccelKernelCommands` names survive in the binary as
log-format strings, so the set is known even though the numbering has to be read off the arms:

| token | name | args |
|---:|---|---|
| 0 | `kIOAccelKernelCommandDebugLog` | `{u32 flag; u32 length; char text[]}` — needs ≥ 8, text from `+16` |
| 1 | `kIOAccelKernelCommandDebugLogResource` | needs ≥ 16; indexes a resource in the segment list and bounds-checks the offset against the resource's size |
| 2 | `kIOAccelKernelCommandDebugSleep` | needs ≥ 8; calls one out (`MEMORY[0x10324]`) and stores the result at `+8` |
| 3… | see the second entry point below | handled by a *different* function |

Those three are the whole of the segment-level arm. Tokens **3 to 13** are handled by
`IOAccelCommandQueue::processKernelCommand` (vtable slot 330, `0x148898fc`), a second entry point
whose switch is visible:

| token | command (from the arm's own log string) | size gate |
|---:|---|---:|
| 3 | `kIOAccelKernelCommandCollectTimeStamp` | `> 7` |
| 4, 13 | signal family (grouped arm) | — |
| 5, 11 | signal/wait family (grouped arm) | `<= 0` |
| 6 | `kIOAccelKernelCommandSignalSharedEvent` | `> 0` |
| 7, 12 | signal family (grouped arm) | `<= 0` |
| 8 | `kIOAccelKernelCommandLockPeer` | `<= 7` and `< 4` (two fields) |
| 9 | `kIOAccelKernelCommandPurgeResources` | `> 3` |
| 10 | `kIOAccelKernelCommandSetProtectionOptions` (arm also names PurgeResources) | `> 7` |

### The seven signal/wait tokens are four bodies, not seven

The `case` labels are grouped — `case 4: case 13:`, `case 5: case 11:`, `case 7: case 12:` — so
several tokens share one body, and the shared bodies share one log string
(`kIOAccelKernelCommandSignalSharedEvent: … sIOAccelKernelCommandSignalOrWaitEventArgs`). Grouped by
the body they actually execute and the payload offsets that body dereferences:

| body | tokens | payload read | size gate |
|---|---|---|---:|
| A | 4, 13 | `+8` | — |
| B | 5, 11 | `+8`, `+28`, `+32` | `> 0` |
| C | 7, 12 | `+8`, `+28`, `+32` | `> 0` |
| D | 6 | `+8` | `> 0` |

So the variants differ by *which half of the structure they touch*: A and D read only the first
dword at `+8` (the event id), while B and C also read `+28` and `+32` — the second 64-bit field,
in the same position as `value` in the IOGPU struct. Telling signal from wait inside each body is
**not decidable from the binary's strings**, because Apple reused one message for all of them and
the differentiating branch does not log; that is a genuine limit of this decode rather than a gap
this session simply did not reach.

The size gates match IOGPU's for the same-named commands — `CollectTimeStamp` 8, `PurgeResources` 4,
`SetProtectionOptions` 8 — so the two streams carry the same *commands*, renamed and renumbered. The
signal/wait family is the one that expanded: seven IOAccel tokens (4, 5, 6, 7, 11, 12, 13) cover what
IOGPU does with four, which is why their arms are grouped in pairs and share log strings.

The nine names, taken from the binary's format strings:

```
kIOAccelKernelCommandDebugLog            sIOAccelKernelCommandDebugLogArgs
kIOAccelKernelCommandDebugLogResource    sIOAccelKernelCommandDebugLogResourceArgs
kIOAccelKernelCommandDebugSleep          sIOAccelKernelCommandDebugSleepArgs
kIOAccelKernelCommandLockPeer            sIOAccelKernelCommandLockPeerArgs
kIOAccelKernelCommandCollectTimeStamp    sIOAccelKernelCommandCollectTimeStampArgs
kIOAccelKernelCommandPurgeResources      sIOAccelKernelCommandPurgeResourcesArgs
kIOAccelKernelCommandSetProtectionOptions sIOAccelKernelCommandSetProtectionOptionsArgs
kIOAccelKernelCommandSignalSharedEvent   sIOAccelKernelCommandSignalOrWaitEventArgs
kIOAccelKernelCommandWaitSharedEvent     sIOAccelKernelCommandSignalOrWaitEventArgs
```

This is the same command family IOGPU has (`docs/06`), re-hosted: signal/wait shared event,
purge resources, set protection options, collect timestamp — with `DebugLog`, `DebugLogResource`,
`DebugSleep` and `LockPeer` as IOAccel-only extras. The two signal/wait entries share one args
struct here as well.

## Payload shapes, read off the handlers

Two layouts are shared by most of the render tokens, and both were read directly out of the
handler code rather than inferred from the token names.

**The resource list** (`IGAccelSegmentResourceList`, the second argument to every handler):

```c
if (*(u32 *)(list + 12) > index)                 /* count */
    res = *(u64 **)(list + 16)[index];           /* array of resource pointers */
```

So `+12` is a `u32` count and `+16` is the array — the same two fields appear in every `Bind*`
handler, and a NULL or out-of-range index returns error **9**.

**The command payloads** (offsets from the command base, so payload begins at `+8`):

| token | handler | payload |
|---:|---|---|
| `0x10000` | `BindCommandBuffer` | `+8 u32 count`, `+12 u32 resourceIndex`, `+16 u32 offset`, `+24 u8 flags` (bit 0 selects the ICB-buffer path). Returns **10** when the offset/count exceed the resource |
| `0x10007` | `BindIndexBuffer<sBindIndexBuffer,false>` | `+8 u32 count`, `+12 u32 resourceIndex`; requires the descriptor's buffer to hold `0x14 + 4*count` bytes |
| `0x10011` | `GatherPoolAlloc` | `+8 u32`, `+12 u32`, `+16 u32` |
| `0x10012` | `BindingTablePoolAlloc` | `+8 u32`, `+12 u32`, `+16 u32` |
| `0x10006` | `BindDepthBuffer` | `+8 u32`, `+12 u32` resource index, `+16 u64` (tested against 0), `+24 u32`, `+32 u8` |

The return codes are shared too: **8** = a required descriptor field is NULL, **9** = resource index
out of range, **10** = offset or length outside the resource. Those three are also what
`eIOAccelCommandQueueError` names, so the enum is at least partially recovered from the handlers'
own return sites.

`BindCommandBuffer` additionally validates its *predecessor*: it reads the previous command's token
high half (`*(u16 *)(prev + 2) << 16`) and requires it to be `0x10000`, i.e. a render-class command.
That is a cross-command consistency check, and it means the render stream cannot begin with an
opcode whose predecessor is a different class — worth knowing before emitting commands in a
different order.

### One token decoded end to end: render `0x10020`

`ConditionalResolveHiZMulti` is the first token where the writer, the reader and the bounds all
agree on a complete layout, so it is worth spelling out as the worked example.

Writer — `sub_7FFB04517170` in the driver:

```c
size = 4 * count + 48;
if (size > capacity - used) grow(size rounded to 16 KiB);
used = ptr + size;                 /* reserve the whole frame, then let the caller fill it */
*(u32 *)ptr        = 0x10020;
*(u32 *)(ptr + 8)  = (a1[9] - a1[8]) >> 2;
*(u8  *)(ptr + 30) = 0;
*(u32 *)(ptr + 4)  = size;
```

Reader — `process_token_ConditionalResolveHiZMulti` (`0x1418b84a`) in the kernel, with the command
in `v6`:

```c
range low  = *(u16 *)(v6 + 24);
range high = *(u16 *)(v6 + 26);
shift      = 1LL << (*(u8 *)(v6 + 29) + (u8)*(u32 *)(v6 + 28) - 1);
flags      = *(u8  *)(v6 + 30);      /* the byte the writer cleared */
```

So `sIntelRenderToken10020Args` is `{u32 count @8; u16 lo @24; u16 hi @26; u32 shiftBase @28;
u8 level @29; u8 flags @30; entries @48, count * 4 bytes}`, and the reserved-then-filled split is
visible: the writer sets only `count`, `flags` and the size, while `lo`/`hi`/`shiftBase`/`level` are
written by the caller into the space the writer reserved. `abi/include/IntelMTLTokens.h` carries
exactly this layout, generated from these two listings.

### Payload offsets by token

Offsets are from the command base, so the payload starts at `+8`. Each entry is what that arm
actually dereferences. Where a shape is determinable from the bounds arithmetic it is given too.

**Render (inline arms of the dispatcher):**

| token | offsets read | shape |
|---:|---|---|
| `0x10001` | `+24`, `+32` | |
| `0x10002` | `+12`, `+16` | |
| `0x10004` | `+16`, `+24` | |
| `0x10005` | `+12` | |
| `0x10009` | `+16`, `+20` | |
| `0x1000c`, `0x1000d`, `0x10010` | `+16` | |
| `0x10014`, `0x10018` | `+12` | |
| `0x1001d` | `+12`, `+16` | |
| `0x1001e`, `0x1001f` | `+12` | |

**Blit:**

| token | offsets read | shape |
|---:|---|---|
| `0x30000` | `+12` | resource index (same position as the render `Bind*` payloads) |
| `0x30001` | `+32`, `+36`, `+40`, `+44` | four consecutive `u32`s |
| `0x30002` | `+12`, `+20`, `+24` | also uses `size - 32` (`a4[1] + 0xFFFFFFFE0`) |
| `0x30003` | *(none)* | passes the command straight through |
| `0x30004` | `+12`, `+16`, `+20…` | **`{u32 count; u32 limit; u8 entries[count][8]}`** — bounded by `8*count + 20`, entries start at `+20`, and `count <= limit` |
| `0x30005` | *(none)* | |

**Compute:**

| token | offsets read | shape |
|---:|---|---|
| `0x40000` | *(none)* | the 28-byte class prologue written by the driver |
| `0x40001` | `+12`, `+16`, `+24`, `+26`, `+28…` | **`{u32 count; u32 flag; u16 zero; u16 zero; commands from +28}`** — requires both `u16`s at `+24`/`+26` to be zero and continues walking at `+28` |
| `0x40002` | `+32` | |
| `0x40003` | `+12` | |
| `0x40004` | `+16` | |
| `0x40005`, `0x40006` | `+12`, `+16` | `0x40006` requires `+12` non-zero |
| `0x40007` | `+12`, `+16`, `+20…` | **same variable-list shape as blit `0x30004`**: `8*count + 20`, `count <= limit`, entries from `+20` |
| `0x40008` | *(none)* | |

Three shapes come out of this that are worth naming as ABI:

1. **`+12` is the resource index** in every `Bind*` render token and in blit `0x30000`, and the count
   field in the variable-list tokens. Same offset, two roles, and the role follows from the token.
2. **`0x30004` and `0x40007` are the same command** in different classes: a `count`/`limit` pair
   followed by `count` 8-byte entries, with the total bounded by `8*count + 20`.
3. **Compute `0x40001` nests another command area at `+28`**, which matches the writer exactly —
   `size = 4*count + 28` (`sub_7FFB044F1F76`). A reader that treats that token as a leaf will
   silently skip nested commands.

The byte-level reads at `+26` in compute `0x40001` are the reason it must not be decoded with
dword-granularity assumptions: the two `u16` fields there are a zero-check, not a `u32`.

## Where the queue enters this path

`IOAccelCommandQueue`'s vtable (in `abi/ioaccel-commandqueue-vtable.md`, slot by slot):

| slot | offset | method |
|---:|---:|---|
| 268 | `+0x860` | `externalMethod` |
| 318 | `+0x9f0` | `commandQueueStart` |
| 319 | `+0x9f8` | `commandQueueStop` |
| 320 | `+0xa00` | `parseSegmentList` |
| 321 | `+0xa08` | `processSegment` |
| 322 | `+0xa10` | `processSegmentKernelCommands` |
| 323 | `+0xa18` | `processSegmentKernelCommand` |
| 324 | `+0xa20` | `beginCoalescedSegment` |
| 325 | `+0xa28` | `endCoalescedSegment` |
| 326 | `+0xa30` | `processCommandBuffer` |
| 327 | `+0xa38` | `setPriority` |
| 328 | `+0xa40` | `parseSegmentList` (second overload — a different signature) |
| 329 | `+0xa48` | `processKernelCommands` |
| 330 | `+0xa50` | `processKernelCommand` |

`IGAccelCommandQueue` (the Ice Lake subclass) **overrides 318, 319, 321, 322, 323, 324, 325, 326,
327 and 328** — verified by diffing the two vtables slot by slot — so the Ice Lake driver supplies
its own segment walk, its own coalescing and its own token dispatcher, while `externalMethod` (268)
and the `processKernelCommand(s)` pair (329/330) stay inherited.

## The writers, in the driver

The Ice Lake driver emits these commands itself, with a bump allocator over the kernel-command
area. Two arms of one function (`sub_7FFB044F138A`) show the frame for both classes:

```c
u32 *cmd = write_ptr;                     /* a1[17], advanced by each write */
cmd[0] = is_compute ? 0x40000 : 0x10000;  /* token  */
cmd[1] = 28;                              /* size   */
cmd[2] = (a1[1] - a1[0]) >> 2;            /* a dword distance between two client pointers */
cmd[4] = 0;
cmd[6] = is_compute ? 1 : ((cmd[6] & ~1) | 1);   /* flags at +24, bit 0 */
```

That is a **28-byte command** for both `0x10000` and `0x40000`, and the dwords it writes are exactly
the ones the kernel's arms read: `+8` (count/selector), `+16`, and `+24` (flags, tested as a byte
with `& 1` on the reader side). The remaining payload fields at `+12` and `+20` are filled by the
caller, not by this frame builder.

Growth is visible in the same listing, and it confirms the framework's role:

```c
if (size > capacity - used) {
    storage[6] = used;
    MTLIOAccelCommandBufferStorageGrowKernelCommandBuffer(storage, request_rounded_to_16KiB);
    used = storage[6];
}
```

And the compute "command buffer end" token has its own complete writer
(`sub_7FFB044F1F76`):

```c
u32 size = 4 * count + 28;
if (size > capacity - used)
    MTLIOAccelCommandBufferStorageGrowKernelCommandBuffer(storage, (4*count + 16411) & 0xFFFFC000);

*(u32 *)ptr       = 0x40001;                  /* compute CommandBufferEnd */
*(u32 *)(ptr + 4) = size;                     /* the size the kernel walks by */
*(u32 *)(ptr + 8) = (a1[9] - a1[8]) >> 2;
*(u64 *)(ptr + 12) = 0;
*(u8  *)(ptr + 20) &= 0xF0;
*(u32 *)(ptr + 24) = 0;
```

`16411 = 28 + 16383`, so the growth request is the command size rounded up to a 16 KiB page — the
allocator's granularity, visible as an arithmetic identity rather than as a claim.

Two details in that writer matter to anyone reimplementing it. First, it is **reserve-then-fill**:
`used` is advanced by the whole `4*count + 28` before any entry is written, and the function returns
the frame pointer so the caller writes the `count` entries at `+28`. Second, the byte at `+20` is
*anded* with `0xF0` (`*(_BYTE *)(result + 20) &= 0xF0`) rather than assigned — it preserves the high
nibble of whatever byte was already in the recycled buffer, so that nibble carries state across
reuse and must not be treated as part of the command's own payload.

**A trap for anyone searching these binaries by constant:** `0x10000`, `0x30000` and `0x40000` also
appear in an unrelated role. `sub_7FFB044A832B` uses those same values as *size-class buckets*
(`0x10000` for `size < 0x401`, `0x20000` for `< 0x801`, `0x30000` for `< 0x1001`, …) and masks them
into bits 16–18 of a descriptor word. An immediate search for a token therefore returns both real
token writers and bucket arithmetic, and the way to tell them apart is the accompanying
`*(u32 *)(cmd + 4) = size` store — present only in the real writers.

## Stage one: 1044-byte descriptors

Before anything reaches the kernel command area, the driver builds a descriptor per command. Every
token encoder examined does the same three things:

```c
desc = sub_7FFB0455AD06(1044);   /* 1044-byte allocation */
*desc = <token>;                 /* the FULL token, class tag included, at +0 */
...
```

Three verified examples, one per class: `sub_7FFB04552D64` writes `196612` (`0x30004`, blit),
`sub_7FFB044DEC10` writes `262151` (`0x40007`, compute), `sub_7FFB04517A3A` writes `65556`
(`0x10014`, render). The 1044-byte size is identical in all three, so it is a fixed descriptor
shape rather than a per-command one.

Resolving the three stubs the encoders call turns two names in this document from inference into
measurement: the 1044-byte allocation is a plain `_malloc`, and the call that produces the value
stored at payload `+12` is `_IOAccelResourceListAddResource`. So `+12` is not "probably a resource
index" — it is **the index that `IOAccelResourceListAddResource` returned for that resource**, which
is why every `Bind*` arm validates it against the segment list's count.

That is a **two-stage design**: descriptors first (fixed 1044 bytes each, token at `+0`), then a
serialisation pass that emits the variable-length `{token, size}` frames into the segment's kernel
command area. The kernel handlers' signature confirms which stage they consume — they take
`IOAccelKernelCommand const&` **and** `IGAccelCommandDescriptor&`, i.e. the serialised command plus a
descriptor-shaped scratch object.

Reading one builder in full (`sub_7FFB04517A3A`, the render `0x10014` encoder) refines that picture:
the 1044-byte buffer is **not** the outer object. It is one of several allocations hanging off a larger
structure:

```c
*(u64 *)outer        = 0x80000000000000;
*(u8  *)(outer + 8)  = 0;
sub = malloc(1044);  *(u64 **)(outer + 48) = sub;
*(u64 *)(sub + 12)   = 0x8000000000;
*(u32 *)sub          = 65556;               /* token 0x10014 */
*(u8  *)(outer + 40) = 0;
big = malloc(3096);  *(u64 **)(outer + 80) = big;
*(u64 *)big          = 0xC1800010009;
```

So the layout is: an outer struct with a byte at `+8`, a byte at `+40`, the 1044-byte token buffer at
`+48`, a byte at `+56`, a constant at `+60`, a 3096-byte allocation at `+80`, and a returned pointer at
`+112`.

Two of those constant stores decode as token/flag pairs, which is how the same `{token, …}` shape shows
up at three levels:

| store | low dword | high dword |
|---|---|---|
| `*(u64 *)(sub) = 65556` | `0x10014` (render token) | — |
| `*(u64 *)(sub + 12) = 0x8000000000` | `0` | `0x80` |
| `*(u64 *)(big) = 0xC1800010009` | **`0x10009`** (render token) | `0xC18` |
| `*(u64 *)(outer) = 0x80000000000000` | `0` | `0x80` |

So the `0x80` flag dword recurs at `+16` positions across these buffers, and the 3096-byte allocation
carries a *second* render token (`0x10009`) beside the one the encoder was asked for — an encoder can
emit more than one command. The token buffer's interior beyond `+0` and `+12` is still unmapped.

### The second allocation holds a serialised kernel command

The first stub's `0xC18` looked like a coincidence — it is exactly the size of the allocation holding it.
The second stub settles it, because the same packing appears with different numbers:

| stub | second allocation | first qword | high dword | low dword |
|---|---:|---|---:|---:|
| render `0x10014` | 3096 B = `0xC18` | `0xC1800010009` | `0xC18` = **the size** | `0x10009` = render token 9 |
| compute `0x40007` | 4120 B = `0x1018` | `0x101800040004` | `0x1018` = **the size** | `0x40004` = compute token 4 |

So that header is `(size << 32) | token` — **the same `{u32 token; u32 size}` pair the kernel walks**,
written by the user space, with the size being the allocation it sits in. That makes the "two stages"
concrete: the encoder both builds a descriptor *and* prepares a kernel command frame in one object, and
the frame is already self-describing before anything is submitted.

Both stubs also zero the bytes just past the header (`*(u16 *)(result + 16) = 0`,
`*(u8 *)(result + 18) = 0`), which is why a freshly grown command area reads as zeros rather than
garbage in the arms that check for it.

### Two emission paths, and only one of them is traced to the segment

The measurements above describe **two different ways** the driver produces a command, and this document
should not blur them:

1. **Write-in-place frames.** `sub_7FFB044F138A`, `sub_7FFB044F1C78` and `sub_7FFB044F1F76` build a
   `{token, size}` frame directly into a bump-allocated area held at `a1[16]`/`a1[17]`/`a1[18]`,
   growing it with `MTLIOAccelCommandBufferStorageGrowKernelCommandBuffer` when the request does not
   fit. The size written at `+4` is the frame's own length, and this is the area the kernel's walk
   consumes.
2. **Per-command objects.** The descriptor stubs `malloc` a 1044-byte buffer, put a token at its `+0`,
   and allocate a second buffer whose header is `(size << 32) | token`. Those objects are
   self-describing in the same format, but this session did **not** establish how (or whether) they are
   copied into the segment area — no walker that advances by the `+4` size field was found in the
   driver's code, so the second path's destination is an open question rather than a conclusion.

What is certain about path 2 is its format, its two allocations and its per-class outer offsets; what
is not certain is its plumbing.

Where each class keeps its token buffer also differs, which is a clean measurement across the three
stubs that allocate one:

| encoder | token buffer | second allocation |
|---|---|---|
| render `0x10014` (`sub_7FFB04517A3A`) | 1044 B at outer `+48` | 3096 B at outer `+80` |
| compute `0x40007` (`sub_7FFB044DEC10`) | 1044 B at outer `+216` | 4120 B at outer `+248` |
| blit `0x30004` (`sub_7FFB04552D64`) | 1044 B (offset not visible in this listing) | — |

So the outer object is not one fixed descriptor shape with a token at a fixed offset; each encoder class
addresses its own slots. That is why a single "descriptor layout" would be the wrong thing to publish,
and why this document stops at the per-class offsets it actually measured.

Note that 1044 does not appear as an immediate anywhere in `AppleIntelICLGraphics`, so the kernel side
does not allocate a buffer of that size — both numbers belong to the user-space side only.

## Where `commit` goes

`-[MTLIGAccelCommandBuffer commit]` (`0x7ffb0452a229`) does very little itself: it flushes the
context-init flags to the encoders, attaches completion handlers, and then hands the actual work to
its superclass —

```c
v8[0] = self; v8[1] = &objc_super_class;
return objc_msgSendSuper2(v8, @selector(commit));
```

So the segment submission (and therefore the segment list and `MTLIOAccelCommandBufferStorageEndSegment`)
lives in the **superclass**, `MTLIOAccelCommandBuffer`, not in the Intel driver. A driver
reimplementation cannot copy this path from the Intel bundle: the only Intel-specific parts are the
token encoders and the descriptor builders documented above.

Resolving the stubs in that function is also what pins several names used elsewhere in this
document: `_malloc` (the 1044-byte descriptor), `_MTLIOAccelCommandBufferStorageGrowKernelCommandBuffer`
(the growth call in every encoder) and `_IOAccelResourceListAddResource` (the `+12` index).

## The user-space builder: `MTLIOAccelCommandBufferStorage*`

The driver does not write the command area by hand — it calls a C API exported by
`IOAccelerator.framework`. Twenty-four entry points survive as strings in that framework's binary:

```
Create / CreateExt / Dealloc / Reset                    storage lifecycle (pool-managed)
PoolCreate / PoolCreateStorage / PoolDealloc /
PoolPurge / PoolReturnStorage                           the storage pool
BeginSegment / EndSegment / ResumeSegment               one submission segment
BeginKernelCommands / EndKernelCommands                 the sIOAccelKernelCommand area
GrowKernelCommandBuffer / GrowSegmentList               reallocation
FinalizeShmemHeader                                     publishes the segment list
AllocResourceAtIndex                                    resource table for a segment
ReleaseAllResources / ReleaseDeviceShmems /
ReleaseExtraResources                                   teardown
GetSegmentListPointers                                  segment list handle
Get/SetSegmentListLockedPeerIndex                        the kIOAccelKernelCommandLockPeer payload
```

`BeginKernelCommands`/`EndKernelCommands` bracketing a live `GrowKernelCommandBuffer` is precisely
the shape the kernel side requires: a command area whose *end* pointer is what the walk terminates
on, so growth has to move the pointer and the driver never tracks lengths itself.

Of those twenty-four, the Ice Lake driver imports **four** — measured from its own indirect symbol
table, not assumed:

```
_MTLIOAccelCommandBufferStorageAllocResourceAtIndex
_MTLIOAccelCommandBufferStorageBeginSegment
_MTLIOAccelCommandBufferStorageEndSegment
_MTLIOAccelCommandBufferStorageGrowKernelCommandBuffer
```

So the segment framing and the resource table come from the framework, while the *token writing*
is the driver's own business — which is why the token encoders live in
`AppleIntelICLGraphicsMTLDriver` and were not shipped as part of this API.

## Cross-check against the Kaby Lake driver

The same kernel ABI is used by the other Intel generation this OS ships:

| | Ice Lake | Kaby Lake |
|---|---:|---:|
| render tokens | `0x10000`…`0x10021` (34) | `0x10000`…`0x10017` (24) |
| blit tokens | `0x30000`…`0x30005` (6) | `0x20000`…`0x20007` (8) |
| compute tokens | `0x40000`…`0x40008` (9) | `0x30000`…`0x30006` (7) |
| distinct `process_token_*` handlers in the kext | 74 | 73 |
| token immediates stored in the user-space MTL driver | 13 | 2 |
**Those two counts were re-measured and the earlier numbers were wrong.** An earlier version of this
table said 73 and 72 with "66 byte-identical"; counting the symbols afresh gives ICL **74** and KBL
**73**, of which **67** are the same handler name. The method matters and is worth writing down, because
three different counts are all defensible:

| counting by | ICL | KBL | shared |
|---|---:|---:|---:|
| full mangled suffix (name **and** signature) | 77 | 75 | 68 |
| handler name, template markers kept | 74 | 73 | 67 |
| handler name with `I`/`E` template markers merged | 74 | 73 | 67 |

The signature-level count is the one that looks most different between generations, and it overstates
the difference: `process_token_BindDepthBuffer` exists in both kexts but takes an extra
`IOAccelEvent *` in Ice Lake, so at full-suffix granularity it counts as shared *nowhere*. Comparing
names is the honest level for a question about which operations each generation implements. The
earlier 73/72 figures came from neither method consistently, which is why they do not match either row
above.


Ranges alone suggest the render set is append-only (Kaby Lake's 24 are numerically inside Ice Lake's
34). **It is not.** Matching the two dispatchers by *handler name* instead of by number shows the
numbering diverges:

| handler | Ice Lake | Kaby Lake | delta |
|---|---:|---:|---:|
| `BindCommandBuffer` | `0x10000` | `0x10000` | 0 |
| `CommandBufferEnd` | `0x10001` | `0x10001` | 0 |
| `IndirectStateBaseAddress` | `0x10003` | `0x10003` | 0 |
| `BindDepthBuffer` | `0x10006` | `0x10006` | 0 |
| `BindIndexBuffer` | `0x10007` | `0x10007` | 0 |
| `BindIndirectBuffer` | `0x10008` | `0x10008` | 0 |
| `BindStencilBuffer` | `0x1000a` | `0x1000a` | 0 |
| `BindHiZBuffer` | `0x1000b` | `0x1000b` | 0 |
| `BindClearParam` | *(absent)* | `0x1000c` | — |
| `VisibilityQueryBegin` | `0x1000e` | `0x1000f` | **+1** |
| `VisibilityQueryEnd` | `0x1000f` | `0x10010` | **+1** |
| `GatherPoolAlloc` | `0x10011` | `0x10012` | **+1** |
| `BindingTablePoolAlloc` | `0x10012` | `0x10013` | **+1** |
| `BindIndirectBufferTess` | `0x10013` | `0x10014` | **+1** |
| `SkipDrawIfDepthResourceCleared` | `0x10017` | `0x10015` | **−2** |
| `ConditionalResolveHiZMulti` | `0x10020` | *(absent)* | — |

So only `0x10000`…`0x1000b` (eight named tokens) are stable across the two generations. From
`0x1000c` onward Ice Lake **dropped** `BindClearParam` (−1 to everything after it) and then
**inserted** two more opcodes before `SkipDrawIfDepthResourceCleared` (+2 back), so the same token
number means a different operation depending on the generation — and `0x10020` exists only on Ice
Lake. The blit and compute sets are different again: renumbered (`0x2xxxx` → `0x3xxxx`,
`0x3xxxx` → `0x4xxxx`) and with different counts (blit 8 → 6, compute 7 → 9).

Sixty-six handler names are byte-identical between the two kexts. The remaining six pair up one
for one and differ only because they are C++ template instantiations whose mangled arguments my
extraction truncated (`BindIndexBuffer<IntelMTLRender::sBindIndexBuffer,false>` reads as
`BindIndexBufferIN` in one kext and `BindIndexBufferR` in the other) — so the handler *set* is the
same, not merely similar. The kernel side of the ABI is therefore generation-independent, while the **user-space emission strategy differs sharply**: the Ice Lake
driver writes thirteen token values as immediates, the Kaby Lake driver writes two. A driver
reimplementation can therefore take the token numbering and the segment walk from either kext, but
not the encoder structure from the Ice Lake bundle alone.

Both kexts share `IntelMTLRenderFunctions::execute`, `IntelMTLBlitFunctions::execute` and
`IntelMTLComputeFunctions::execute` with identical mangled signatures — same three enum types
(`eTokens`), same argument list — which is what makes the token space comparable at all.

### Payload-offset comparison: which classes actually changed

Matching the two generations by the payload offsets each arm dereferences (not by number, not by
name) shows exactly where the ABI moved:

| Ice Lake | offsets | Kaby Lake | offsets | reading |
|---|---|---|---|---|
| compute `0x40001` | 12, 16, 24, 26, 28 | `0x30001` | 12, 16, **20**, 24, 26, 28 | same op, Ice Lake drops one dword read |
| compute `0x40002` | 12, 32 | `0x30002` | 12, 32 | identical |
| compute `0x40003` | 12 | `0x30003` | 12 | identical |
| compute `0x40005` | 12, 16 | `0x30005` | 12, 16 | identical |
| blit `0x30000` | 12 | `0x20000` | 12 | identical |
| blit `0x30002` | 4, 12, 20, 24 | `0x20002` | 4, 12, 16, 20, 24, 28 | same op, Ice Lake drops two dword reads |
| blit `0x30004` | 12, 16, 20 (variable list) | `0x20006` | 12, 16, 20 | **same op, four opcodes earlier** |

So for **compute the numbering is a pure tag shift** (`0x3000n` → `0x4000n`, opcode preserved), while
A second, independent check compares the **sets of payload offsets each arm dereferences** instead of
opcode numbers. For compute it reproduces the shift exactly and adds one detail the numbering alone
could not show:

| Ice Lake | reads | Kaby Lake | reads | verdict |
|---|---|---|---|---|
| `0x40000` | — | `0x30000` | — | **vacuous** (both sets empty) |
| `0x40002` | 12, 32 | `0x30002` | 12, 32 | exact |
| `0x40003` | 12 | `0x30003` | 12 | exact |
| `0x40005` | 12, 16 | `0x30005` | 12, 16 | exact |
| `0x40008` | — | `0x30006` | — | **vacuous** (both sets empty) |
| `0x40001` | 12, 16, 24, 26, 28 | `0x30001` | 12, 16, **20**, 24, 26, 28 | same op, **Kaby Lake has one extra field at `+20`** |
| `0x40004` | 16 | — | — | Ice Lake only |
| `0x40006` | 12, 16 | — | — | Ice Lake only |
| `0x40007` | 12, 16, 20… | — | — | Ice Lake only (the variable list) |
| — | — | `0x30004` | 14 | Kaby Lake only |

Two of those rows are vacuous: an empty offset set equals an empty offset set, so `0x40000`/`0x30000`
and `0x40008`/`0x30006` are evidence of nothing and are marked as such. The other three exact matches
are real (non-empty sets on both sides), and they are what makes the near-match on `0x40001` readable
as a near-match rather than a difference.

So compute really is a tag shift *plus* two insertions and one deletion, and the one shared op whose
payload changed grew by a dword. For blit the same method is much weaker — only `0x30000`↔`0x20000`
and `0x30003`↔`0x20007` match by signature, and five Kaby Lake blit tokens have no Ice Lake
counterpart at all — so the blit correspondence rests on the readings above (arm by arm) rather than on
this table. That asymmetry is itself a finding: compute was refactored incrementally, blit was not.

For **blit the opcodes were compacted** — Ice Lake's variable-list command is `0x30004` where Kaby
Lake's is `0x20006`, so two opcodes that Kaby Lake had before it are gone in Ice Lake. That is the
same divergence the handler-name table shows for render, seen from the payload side instead of the
symbol side.

## What this establishes, and what it does not

Established: the header and its validation rules, the class-tagged token layout, the exact token
ranges for render/blit/compute (34/6/9, with the render range contiguous), sixteen named render
handlers, the nine IOAccel-level command names, and which vtable slots the Ice Lake subclass owns.

### Kaby Lake's blit class, complete with size gates

**A method note that cost three corrections:** a `case` label with no body between it and the next
label is a fall-through, and the body it executes belongs to the *last* label of its run. Extracting
per-label therefore reports such a token as "no bound, no reads" when in truth it shares a neighbour's
body — and when six labels share one `return 10;`, that misreading hides six refused tokens behind a
size column full of dashes. `abi/token-tables.tsv` is extracted by group, expanding each run so every
token appears once with the body it really runs, and its `note` column carries `refused` where the
body is nothing but `return 10;`.

`tools/decode_intel_stream.py` walks a buffer by exactly these rules and reports each command against
that table — `--selftest` runs six known cases including a refused token and a handler reading past its
declared size. The rules below are therefore executable, not just stated.

Every table in this section also exists as data in `abi/token-tables.tsv` (88 rows: generation,
class, token, inline size gate, dereferenced offsets), which is what a reader should consult before
re-deriving any of it by hand. `tools/check_tree.py` compares the two **in both directions** — a size
quoted here that the table does not support, or a table row this document never quotes — and the check
was proved non-vacuous by changing one documented size from 32 to 33, which reddened it with
`docs/11 says render 0x10003 needs 33 bytes`, then reverting. (The first attempt at that proof changed
the *Kaby Lake* table's `0x10003`, which legitimately is 32 as well, so nothing moved; a mutation that
matches nothing prints ok, which is exactly why the proof has to name the row it hit.)

Decompiling `IntelMTLBlitFunctions::execute` (`0x14386680`) arm by arm gives all eight blit tokens with
the bound each arm enforces — and the bound is a different *kind* of check from Ice Lake's. These arms
compare against the command's end pointer (`a5 - a4 < N`, where `a5` is the end of the buffer), while
Ice Lake's arms carry no such comparison and rely on the `size` field in the command header:

| token | min size | offsets dereferenced |
|---|---:|---|
| `0x20000` | 16 | 12 |
| `0x20001` | 56 | 16, 24, 36, 40, 44, 48, 52, 53, 54 |
| `0x20002` | 32 | 4, 12, 16, 20, 24, 28 |
| `0x20003` | 80 | 16, 24, 28, 32, 36, 40, 44, 48, 52, 56… |
| `0x20004` | 208 | 16, 24, 120 |
| `0x20005` | 104 | 13, 16, 32, 40, 72 |
| `0x20006` | — | 12, 16, 20 |
| `0x20007` | — | — |

The two largest (`0x20004` at 208 bytes, `0x20005` at 104) are the ones that carry their own embedded
structures — `0x20004` reads a field at `+120`, two-thirds of the way in, and `0x20005` reads a byte at
`+13`, so neither is a flat argument list. **One** arm has no inline bound: `0x20007`, and it also dereferences no command offset at
all. The same is true of `0x40008` and `0x10021` — the last token of each remaining range reads
nothing — which is a pattern worth noting without interpreting it: three of the six ranges end on a
token that touches no payload, and what that token *means* is not established here.

**Scope of that difference, measured three times before stating it.** It is a *class* property, not a
generation one, and it took three passes to get right:

| dispatcher | arms | arms with an inline `a5 - a4` end-pointer check |
|---|---:|---:|
| KBL blit (`0x14386680`) | 8 | 7 |
| KBL compute (`0x14399718`) | 7 | **0** |
| ICL blit + compute (`0x14169b98` arms) | 15 | **0** |
| ICL render (`0x14187c5c`) | 34 | **26** |
| KBL render (`0x1437c501`) | 24 | **16** |

So "Kaby Lake bounds-checks, Ice Lake does not" was wrong (the pass-1 error), and so was "it is blit-only"
(the pass-2 error, written before I had looked at Ice Lake's render dispatcher). With all four
dispatchers read, the measured rule is: **render checks in both generations; compute checks in neither;
blit checks only in Kaby Lake.** Any claim that generalises further — across a generation, or across the
blit class — contradicts the table above.

Kaby Lake's render range is 24 tokens (`0x10000`–`0x10017`) against Ice Lake's 34, and the sizes differ
wherever the numbering shifted: KBL `0x10008` demands 52 bytes where ICL `0x10008` demands 36, which is
the same evidence as the handler-name comparison (the two numbers name different operations) arrived at
through sizes instead of names.

| KBL render | size | KBL render | size | KBL render | size |
|---|---:|---|---:|---|---:|
| `0x10000` | 28 | `0x10008` | 52 | `0x10010` | 20 |
| `0x10001` | — | `0x10009` | — | `0x10011` | — |
| `0x10002` | 20 | `0x1000a` | 28 | `0x10012` | 24 |
| `0x10003` | 32 | `0x1000b` | 20 | `0x10013` | 24 |
| `0x10004` | — | `0x1000c` | 32 | `0x10014` | 44 |
| `0x10005` | — | `0x1000d` | — | `0x10015` | 16 |
| `0x10006` | 28 | `0x1000e` | — | `0x10016` | 20 |
| `0x10007` | 24 | `0x1000f` | 20 | `0x10017` | — |

It still matters for anyone reimplementing the reader: an Ice Lake-style reader transplanted onto Kaby
Lake *blit* commands would walk past the end of a short command buffer without noticing, and the
stricter check costs nothing where it exists.

### Ice Lake's render class: all 34 tokens with their minimum sizes

The same extraction over `IntelMTLRenderFunctions::execute` (`0x14187c5c`) yields the full render range —
`0x10000` through `0x10021`, contiguous, 34 tokens — with the minimum command size each arm demands:

| token | min size | token | min size | token | min size |
|---|---:|---|---:|---|---:|
| `0x10000` | 28 | `0x1000c` | 20 | `0x10018` | 20 |
| `0x10001` | — | `0x1000d` | 20 | `0x10019` | — |
| `0x10002` | 20 | `0x1000e` | 20 | `0x1001a` | — |
| `0x10003` | 32 | `0x1000f` | 20 | `0x1001b` | — |
| `0x10004` | 20 | `0x10010` | 20 | `0x1001c` | — |
| `0x10005` | 16 | `0x10011` | 20 | `0x1001d` | 16 |
| `0x10006` | 40 | `0x10012` | 20 | `0x1001e` | 16 |
| `0x10007` | 24 | `0x10013` | 40 | `0x1001f` | 14 |
| `0x10008` | 36 | `0x10014` | 16‡ | `0x10020` | 48 |
| `0x10009` | 20 | `0x10015` | — | `0x10021` | — |
| `0x1000a` | 32 | `0x10016` | — | | |
| `0x1000b` | 24 | `0x10017` | 16 | | |

`20` is the modal size (**eleven** arms — `0x10002`, `0x10004`, `0x10009`, `0x1000c`–`0x10012`,
`0x10018`), which is the header's 8 bytes plus three arguments — the shape of a state-setting command.

‡ `0x10014` spells its bound the other way round — `if (a5 - a4 >= 16)` followed by
`a5 - a4 >= 8*count + 20 && count <= limit` — so an extractor that matches only `< N` reports no bound
for it. That is what happened here: it read as "—" in a first version of this table.

The eight tokens without a plain bound are not one kind, and this is the part that a size column cannot
show on its own:

| tokens | what the arm actually does |
|---|---|
| `0x10015`, `0x10016`, `0x10019`, `0x1001a`, `0x1001b`, `0x1001c` | share **one** body that is nothing but `return 10;` — these tokens are **refused** by Ice Lake's render dispatcher, before any read |
| `0x10001` | reads `+24` (a `u16` mask) and `+32` (a `u32`) with **no length test**, then either calls `process_token_CommandBufferEnd_SaveState` or a slow path |
| `0x10021` | accepted and does nothing: the `default` arm returns `0` for exactly this value |

Are those six refused tokens something the driver still emits? Measured, no: scanning
`AppleIntelICLGraphicsMTLDriver` for each value finds **no store** (a `C7` with the immediate in the
preceding six bytes) and **no `mov r32, imm32`** anywhere, and the raw occurrences that do exist (25 for
`0x10016`, 2 for `0x10015`) sit behind opcodes like `0x00`, `0xb1` and `0x8d` — coincidental byte
sequences, not token material. So Ice Lake's kernel refuses six tokens that Ice Lake's driver never
sends, and the refusal is defensive rather than a live disagreement between the two halves. That is the
opposite of the Kaby Lake finding earlier, where `0x30006` is a kernel case label with no writer.

So six of the thirty-four render tokens are unimplemented rather than unchecked, and only `0x10001` is
the risky case — it dereferences up to `+36` on an arm that no bound protects. The variable-list arm
(`0x10014`) checks twice, and the no-op is a no-op.

### What guards the command before any of that: the walk

`IOAccelCommandQueue::processSegmentKernelCommands` — **vtable slot 322**, `0x14888fec`, the plural
name — is the validating loop, and its whole validation is five conditions. The decompilation is
committed at `abi/ioaccel-decomp/processSegmentKernelCommands.c`:

```c
if ( v5 + 2 > end )                       /* 8 bytes for the header   */
    "Insufficient space (%lu) to hold sIOAccelKernelCommand (%lu)"
v8 = v5[1];                               /* the declared size        */
if ( __CFADD__(v5, v8)                    /* no pointer overflow      */
  || v8 < 8                               /* size at least 8          */
  || v9 > end                             /* next command inside end  */
  || (v8 & 3) != 0 )                      /* size a multiple of 4     */
    "Invalid command_size (%u) min=%lu ..."  ->  a1[388] = 10
```

Two consequences follow, and both are measured rather than inferred:

- **`10` is the queue's error state.** The walker sets `a1[388] = 10` on a rejected command, and 10 is
  also the value the refused render tokens return and the value every failed `a5 - a4` bound returns.
  So the "error code" is not per-handler bookkeeping; it is one queue-level state that a rejection,
  a bad bound and an unimplemented token all reach.
- **The declared size is never compared with what a handler reads.** The walker checks that `+4` is
  sane enough to advance by; the arms check `a5 - a4` against the *segment end*, not against the
  command's own size. A command declaring `size = 8` whose handler reads `+32` therefore passes both,
  and reads 24 bytes past its own frame — inside the segment and harmless, unless it is the last
  command, where it reads past the end of the mapped command buffer. That is the hole `0x10001` falls
  into, and it is a property of the whole family rather than of that one arm: every unbounded arm in
  every one of the six ranges has it.

### And the Intel subclass replaces that loop

This reverses the framing a first version of this section used, so the evidence is spelled out. Decoding
the Intel subclass's own vtable in the kernel collection (`__ZTV19IGAccelCommandQueue`, entry
`com.apple.driver.AppleIntelICLGraphics`) gives:

| offset | slot (Intel) | target | symbol |
|---:|---:|---|---|
| `+0x9f8` | 319 | `0x1416970c` | `IGAccelCommandQueue::processSegment` |
| `+0xa00` | 320 | `0x141697e0` | `IGAccelCommandQueue::processSegmentKernelCommands` |
| `+0xa08` | 321 | `0x14169b98` | `IGAccelCommandQueue::processSegmentKernelCommand` |

versus the base class's `+0xa08`/`+0xa10`/`+0xa18`. **The two vtables are offset by two slots**, so any
comparison by index across the classes is meaningless — the same class of error this document has had to
correct elsewhere. Compared by *name*, the subclass's `processSegmentKernelCommands` at `0x141697e0`
**overrides** the base's validating loop.

What the override does, decompiled: one protection-range test on the command's address pair, a log line
`protection violation: %016llx -> %016llx` and a `replayKernelCommand` on refusal, then a single
dispatch through `off_14255188`. It contains **no size validation and no loop**.

The caller above the override is measured too, and it does no validation of its own:
`IOAccelCommandQueue::processAndSubmitCoalescedSegments` (`0x14889190`) loops over **32-byte segment
entries** and, for each, calls the virtual at base offset `+0x500` (slot 320) with three pointers taken
straight out of the entry:

```c
v7 = 32 * count;
do {
    a1[155] = *(_QWORD *)(a2 + v8 + 24);
    (*(...)(*a1 + 2560LL))(a1, *(a2 + v8), *(a2 + v8 + 8), *(a2 + v8 + 16));
    v8 += 32;
} while (v7 != v8);
```

Those three arguments are exactly the `(resourceList, cmd, cmdEnd)` triple the Intel override takes, and
the loop body contains **no comparison of any kind** beyond its own counter.

So the honest statement is:

- the five validations exist, in the base class's `processSegmentKernelCommands` (`0x14888fec`);
- the Intel subclass overrides that function (`0x141697e0`) with one that performs none of them and
  dispatches a single command;
- the caller that reaches it hands `(cmd, cmdEnd)` across with no check; and
- therefore, on the Intel path, the only size checks that demonstrably run are the per-arm
  `a5 - a4` comparisons inside `IntelMTL*Functions::execute` — which is exactly why the 6 unbounded
  arms and the refused six matter, and why `0x10001` is the sharp edge.

**And that sharp edge is dulled by its writer, measured.** `sub_7FFB044F1C78` is the only encoder that
stores `0x10001`, and it computes `v3 = 4 * count + 40` — never below 40 bytes — then writes
the fields the reader touches:

```c
*(_DWORD *)(result +  4) = v3;              /* declared size, >= 40          */
*(_DWORD *)(result +  8) = (a1[9] - a1[8]) >> 2;
*(_QWORD *)(result + 12) = 0;
*(_BYTE  *)(result + 20) &= 0xFC;
*(_DWORD *)(result + 24) = 0;
*(_QWORD *)(result + 28) = 0;
*(_WORD  *)(result + 36) = 0;               /* deepest byte written: +37     */
```

The reader's `+32` (`u32`) and `+24` (the masked `u16`) both sit well inside 40 bytes, and the growth
request uses the `(4 * count + 16423) & 0xFFFFC000` spelling — the same `40 + 16383` idiom as every
other encoder here. So `0x10001` is **an unbounded reader whose bound is supplied by its writer's fixed
floor**: safe against this driver, unsafe against a hand-built command, and real enough that a
reimplementation copying the reader without copying the floor would over-read.

The same scan over all eight unbounded render arms, counting direct stores and `mov r32, imm32` forms,
completes the picture:

| token | stores | `mov` imm | written by |
|---|---:|---:|---|
| `0x10001` | 1 | 0 | `sub_7FFB044F1C78`, floor 40 bytes |
| `0x10015`, `0x10016`, `0x10019`, `0x1001a`, `0x1001b`, `0x1001c` | 0 | 0 | nothing — and the kernel refuses them |
| `0x10021` | 0 | 0 | nothing, though the kernel accepts it |

So no unbounded arm is fed by a writer that would trip it: six are refused by the dispatcher, one is a
no-op nothing emits, and the seventh (`0x10001`) declares 40 bytes against a deep read of 36. The
remaining risk is a hand-built command, not this driver's output.

### A cross-vendor look: AMD's driver uses the same class tags

Neither Intel generation owns the idea of a `0x10000`-class render token. Splicing
`AMDRadeonX6000MTLDriver` out of the same dyld cache (`tools/macho_splice.py --image
AMDRadeonX6000MTLDriver`) and scanning its `__TEXT` for store-form immediates in the token classes gives:

| driver | stores with `0x10000` | `0x20000` | `0x30000` |
|---|---:|---:|---:|
| `AppleIntelICLGraphicsMTLDriver` | 11 | — | — |
| `AMDRadeonX6000MTLDriver` | 6 | 1 | 1 |

and the AMD driver's library list includes **`IOAccelerator.framework`** and not `IOGPU.framework`,
exactly like Intel's — so both vendors feed the same `sIOAccelKernelCommand {token; size}` stream and
number their render commands from `0x10000`.

**Settled, because AMD's kext kept its symbols.** `com.apple.kext.AMDRadeonX6000` in the same kernel
collection still carries names, so its dispatcher could be read exactly rather than inferred:

```c
char AMDRadeonX6000_AMDAccelCommandQueue::processSegmentKernelCommand(this, list, cmd)
{
    v5 = *cmd - 0x10000;
    if (v5 > 0xA)                                   /* outside the class -> base class */
        return (*(off_BF901B8 + 323))();
    v6 = qword_BF92660[2 * v5];                     /* 16-byte stride table            */
    if ((u8)v6 & 1) v6 = *(v6 + *(u64 *)this - 1);  /* chained-fixup resolution        */
    return v6();
}
```

and the eleven-entry table at `0xBF92660` resolves to AMD's own named handlers, in order:

| token | handler | token | handler |
|---:|---|---:|---|
| `0x10000` | `process_SetSegmentChannel` | `0x10006` | `process_UpdateFence` |
| `0x10001` | `process_SubmitCommand` | `0x10007` | `process_WaitForFence` |
| `0x10002` | `process_AndXorFlag` | `0x10008` | `process_NoOp` |
| `0x10003` | `process_CondExec` | `0x10009` | `process_GlobalRsrcList` |
| `0x10004` | `process_RsrcAndXorFlag` | `0x1000a` | `process_ISAILHash` |
| `0x10005` | `process_RsrcCondExec` | — | — |

So the answer to the cross-vendor question is precise and it is neither of the two simple ones:
**`0x10000` is a shared base for the first command class, and nothing more.** AMD's first class is
queue-level plumbing — segment channel, submit, fences, conditional execution, resource lists — whereas
Ice Lake's first class is render state. Both vendors number from the same base because the base is an
IOAccel-level convention; what each class *contains* is per-vendor, which is why a token number alone
identifies nothing without the driver that emitted it.

`process_InvalidCommand` (`0xbe439ea`) exists in AMD's symbol table but is not in the table above —
it is not reachable through this dispatcher's 11 entries, so it belongs to the path taken when `v5`
falls outside the class (the base-class forward at slot 323), or to a different command level. That
distinction is left stated rather than resolved.

### A consistency audit, and why its first answer was wrong

With both a declared minimum and a list of dereferenced offsets in the same table, the obvious check is
"is every offset inside the declared minimum?" — `max(offsets) + 4 <= min_size`. Run over all 88 rows it
reports **seven violations**, and all seven are wrong. The three reasons are worth keeping because each
is a different way the check was too simple:

| row | declared | deepest read | why it is not a violation |
|---|---:|---:|---|
| ICL render `0x10004`, `0x10009` | 20 | `+24` | a **second** bound follows: `a5 - a4 < 24 * count + 24`, count at `+16` |
| ICL render `0x1001d` | 16 | `+16` | second bound `112 * count + 16` |
| ICL render `0x1001f` | 14 | `+12` | second bound `16 * u16 + 32` |
| KBL blit `0x20006` | 16 | `+20` | second bound `8 * count + 20` |
| KBL blit `0x20001` | 56 | `+54` | the read is a single **byte**, so 55 bytes suffice — `+4` was the wrong increment |
| KBL blit `0x20003` | 80 | `+80` | the count is derived from the remaining length (`(a5 - a4 - 80) / 24`), so the tail is self-bounded |

The first four were missed by the extractor because the second bound is spelled with a cast —
`24 * (__int64)v94 + 24`, `16 * (unsigned int)*(unsigned __int16 *)(a4 + 12) + 32LL` — which a pattern
looking for `< digits * word + digits` does not match. So the honest result of the audit is: **no arm
reads outside a bound that its own code establishes**, and the table's `min_size` column is a *floor*, not
a frame length, for every arm that then applies a variable-length bound.

One caveat kept deliberately: the two vtables are offset, so the base offsets quoted here (`+0x500`,
`+0x510`, `+0x518`) index the *base* layout, and which Intel method each lands on is inferred from the
argument shape rather than proven from the layout. The argument triple matching the override's
signature is strong, but it is inference, and it is labelled as such. Closing it properly needs the
Intel class's hierarchy, not more index arithmetic.

Those counts are from `collections.Counter` over the extracted table, not from reading it, and they were
wrong three times on the way here: "27 of 34" and "seven arms" (eyeballed), then "25 checked / 9
unchecked" (matched only the `< N` spelling), before the numbers above. The eleven-arm mode of 20
happened to be right the first time.

### One token the kernel accepts and the driver never emits

`tools/verify_tokens.py` checks every enumerator in `abi/include/IntelMTLTokens.h` for a 32-bit
immediate in the binary its name names. 102 of 103 are found. The exception is Kaby Lake's compute
`0x30006`, and the reason is not a header error: it **is** `case 196614` in
`IntelMTLComputeFunctions::execute` (`0x14399718`), so the kernel handles it, but the value occurs as
an immediate nowhere — not in `AppleIntelKBLGraphics` (the switch compiles to a jump table indexed off
the `0x30000` class tag, so only the base appears) and **not in
`AppleIntelKBLGraphicsMTLDriver` either**, which is the interesting half: user space never emits it.
That is the same one-directional shape as IOGPU's opcode 15 ("no writer"), reached here from the
verification tool rather than from reading the encoder.

The tool's own first version also had to be corrected twice, which is worth recording because both
mistakes are the kind a gate makes silently: it looked for Kaby Lake tokens in the Ice Lake binary
(a category error, reported as a phantom failure), and it treated "no immediate" as "missing" without
knowing that a jump-table dispatch legitimately has none.

Not established: the payload layout of the remaining inline tokens (five render, six blit and eight
compute). Sixteen render, five blit and eight
compute handlers plus nine IOAccel commands are decoded only as far as *which* function or inline
block consumes them; their field offsets need one decompilation each, and the inline ones have no
symbol to name them by. The IOAccel tokens 3 and above are not handled by the base class's arm,
which means the code that handles them lives somewhere this session has not looked — a subclass in
another kext, most likely.
