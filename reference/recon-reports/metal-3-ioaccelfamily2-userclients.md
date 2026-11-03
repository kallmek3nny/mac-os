# METAL-3 — IOAcceleratorFamily2 user-client entry points (macOS 15.7.9 / 24G830)

Source KC: `reference/apple-kexts/macos-15.7.9-24G830-system/Macintosh HD/System/Library/KernelCollections/SystemKernelExtensions.kc`, entry `com.apple.iokit.IOAcceleratorFamily2` (LC_SYMTAB 4706 symbols, collection offsets).

Command: `python tools/kc_symbols.py --entry com.apple.iokit.IOAcceleratorFamily2 --classes --methods --match <Class>`, with destructors, operator new/delete, getMetaClass and MetaClass boilerplate filtered out.

## Caveats

- kc_symbols lists methods in **address order, not vtable order**. You can't get selector numbers from these lists. They have to come from the dispatch tables (see Open items).
- Addresses are KC virtual addresses and apply to 24G830 only.
- The raw method counts (58 / 52 / 50) include boilerplate that the filtered lists below leave out.
- Shorthand: u32 = unsigned int, u64 = unsigned long long, u8 = unsigned char.

## Class summary

| Class | vtable (`__DATA,__const`) | span | ≈ words | methods | dispatch style |
| --- | --- | --- | --- | --- | --- |
| IOAccelSharedUserClient2 | 0x148ba210 | 0x9b8 | 311 | 58 | `externalMethod` override + legacy `getTargetAndMethodForIndex`; only 2 `s_` stubs |
| IOAccelGLDrawableUserClient | 0x148b1610 | 0x9f0 | 318 | 52 | `externalMethod` override + 6 `s_` stubs |
| IOAccelDisplayPipeUserClient2 | 0x148c1ab0 | 0x978 | 303 | 50 | `externalMethod` override + 14 `s_` stubs |

Word counts are span/8. They include the 2-word vtable header and any trailing padding. Each class reserves 6 `_RESERVED…0–5` slots.

## IOAccelSharedUserClient2

Dispatch: `externalMethod` 0x14870e22, `getTargetAndMethodForIndex` 0x14870fea. Static stubs: `s_new_resource` 0x14870c02, `s_set_resources_purgeable` 0x14870fde. The other handlers are probably reached as member-function pointers through the legacy IOExternalMethod table (not yet confirmed).

Candidate user-facing handlers:

| addr | method |
| --- | --- |
| 0x1486ec0c | new_resource(IOAccelNewResourceArgs*, IOAccelNewResourceReturnData*, u64, u32*) |
| 0x1486f870 | delete_resource(u32) |
| 0x1486f986 | page_off_resource(IOAccelSharedPageoffResourceArgs*) |
| 0x1486fba0 | finish_object_event(u32, u32) |
| 0x1486fda2 | set_resource_purgeable(u32, eIOAccelResourcePurgeable, eIOAccelResourcePurgeable*) |
| 0x148708da | set_resources_purgeable(u32 const*, eIOAccelResourcePurgeable, eIOAccelResourcePurgeable*, int) |
| 0x1486ff00 | get_surface_info(u32, u32* ×5) |
| 0x148700d6 | get_resource_info(u32, IOAccelGetResourceInfoReturnData*, u32*) |
| 0x148701e2 | create_shmem(u32, IOAccelDeviceShmemData*) |
| 0x148702a2 | destroy_shmem(u32) |
| 0x14870348 | get_shared_info(IOAccelSharedGetInfoReturnData*) |
| 0x14870432 | setup_dirty_ring(IOAccelSharedSetupDirtyRingReturnData*) |
| 0x148704e0 | process_dirty_commands() |
| 0x1487057c | allocate_fence_memory(u64*, u64*) |
| 0x14870634 | create_mtlevent(u64*, IOAccelCreateMTLEventResult*) |
| 0x148706ec | destroy_mtlevent(u32) |
| 0x14870792 | get_memory_data(IOAccelMemoryData*) |
| 0x14870834 | disconnect_peer(u32) |
| 0x148708e6 | get_resource_offset(u64*, u64*) |
| 0x148709fc | get_allocated_size(IOAccelAllocatedSize*) |
| 0x14870aa2 | set_resource_owner_identity(IOAccelResourceSetResourceOwnerIdentityData*) |

Lifecycle/internal: getPeerAccelerator 0x1486d004, add_orphaned_mappings(OSSet*) 0x1486de2a, try_detach_shared 0x1486dea4, detach_shared 0x14870d2e, init(OSDictionary*, task*) 0x1486e45e, start 0x1486e4ce, free 0x1486e640, stopLocked 0x1486e6aa, stop 0x1486e6f4, connectClient(IOUserClient*) 0x1486e7e8, enter_external_rpc 0x1486e932, exit_external_rpc 0x1486e968, requestTerminate 0x1486eac0, didTerminate 0x1486eac8, clientClose 0x1486ebb8, sharedStart 0x14870b5a, sharedStop 0x14870bbc.

Helper list class: IOAccelSharedUserClientList (init, getCount, getCountWithPID(int), addSharedUserClient, removeSharedUserClient) + Iterator::getNextSharedUserClient.

## IOAccelGLDrawableUserClient

Dispatch: `externalMethod` 0x1484ed84.

| stub | addr | handler | addr |
| --- | --- | --- | --- |
| s_set_surface | 0x1484e78e | set_surface(IOAccelGLDrawableClientSetSurfaceData*) | 0x1484efa6 |
| s_set_surface_get_config_status | 0x1484e79c | set_surface_get_config_status(IOAccelGLDrawableClientSetSurfaceData*, IOAccelGLDrawableClientGetConfigStatus*, u64, u64*) | 0x1484f5da |
| s_set_swap_rect | 0x1484e7ae | set_swap_rect(int, int, int, int) | 0x1484f4bc |
| s_set_swap_interval | 0x1484e7e6 | set_swap_interval(int, int) | 0x1484f4e2 |
| s_signal_shared_event | 0x1484e808 | signal_shared_event(task*, u64, u32, u64) | 0x1484fb66 |
| s_create_mach_port_from_iosurface | 0x1484e828 | create_mach_port_from_iosurface(u64, u32*) | 0x1484f4f8 |

Non-stub accessors and likely virtual hooks: get_config(u32*) 0x1484f9f2, get_surface_size(u32* ×4) 0x1484fa8e, get_status(u32*) 0x1484fb5e, set_client_info(IOAccelClientInfo*, u64) 0x1484edd2, contextModeBits 0x1484edfa, getSurfaceReqBits 0x1484ee0a, requiresBackingStore 0x1484ee16, add_task_surface_to_array(OSArray*) 0x1484ee22, set_compatible_surface_mode(u64*, u64, u32) 0x1484ef5c, remove_surface(IOAccelSurfaceMTL*) 0x1484ef64, invalidate 0x1484ef7e, removeSurface 0x1484ef84, allowsExclusiveMode 0x1484ef96, isTripleBuffered 0x1484ef9e.

Lifecycle: init 0x1484ea0a, attach 0x1484ea6e, start 0x1484ea98, stopLocked 0x1484eb8e, stop 0x1484ebe0, clientClose 0x1484ecb4, drawableStart 0x1484ece8, drawableStop 0x1484ed14, free 0x1484ed54.

Helper list class: IOAccelGLDrawableUserClientList (same 5-method shape as the shared list) + Iterator::getNextGLDrawableUserClient.

## IOAccelDisplayPipeUserClient2

Dispatch: `externalMethod` 0x14893d76. Async path: sendAsyncResult64 0x14893da4 / setAsyncReference64 0x14893dae (used by requestNotify). Entitlement gate: doesEntitlementExist(char const*) 0x14894bea.

| stub | addr | handler | addr |
| --- | --- | --- | --- |
| s_set_pipe_index | 0x148932aa | setPipeIndex(u32, u64*) | 0x14893db8 |
| s_get_display_mode_scaler | 0x148932be | getDisplayModeScaler(IOAccelDisplayPipeScaler*) | 0x14893f32 |
| s_get_capabilities_data | 0x148932cc | getCapabilitiesData(u8*, u64*) | 0x14893fea |
| s_request_notify | 0x14893372 | requestNotify(u64*, IOAccelDisplayPipeRequestNotifyArgs*) | 0x1489413e |
| s_transaction_begin | 0x14893396 | transactionBegin(u32*) | 0x1489421c |
| s_transaction_set_plane_gamma_table | 0x148933d0 | transactionSetPlaneGammaTable(IOAccelDisplayPipeGammaTableArgs*) | 0x148942ec |
| s_transaction_set_pipe_pregamma_table | 0x14893484 | transactionSetPipePreGammaTable(IOAccelDisplayPipeGammaTableArgs*) | 0x148943b0 |
| s_transaction_set_pipe_postgamma_table | 0x14893538 | transactionSetPipePostGammaTable(IOAccelDisplayPipeGammaTableArgs*) | 0x14894474 |
| s_transaction_end | 0x148935ec | transactionEnd(IOAccelDisplayPipeTransactionArgs*) | 0x148946c0 |
| s_transaction_wait | 0x148935fa | transactionWait(IOAccelDisplayPipeTransactionWaitArgs*) | 0x148948ec |
| s_transaction_set_pipe_precsclinearization_vid | 0x14893608 | transactionSetPipePreCSCLinearizationVID(IOAccelDisplayPipePreCSCLinearizationArgs*) | 0x14894538 |
| s_transaction_set_pipe_postcscgamma_vid | 0x148936b8 | transactionSetPipePostCSCGammaVID(IOAccelDisplayPipePostCSCGammaTableArgs*) | 0x148945fc |
| s_copy_surface | 0x14893768 | copySurface(u32, u32) | 0x14894b24 |
| s_triage | 0x148937a2 | triage(char**, u64*) | 0x14894adc |

Other: canUseDisplayPipe 0x14893f20, getDisplayPipeNoLock 0x14894aa2. Lifecycle: init 0x14893a1c, free 0x14893a80, start 0x14893ab0, attach 0x14893b1c, stop 0x14893b64, clientClose 0x14893c90.

Hypothesis (not yet confirmed): the stubs' address order matches the dispatch-table order, which would make them selectors 0–13 in the order above. Check this against the IOExternalMethodDispatch array before relying on it.

## Rest of the IOAcceleratorFamily2 class list (past the 200-line cap)

IOAccelTaskList::Iterator (3 methods), IOAccelTraceStream2 (19), IOAccelTraceStreamConnection (18), IOAccelVidMemory (33), IOAccelVidMemoryList (6), IOAccelVidMemoryList::Iterator (5), IOAccelVidMemoryList::ReverseIterator (5), IOAccelVideoContext2 (19), IOGraphicsAccelerator2 (206), IOSurfaceMTLSharedEventFence (14).

## Open items

1. Get selector numbers and scalar/struct in/out counts. Disassemble each `externalMethod` (0x14870e22, 0x1484ed84, 0x14893d76) and `IOAccelSharedUserClient2::getTargetAndMethodForIndex` (0x14870fea), then decode the dispatch arrays they reference.
2. Get the vtable slot order from the three `__ZTV…` vtables, to see which non-stub methods are virtual hooks that a vendor subclass overrides.
3. Map each handler to its IOGPUFamily counterpart to decide which ABI surface the Intel and 3050 accelerators need to implement first.
4. Work out the layouts of the named argument structs (IOAccelNewResourceArgs, IOAccelGLDrawableClientSetSurfaceData, IOAccelDisplayPipeTransactionArgs, …) from the handler bodies.
