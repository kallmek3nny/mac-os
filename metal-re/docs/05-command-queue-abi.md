# The command-queue ABI: `IOGPUDeviceNewCommandQueueArgs`, end to end

This is the one structure a Metal driver must get exactly right before it can submit anything:
the argument block of `IOGPUDeviceUserClient` selector 8. It is not in any header, it has no
name in the user-space binaries, and the kernel only validates one field of it. Everything
below is measured, in this order:

1. the selector table says selector 8 takes `0` scalars in, a **1032-byte** structure in,
   `0` scalars out, a 16-byte structure out (`abi/ioGPUFamily-dispatch.json`);
2. the handler decompiles to a call into the queue's `init` member with that structure as its
   fourth argument;
3. resolving the queue vtable slot `+0x178` names **`IOGPUCommandQueue::init(IOGPU*,
   IOGPUDevice*, IOGPUDeviceNewCommandQueueArgs*)`** — which is where the structure gets its
   name and its 30-character class;
4. decompiling `init` gives exactly which bytes of it the kernel looks at.

## The structure

`IOGPUDeviceNewCommandQueueArgs`, 1032 bytes, used only at selector 8:

| offset | size | meaning | evidence |
|---:|---:|---|---|
| 0 | 1024 | **client process path** (`proc_pidpath`), NUL-terminated | caller: `_pid_for_task` → `_proc_pidpath(pid, buf, 1024)`; kernel: `memcpy(queue + 16, args, 1024)` |
| 1024 | 4 | `uint32`, **must be ≤ 4** or `init` refuses and the whole call returns `0` | `if (*(_DWORD *)(args + 1024) <= 4u)` guards every allocation in `init` |
| 1028 | 1 (+3 pad) | `bool`, stored into the queue object | `*(_BYTE *)(queue + 1081) = *(_BYTE *)(args + 1028) != 0` |

Total 1032, which is precisely the `structureInputSize` the dispatch table enforces — the two
readings agree from opposite ends, which is what makes the layout believable rather than
plausible.

The payload is not configuration at all: it is the **path of the process that created the
queue**, and the kernel copies it into the queue object at `+16` so hang reports and logs can
name the offending client. That explains why `init` only `memcpy`s it and never interprets it —
it is a string, and the rest of the 1024 bytes are whatever `proc_pidpath` left (zeroed first by
the caller's buffer setup).

## What `init` does with it

Decompiled from `0x149ba8e4`; the queue object it fills is 1368+ bytes, and the fields it
writes are:

| queue offset | value |
|---:|---|
| +16 | the 1024-byte payload, `memcpy` |
| +1060 | `-1`, later replaced by a value returned from `IOGPU::something(queue)` |
| +1072 | typed allocation (`kalloc_type_view`, 680 bytes) whose own `+664` gets a second buffer |
| +1081 | the caller's `bool` from `args + 1028` |
| +1092 | `0x2_0000_0001` (two `uint32` fields: 1 and 2) |
| +1100 | `3` |
| +1104 | `uint32` from `args + 1024` |
| +1108 | `0` |
| +1112, +1320 | two further allocations |
| +1120 / +1128 | self-referencing list head (`+1128 = &+1120`) |
| +1152 | object obtained from the device, retained (`vtable + 32`) |
| +1160 | the `IOGPU*` argument |
| +1168 | a `uint32` read from `IOGPU + 96` |
| +1328 | the `IOGPUDevice*` argument |
| +1336 | `*(IOGPUDevice + 344)`, retained |
| +1360 | an `OSObject` from `operator new`-style allocator |

Failure at any allocation returns 0 and the caller tears the half-built queue down
(`sub_149BD300`) and notifies (`sub_149980E2`) — the shape in `docs/decompiled-iogpu.md`.

## The caller side, verified field by field

The submit handler (`selectors 30`) and the queue-create handler both read
`IOExternalMethodArguments` through raw offsets, and those offsets match xnu's
`IOUserClient.h` exactly, which independently confirms the selector table's counts:

| offset | field | how the OIGPU handlers use it |
|---:|---|---|
| 32 | `scalarInput` | selector 30 indexes `[2]` and `[3]` as the size arguments |
| 40 | `scalarInputCount` | **checked `== 4`**, exactly the 4 scalars the table declares |
| 48 | `structureInput` | selector 8's 1032-byte args, passed straight to `init` |
| 56 | `structureInputSize` | separator for the descriptor path |
| 64 | `structureInputDescriptor` | when non-null, size and address come from the descriptor (`vtable + 456` / `+ 280`) |
| 88 | `structureOutput` | selector 8's status writeback |

So a caller that supplies three scalars to selector 30, or 1031 bytes to selector 8, is
rejected by the kernel before any of this code runs — the dispatch table is the gate, and the
handler re-checks the scalar count anyway.

Other constants recovered on this path:

* refusal return `0xE00002C1` when the queue count exceeds the accelerator's limits, which
  live at `uint32` offsets `+652` and `+656` of the accelerator object;
* `-536870200` (`0xE00002C8`) when a structure-input descriptor cannot be mapped;
* `-536870206` (`0xE00002C2`) for a bad scalar-input count.

## The caller side, found and matched

The builder is in `IOGPU.framework`, not in the per-GPU driver: `sub_7FF9035AEE90` (image base
`0x7ff903595000`), found by searching the framework's code for the immediate `0x408`
(`tools/find_immediate.py`). Its stack frame is the structure, and the last four stores are the
whole contract:

```c
_DWORD v20[258];                       /* 1032 bytes of arguments */
sub_7FF9035B9006(v17, v20, 1024);      /* fill the opaque 1024-byte payload */
v20[256] = v4;                         /* +1024  uint32   <- the field init requires <= 4 */
LOBYTE(v20[257]) = v3;                 /* +1028  bool     <- the field init stores */
sub_7FF9035B8BEC(/*conn*/ …, 8, 0, 0, v20, 1032, 0, 0, &out, &outSize);   /* selector 8 */
```

Read that against the kernel table above: the same 1024 + 4 + 1 layout, the same 1032 as the
declared structure-input size, selector **8**, and zero scalars in. The kernel's `init` and the
framework's builder are the two halves of one contract and they agree exactly — which is the
strongest evidence in this document, because neither was derived from the other.

The three call targets above are not named in the decompilation; they were resolved by mapping
each stub address through the image's `LC_DYSYMTAB` indirect symbol table
(`Image.indirect_symbols()` in `tools/dyldcache.py`), which is what turns `sub_7FF9035B9006`
into `_proc_pidpath` and `sub_7FF9035B8BEC` into `_IOConnectCallMethod`:

```
0x7ff9035b8ffa  _pid_for_task
0x7ff9035b9006  _proc_pidpath
0x7ff9035b8bec  _IOConnectCallMethod
```

Two more things the same function shows:

* it then calls selector **29** with two scalars (`s_set_notification_queue` in the dispatch
  table is exactly 2 scalars / 0 struct), so the queue object is immediately bound to a
  notification port;
* it keeps its own queue counter and warns past 50 — the user-space mirror of the kernel's
  accelerator limits at `+652`/`+656`. A driver therefore enforces the limit in two places, and
  a reimplementation that only honours the kernel's copy will diverge in the warning path.

## The whole queue creation, including a retry on refusal

Decompiling the function that contains the selector-8 call site (`sub_7FF9035AEE90`, entry
`0x7ff9035aee90`) gives the complete path and settles most of what used to be open here:

```c
_QWORD *make_queue(device, int a2, char a3)          /* a2 = the <=4 value, a3 = the bool */
{
    v18 = 16;                                        /* structureOutputSize = 16           */
    wrapper = alloc(32);  wrapper[2] = device;       /* 32-byte client object             */
    _InterlockedIncrement(&globalQueueCount);        /* the counter behind the >50 warning */
    _pid_for_task(*(u32 *)MEMORY[0x7FF940077D20], &pid);   /* the task port global */
    _proc_pidpath(pid, path, 1024);                  /* 1024-byte payload                 */
    path[256] = a2;                                  /* +1024, the <=4 value              */
    byte_1028  = a3;                                 /* +1028, the bool                   */
    rc = IOConnectCallMethod(dev, 8, 0, 0, path, 1032, 0, 0, &out16, &v18);
    if (rc == 0xE00002C1) { a2 = 2; a3 = 0; goto retry; }   /* <-- the interesting line    */
    if (rc) fail;
    *(_OWORD *)(wrapper + 3) = out16;                /* 16 bytes of output, two qwords    */
    shmem = create_shmem(device, 256, 40);
    scalars[0] = wrapper[3];                         /* the queue handle                  */
    scalars[1] = from_shmem(shmem);
    IOConnectCallMethod(dev, 29, scalars, 2, 0, 0, 0, 0, 0, 0);
}
```

Three things this establishes that the earlier reading could not:

1. **A refusal is retried, with different parameters.** `0xE00002C1` (`kIOReturnNoResources`, the
   value the kernel returns when the accelerator's queue limit is reached) does not fail the call: it
   loops back and re-issues selector 8 with the `<= 4` value forced to **2** and the bool forced to
   **false**. A reimplementation that treats that return as fatal behaves differently from Apple's at
   exactly the moment the machine is under pressure.
2. **Selector 8 returns 16 bytes**, not 8 — the caller requests `structureOutputSize = 16` and stores
   the result as one `OWORD` into its wrapper. So the kernel writes two qwords back.
3. **Selector 29's two scalars are identified**: the first is that queue handle (the low qword of the
   16-byte output), the second a value derived from a 256×40 shared-memory object the client creates
   immediately afterwards.

What is still open: the *meaning* of the `<= 4` value. What is now known about it is that it is a
per-queue parameter the caller passes straight through, that the retry path forces it to 2, and that
it is stored in the descriptor at `+1024` — which is a narrower gap than "unknown field", but still a
gap. Naming it needs a differential (create queues with different values and diff what the kernel
publishes), not another static read.

## Every selector `IOGPU.framework` itself calls

The queue builder above is one of **38** call sites of `_IOConnectCallMethod` inside
`IOGPU.framework`. Reading the register setup in front of each one gives the selector (`rsi`), the
structure size (`r9d`) and the scalar count (`ecx`) wherever they are literals:

```sh
python tools/stub_callers.py --image IOGPU.framework --stub _IOConnectCallMethod --window 110
```

| selector | sites | structure in | scalars in |
|---:|---:|---:|---|
| `0x03` | 1 | — | 1 |
| `0x04` | 2 | — | 3 |
| `0x08` | 1 | 1032 | — |
| `0x09` | 1 | — | 1 |
| `0x0a` | 1 | — | — |
| `0x0f` | 1 | — | 2 |
| `0x11` | 1 | — | 2 |
| `0x12` | 1 | — | 1 |
| `0x16` | 1 | — | — |
| `0x17` | 1 | — | 1 |
| `0x18` | 1 | — | 1 |
| `0x19` | 1 | — | 1 |
| `0x1d` | 1 | — | 2 |
| `0x1e` | 1 | — | 4 |
| `0x1f` | 1 | 12 | 1 |
| `0x20` | 1 | 4 | 1 |
| `0x21` | 1 | — | — |
| `0x22` | 1 | — | 1 |
| `0x23` | 1 | — | 2 |
| `0x24` | 1 | — | 1 |
| `0x2a` | 1 | — | 1 |
| `0x2b` | 1 | 24 | 24 |
| `0x2c` | 1 | 24 | 24 |
| `0x2d` | 1 | — | 1 |
| `0x2e` | 1 | — | 1 |
| `0x2f` | 1 | — | 2 |
| `0x30` | 1 | — | 1 |
| `0x31` | 1 | — | 2 |
| `0x32` | 1 | — | 1 |
| `0x33` | 1 | — | 1 |
| `0x34` | 1 | — | 2 |
| `0x35` | 1 | — | 2 |
| `0x36` | 1 | — | 1 |
| `0x37` | 1 | — | 1 |
| `0x38` | 1 | — | 3 |
| `0x39` | 1 | — | 2 |
| `0x3a` | 1 | — | 2 |

**Five selectors carry a structure**, and only one of them is the 1032-byte queue descriptor:
`0x08` → 1032, `0x1f` → 12, `0x20` → 4, `0x2b` → 24, `0x2c` → 24. Everything else is scalars-only,
which matches the kernel-side finding that most `sDeviceMethods` rows take 2–4 scalars and no
structure.

**A measurement trap, recorded because it produced a wrong table here first.** The selector has to be
read from the *nearest* `be` (`mov esi, imm8`) before the call. A window wide enough to reach the
structure-size setup also reaches *earlier* `mov esi` instructions for neighbouring calls, so taking
the first one assigns sizes to the wrong selectors — a first version of this table gave `0x1f` a
12-byte structure and `0x2a` a 24-byte one, when the sizes belong to `0x20` and `0x2b`. The tell is
that the same scan at window 48 and window 110 disagrees on the selector *count* (32 versus 37);
agreeing counts are the check that the attribution is stable.

The table is an inventory of what is **visible** as immediates: a dash means the argument was computed
elsewhere, not that the call passes nothing.

## The three 24-byte structures: selectors 42, 43 and 44

The inventory above shows five selectors carrying a structure. Three of them (`0x2a`, `0x2b`, `0x2c` —
42, 43, 44) carry the same **24-byte** one, and decompiling the call sites (`sub_7FF9035AFDA1` for 43,
`sub_7FF9035AFDE8` for 44) shows they are a matched family. The layout, field by field:

| offset | width | selector 43 (0x2b) | selector 44 (0x2c) |
|---:|---|---|---|
| 0 | 4 | `*(u32 *)(self + 48)` | `*(u32 *)(self + 48)` |
| 4 | 1 | — | `flags = arg4 \| (2 * arg5)` |
| 8 | 8 | `arg2` | `arg2` |
| 16 | 8 | `arg3` | `arg3` |
| out | | none at all | one scalar (`(dword *)count = 1`) |

The two calls as written:

```c
/* selector 43 */
LODWORD(v4[0]) = *(u32 *)(self + 48);  v4[1] = a2;  v4[2] = a3;
IOConnectCallMethod(connect, 43, 0, 0, v4, 24, 0, 0, 0, 0);

/* selector 44 */
LODWORD(v22[0]) = *(u32 *)(self + 48);  BYTE4(v22[0]) = a4 | (2 * a5);  v22[1] = a2;  v22[2] = a3;
v23 = 1;
IOConnectCallMethod(connect, 44, 0, 0, v22, 24, &v24, &v23, 0, 0);
if ((a5 ^ 1) == 0 && result == 0) *a6 = v24;      /* i.e. when a5 == 1 and the call succeeded */
```

So the shape is `{ u32 id; u8 flags; u64 ptr; u64 length }` with `id` taken from the wrapper's `+48`
field — the same field the new-resource object exposes — and selector 44 being the variant that
carries a flag byte at `+4` and returns one scalar. The `a5` flag does double duty: it sets **bit 1**
of the struct's flag byte via `2 * a5`, and it gates whether the returned scalar is stored at all.

What is *not* established here: what the scalar returned by 44 means, and what the `id` at `+0`
identifies. Both would need a caller-level differential (two workloads, diff the values) rather than
another static read.
