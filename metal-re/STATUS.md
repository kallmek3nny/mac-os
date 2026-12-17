# metal-re status

The macOS 26 and 27 continuation has its own [build comparison](docs/12-macos-26-27-metal.md).
The status below describes the original Sequoia investigation.

Session of 2026-12-06. Build under analysis: macOS 15.7.9, 24G830, x86_64h.

## Done, and how it was checked

| item | result | check |
|---|---|---|
| dyld shared cache extracted from the OS cryptex | 7 cache files + `.map`/`.atlas`, 4.9 GB | every file byte size matches the APFS inode size; `.map` decodes to valid text |
| APFS LZBITMAP path | `sources/zblz` (libzbitmap, MIT) called via ctypes | main cache file decodes where dissect's decoder raises `StopIteration` |
| cache reader (main + 6 subcaches, 28 mappings) | 3258 images enumerable, cross-subcache reads work | `tools/dyldcache.py --sections Metal` prints correct segments/sections |
| rebase-pointer scheme | target = `raw & 0xFFFFFFFFF` + `sharedRegionStart` (`0x7ff800000000`) | calibration scores 341/341 class decodes vs 0 for image-base-relative |
| shared selector-string base | `__objc_opt_ro + *(u64*)(+40)` = `0x7ff82144d450` | 627/627 selector names resolve in `_MTLDevice`'s method list |
| ObjC ABI dumps, 11 images | Metal 341 classes / 7766 methods / 90 protocols; ICL driver 36 / 2322 / 58 | 0 undecodable entries reported per image in `abi/objc/SUMMARY.md` |
| regenerated headers | `abi/include/{Metal,IntelICLMTLDriver,IOGPU}.h` | decode hole counts printed per header (26 / 8 / 3), no silent drops |
| kernel selector tables | IOGPUFamily 6 tables, IOAcceleratorFamily2 14, ICL framebuffer 1 | every handler pointer resolves to a symbol in the same entry; 0 failures |
| spliced Mach-O for disassembly | `IOGPUFamily.macho` + `AppleIntelICLGraphicsMTLDriver.macho` | llvm-objdump parses both and sees 2668 rebuilt symbols in the kext; IDA loads both |
| vtable ABI | 344 slots across 11 IOGPU classes, names + signatures | `abi/iogpu-vtables.md`, every slot resolves to a level-1 symbol |
| command-queue descriptor | `IOGPUDeviceNewCommandQueueArgs` = 1024-byte payload + `uint32 <= 4` + `bool` = 1032 | matches selector 8's declared struct size exactly; `init` decompiled |
| kernel command stream | 13 opcodes, their argument struct names and minimum sizes | switch in `processKernelCommand` + retained log strings agree |
| Intel Gen12 state structures | 58 named structs; caps record, 30 3D state commands, 4 shader-info records | field names and bitfield widths taken from the encodings, not inferred |
| AMD GFX10 state structures | 339 named structs | same generator, same encoding source |
| resource creation ABI | `IOGPUNewResourceArgs`, ≥88 bytes, 11 field offsets read by the kernel | chain `s_new_resource` → `sub_1499A2C4` → `sub_149B07C4`, decompiled; struct and enum names from symbols |
| accelerator personality | `IntelAccelerator`, `MetalPluginName` handshake verified from both ends; 12 PCI IDs; 23 shipped tunables (ring 32 KB, PPGTT, 64-bit page tables); 45 log categories | `docs/09`; Metal.framework's own strings contain `MetalPluginName`/`MetalPluginClassName` |
| no TGL driver on this OS | kernel collection has CFL/ICL/KBL only; cache has ICL+KBL Metal/GL bundles | `kc_symbols --list-entries` + cache image list |
| Intel accelerator vtables | 8 `IGAccel*` vtables, with named/unnamed/unresolved counts per class | `abi/igaccel-vtables.md` |
| queue descriptor fully explained | 1024-byte payload is `proc_pidpath()` output (client process path), `+1024` uint32, `+1028` bool | stub resolution: `_pid_for_task` / `_proc_pidpath` / `_IOConnectCallMethod` on selector 8 |
| user-space selector map | 16 `IOConnect*Method` call sites in the Intel driver with their selector immediates | driver links `IOAccelerator.framework`, not IOGPU: 0x01/0x03/0x08/0x09 fit `IOAccelDevice2`, 0x0a/0x0b only fit `IOAccelSharedUserClient2` |
| selector dispatch chain found | all three `externalMethod`s forward to **vtable slot `+0x860`** on a per-kext global accelerator object | disassembly at `0x14850c40`, `0x14870e9e`, `0x14169ec1`; IOAcceleratorFamily2 decodes only selectors 0 and 0x11 itself |
| fixup level scheme resolved for one slot | `0x148ad028` = level 1 -> `0x14a1a160` = `IOAccelerator::gMetaClass` (IOGraphicsFamily) | read through `tools/kc_symbols.PointerReader`; proves level-1 targets are absolute |
| `0x148ad088` is read-only | 46 references in IOAcceleratorFamily2, all loads, zero stores, zero `lea`; absent from IOGPUFamily, AppleIntelICLGraphics and IOGraphicsFamily | the object it points at is installed at runtime |
| **vtable `+0x860` RESOLVED** | slot 268 = `externalMethod`: `__ZTV14IOAccelDevice2[268]` and `__ZTV19IOAccelCommandQueue[268]` both land on it | the forwarding is the standard IOKit user-client -> provider chain; no runtime probe needed, earlier "cannot be named" retracted |
| vtable `+0x860` NOT nameable statically | `__GLOBAL__sub_I_IOGraphicsAccelerator.cpp` (`0x148869bf`) registers "IOGraphicsAccelerator2" (instance size 3544); the slot is a runtime singleton in `__DATA`, and its raw value resolves into no KC entry | earlier `0x149ba488` reading retracted — that address is IOGPUFamily `__TEXT` *code* |
| high selectors are computed | `7331`, `0x103`, `0x107` absent as immediates in `AppleIntelICLGraphics`, `IOAcceleratorFamily2` and `IOAccelerator.framework` | measured with `find_immediate.py`; the kernel dispatch has to be read, not searched |
| import resolution for cache images | `Image.indirect_symbols()` names stubs/GOT slots from `LC_DYSYMTAB` | 552 slots resolved in `IOGPU.framework` |
| queue descriptor confirmed from both ends | `IOGPU.framework sub_7FF9035AEE90`: 1024-byte payload + `uint32` at +1024 + `bool` at +1028, passed to selector 8 at exactly 1032 bytes, then selector 29 with 2 scalars | caller and kernel `init` agree field for field, neither derived from the other |
| struct layouts from Apple's type encodings | `{IOGPUKernelCommandSignalOrWaitEventArgs=IIQ}` (16 B) and `{…SignalEventAgentArgs=IIQQ}` (24 B) read out of ObjC encodings | matches the kernel-side decode field for field; no inference left |
| high selectors absent from the whole KC | raw scan of 365 MB for `cmp esi,0x103` = 0 hits; `0x107` = 1 hit, in `com.apple.filesystems.udf` | the kernel cannot be comparing 259/263 as immediates anywhere, so the handler must use a computed dispatch |
| **class tags are per-generation** | KBL kext dispatches 0x10000/0x20000/0x30000 (render/blit/compute); ICL dispatches 0x10000/0x30000/0x40000 | verified in each kext's own `IGAccelCommandQueue::processSegmentKernelCommand`; a KBL compute token is an ICL *blit* token |
| **render numbering diverges** | matching handlers by NAME: only `0x10000`..`0x1000b` stable; ICL dropped `BindClearParam` (−1) then inserted two (+2), and `0x10020` is ICL-only | earlier "append-only" claim retracted; 15 measured KBL names now emitted as `IntelMTLRenderTokenKBLNamed` |
| the command walk's validation | 5 conditions: 8 bytes for the header, no overflow, size ≥ 8, next inside end, size % 4 == 0; error sets `a1[388] = 10` | decompiled at `abi/ioaccel-decomp/processSegmentKernelCommands.c`; declared size is never compared against handler offsets |
| **Intel overrides the validating loop** | Intel vtable `+0xa00`/slot 320 = `IGAccelCommandQueue::processSegmentKernelCommands` (`0x141697e0`) — protection check + single dispatch, **no size validation, no loop** | base and Intel vtables are offset by 2 slots, so index comparison across classes is invalid; retracts an earlier "the walk guards it" framing. The caller `processAndSubmitCoalescedSegments` (`0x14889190`) loops 32-byte segment entries calling base `+0x500` with `(cmd, cmdEnd)` and compares **nothing**; so on the Intel path only the per-arm `a5 - a4` checks run |
| KBL blit class complete | 8 tokens, 7 with inline size gates (16/56/32/80/208/104) and `0x20007` with none; read from `IntelMTLBlitFunctions::execute` `0x14386680` | end-pointer checks are a **class** property, corrected four times | KBL blit 7/8, KBL compute 0/7, KBL **render 16/24**, ICL blit+compute 0/15, ICL **render 26/34** | measured rule: render checks in both generations, compute in neither, blit only in KBL; passes 1 and 2 were both wrong |
| ICL render: all 34 tokens + min sizes | `0x10000`–`0x10021` contiguous; sizes 14–48, **20 modal (11 arms)**; 9 arms have no inline check | read from `IntelMTLRenderFunctions::execute` `0x14187c5c` arm by arm |
| compute map re-derived from payload offsets | 5 exact matches, `0x40001`↔`0x30001` differs by an extra KBL field at `+20`, 3 ICL-only + 1 KBL-only | method independent of opcode numbering; blit gives only 2 exact matches, so compute was refactored incrementally and blit was not |
| blit/compute opcodes unnameable from symbols | both generations scanned arm-by-arm: no blit/compute arm calls a named function | only the render class has named handlers (16 of 34 arms); the rest must be read body by body |
| IOAccel event tokens: 4 bodies not 7 | `{4,13}`, `{5,11}`, `{7,12}`, `{6}` — the grouped `case` labels share bodies and share one log string | B/C additionally read `+28`/`+32` (the 64-bit value half); signal-vs-wait is not decidable from strings |
| IOAccel token gates | tokens 0..2 handled at segment level (8/16/8 bytes), 3..13 at command level (8,1,8,4,8,1,1,1) | read from the two switches; emitted as `IOAccelKernelCommandMinBytes` in the generated header |
| payload cross-check ICL vs KBL | compute numbering is a pure tag shift (`0x3000n`→`0x4000n`); blit compacted (ICL's variable-list is `0x30004`, KBL's is `0x20006`) | measured by comparing the payload offsets each arm dereferences |
| token ranges ICL vs KBL | render 34 vs 24, blit 6 vs 8, compute 9 vs 7 | KBL ranges emitted into `abi/include/IntelMTLTokens.h` |
| Intel ABI cross-check ICL vs KBL | kernel handlers: ICL 73, KBL 72 distinct `process_token_*`; user-space token immediates: ICL 13, KBL 2 | kernel ABI is generation-independent; the encoder structure is not |
| token tables as data | `abi/token-tables.tsv`: 88 rows, counts 34/6/9 (ICL render/blit/compute) and 24/8/7 (KBL) | matches every range established independently, so the extraction agrees with the earlier symbol- and switch-based counts |
| `0x10001` read covered by its writer | `sub_7FFB044F1C78` emits `4*count + 40` bytes (floor 40, deepest write `+37`); reader touches `+24` and `+32` | safe against this driver, unsafe against a hand-built command |
| `off_148AD088` is not a vtable base | the qword there is `0x40000000177488`, a chained fixup; base+0x177488 = **0x149BA488**, the value an earlier session already retracted as a vtable (it is code in IOGPUFamily `__TEXT`) | so Hex-Rays' "slot 268 of a vtable at off_148AD088" is an artifact of an undecoded fixup; the +0x860 mapping stands on its own separate KC measurement, not on this one |
| `IOAccelDevice2::externalMethod` is a forwarder, not a dispatcher | body = lock, forward to slot **268** (`+0x860`) of `off_148AD088`, unlock; `+274` is a readiness flag returning `0xE00002D7` while set | so `sDeviceMethods` lives one level down in `IOGraphicsAccelerator2::externalMethod`; selectors 12-14 stay unmapped rather than guessed. A 24-byte-stride scan of `__DATA_CONST` produced only coincidental runs and was abandoned |
| ICL driver caller-side selectors | 23 `_IOConnectCallMethod` sites, 7 with a literal selector: 0x01/0x02 (32 B), 0x03 (16 B), 0x0c (24 B), 0x0d (16 B, two sites), 0x0e (48 B) | 0x0c-0x0e lie beyond the row map docs/10 stopped at; scalar counts are unrecoverable this way because `rcx` is loaded from a register. Selector 12 decoded as a per-index startup query loop |
| queue creation retries on refusal | selector 8 returning `0xE00002C1` does **not** fail the call: the caller re-issues it with the `<=4` value forced to **2** and the bool to false | read from `sub_7FF9035AEE90`; also establishes selector 8 returns **16** bytes (two qwords) and identifies selector 29's two scalars |
| selectors 42/43/44 are one structure | `{u32 id; u8 flags; u64 ptr; u64 len}` = 24 bytes; 43 takes no output, 44 sets `flags = arg4 OR (2*arg5)` and returns one scalar | decompiled from `sub_7FF9035AFDA1` / `sub_7FF9035AFDE8`; `id` comes from the wrapper's `+48`, the same field the resource object exposes |
| new-resource selector 10: the user-space caller | `sub_7FF9035AF577` in `IOGPU.framework` calls it with **zero scalars, one struct in, one struct out**, output size `*(u32)(self+52)+80` | it reads `+0` low nibble and `+20` bit `0x40` — **the same bit the kernel tests at +20**, so that flag is confirmed on both sides; `+21`/`+22` still have no user-space reader |
| IOGPU caller-side selector inventory | 38 `_IOConnectCallMethod` sites in `IOGPU.framework`, **37 distinct selectors**; 5 carry a structure (0x08=1032, 0x1f=12, 0x20=4, 0x2b=24, 0x2c=24) | selector 8 at 1032 bytes independently reproduces the earlier queue-descriptor finding; attribution must take the **nearest** `mov esi`, the trap that first mis-assigned 0x20/0x2b sizes to 0x1f/0x2a |
| reader-bounds consistency audit | `max(offsets)+4 <= min_size` flags 7 rows; **all 7 are false positives** | 4 have a second bound hidden behind a cast (`24*(__int64)v+24`), 1 reads bytes not dwords, 1 derives its count from the remaining length; result: no arm reads past a bound its own code establishes |
| refused render tokens have no writer | `0x10015/16/19/1a/1b/1c` show no store and no `mov r32,imm32` in `AppleIntelICLGraphicsMTLDriver`; the raw hits sit behind unrelated opcodes | refusal is defensive, and both halves agree — the opposite of KBL `0x30006`, a kernel case label with no writer |
| the Intel driver implements encoders, not transport | **13 of 17** `MTLIGAccel*` classes subclass an `MTLIOAccel*` one; 2 derive from `MTLCounter*Internal` and 2 (the indirect encoders) are plain `NSObject` | allocation, connection and the kernel call live in the framework; the driver overrides state description and token encoding, matching its import list |
| IOGPUNewResourceArgs is not the Intel path | the ICL Metal driver's dylib list has **no IOGPU.framework** — it links IOAccelerator.framework, whose resource API is `IOAccelResource*` | closes a long-standing open item as misdirected: no 88-byte builder can exist in that binary, so searching for one was searching for a structure it has no reason to contain |
| IOGPU opcode 2 'discrepancy' narrowed | the qword `0x1000000001` cannot be a command header: as `{u32 token; u32 size}` it decodes to size 1, which the walker refuses before any handler | one interpretation eliminated by the walker's own rule; whether the header is written elsewhere or the path never emits CollectTimeStamp on x86_64 is still open |
| gate runner | `python tools/run_gates.py` runs tree + tokens + addresses + decoder; 0 failures, and a broken citation makes it exit 1 | non-vacuity proved both ways: a missing-file citation reddens `tree`, a mutated address reddens `addresses` |
| the citation gate could not see `.tsv` | `check_tree.py`'s extension list stopped at `md|json|py|h|c|cpp|swift|txt`, so `abi/token-tables.tsv` was unciteable-by-gate for a whole session: a doc could name a missing table and stay green | found by testing the runner with a deliberately broken citation; extension list now covers every file kind the tree actually contains |
| README named 7 of the then-19 tools | the twelve it omitted were the oldest and most load-bearing (`dyldcache`, `decompile`, `macho_splice`, `kext_abi`, ...) | `check_tree.py` now requires every `tools/*.py` to be named in README; proved non-vacuous by renaming one entry, which reddens with the tool named |
| PSO placement is zeroed at creation | `initWithDevice:pipelineStateDescriptor:` (`0x7ffb0452d2b0`) clears `mPsoAddress/GpuAddress/Size/NeedSLM/Buffer/HeapOffset` (+416…+448) — creation does not place the program; 3× `CHAL_DECODED_BINARY_INFO` allocated at **24,560 B** each with a device handle at **+23208**; `mDynamicStrideMask` (+464) = 31 bits, bit `i` set when query `i` returns `-1` | the upload is a later step by construction; the CHAL type now has a measured size even though it has no name |
| displacement scan cannot deny a writer | `mPsoAddress/GpuAddress/Buffer` (`+0x1A0/+0x1A8/+0x1B8`) returned **0 sites** for direct `disp32` stores; the same scan shape had already failed on the selector-10 `+0x14` flag | recorded in `docs/04`: the scan can confirm a writer, never deny one — an empty result means `lea`/indexed/temporary bases are invisible to it, so the next step is a decompiled body, not a wider pattern |
| compute PSO names the upload target | `MTLIGComputePipelineState` (53 ivars): `chalDecodedKernelBinaries` +64, relocation block +96…+218, and **`mPsoAddress` +416 / `mPsoGpuAddress` +424 / `mPsoBuffer` +440 / `mPsoAllocatedSize` +544** | the program is copied into a buffer and its GPU address cached — that is what `KernelStartPointer` holds. Which call produces `mPsoBuffer` is still unread. `CHAL_DECODED_BINARY_INFO` is undefined in every dumped image, which is why the container format stays opaque |
| shader upload is not in pipeline creation | `initWithDevice:pipelineStateDescriptor:vertexVariant:fragmentVariant:` (`0x7ffb0449da84`) copies the descriptor into the 30 KB state block and reads the shader info's `+8`/`+84` fields, but performs **no memcpy, no allocation and no `KernelStartPointer` write** | narrows the upload to the later bind/use path; recorded as a narrowing, not an answer |
| where a compiled shader lives | `MTLIGRenderPipelineState`: `mHWCommands` (30,224 B at offset 160) + `mPS/mVS/mHS/mDS` shader infos at 30384-30408 + compiler-output blobs at 30416/30424; each info holds `m_pKernelProgramPtr`/`m_kernelProgramSize`, while the state commands carry only a 58-bit `KernelStartPointer` | the code sits in the pipeline object and the stream carries its address, so a driver must upload and patch between the two — that upload step is not measured |
| handler counts re-measured | ICL **74** / KBL **73** distinct `process_token_*` names, **67** shared — the documented 73/72/66 matched no consistent method | three defensible counts exist (77/75/68 by full signature, 74/73/67 by name); comparing at signature level overstates the difference because `BindDepthBuffer` gained an `IOAccelEvent *` in Ice Lake |
| AMD GL token table decoded | `tools/kc_datasym.py` (new: chained-fixup walk over a plain data symbol, stride selectable) reads all **24 slots** of `ati_token_process_methods` — 15 real handlers, 11 `process_UnhandledToken` fillers, taking `IOAccelCommandStreamInfo` | AMD's table is dense and total where Intel's dispatcher uses a `default:` arm plus refused tokens. `AMDAccelCLContext::process_table` only partly decodes: past slot 4 the walk runs into `gMetaClass` and a destructor, so its width is unestablished |
| AMD's `0x10000` class fully named | its dispatcher switches on `*cmd - 0x10000` against an 11-entry table at `0xBF92660`: SetSegmentChannel, SubmitCommand, AndXorFlag, CondExec, RsrcAndXorFlag, RsrcCondExec, UpdateFence, WaitForFence, NoOp, GlobalRsrcList, ISAILHash | settles the cross-vendor question: `0x10000` is a shared *base* only — AMD's first class is queue plumbing, Ice Lake's is render state, so a token number without its driver identifies nothing |
| executable stream decoder | `tools/decode_intel_stream.py` implements the walk's five validations and checks every command against the per-token table; `--selftest` 6/6 (valid, overrun, refused token, size<8, size%4≠0, trailing bytes) | the documented rules are now runnable: malformed buffers produce state 10 and an overrunning handler is named with the offset it reads past |
| cited-address gate | `tools/check_addresses.py`: 122 distinct addresses from the docs checked against the segment tables of 8 reference images, 0 problems | non-vacuous (one mutated address reddens it); 24 informational hits are GOT slots and packed constants, kept out of the exit status because a gate that reddens on correct documents gets deleted |
| token header vs binary | `tools/verify_tokens.py`: 103 enumerators checked, 102 present as immediates; KBL compute `0x30006` is a kernel case label that user space never emits | found from the gate, not from reading an encoder; same shape as IOGPU opcode 15 |
| doc-vs-table gate | `check_tree.py` now compares the render size gates in docs/11 against `abi/token-tables.tsv` in both directions | proven non-vacuous by a 32→33 mutation that reddened with the exact row named |
| stale counts in the docs themselves | three in one pass: README said 122 addresses (was 123), STATUS said the tree had twelve docs and sixteen tools (it has 20 now), and "7 of 19 tools" described a past measurement as if current | `check_tree.py` now verifies any `N docs / M tools` claim against the tree; proved non-vacuous by planting a wrong count, which reddens with both numbers printed |
| tree self-check | `tools/check_tree.py`: every doc and tool accounted for, every cited file exists, generated header byte-identical after regeneration, 0 problems | catches a doc citing a renamed file and a stale generated header |
| generated Intel token header | `abi/include/IntelMTLTokens.h`, 58 tokens + payload frames, emitted by `tools/gen_icl_tokens.py` and **compiled** with gcc `-fsyntax-only` | unknown fields emit as `reserved<offset>`, never as guessed names |
| two emission paths distinguished | write-in-place frames (bump area `a1[16..18]`, `{token,size}`) vs per-command objects (1044 B + `(size<<32)|token` header) | no user-space walker advancing by `+4` was found, so path 2's destination is open, not assumed |
| user space writes the kernel frame header | `0xC18_00010009` (render) and `0x1018_00040004` (compute) = `(size<<32)|token` with the size equal to the allocation | confirmed on two independent stubs; the frame is self-describing before submission |
| Intel descriptor stage refined | the 1044-byte buffer hangs off an outer struct at `+48`; outer also holds a 3096-byte allocation at `+80`, bytes at `+8`/`+40`/`+56` | read in full from `sub_7FFB04517A3A`; token buffer interior beyond `+0`/`+12` still unmapped |
| Intel descriptor stage | every token encoder allocates a **1044-byte** descriptor with the full token at `+0` (blit/compute/render examples) | two-stage design: descriptors, then variable-length `{token,size}` frames |
| Intel token writers found | driver emits 28-byte frames for `0x10000`/`0x40000` and a `4*count+28` frame for `0x40001`, all through a bump allocator + `GrowKernelCommandBuffer` | writer-side confirm of `{token, size}` header; `0x10000/0x30000/0x40000` also appear as unrelated size-class buckets — documented tell |
| Intel token stream mapped | `sIOAccelKernelCommand {u32 token; u32 size}`, token = `(class<<16)|opcode`, classes 1/3/4 = render/blit/compute | 34 render + 6 blit + 9 compute opcodes enumerated; 16 render handlers named; `abi/ioaccel-commandqueue-vtable.md` |
| opcode 15 has no writer | `setResourceGroups` appears 0 times in `IOGPU.framework` (string search) | resource groups are AGX-only on this build; `MTLToolsCommandBuffer setResourceGroups:count:` exists but is a passthrough shim |
| opcode 2 writer disagrees | `kernelCommandCollectTimeStamp` stores `0x1000000001` — dword 1, not the kernel's 2 | open discrepancy, recorded not assumed |
| 5 kernel-command writers located | signal→5, wait→6/10, purge→8, protection→9, taskIDs→14; header second dword never read by the kernel | purge's `0xc + 4*count` matches the kernel's `4*count + 4` needed-bytes arithmetic |
| 3 of 5 IOGPU encoders `abort()` | `SignalEventAgent`, `SignalEventScheduled`, `ConditionalEventAbort` are `NSLog(cfstr); abort();` — stubs resolved to `_NSLog` / `_abort` | so opcodes 3/11/12/13 have no writer on x86_64; only opcodes 5 and 6/10 are emitted by `IOGPU.framework` |
| opcode 6/10 corrected to WAIT | user-space encoders **return** the opcode: signal returns 5, wait returns `4*(flag==0)+6` = 6 or 10 | the kernel's own log string for those arms says "SignalSharedEvent" — Apple copy-paste, retracted in `docs/06` |
| kernel command jump table decoded | dispatch table at `0x149bc89c`, 14 entries: opcodes 3/11/12/13 share one arm, 6/10 share one, 7 has no arm | opcode 9 lands on `setProtectionOptions` = `*(u64*)(queue+0x548) = arg` |
| kernel command opcodes named + laid out | 13 cases with Apple's own `kIOGPUKernelCommand…` names from the binary's log strings, arg structs `SignalOrWaitEventArgs` (16 B) and `SetResourceGroupsArgs` (164 B) complete | three independent sources agree: size gates, field reads, and the format strings |
| command arg layout started | `sIOGPUKernelCommandResponsibleTaskIDArgs`: `uint32 count` + `uint32 ids[]` | read out of `processKernelCommand` case 14 |
| first decompilation | `IOGPUDeviceUserClient::s_new_command_queue` (0x149985aa) and `s_submit_command_buffers` (0x14998b5e) | Hex-Rays output in `docs/decompiled-iogpu.md`, decompiled from the spliced kext |

## Not done

1. **Only two functions have been decompiled** (the IOGPU queue-create and submit handlers).
   The rest of the workspace is still interface-level. The pipeline now works end to end —
   splicer with a rebuilt symbol table, idalib driver — so more is mechanical, not research.
   The available time went into making the pipeline correct rather than into breadth.
2. **`AppleIntelICLGraphics` has no user-client dispatch array of its own — explained, not a
   gap.** Its only `*Methods` symbols are `IGAccelCLContext::contextStart()`'s
   `s_cTokenProcessMethods` / `s_cTokenDiscardMethods`, which are OpenCL token tables, not
   IORegistry selectors. The accelerator's user clients are the **inherited**
   `IOAccelDevice2` / `IOAccelCommandQueue` tables in `IOAcceleratorFamily2`
   (`abi/ioaccel-intel-dispatch.md`), which is also why `abi/igaccel-vtables.md` has to load
   that entry's symbols to name anything.
3. **The 1032-byte queue descriptor is bounded but not field-mapped.** Its three regions are
   known (1024-byte payload, `uint32 <= 4`, `bool`) and the payload is known to be the queue
   object's own configuration block at `+16`, but which field means what is still open; that
   needs the submit path read at the same offsets. The `sIOGPUKernelCommand*Args` blobs have
   sizes but not layouts either.
4. **No Apple Silicon / AGX work.** This cache is the Intel build; `AGX*` appears only as
   `AGXCompilerCore` and `AGXGPURawCounter`. An arm64e cache would be a separate pull.
5. **`MTLCompiler` / `GPUCompiler` ABI is untouched.** They are C++ (no ObjC metadata), so a
   C++ symbol-level treatment is required, including the AIR → machine-code container
   format that a driver would have to consume.
6. **Nothing was run.** No image was loaded, no kext was loaded, and no Metal call was made.
   Every statement is a static read of shipping binaries.

## Next moves, in value order

0. Read the field offsets each `sIOGPUKernelCommand*Args` case touches inside
   `processKernelCommand` and turn the thirteen sizes into thirteen layouts — the
   decompilation is already on disk, so this is a reading pass, not new tooling.

1. Decompile `IOGPUDeviceUserClient::s_new_command_queue` and `s_submit_command_buffers` from
   the kernel collection (with `tools/macho_splice.py --kc`), and the matching
   `MTLIGAccelCommandQueue` submit path, to produce the two struct layouts. That converts the
   single biggest unknown in the driver ABI into a header.
2. Cross-check user space against the tables: find `IOConnectCallStructMethod` call sites in
   `AppleIntelICLGraphicsMTLDriver` and confirm the selector numbers and struct sizes match
   `abi/ioGPUFamily-dispatch.md`. Any disagreement means one of the two readings is wrong.
3. Give `AppleIntelICLGraphics`'s user clients the same treatment (fix the table scan).
4. Only then consider the AIR/metallib container, which is the piece that would make a
   from-scratch driver able to consume compiled shaders.
