## com.apple.iokit.IOGPUFamily

- collection base: `0x0`
- candidate dispatch arrays in `__DATA,__const`: 7

### __ZN15IOGPUSurfaceMTL20sSignalEventDispatchE

`0x149d0bd0`, dispatch table, stride 24, 1 of 1 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOGPUSurfaceMTL::s_signal_shared_event(IOGPUSurfaceMTL*, void*, IOExternalMethodArguments*)` | 3 | 0 | 0 | 0 |

### __ZN21IOGPUDeviceUserClient14sDeviceMethodsE

`0x149cf240`, dispatch table, stride 24, 57 of 60 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOGPUDeviceUserClient::s_get_config(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 64 |
| 1 | `IOGPUDeviceUserClient::s_get_name(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 64 |
| 2 | `IOGPUDeviceUserClient::s_get_event_machine(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 536 |
| 3 | `IOGPUDeviceUserClient::s_get_surface_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 16 |
| 4 | `IOGPUDeviceUserClient::s_get_current_trace_filter(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 8 |
| 5 | `IOGPUDeviceUserClient::s_get_device_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 32 |
| 6 | `IOGPUDeviceUserClient::s_get_next_gid_group(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 16 |
| 7 | `IOGPUDeviceUserClient::s_set_api_property(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 16 | 0 | 4294967295 |
| 8 | `IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 1032 | 0 | 16 |
| 9 | `IOGPUDeviceUserClient::s_delete_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 10 | `IOGPUDeviceUserClient::s_new_resource(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 4294967295 | 0 | 4294967295 |
| 11 | `IOGPUDeviceUserClient::s_delete_resource(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 12 | `IOGPUDeviceUserClient::s_finish_object_event(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 13 | `IOGPUDeviceUserClient::s_set_resource_purgeable(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 1 | 0 |
| 15 | `IOGPUDeviceUserClient::s_create_shmem(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 16 |
| 16 | `IOGPUDeviceUserClient::s_destroy_shmem(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 17 | `IOGPUDeviceUserClient::s_create_notificationqueue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 16 |
| 18 | `IOGPUDeviceUserClient::s_destroy_notificationqueue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 19 | `IOGPUDeviceUserClient::s_get_shared_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 8 |
| 22 | `IOGPUDeviceUserClient::s_create_mtlfence(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 4 |
| 23 | `IOGPUDeviceUserClient::s_destroy_mtlfence(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 24 | `IOGPUDeviceUserClient::s_create_mtlevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 24 |
| 25 | `IOGPUDeviceUserClient::s_destroy_mtlevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 26 | `IOGPUDeviceUserClient::s_get_memory_data(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 48 |
| 27 | `IOGPUDeviceUserClient::s_unsupported(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 4294967295 |
| 28 | `IOGPUDeviceUserClient::s_get_allocated_size(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 1 | 0 |
| 29 | `IOGPUDeviceUserClient::s_set_notification_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 30 | `IOGPUDeviceUserClient::s_submit_command_buffers(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 4 | 4294967295 | 0 | 0 |
| 31 | `IOGPUDeviceUserClient::s_set_priority_and_background(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 12 | 1 | 0 |
| 32 | `IOGPUDeviceUserClient::s_set_quality_of_service(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 4 | 0 | 0 |
| 33 | `IOGPUDeviceUserClient::s_create_mtllateevalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 2 | 0 |
| 34 | `IOGPUDeviceUserClient::s_destroy_mtllateevalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 35 | `IOGPUDeviceUserClient::s_async_signal_mtlLateEvalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 36 | `IOGPUDeviceUserClient::s_query_mtlLateEvalevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 2 | 0 |
| 37 | `IOGPUDeviceUserClient::s_set_display_params_for_gpu(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 38 | `IOGPUDeviceUserClient::s_set_app_gpu_role(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 39 | `IOGPUDeviceUserClient::s_get_app_gpu_role(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 1 | 0 |
| 40 | `IOGPUDeviceUserClient::s_set_resource_owner_identity(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 41 | `IOGPUDeviceUserClient::s_create_resource_iosurface(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 3 | 0 | 1 | 0 |
| 42 | `IOGPUDeviceUserClient::s_resource_detach_backing(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 43 | `IOGPUDeviceUserClient::s_resource_replace_backing_bytes(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 24 | 0 | 0 |
| 44 | `IOGPUDeviceUserClient::s_resource_replace_backing_ranges(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 24 | 1 | 0 |
| 45 | `IOGPUDeviceUserClient::s_create_vniodesc(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 2 | 0 |
| 46 | `IOGPUDeviceUserClient::s_destroy_vniodesc(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 47 | `IOGPUDeviceUserClient::s_create_io_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 2 | 0 |
| 48 | `IOGPUDeviceUserClient::s_destroy_io_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 49 | `IOGPUDeviceUserClient::s_set_io_notification_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 50 | `IOGPUDeviceUserClient::s_submit_io_commands(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 4294967295 | 0 | 0 |
| 51 | `IOGPUDeviceUserClient::s_create_io_command_buffer(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 2 | 0 |
| 52 | `IOGPUDeviceUserClient::s_destroy_io_command_buffer(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 53 | `IOGPUDeviceUserClient::s_try_cancel_io_command_buffer(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 54 | `IOGPUDeviceUserClient::s_perform_io(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 55 | `IOGPUDeviceUserClient::s_io_command_buffer_complete(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 56 | `IOGPUDeviceUserClient::s_io_command_buffer_barrier_complete(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 3 | 0 | 0 | 0 |
| 57 | `IOGPUDeviceUserClient::s_group_add_resources(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 4294967295 | 0 | 0 |
| 58 | `IOGPUDeviceUserClient::s_group_remove_resources(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 4294967295 | 0 | 0 |
| 59 | `IOGPUDeviceUserClient::s_create_device_assertion(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 1 | 0 |

### __ZN21IOGPUDeviceUserClient24sDeviceMethodsRestrictedE

`0x149cf7e0`, dispatch table, stride 24, 57 of 60 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOGPUDeviceUserClient::s_get_config(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 64 |
| 1 | `IOGPUDeviceUserClient::s_get_name(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 64 |
| 2 | `IOGPUDeviceUserClient::s_get_event_machine(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 536 |
| 3 | `IOGPUDeviceUserClient::s_get_surface_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 16 |
| 4 | `IOGPUDeviceUserClient::s_get_current_trace_filter(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 8 |
| 5 | `IOGPUDeviceUserClient::s_get_device_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 32 |
| 6 | `IOGPUDeviceUserClient::s_get_next_gid_group(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 16 |
| 7 | `IOGPUDeviceUserClient::s_set_api_property(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 16 | 0 | 4294967295 |
| 8 | `IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 1032 | 0 | 16 |
| 9 | `IOGPUDeviceUserClient::s_delete_command_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 10 | `IOGPUDeviceUserClient::s_new_resource(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 4294967295 | 0 | 4294967295 |
| 11 | `IOGPUDeviceUserClient::s_delete_resource(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 12 | `IOGPUDeviceUserClient::s_finish_object_event(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 13 | `IOGPUDeviceUserClient::s_set_resource_purgeable(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 1 | 0 |
| 15 | `IOGPUDeviceUserClient::s_create_shmem(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 16 |
| 16 | `IOGPUDeviceUserClient::s_destroy_shmem(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 17 | `IOGPUDeviceUserClient::s_create_notificationqueue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 16 |
| 18 | `IOGPUDeviceUserClient::s_destroy_notificationqueue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 19 | `IOGPUDeviceUserClient::s_get_shared_info(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 8 |
| 22 | `IOGPUDeviceUserClient::s_create_mtlfence(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 4 |
| 23 | `IOGPUDeviceUserClient::s_destroy_mtlfence(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 24 | `IOGPUDeviceUserClient::s_create_mtlevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 24 |
| 25 | `IOGPUDeviceUserClient::s_destroy_mtlevent(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 26 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 48 |
| 27 | `IOGPUDeviceUserClient::s_unsupported(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 4294967295 |
| 28 | `IOGPUDeviceUserClient::s_get_allocated_size(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 1 | 0 |
| 29 | `IOGPUDeviceUserClient::s_set_notification_queue(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 30 | `IOGPUDeviceUserClient::s_submit_command_buffers(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 4 | 4294967295 | 0 | 0 |
| 31 | `IOGPUDeviceUserClient::s_set_priority_and_background(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 12 | 1 | 0 |
| 32 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 4 | 0 | 0 |
| 33 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 0 | 2 | 0 |
| 34 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 35 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 36 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 2 | 0 |
| 37 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 38 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 39 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 1 | 0 |
| 40 | `IOGPUDeviceUserClient::s_set_resource_owner_identity(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 41 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 3 | 0 | 1 | 0 |
| 42 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 43 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 24 | 0 | 0 |
| 44 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 0 | 24 | 1 | 0 |
| 45 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 2 | 0 |
| 46 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 47 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 2 | 0 |
| 48 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 49 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 50 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 4294967295 | 0 | 0 |
| 51 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 2 | 0 |
| 52 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 53 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 54 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 55 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 0 | 0 |
| 56 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 3 | 0 | 0 | 0 |
| 57 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 4294967295 | 0 | 0 |
| 58 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 4294967295 | 0 | 0 |
| 59 | `IOGPUDeviceUserClient::s_restricted(IOGPUDeviceUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 1 | 0 |

### __ZN25IOGPUGLDrawableUserClient15sMethodDispatchE

`0x149cdc60`, dispatch table, stride 24, 6 of 6 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOGPUGLDrawableUserClient::s_set_surface(IOGPUGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 0 | 48 | 0 | 0 |
| 1 | `IOGPUGLDrawableUserClient::s_set_surface_get_config_status(IOGPUGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 0 | 48 | 0 | 40 |
| 2 | `IOGPUGLDrawableUserClient::s_set_swap_rect(IOGPUGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 4 | 0 | 0 | 0 |
| 3 | `IOGPUGLDrawableUserClient::s_set_swap_interval(IOGPUGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 2 | 0 | 0 | 0 |
| 4 | `IOGPUGLDrawableUserClient::s_signal_shared_event(IOGPUGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 3 | 0 | 0 | 0 |
| 5 | `IOGPUGLDrawableUserClient::s_create_mach_port_from_iosurface(IOGPUGLDrawableUserClient*, void*, IOExternalMethodArguments*)` | 1 | 0 | 1 | 0 |

### __ZZN15IOGPUSurfaceMTL14externalMethodEjP25IOExternalMethodArgumentsP24IOExternalMethodDispatchP8OSObjectPvE19newResourceDispatch

`0x149d0f80`, dispatch table, stride 24, 1 of 1 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOGPUSurfaceMTL::s_set_shape(IOGPUSurfaceMTL*, void*, IOExternalMethodArguments*)` | 2 | 4294967295 | 0 | 0 |

### __ZZN25IOGPUMemoryInfoUserClient14externalMethodEjP25IOExternalMethodArgumentsP24IOExternalMethodDispatchP8OSObjectPvE15gather_dispatch

`0x149d77b0`, dispatch table, stride 24, 3 of 3 rows decoded (0 failures)

| sel | handler | scalars in | struct in | scalars out | struct out |
|---:|---|---:|---:|---:|---:|
| 0 | `IOGPUMemoryInfoUserClient::s_gather_memory_data(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 1 | 4294967295 |
| 1 | `IOGPUMemoryInfoUserClient::s_gather_memory_data_totals(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 4294967295 | 0 | 112 |
| 2 | `IOGPUMemoryInfoUserClient::s_purge_all_vid_memory(OSObject*, void*, IOExternalMethodArguments*)` | 0 | 0 | 0 | 0 |
