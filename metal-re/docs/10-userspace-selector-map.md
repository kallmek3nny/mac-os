# The Intel Metal driver's user-client calls, from its own call sites

Kernel-side selector tables (`abi/ioGPUFamily-dispatch.md`, `abi/ioaccel-intel-dispatch.md`) say
what a selector *is*. This page is the other direction: which selectors
`AppleIntelICLGraphicsMTLDriver` actually calls, read out of its code.

Method: on x86-64 a call to an imported function is `e8 <rel32>` targeting a stub in the same
image, and a cache image's `LC_DYSYMTAB` names those stubs
(`tools/dyldcache.py: Image.indirect_symbols()`). `tools/stub_callers.py` scans `__text` for
calls to the named stub and prints the bytes before each one, which is where the arguments are
set up. No disassembler needed, and every row below is a byte pattern, not an inference.

## `IOConnectCallMethod` call sites

Argument registers: `rsi` = selector, `rdx` = scalar input, `rcx` = scalar count, `r8` = struct
input, `r9` = struct size.

| call site | selector (`mov esi,…`) | other setup visible |
|---|---:|---|
| `0x7ffb044cc2cf` | **0x107** | `xor edx,edx`, `xor ecx,ecx`, `mov r8,rbx` |
| `0x7ffb044cc904` | **0x107** | same shape |
| `0x7ffb044e4713` | **0x0d** | `mov r9d,0x10`, `mov r8,r14` |
| `0x7ffb04525835` | **0x0e** | `mov r9d,0x30` |
| `0x7ffb045368fe` | **0x103** | `mov ecx,0x30`, `xor edx,edx`, `mov r8,r15` |
| `0x7ffb0453699e` | **0x103** | same shape |

## `IOConnectCallStructMethod` call sites

| call site | selector | other setup visible |
|---|---:|---|
| `0x7ffb04498001` | **0x00**? | `mov r8,[rip+…]`, `xor esi,esi` region |
| `0x7ffb04498041` | **0x01** | `mov r8,[rip+…]` |
| `0x7ffb044980b1` | **0x03** | `mov r8,[rip+…]` |
| `0x7ffb04498727` | **0x09** | `mov r8,[rip+…]` |
| `0x7ffb04498772` | **0x0a** | `mov r8,[rip+…]` |
| `0x7ffb044987c4` | **0x0b** | `mov r8,[rip+…]` |
| `0x7ffb04498f5f` | **0x08** | `mov r8,[rip+…]` |
| `0x7ffb04499332` | **0x1ca3** | `mov r9d,0x10`, `lea r8,[rbp-0x20]` |
| `0x7ffb044c5313` | **0x18** | `mov r9d,0x10` |
| `0x7ffb04558ead` | **0x108** | `lea r8,[rbp+…]`, size `0xc0` |

## Which API these calls go to

The driver's own load commands answer it: it links **`IOAccelerator.framework`**, not
`IOGPU.framework`. Its graphics imports are the legacy accelerator C API
(`llvm-objdump --dylibs-used`, plus `Image.indirect_symbols()` on the driver):

```
_IOAccelDeviceGetConnect
_IOAccelSharedGetConnect
_IOAccelResourceFinishEvent
_IOAccelResourceGetClientSharedPrivate
_IOAccelResourceListAddResource
_IOAccelResourcePageoff
_MTLIOAccelCommandBufferStorageAllocResourceAtIndex
_MTLIOAccelCommandBufferStorageBeginSegment / EndSegment / GrowKernelCommandBuffer
```

So the "device" connection is `IOAccelDeviceGetConnect()` and the "shared" connection is
`IOAccelSharedGetConnect()` — i.e. this driver is on the **IOAcceleratorFamily2** path, not the
IOGPUFamily path. That changes the attribution of every row above.

## What this establishes

* **Selectors 0x01, 0x03, 0x08 and 0x09 fit `IOAccelDevice2::sDeviceMethods`** (10 rows, 0–9):
  `1 = get_name`, `3 = get_surface_info(unsigned int, 24-byte out)`,
  `8 = get_next_gid_group(0 in, 16-byte out)`, `9 = set_api_property(16 scalars, variable)`.
  The `0x09` site's "no scalars in, struct in" shape does not match `set_api_property`, so at
  least one of these is on the *shared* connection instead, where `0x09` is
  `get_shared_info(0 in, 16-byte out)` — which does match `0x7ffb04498727` exactly.
* **Selectors `0x0a` and `0x0b` cannot be `IOAccelDevice2`** — that table has only ten rows,
  0 through 9. `IOAccelSharedUserClient2::sSharedMethods` has 21 rows, and its `10` is
  `setup_dirty_ring(0 in, 24-byte out)` and `11` is `process_dirty_commands(0 in, 0 out)`, so the
  shared client is the only decoded table those two can come from.
* Struct sizes `0x10`, `0x18`, `0x30`, `0xc0` appear next to specific selectors, matching the
  `count1` values `16`, `24` in those tables — useful anchors when matching a call to a row.

## Where the high selectors actually go: vtable slot `+0x860`

The three user-client classes this driver can reach all end their `externalMethod` the same way.
Disassembly, no decompiler involved:

```
IOAccelDevice2::externalMethod              0x14850c25  mov rax,[0x148ad088]
                                            0x14850c40  callq *0x860(%rax)
IOAccelSharedUserClient2::externalMethod    0x14870e83  mov rax,[0x148ad088]
                                            0x14870e9e  callq *0x860(%rax)
IGAccelCommandQueue::externalMethod         0x14169eba  mov rax,[0x14255188]
                                            0x14169ec1  callq *0x860(%rax)
```

Each one loads a per-kext global (`0x148ad088` in IOAcceleratorFamily2, `0x14255188` in
AppleIntelICLGraphics) and calls **vtable slot `+0x860`** with the untouched selector, the
arguments, the dispatch and the provider. So `IOAcceleratorFamily2` does *not* decode these
selectors at all — it **forwards** every selector it does not own to the accelerator object, and
the numeric space `0x103`/`0x1ca3`/`0x1caa` belongs to whatever is installed at that slot. This
is the concrete reason those numbers appear nowhere as literals in either kext.

The two selectors `IOAccelSharedUserClient2` *does* own are visible in the same listing: `0` and
`0x11` are the only values it compares against (`testl %esi,%esi` at `0x14870e39`,
`cmpl $0x11,%r15d` at `0x14870e45`), and for those two it substitutes its own single-entry
dispatch row — `0x148bb0a0` for selector 0 and `0x148bb238` for selector 17, the latter being
exactly `0x148bb0a0 + 17 * 24`, i.e. row 17 of the same array. Every other selector goes
straight to the forward at `+0x860` with the dispatch pointer it was handed
(`movq %rcx,%r14` / `movq %r8,%r13`).

`IOAccelDevice2::externalMethod` has the same shape one level simpler: it takes a lock at
`this+0x180`, checks a flag byte at `this+0x112`, and either returns `0xe00002d7` or forwards to
`+0x860`.

**That code is `kIOReturnNotReady`, not `kIOReturnUnsupported`** — an earlier version of this
paragraph named it wrongly. `kIOReturnUnsupported` is `0xe00002c7`; `0xe00002d7` is
`kIOReturnNotReady`, and the decompilation agrees: the value is the literal `-536870185`, whose
unsigned form is exactly `0xe00002d7`, and it is returned when the flag byte is **set**, i.e. while
the device is not ready. The distinction is not cosmetic — a caller seeing "unsupported" concludes the
selector does not exist, while "not ready" says retry.

`IGAccelCommandQueue::externalMethod` forwards first and only then handles its own selector 1
(`cmpl $0x1,%r15d`), which walks per-slot state at `this+0x700`/`+0x708`/`+0x6d0` and calls
`vtable+0x178` on each entry — a release path, not a submit.

### Attempting to name that slot, and why it did not work

The slot is reached through a `__DATA` global, so the obvious move is to resolve that global
statically. Done, and it fails in a way worth recording rather than glossing:

* `__GLOBAL__sub_I_IOGraphicsAccelerator.cpp` (`0x148869bf`) is the initializer that owns the
  neighbouring data: it registers the class with `OSMetaClass(…, "IOGraphicsAccelerator2",
  off_148AD028, 3544)` and then stores a metaclass at `&unk_148BF3F8`. So the `__DATA` page at
  `0x148ad000` is **metaclass bookkeeping**, and `0x148ad088` is one more slot on that page.
* Following `off_148AD028` lands in `com.apple.iokit.IOGraphicsFamily` at `0x14a1a160`, which the
  kernel collection's own symbols name `__ZN13IOAccelerator10gMetaClassE` — a metaclass object,
  not a function table.
* The raw value at `0x148ad088` is `0x40000000177488`. Under the chained-fixup decode that
  *does* calibrate elsewhere in this kext (`target = raw & 0x3FFFFFFF`, confirmed on
  `__ZTV14IOAccelDevice2` whose first two entries are a destructor pair ten bytes apart), that
  yields `0x177488`, an address inside **no** KC entry.
* **Retraction:** an earlier attempt in this session decoded the same slot base-relative and got
  `0x149ba488`, which I read as "vtable in IOGPUFamily". Checked against all 189 fileset entries,
  `0x149ba488` lands in **IOGPUFamily's `__TEXT`**, i.e. in *code*, and the bytes there
  (`5b f0 89 44 eb 65 5b 8c …`) decode as instructions, not as a vtable. That inference was wrong
  and is withdrawn.
* **But the slot itself is nameable, and was named later in this document** — see
  [RESOLVED: slot `+0x860` is `externalMethod`](#resolved-slot-0x860-is-externalmethod). What was
  unresolvable here is only *which object instance* the global holds at runtime, which does not
  affect the meaning of the slot.

The decoded bytes at `0x149ba488`, for the record: they start `5b f0 89 44 eb 65 5b 8c` — a
`pop`/`mov`/`jmp` prologue shape, not pointer data.

### What the collection's own fixup reader says about the two slots

Run through `tools/kc_symbols.py`'s `PointerReader` (the reader `tools/kext_abi.py` already uses
for every handler pointer in `abi/ioGPUFamily-dispatch.md`), which decodes a word as
"cache level plus an offset from that level's header":

| slot | decoded | resolved | what is there |
|---|---|---|---|
| `0x148ad028` (`off_148AD028`) | `level 1`, target `0x14a1a160` | `0x14a1a160` | `__ZN13IOAccelerator10gMetaClassE` in `com.apple.iokit.IOGraphicsFamily` — **confirmed**, and it proves level-1 targets are absolute cross-kext addresses |
| `0x148ad088` (the forward target) | `level 0`, target `0x177488` | `0x149ba488` (= entry base `0x14843000` + target) | `com.apple.iokit.IOGPUFamily` `__TEXT`, and the bytes are **code** |

So the level scheme resolves one slot cleanly and the other into code, and no reading of the
word at `0x148ad088` makes it a table. Two more measurements say the same thing from the other
side:

* `llvm-objdump` over the whole of IOAcceleratorFamily2 finds **46 references to
  `0x148ad088` and every one of them is a load** — no store, no `lea`. A slot that is only ever
  read is not being built up by this kext.
* Neither `com.apple.iokit.IOGPUFamily`, `com.apple.driver.AppleIntelICLGraphics` nor
  `com.apple.iokit.IOGraphicsFamily` refers to `0x148ad088` at all.

### RESOLVED: slot `+0x860` is `externalMethod`

The slot *is* nameable, and it does not need a runtime probe after all — the miss was looking for
it in the forwarding code instead of in a vtable. Read the vtables directly:

```
__ZTV14IOAccelDevice2      [268] -> 0x14850be2  IOAccelDevice2::externalMethod(…)
__ZTV19IOAccelCommandQueue [268] -> 0x14888c1a  IOAccelCommandQueue::externalMethod(…)
```

`268 * 8 = 0x860`. So `callq *0x860(%rax)` in all three user-client `externalMethod`
implementations is simply **`object->externalMethod(selector, args, dispatch, provider, refcon)`**
— the standard IOKit chain from a user client to its provider's method table. There is no private
accelerator object and no hidden dispatcher; the selector numbers are the provider's, which is
exactly why they are not in the user client's own tables.

That also supersedes the earlier claim in this document that the slot could not be named. What was
unresolvable was only *which instance* the `__DATA` global holds at runtime — irrelevant to the
semantics of the slot, and the reason the static decode of that one pointer stayed stubborn.

The same table read gives the sibling entries for free, because `IOAccelCommandQueue`'s vtable is
in `IOAcceleratorFamily2` and fully symbolised:

```
__ZTV19IOAccelCommandQueue [321] -> IOAccelCommandQueue::processSegment(…)
                           [322] -> IOAccelCommandQueue::processSegmentKernelCommands(…)
```

`IGAccelCommandQueue::processSegment` (`0x1416970c`, the Intel subclass) calls
`off_14255188[321]` after its dtrace bookkeeping — i.e. the subclass only traces, and the real
segment walk is the superclass's `processSegmentKernelCommands`.

## The high selectors are computed, not written

`0x103`, `0x107`, `0x1ca3` and `0x1caa` are the interesting rows, and they are **absent as
immediates everywhere that could define them** — measured, not assumed, with
`tools/find_immediate.py`:

| image | `7331` (0x1ca3) | `0x103` | `0x107` |
|---|---:|---:|---:|
| `AppleIntelICLGraphics` (KC entry) | 0 sites | 0 | 0 |
| `IOAcceleratorFamily2` (KC entry) | 0 sites | 0 | 0 |
| `IOAccelerator.framework` (user space) | 0 sites | 1 (a size, not a selector) | 0 |

A stronger version of that measurement: scanning the **whole 365 MB kernel collection** for
`cmp esi, 0x103` / `cmp edi, 0x103` finds **zero** occurrences, and for `0x107` finds one that
belongs to `com.apple.filesystems.udf`. There is no kext anywhere in this collection that compares
the selector as an immediate. So the kernel side never compares against these numbers as literals: either the caller *computes*
them from a base plus a small index, or the handler indexes a table with them. That is why the
kernel-side switch could not be located by constant search, and it is why the next attempt has to
read `IOAccelDevice2::externalMethod` (`0x14850be2`) and
`IOAccelSharedUserClient2::externalMethod` (`0x14870e22`) rather than search for the value.

## What this does not establish

* Which *connection* each call site uses. The `rsi` value proves the selector, not the user
  client; that comes from the IOKit connection object in `rdi`. This is the same gap as above:
  it needs `IOAccelDevice2::externalMethod` read with its import stubs named, because
  Hex-Rays renders them as `MEMORY[0x10132](…)` and the dispatch becomes unreadable.
* That every call site was found. Only direct `e8` calls to the named stub are scanned; an
  indirect call through a cached function pointer would be missed. The counts are therefore
  lower bounds, not totals.

## The caller-side inventory, measured

The same technique the IOGPU document uses works here: scan every `e8` call to the
`_IOConnectCallMethod` stub in `AppleIntelICLGraphicsMTLDriver` and read the argument setup.
23 call sites, of which **seven** set the selector to a literal:

```sh
python tools/stub_callers.py --image AppleIntelICLGraphicsMTLDriver \
    --stub _IOConnectCallMethod --window 110
```

| selector | structure input | call sites |
|---:|---:|---|
| `0x01` | 32 | `0x7ffb0449a37d` |
| `0x02` | 32 | `0x7ffb0449a3f2` |
| `0x03` | 16 | `0x7ffb0449a467` |
| `0x0c` | 24 | `0x7ffb044b032e` |
| `0x0d` | 16 | `0x7ffb0449953e`, `0x7ffb044e4713` |
| `0x0e` | 48 | `0x7ffb04525835` |

Three notes on reading it. **The scalar count is not recoverable this way** — `rcx` is loaded through a
register, so the count shows as `?` rather than a number; the structure sizes are the reliable column.
**`0x01`–`0x03` are the early device calls**, made before any command buffer exists, and their sizes
(32/32/16) are consistent with the `sDeviceMethods` rows this document mapped. **`0x0c`–`0x0e` are new**
relative to that map, which stopped at row 11, so they belong to a method table beyond it — most likely
`IGAccelDevice`'s own, whose rows were not enumerated.

### Where the device-side tables actually live (a correction in progress)

`IOAccelDevice2::externalMethod` (`0x14850be2`) was the natural place to look for `sDeviceMethods`, and
decompiling it shows it is **not** a dispatcher. Its whole body is a lock, a conditional forward, and an
unlock:

```c
MEMORY[0x10132]((char *)this + 384);              /* lock                              */
v11 = -536870185;                                 /* kIOReturnNotReady if the flag below */
if (*((_BYTE *)this + 274) == 0)
    v11 = (*(...)(off_148AD088 + 268))(this, a2, a3, a4, a5, a6);   /* forward to slot 268 */
v12 = v11;
if (MEMORY[0x1012C](v10) == 1 && *((_BYTE *)this + 274) == 1) { ...busy bookkeeping... }
return v12;
```

Two things follow. **`+274` is a readiness flag**: while it is set, every method returns
`0xE00002D7` (`kIOReturnNotReady`) without dispatch — the same code an earlier session observed
`IOAccelDevice2::externalMethod` returning and attributed to `this+0x112`. And the forward goes to
**slot 268 (`+0x860`)** of the object whose vtable is `off_148AD088`, which is the chain this tree
already documented for `+0x860`. So the per-selector tables are one level further down, in
`IOGraphicsAccelerator2::externalMethod`, and **the rows for selectors 12, 13 and 14 are not mapped
here** — this document maps 0–11 and says so rather than guessing at three unseen rows.

**And the `off_148AD088` in that listing should not be read as a vtable base.** The qword stored at
that address in the spliced image is `0x40000000177488` — a chained fixup, not an address — and
decoding it the way this tree decodes fixups (`base + low bits`, base `0x14843000`) gives
`0x149BA488`. That is the same value an earlier session examined and **retracted** as a vtable: it
lands inside IOGPUFamily's `__TEXT`, where the bytes are code. Re-read for this document, the sixteen
bytes at `0x149ba488` are

```
8c 5b 65 eb 44 89 f0 5b 41 5e 5d c3 55 48 89 e5
```

which ends in `41 5e 5d c3` (pop r14 / pop r13 / pop rbp / ret) followed by `55 48 89 e5` (the next
function's prologue) — a function epilogue and the start of its neighbour. So the retraction stands.
One detail worth correcting while here: the earlier note quoted those bytes as
`5b f0 89 44 eb 65 5b 8c`, which is the **reverse** of the first eight — the bytes had been rendered
as a little-endian qword rather than in memory order. Same conclusion, wrong presentation, and that is
exactly the kind of thing a later reader re-derives confusion from. So Hex-Rays' rendering of that call as
"slot 268 of a vtable at `off_148AD088`" is an artifact of the undecoded fixup, and the real target of
the forward is not established by this decompilation. The `+0x860` / slot-268 mapping documented
earlier came from a *different* measurement (decoding `__ZTV14IOAccelDevice2` out of the kernel
collection), and that one stands; this forward is a separate question, not a confirmation of it.

A byte-level attempt to find the tables by scanning `__DATA_CONST` for 24-byte stride rows was run and
**produced only coincidental runs**: hundreds of candidate tables whose handlers pointed at the image
base itself and whose "sizes" were 11/21/31 — arithmetic on pointer arrays, not dispatch tables. That
approach was abandoned rather than tuned; the decompiler at the right call site is the reliable route,
which is how rows 0–11 were obtained.

### Selector 12 (`0x0c`) is a per-index startup query

Decompiling the containing function (`sub_7FFB044B02B8`, site `0x7ffb044b032e`) shows a loop rather
than a one-off call:

```c
for (i = 0; i < count; i++) {
    harness[i + 114] = 0;                 /* clear the "valid" flag            */
    outSize = 24;
    in[0] = i;                            /* +0: the index                     */
    in[1] = 1;                            /* +4: constant 1                    */
    in[2] = 0; in[3] = 0;                 /* +8 and +16: zeroed                */
    if (IOConnectCallMethod(conn, 12, 0, 0, in, 24, out, &outSize, 0, 0) == 0) {
        value = out_qword;                /* the qword at +8 of the output     */
        harness[i + 114] = 1;             /* mark this index valid             */
    }
    table[i] = value;                     /* 0 when the query failed           */
}
```

So selector 12 takes `{u32 index; u32 one; u64 0; u64 0}` and returns at least 24 bytes, of which the
caller keeps the qword at `+8`. The failed branch is handled by writing **0** and clearing a validity
byte rather than aborting, which is what makes the loop safe to run before anything is known about the
device: a machine with fewer objects than the loop bound produces zeros, not a failure.

Where the connection comes from is visible one frame up. `sub_7FFB044995AC` — a caller of the loop —
snapshots three qwords (`a1[9]`, `a1[10]`, `a1[11]`), calls **vtable slot `+72`** on the same object, and
passes the returned dword straight into the selector-12 loop as its connection:

```c
v2 = a1[9]; v3 = a1[10]; v4 = a1[11];
conn = (*(...)(*a1 + 72LL))(a1);          /* the connection is obtained, not owned */
selector12_loop(conn, ...);
sub_7FFB0455A700(a1);                     /* refresh                               */
if (v4 != a1[11] || v2 != a1[9] || v3 != a1[10]) { a1[13] = a1[9]; a1[14] = a1[10]; }
```

So the loop is a **refresh** step: query by index, then reconcile two cached pairs. That is consistent
with the validity byte — an entry that fails to refresh stays marked absent rather than being dropped.

Two details that a first reading of this loop got wrong, recorded because both are visible in the
decompilation: `outSize = 24` is assigned **inside** the loop body, once per iteration, not hoisted
before it; and on a failed call the caller never reads the output buffer at all — it writes `0` into
its table and clears the validity byte. So a reimplementation is *not* obliged to produce sensible
output for an index it rejects; it only has to fail the call, and the caller will record "absent"
correctly. Writing a 24-byte output of zeros on the failure path would look identical to a successful
query with a zero value, which is exactly the ambiguity the validity byte exists to resolve.
