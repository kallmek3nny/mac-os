# The kernel command stream: opcodes, argument structs, sizes

A Metal driver does not hand the GPU a command buffer it invents. It writes a stream of
*IOGPU kernel commands* into the structure input of `s_submit_command_buffers` (selector 30),
and `IOGPUCommandQueue` walks them in the kernel. On this build the kernel interprets
thirteen opcodes and delegates the rest to the per-vendor accelerator object.

Everything below was measured from `com.apple.iokit.IOGPUFamily` in the 24G830 kernel
collection, three ways, and the three agree:

1. `IOGPUCommandQueue`'s vtable slot order and demangled signatures (`abi/iogpu-vtables.md`,
   344 slots decoded with `tools/vtable_slot.py`);
2. Hex-Rays output for `IOGPUCommandQueue::processKernelCommand` at `0x149bbe10`, which
   `switch`es on the first 32-bit word of the command;
3. the retained log format strings, which name both the command enum and its argument struct
   (`kIOGPUKernelCommandXxx: Insufficient bytes (%llu) for sIOGPUKernelCommandYyyArgs (%lu)`).

## The types involved

Recovered from the collection's own C++ symbols, so these are the real class names:

| type | role |
|---|---|
| `IOGPUKernelCommand` | one command in the stream; the kernel reads its first word as the opcode |
| `IOGPUSegmentResourceList` | the resource binds a segment references |
| `IOGPUCommandQueueCommandBufferArgs` | one command buffer inside a submission |
| `IOGPUQueueCommandBufferArgs` / `IOGPUQueueSubmitArgs` | the submission wrapper (`s_submit_command_buffers`) |
| `sIOGPUKernelCommand*Args` | per-opcode argument blobs, size-checked before use |

`IOGPUCommandQueue`'s virtual methods, in slot order (full table in `abi/iogpu-vtables.md`):

```
+0x120  setCurrentDebugBufferShmem(IOGPUDeviceShmem*)
+0x128  clientRelease()
+0x130  processSegment(IOGPUSegmentResourceList*, IOGPUKernelCommand const*,
                       IOGPUKernelCommand const*, u8 const*, u8 const*,
                       IOGPUCommandQueueCommandBufferArgs const*)
+0x138  processSegmentKernelCommands(…same…)
+0x140  processSegmentKernelCommand(…same…)
+0x148  processCommandBuffer(IOGPUCommandQueueCommandBufferArgs const*)
+0x168  processKernelCommands(IOGPUKernelCommand const*, IOGPUKernelCommand const*)
+0x170  processKernelCommand(IOGPUKernelCommand const*, IOGPUKernelCommand const*)
+0x1b8  submitCommandBuffer(IOGPUCommandQueueCommandBufferArgs const*)
```

That call graph is the whole kernel-side submission pipeline: `submit → processCommandBuffer
→ processSegment(s) → processKernelCommand(s)`, with a segment carrying a resource list and
two command bounds (`[begin, end)` pointers), which is how a driver describes "this range of
my command buffer touches these resources".

## Opcodes, as decoded

This is the first-pass table, kept because it records what the *kernel's own log strings* claimed.
The authoritative version is [the cross-checked table](#opcode-table-cross-checked-three-ways)
below, which corrects two rows here: opcodes **6 and 10 are the wait**, not the signal (the writer
returns the opcode), and opcode **8's** argument is a `count`/`ids[]` pair rather than a bare
`u32`.

`switch (*command)` in `processKernelCommand`, with the minimum size each case enforces
before touching the argument blob:

| opcode | command | argument struct | min bytes |
|---:|---|---|---:|
| 2 | `kIOGPUKernelCommandCollectTimeStamp` | `sIOGPUKernelCommandDebugSleepArgs` (and `…CollectTimeStampArgs`) | 8 |
| 3 | grouped with 11/12/13 — signal/wait family | `sIOGPUKernelCommandSignalOrWaitEventArgs` | 16 |
| 4 | `kIOGPUKernelCommandSignalSharedEvent` / `…WaitSharedEvent` | `sIOGPUKernelCommandSignalOrWaitEventArgs` | 16 |
| 5 | signal family (accelerator delegation id 4) | `sIOGPUKernelCommandSignalOrWaitEventArgs` | 16 |
| 6 | no log string — pure accelerator delegation | — | — |
| 8 | `kIOGPUKernelCommandPurgeResources` | `sIOGPUKernelCommandPurgeResourcesArgs` | 4 |
| 9 | `kIOGPUKernelCommandSetProtectionOptions` | `sIOGPUKernelCommandSetProtectionOptionsArgs` | 8 |
| 10 | `kIOGPUKernelCommandWaitSharedEvent` | `sIOGPUKernelCommandSignalOrWaitEventArgs` | 16 |
| 11, 12, 13 | signal family (delegation id 4) | `sIOGPUKernelCommandSignalOrWaitEventArgs` | 16 |
| 14 | `kIOGPUKernelCommandResponsibleTaskIDs` | `sIOGPUKernelCommandResponsibleTaskIDArgs` | 4 |
| 15 | `kIOGPUKernelCommandSetResourceGroups` | `sIOGPUKernelCommandSetResourceGroupsArgs` | 164 |

Two opcodes are absent from the switch — 1 and 7 — which means the enum has holes the kernel
does not handle here; a driver emitting them would be ignored rather than rejected, and that
is worth knowing before trusting an opcode numbering from any other OS version.

Two more commands exist as log strings but not as cases in this function:
`kIOGPUKernelCommandDebugLog` (`sIOGPUKernelCommandDebugLogArgs`) is handled on the debug
path, and the signal/wait family logs the extra conditions it checks:
`bad event port name: %d obj: %p` and `couldn't allocate signal object`.

## What the kernel does *not* interpret

The GPU-side work — pipeline state, draws, dispatches — never appears above. Those commands
are handed to the accelerator object (`sub_149ACB5C(accelerator, 4, …)` in the decompilation,
i.e. accelerator dispatch id **4** for the signal-group case), and the accelerator is the
per-vendor code. So the ABI split is:

* **generic** (this document): queue lifecycle, resource groups, shared-event signalling,
  purge, protection options, task ids, timestamps — the parts every GPU family shares;
* **vendor** (the accelerator subclass, e.g. the Intel or AGX one): the actual command
  stream contents.

That split is the same one `docs/02-driver-abi.md` describes at the user-client level, arrived
at from the kernel side.

## Open

* Field layouts of the `sIOGPUKernelCommand*Args` blobs. Each has a established *size* now,
  and each is read at fixed offsets inside its case, so the next step is to read those offsets
  out of the same decompilation — a mechanical pass over
  `docs/../abi/iogpu-decomp/processKernelCommand.c`.
* Which user-space code emits these opcodes: the driver's command-buffer encoder
  (`MTLIGAccelCommandBuffer`) packs them, and finding its packing function is the natural
  follow-up to `docs/05-command-queue-abi.md`.

## Opcode table, cross-checked three ways

`IOGPUCommandQueue::processKernelCommand` (`0x149bbe10`) is one `switch (*a2)` with **13 cases**.
Three independent sources agree on what each one is, which is why this table is worth trusting:

1. the **size gate** in each arm (`if (v6 <= N) → "Insufficient bytes"`, where `v6 = end - (cmd+8)`);
2. the **field reads** in that arm;
3. **Apple's own opcode names**, which survive in this binary as log-format strings
   (`%s:kIOGPUKernelCommand…: Insufficient bytes (%llu) for sIOGPUKernelCommand…Args (%lu)`).

The header is 8 bytes: `u32 cmd` at `+0`, `u32 reserved` at `+4`. `v5` in the decompilation is
`cmd + 8`, i.e. the arguments.

| opcode | `kIOGPUKernelCommand…` | args struct | gate | what the kernel does |
|---:|---|---|---:|---|
| 2 | `CollectTimeStamp` | `u32` (in an 8-byte field) | `> 7` | `IOPerfControl` timestamp collection, via an imported thunk |
| 3, 11, 12, 13 | `SignalSharedEvent` | `SignalOrWaitEventArgs` (16) | `> 0xF` | `IOGPUScheduler::flush_scheduler()`, then `IOGPUSharedEventFence::withSharedEvent` → `IOGPUFenceMachine::addEventFence`. The four opcodes share one arm; `flush_scheduler` is called with reason `4` in every one |
| 4 | *(message says `WaitSharedEvent`; no writer found)* | `SignalOrWaitEventArgs` (16) | `> 0xF` | `IOGPUDevice::retainMTLEvent()` → `IOGPUFenceMachine::waitEventSignal()`, falling back to `clock_interval_to_deadline(args->timeoutSeconds, NSEC_PER_SEC)` and `IOGPUMTLEvent::copySubmitted`. Sets queue state `2` on timeout |
| 5 | `SignalSharedEvent` — **confirmed by its writer** | `SignalOrWaitEventArgs` (16) | `> 0xF` | `retainMTLEvent()` → `IOGPUEventMachine::mergeEvent()` → `IOGPUMTLEvent::signalSubmitted()`. Reads only `eventID` and `value`; never reads `timeoutSeconds`, which is correct for a signal |
| 6, 10 | **`WaitSharedEvent`** — confirmed by its writer; the kernel's own message string in these arms is wrong | `SignalOrWaitEventArgs` (16) | `> 0xF` | `retainMTLEvent()` → `IOGPUEventMachine::initEvent()` → `IOGPUMTLEvent::copySubmitted()`, with the deadline built from `args->timeoutSeconds`. 6 and 10 differ only in *which* event machine the copy merges into (`a1+1240` vs `queue->field_1304 + 112`) |
| 8 | `PurgeResources` | `u32 count`, `u32 ids[count]` | `> 3`, then `4*count + 4` | `IOGPUDevice::retainResource()` + `IOGPUResource::getStorageResource()` per id |
| 9 | `SetProtectionOptions` | `u64 options` | `> 7` | tail call to `IOGPUCommandQueue::setProtectionOptions(u64)` (vtable `+0x158`), whose entire body is `*(u64 *)(this + 0x548) = options` |
| 14 | `ResponsibleTaskIDs` | `ResponsibleTaskIDArgs`: `u32 count`, `u32 ids[count]` | `> 3`, then `count*4 + 4` | `IOGPUBlockFence::IOPerfControlAddResponsibleTaskID()` per id |
| 15 | `SetResourceGroups` | `SetResourceGroupsArgs`: `u32 groupCount`, `u32 groups[40]` | `> 0xA3` (164) | `IOGPUCommandQueue::set_command_buffer_resource_groups(count, ids)`; refuses `groupCount >= 0x29` |

### The dispatch is a jump table, and it confirms the grouping

`processKernelCommand` is not a chain of compares: it computes `index = opcode - 2`, bounds it
with `cmp $0xd` / `ja default`, then does `movslq table[index]; add table; jmp rax`. The table is
at `0x149bc89c` and its 14 entries are:

```
opcode  2 -> 0x149bc16f      opcode  9 -> 0x149bbf77
opcode  3 -> 0x149bbe52      opcode 10 -> 0x149bbefd
opcode  4 -> 0x149bc0f9      opcode 11 -> 0x149bbe52
opcode  5 -> 0x149bc1c2      opcode 12 -> 0x149bbe52
opcode  6 -> 0x149bbefd      opcode 13 -> 0x149bbe52
opcode  7 -> 0x149bc18e      opcode 14 -> 0x149bbfe6
opcode  8 -> 0x149bc21c      opcode 15 -> 0x149bbfa1
```

Four facts come out of those addresses directly. Opcodes **3, 11, 12 and 13 are one arm**; **6 and
10 are one arm**; **7 has no arm at all** (it lands on the default handler, which logs
`_os_log_fmt__18_`), so the 13 cases are 13 opcodes out of 14 possible values; and every other
value gets its own body.

Opcode 2 is a tail jump to an imported thunk (`0x1002a`) with a **32-bit** argument read from
`cmd + 8`, so `CollectTimeStampArgs`'s 8-byte gate carries a `u32` timestamp selector plus four
bytes of padding. Opcode 9's tail call resolves through the queue's own vtable `+0x158`, which
`abi/iogpu-vtables.md` names `IOGPUCommandQueue::setProtectionOptions(unsigned long long)` — the
one arm whose body this session had listed as hidden, now read down to a single store.

### The writer returns the opcode, and Apple's encodings declare the struct

`IOGPU.framework`'s encoders do not take an opcode — they **return** it, and the caller stores it
into the command header. That makes them the authoritative source for what an opcode means, and
it disagrees with one of the kernel's own log strings:

```c
/* -[IOGPUMTLEvent _encodeIOGPUKernelSignalEventCommandArgs:value:] */
u32 *args = a3;
args[0] = *(u32 *)(event + 16);      /* eventID */
*(u64 *)(args + 8) = value;          /* value */
return 5;                            /* OPCODE 5 = signal */

/* -[IOGPUMTLEvent _encodeIOGPUKernelWaitEventCommandArgs:value:timeout:] */
u32 *args = a3;
args[0] = *(u32 *)(event + 16);      /* eventID  */
args[1] = timeout;                   /* timeoutSeconds, u32 */
*(u64 *)(args + 8) = value;          /* value */
return 4 * (*(u8 *)(event + 40) == 0) + 6;   /* OPCODE 6 or 10 = wait */
```

So the flag byte at `event + 40` selects **which** wait opcode is emitted, and that is exactly the
one difference between the kernel's two arms: which event machine `copySubmitted` merges into.
The `"kIOGPUKernelCommandSignalSharedEvent"` text in the arms for 6 and 10 is Apple's own
copy-paste error in the *log message*; the message in the case-5 arm says the same thing, so the
strings cannot discriminate and only the writer can.

And the layouts are not an inference at all — they are in the ObjC **type encodings** of those
methods, which the compiler emits from the real declarations:

```
{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}16       -> silent: u32, u32, u64   = 16 bytes
{IOGPUKernelCommandSignalEventAgentArgs=IIQQ}16       -> u32, u32, u64, u64      = 24 bytes
```

The first is the struct decoded above, field for field, in the same order and the same widths —
`I`/`I`/`Q` = `eventID`, `timeoutSeconds`, `value`. The second is a variant used by
`_encodeIOGPUKernelSignalEventAgentCommandArgs:value:agentMask:` (the agent-mask form of the
signal), and it is 24 bytes because it carries a second 64-bit mask.

### Only two of the five IOGPU encoders are implemented on x86_64

`IOGPUMTLEvent` declares five kernel-command encoders. Two have real bodies; **three NSLog an
error and call `abort()`**, which was established by resolving their stubs rather than by reading
the decompiler's `MEMORY[...]` placeholders:

```
_encodeIOGPUKernelSignalEventAgentCommandArgs:value:agentMask:   NSLog(&cfstr); abort();
_encodeIOGPUKernelSignalEventScheduledCommandArgs:value:         NSLog(&cfstr); abort();
_encodeIOGPUKernelConditionalEventAbortCommandArgs:              NSLog(&cfstr); abort();
        (0x7ff9035b8d9c -> _NSLog, 0x7ff9035b8e5c -> _abort)
```

Those three are the host API for the shared-event **agent mask**, the **scheduled** signal and the
**conditional abort** — and their kernel counterparts are exactly the opcodes with no attributable
writer. So on this build:

* opcodes **5** (signal) and **6 / 10** (wait) are written by `IOGPU.framework`;
* opcodes **3, 11, 12, 13** correspond to the three APIs that abort, so nothing emits them here;
* opcodes **2, 8, 9, 14** have writers in `IOGPUMetalCommandBuffer` (see the writer table below);
* opcodes **4** and **15** have **no writer anywhere in this image**: there is no
  `setResourceGroups:count:` method and no `setResourceGroups` string in `IOGPU.framework` at all
  (measured by string search: 0 occurrences, while `newResourceGroup` appears once), so the
  resource-group command is an Apple-Silicon-only feature as far as this build is concerned;
* opcode **2** has a writer, but `-[IOGPUMetalCommandBuffer kernelCommandCollectTimeStamp]` stores
  `0x1000000001` — low dword **1** — which is *not* the value the kernel switches on for
  `CollectTimeStamp` (2). One reading is now eliminated rather than left open, by the kernel's own
  validation: the command walk rejects a declared size below 8, so if that qword were the header
  `{u32 token; u32 size}` it would decode as `(token 1, size 1)` and be refused by
  `IOAccelCommandQueue::processSegmentKernelCommands` before any handler ran. A command that the
  walk would always reject is not the command this path emits, so **the qword is not the header** —
  either the header is written elsewhere in that encoder or this path does not carry a
  `CollectTimeStamp` command at all on x86_64. What remains open is which of those two it is, which
  the write alone cannot distinguish.

That is worth stating plainly because the opposite was assumed earlier: the kernel implements 13
opcodes, but the framework on an Intel Mac writes only five of them (5, 6/10, 8, 9, 14) plus the
collect-time-stamp path that disagrees with the kernel's own numbering.

### The writers, and the command header

Four more writers were found in `IOGPUMetalCommandBuffer`, and one of them pins the header format
exactly:

```c
/* -[IOGPUMetalCommandBuffer _encodePurgedResources] */
size = 0xc + 4 * count;                  /* 12 + 4*count */
cmd  = _reserveKernelCommandBufferSpace(size);
*(u32 *)cmd       = 8;                   /* opcode */
*(u32 *)(cmd + 4) = size;
/* ... ids follow at cmd + 12 ... */
```

That `0xc + 4*count` is the same arithmetic the kernel's `PurgeResources` arm performs
(`needed = 4*count + 4`), so the argument shape is confirmed from both ends:
`sIOGPUKernelCommandPurgeResourcesArgs = { u32 count; u32 ids[count]; }`, identical in form to
`ResponsibleTaskIDArgs`.

| writer | opcode | layout it emits |
|---|---:|---|
| `-[IOGPUMTLEvent _encodeIOGPUKernelSignalEventCommandArgs:value:]` | 5 | `{u32 eventID; u32 timeout; u64 value}` (timeout untouched) |
| `-[IOGPUMTLEvent _encodeIOGPUKernelWaitEventCommandArgs:value:timeout:]` | 6 or 10 | same struct, timeout written |
| `-[IOGPUMetalCommandBuffer _encodePurgedResources]` | 8 | `{u32 count; u32 ids[count]}` |
| `-[IOGPUMetalCommandBuffer setProtectionOptions:]` | 9 | `{u64 options}`, and caches it at `commandBuffer + 696` |
| `-[IOGPUMetalCommandBuffer setResponsibleTaskIDs:count:]` | 14 | `{u32 count; u32 ids[count]}` |

`setProtectionOptions:` also shows the whole-command shape in one listing: `reserve(16)`, store
`0x1000000009` as a qword (low dword `9` = opcode), then store the options at `+8` — i.e. 8 bytes
of header followed by the arguments.

The header's **second dword is not read by the kernel at all**: `processKernelCommand` derives its
bounds from the end pointer (`v6 = end - (cmd + 8)`), never from field `+4`. The writers disagree
about what to put there — `_encodePurgedResources` and the wait path write the byte size, while
`setProtectionOptions:` writes `1` — which is harmless precisely because nothing consumes it.
Anything reimplementing this ABI should write the size for its own sanity and not depend on it.

### `sIOGPUKernelCommandSignalOrWaitEventArgs`, complete

```
+0   u32  eventID          ; case 5 reads it as a2[2], case 4/10 as a2[2]
+4   u32  timeoutSeconds   ; case 4: clock_interval_to_deadline(a2[3], NSEC_PER_SEC, …)
+8   u64  value            ; *((u64 *)a2 + 2) — the fence value signalled or waited on
```
Total 16 bytes, matching every `> 0xF` gate in the four arms that use it. The timeout field is
seconds rather than microseconds because the conversion multiplies by `NSEC_PER_SEC`, and it is
only read on the *wait* path — a signal never timeouts, which is why case 5 ignores `+4`.

### `sIOGPUKernelCommandSetResourceGroupsArgs`, complete

```
+0   u32  groupCount       ; must be < 0x29 (41)
+4   u32  groups[40]       ; resource groups, 160 bytes
```
164 bytes exactly as the gate says, and `set_command_buffer_resource_groups(count, ids)` receives
`count` and `cmd + 12` — the ids as a `Pj`, confirming the array starts immediately after the
count and not at a fixed offset.

### What this retires

`docs/06`'s earlier statement that the arguments were only known by total size is superseded for
**every** opcode: each arm's fields are pinned by the gate arithmetic, the field reads, the jump
table and — for opcode 9 — the callee's one-store body. The names come from the binary rather than
from inference.
