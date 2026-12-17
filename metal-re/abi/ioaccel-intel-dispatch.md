## com.apple.iokit.IOAcceleratorFamily2

- collection base: `0x0`
- candidate dispatch arrays in `__DATA,__const`: 16

### __ZN14IOAccelDevice214sDeviceMethodsE

`0x148b2bb0`, legacy table, stride 48, 10 of 10 rows decoded (0 failures)

| sel | handler | count0 | count1 | flags |
|---:|---|---:|---:|---:|
| 0 | `IOAccelDevice2::get_config(IOAccelDeviceConfigData*)` | 0 | 64 | 2 |
| 1 | `IOAccelDevice2::get_name(char*)` | 0 | 64 | 2 |
| 2 | `IOAccelDevice2::get_event_machine(IOAccelDeviceEventMachineData*)` | 0 | 600 | 2 |
| 3 | `IOAccelDevice2::get_surface_info(unsigned int, IOAccelDeviceSurfaceData*)` | 1 | 24 | 2 |
| 4 | `IOAccelDevice2::set_stereo(unsigned int, unsigned int)` | 2 | 0 | 0 |
| 5 | `IOAccelDevice2::get_next_global_object_id(IOAccelDeviceGlobalObjectIDData*)` | 0 | 8 | 2 |
| 6 | `IOAccelDevice2::get_current_trace_filter(IOAccelDeviceTraceFilterData*)` | 0 | 8 | 2 |
| 7 | `IOAccelDevice2::get_device_info(IOAccelDeviceInfoReturnData*)` | 0 | 24 | 2 |
| 8 | `IOAccelDevice2::get_next_gid_group(IOAccelDeviceGIDGroupData*)` | 0 | 16 | 2 |
| 9 | `IOAccelDevice2::set_api_property(IOAccelDeviceAPIProperty*)` | 16 | 4294967295 | 3 |

### __ZN14IOAccelSurface20sSignalEventDispatchE

`0x148bd5e8`, dispatch table, stride 24, 1 of 1 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelSurface::s_signal_shared_event(IOAccelSurface*, void*, IOExternalMethodArguments*)` | 3 | 0 | 0 | 0 |

### __ZN15IOAccelContext215sContextMethodsE

`0x148b13a0`, legacy table, stride 48, 7 of 8 rows decoded (0 failures)

| sel | handler | count0 | count1 | flags |
|---:|---|---:|---:|---:|
| 0 | `IOAccelContext2::finish()` | 0 | 0 | 0 |
| 1 | `IOAccelContext2::set_client_info(IOAccelClientInfo*, unsigned long long)` | 0 | 4294967295 | 4 |
| 2 | `IOAccelContext2::submit_data_buffers(IOAccelContextSubmitDataBuffersIn*, IOAccelContextSubmitDataBuffersOut*, unsigned long long, unsigned long long*)` | 136 | 4294967295 | 3 |
| 3 | `IOAccelContext2::get_data_buffer(IOAccelContextGetDataBufferIn*, IOAccelContextGetDataBufferOut*, unsigned long long, unsigned long long*)` | 8 | 4294967295 | 3 |
| 4 | `IOAccelContext2::reclaim_resources()` | 0 | 0 | 0 |
| 5 | `IOAccelContext2::finish_fence_event(unsigned int)` | 1 | 0 | 0 |
| 7 | `IOAccelContext2::set_background_rendering(unsigned int)` | 1 | 0 | 0 |

### __ZN17IOAccel2DContext217s2DContextMethodsE

`0x148aedc0`, legacy table, stride 48, 3 of 3 rows decoded (0 failures)

| sel | handler | count0 | count1 | flags |
|---:|---|---:|---:|---:|
| 0 | `IOAccel2DContext2::set_surface(unsigned int, eIOAccelContextModeBits)` | 2 | 0 | 0 |
| 1 | `IOAccel2DContext2::finish(unsigned int)` | 1 | 0 | 0 |
| 2 | `IOAccel2DContext2::blit(IOAccel2DBlitCommand*, unsigned long long)` | 0 | 4294967295 | 4 |

### __ZN17IOAccelSurfaceMTL20sSignalEventDispatchE

`0x148b4240`, dispatch table, stride 24, 1 of 1 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelSurfaceMTL::s_signal_shared_event(IOAccelSurfaceMTL*, void*, IOExternalMethodArguments*)` | 3 | 0 | 0 | 0 |

### __ZN19IOAccelCommandQueue20sCommandQueueMethodsE

`0x148bf770`, dispatch table, stride 24, 6 of 6 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelCommandQueue::s_set_notification_port(IOAccelCommandQueue*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 0 |
| 1 | `IOAccelCommandQueue::s_submit_command_buffers(IOAccelCommandQueue*, void*, IOExternalMethodArguments*)` | 0 | 4294967295 | 0 | 0 |
| 2 | `IOAccelCommandQueue::s_set_priority_and_background(IOAccelCommandQueue*, void*, IOExternalMethodArguments*)` | 0 | 12 | 0 | 0 |
| 3 | `IOAccelCommandQueue::s_get_command_queue_info(IOAccelCommandQueue*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 8 |
| 4 | `IOAccelCommandQueue::s_set_quality_of_service(IOAccelCommandQueue*, void*, IOExternalMethodArguments*)` | 0 | 4 | 0 | 0 |
| 5 | `IOAccelCommandQueue::s_set_get_info(IOAccelCommandQueue*, void*, IOExternalMethodArguments*)` | 0 | 1028 | 0 | 8 |

### __ZN24IOAccelSharedUserClient214sSharedMethodsE

`0x148bacb0`, legacy table, stride 48, 21 of 21 rows decoded (0 failures)

| sel | handler | count0 | count1 | flags |
|---:|---|---:|---:|---:|
| 0 | `IOAccelSharedUserClient2::new_resource(IOAccelNewResourceArgs*, IOAccelNewResourceReturnData*, unsigned long long, unsigned int*)` | 4294967295 | 4294967295 | 3 |
| 1 | `IOAccelSharedUserClient2::delete_resource(unsigned int)` | 1 | 0 | 0 |
| 2 | `IOAccelSharedUserClient2::page_off_resource(IOAccelSharedPageoffResourceArgs*)` | 0 | 8 | 4 |
| 3 | `IOAccelSharedUserClient2::finish_object_event(unsigned int, unsigned int)` | 2 | 0 | 0 |
| 4 | `IOAccelSharedUserClient2::set_resource_purgeable(unsigned int, eIOAccelResourcePurgeable, eIOAccelResourcePurgeable*)` | 2 | 1 | 0 |
| 5 | `IOAccelSharedUserClient2::get_surface_info(unsigned int, unsigned int*, unsigned int*, unsigned int*, unsigned int*, unsigned int*)` | 1 | 5 | 0 |
| 6 | `IOAccelSharedUserClient2::get_resource_info(unsigned int, IOAccelGetResourceInfoReturnData*, unsigned int*)` | 1 | 4294967295 | 2 |
| 7 | `IOAccelSharedUserClient2::create_shmem(unsigned int, IOAccelDeviceShmemData*)` | 1 | 16 | 2 |
| 8 | `IOAccelSharedUserClient2::destroy_shmem(unsigned int)` | 1 | 0 | 0 |
| 9 | `IOAccelSharedUserClient2::get_shared_info(IOAccelSharedGetInfoReturnData*)` | 0 | 16 | 2 |
| 10 | `IOAccelSharedUserClient2::setup_dirty_ring(IOAccelSharedSetupDirtyRingReturnData*)` | 0 | 24 | 2 |
| 11 | `IOAccelSharedUserClient2::process_dirty_commands()` | 0 | 0 | 0 |
| 12 | `IOAccelSharedUserClient2::allocate_fence_memory(unsigned long long*, unsigned long long*)` | 8 | 8 | 3 |
| 13 | `IOAccelSharedUserClient2::create_mtlevent(unsigned long long*, IOAccelCreateMTLEventResult*)` | 8 | 24 | 3 |
| 14 | `IOAccelSharedUserClient2::destroy_mtlevent(unsigned int)` | 1 | 0 | 0 |
| 15 | `IOAccelSharedUserClient2::get_memory_data(IOAccelMemoryData*)` | 0 | 48 | 2 |
| 16 | `IOAccelSharedUserClient2::disconnect_peer(unsigned int)` | 1 | 0 | 0 |
| 17 | `IOAccelSharedUserClient2::set_resources_purgeable(unsigned int const*, eIOAccelResourcePurgeable, eIOAccelResourcePurgeable*, int)` | 4294967295 | 4294967295 | 3 |
| 18 | `IOAccelSharedUserClient2::get_resource_offset(unsigned long long*, unsigned long long*)` | 16 | 8 | 3 |
| 19 | `IOAccelSharedUserClient2::get_allocated_size(IOAccelAllocatedSize*)` | 0 | 8 | 2 |
| 20 | `IOAccelSharedUserClient2::set_resource_owner_identity(IOAccelResourceSetResourceOwnerIdentityData*)` | 16 | 0 | 3 |

### __ZN27IOAccelGLDrawableUserClient15sMethodDispatchE

`0x148b1570`, dispatch table, stride 24, 6 of 6 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelGLDrawableUserClient::s_set_surface(IOAccelGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 0 | 48 | 0 | 0 |
| 1 | `IOAccelGLDrawableUserClient::s_set_surface_get_config_status(IOAccelGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 0 | 48 | 0 | 40 |
| 2 | `IOAccelGLDrawableUserClient::s_set_swap_rect(IOAccelGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 4 | 0 | 0 | 0 |
| 3 | `IOAccelGLDrawableUserClient::s_set_swap_interval(IOAccelGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 4 | `IOAccelGLDrawableUserClient::s_signal_shared_event(IOAccelGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 3 | 0 | 0 | 0 |
| 5 | `IOAccelGLDrawableUserClient::s_create_mach_port_from_iosurface(IOAccelGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 1 | 0 |

### __ZZN14IOAccelSurface14externalMethodEjP25IOExternalMethodArgumentsP24IOExternalMethodDispatchP8OSObjectPvE19newResourceDispatch

`0x148bd990`, dispatch table, stride 24, 1 of 1 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelSurface::s_set_shape(IOAccelSurface*, void*, IOExternalMethodArguments*)` | 2 | 4294967295 | 0 | 0 |

### __ZZN15IOAccelContext214externalMethodEjP25IOExternalMethodArgumentsP24IOExternalMethodDispatchP8OSObjectPvE25enableBlockFencesDispatch

`0x148b1550`, dispatch table, stride 24, 1 of 1 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelContext2::s_enable_block_fences(IOAccelContext2*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 0 |

### __ZZN17IOAccelGLContext212contextStartEvE19methodDispatchDescs

`0x148b7190`, dispatch table, stride 24, 6 of 6 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelGLContext2::s_set_surface(IOAccelGLContext2*, void*, IOExternalMethodArguments*)` | 0 | 48 | 0 | 0 |
| 1 | `IOAccelGLContext2::s_set_surface_get_config_status(IOAccelGLContext2*, void*, IOExternalMethodArguments*)` | 0 | 48 | 0 | 40 |
| 2 | `IOAccelGLContext2::s_set_swap_rect(IOAccelGLContext2*, void*, IOExternalMethodArguments*)` | 4 | 0 | 0 | 0 |
| 3 | `IOAccelGLContext2::s_set_swap_interval(IOAccelGLContext2*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 4 | `IOAccelGLContext2::s_set_surface_volatile_state(IOAccelGLContext2*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 5 | `IOAccelGLContext2::s_read_buffer(IOAccelGLContext2*, void*, IOExternalMethodArguments*)` | 0 | 32 | 0 | 0 |

### __ZZN17IOAccelSurfaceMTL14externalMethodEjP25IOExternalMethodArgumentsP24IOExternalMethodDispatchP8OSObjectPvE19newResourceDispatch

`0x148b45f0`, dispatch table, stride 24, 1 of 1 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelSurfaceMTL::s_set_shape(IOAccelSurfaceMTL*, void*, IOExternalMethodArguments*)` | 2 | 4294967295 | 0 | 0 |

### __ZZN24IOAccelSharedUserClient214externalMethodEjP25IOExternalMethodArgumentsP24IOExternalMethodDispatchP8OSObjectPvE7methods

`0x148bb0a0`, dispatch table, stride 24, 2 of 21 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelSharedUserClient2::s_new_resource(IOAccelSharedUserClient2*, void*, IOExternalMethodArguments*)` | 0 | 4294967295 | 0 | 4294967295 |
| 17 | `IOAccelSharedUserClient2::s_set_resources_purgeable(IOAccelSharedUserClient2*, void*, IOExternalMethodArguments*)` | 1 | 4294967295 | 0 | 4294967295 |

### __ZZN27IOAccelMemoryInfoUserClient14externalMethodEjP25IOExternalMethodArgumentsP24IOExternalMethodDispatchP8OSObjectPvE15gather_dispatch

`0x148c2f80`, dispatch table, stride 24, 3 of 3 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOAccelMemoryInfoUserClient::s_gather_memory_data(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 1 | 4294967295 |
| 1 | `IOAccelMemoryInfoUserClient::s_gather_memory_data_totals(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 4294967295 | 0 | 112 |
| 2 | `IOAccelMemoryInfoUserClient::s_purge_all_vid_memory(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 0 |

## com.apple.driver.AppleIntelICLGraphics

- collection base: `0x0`
- candidate dispatch arrays in `__DATA,__const`: 2

## com.apple.driver.AppleIntelICLLPGraphicsFramebuffer

- collection base: `0x0`
- candidate dispatch arrays in `__DATA,__const`: 1

### __ZN27ApplePMTGraphicsInformation8sMethodsE

`0x14321d70`, dispatch table, stride 24, 12 of 12 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `AppleIntelFramebufferController::pmtGetGPUInfo(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 20 |
| 1 | `AppleIntelFramebufferController::pmtGetPStateFreqTable(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 128 |
| 2 | `AppleIntelFramebufferController::pmtGetPStateResidency(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 264 |
| 3 | `AppleIntelFramebufferController::pmtGetCStateNames(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 64 |
| 4 | `AppleIntelFramebufferController::pmtGetCStateResidency(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 72 |
| 5 | `AppleIntelFramebufferController::pmtGetMiscCntrNum(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 1 | 0 |
| 6 | `AppleIntelFramebufferController::pmtGetMiscCntrInfo(OSObject*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 36 |
| 7 | `AppleIntelFramebufferController::pmtGetMiscCntr(OSObject*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 24 |
| 8 | `AppleIntelFramebufferController::pmtTakeCPStateResidencySnapshot(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 0 |
| 9 | `AppleIntelFramebufferController::pmtGetPStateResidencyDiff(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 264 |
| 10 | `AppleIntelFramebufferController::pmtGetCStateResidencyDiff(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 72 |
| 11 | `AppleIntelFramebufferController::pmtGetPStateResidencyDiffAbs(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 256 |
