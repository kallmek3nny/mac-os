# Decompiled: the two IOGPU submission handlers

Provenance: `com.apple.iokit.IOGPUFamily` taken out of the shipping
`SystemKernelExtensions.kc` (24G830) with `tools/macho_splice.py --kc`, which rebuilds a flat
Mach-O and a symbol table from the collection itself, then decompiled with IDA 9.4 +
Hex-Rays through `tools/decompile.py` (idalib). Function names are `sub_XXXX` because the
spliced image's ObjC/C++ names are not what IDA keys on; the addresses are the handler
addresses decoded from `IOGPUDeviceUserClient::sDeviceMethods` in
`abi/ioGPUFamily-dispatch.json`.

    selector 8   s_new_command_queue          0x149985aa
    selector 30  s_submit_command_buffers     0x14998b5e

What the first one establishes, reading the code rather than the table:

* `IOExternalMethodArguments` fields are read at offsets +48 and +88, and the third argument
  is passed through to the queue object's init member (`vtable + 376`) — the 1032-byte
  structure input from selector 8 is handed straight into `IOGPUCommandQueue::init`.
* The queue object itself is created by a member call on the device's accelerator at
  `vtable + 2472`, so the device object dispatches accelerator-specific queue creation - the
  same shape `IOGPUDeviceUserClient` shares with an Intel/AMD/AGX child.
* A queue count limit is enforced against two fields of the accelerator object at
  `+652` and `+656`, with the exact log strings retained in the binary
  ("Too many queues (%d) created, possibly leaking?", "The number of queues (%d) exceeding
  limit (%d), failing IOGPUCommandQueue creation") and `0xE00002C1` returned on refusal.
* The failure path calls a teardown (`sub_149BD300`) and a notification (`sub_149980E2`)
  before returning, which is the shape a reimplementation must copy to avoid leaking the
  half-created queue on error.

The second function is the submission path and is included in full below.

---

## `sub_149985AA`

Entry address `0x149985aa`.

```c
__int64 __fastcall sub_149985AA(__int64 a1, __int64 a2, __int64 a3)
{
  __int64 v4; // r14
  _QWORD *v5; // r12
  __int64 v6; // rdi
  unsigned int v7; // r9d
  __int64 result; // rax
  __int64 v9; // rax
  _QWORD *v10; // r15
  unsigned int v11; // eax
  unsigned int v12; // r14d

  v4 = *(_QWORD *)(a3 + 48);
  v5 = *(_QWORD **)(a3 + 88);
  v6 = *(_QWORD *)(a1 + 248);
  v7 = *(_DWORD *)(*(_QWORD *)(*(_QWORD *)(a1 + 288) + 136LL) + 48LL);
  if ( v7 <= *(_DWORD *)(v6 + 656) )
  {
    if ( v7 > *(_DWORD *)(v6 + 652)
      && __ROR4__(-858993459 * _InterlockedExchangeAdd((volatile signed __int32 *)(a1 + 284), 1u), 1) <= 0x19999999u )
    {
      MEMORY[0x1030C](
        qword_14994000,
        off_149CD098,
        17,
        "%s: Too many queues (%d) created, possibly leaking?\n",
        "static IOReturn IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)");
      v6 = *(_QWORD *)(a1 + 248);
    }
  }
  else
  {
    MEMORY[0x1030C](
      qword_14994000,
      off_149CD098,
      17,
      "%s: The number of queues (%d) exceeding limit (%d), failing IOGPUCommandQueue creation\n",
      "static IOReturn IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)");
    v6 = *(_QWORD *)(a1 + 248);
    result = 3758587905LL;
    if ( (*(_BYTE *)(v6 + 580) & 8) != 0 )
      return result;
  }
  v9 = (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)v6 + 2472LL))(v6);
  if ( v9 != 0 )
  {
    v10 = (_QWORD *)v9;
    if ( (*(unsigned __int8 (__fastcall **)(__int64, _QWORD, _QWORD, __int64))(*(_QWORD *)v9 + 376LL))(
           v9,
           *(_QWORD *)(a1 + 248),
           *(_QWORD *)(a1 + 288),
           v4) != 0 )
    {
      v11 = sub_1499655C(*(_QWORD *)(*(_QWORD *)(a1 + 288) + 136LL), v10);
      if ( v11 != 0 )
      {
        v12 = v11;
        sub_149BD300(v10, v11);
        sub_149980E2(a1, 1);
        *v5 = v12;
        v5[1] = v10[170];
        (*(void (__fastcall **)(_QWORD *))(*v10 + 40LL))(v10);
        return 0;
      }
      else
      {
        MEMORY[0x1030C](
          qword_14994000,
          off_149CD098,
          17,
          "%s: failed to add into name space\n",
          "static IOReturn IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)");
        (*(void (__fastcall **)(_QWORD *))(*v10 + 40LL))(v10);
        return 3758097115LL;
      }
    }
    else
    {
      MEMORY[0x1030C](
        qword_14994000,
        off_149CD098,
        17,
        "%s: init failed\n",
        "static IOReturn IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)");
      (*(void (__fastcall **)(_QWORD *))(*v10 + 40LL))(v10);
      return 3758097086LL;
    }
  }
  else
  {
    MEMORY[0x1030C](
      qword_14994000,
      off_149CD098,
      17,
      "%s: newCommandQueue failed\n",
      "static IOReturn IOGPUDeviceUserClient::s_new_command_queue(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)");
    return 3758097085LL;
  }
}
```

## `sub_14998B5E`

Entry address `0x14998b5e`.

```c
__int64 __fastcall sub_14998B5E(__int64 a1, __int64 a2, __int64 a3)
{
  __int64 v5; // rdi
  __int64 v6; // rax
  __int64 v7; // rbx
  __int64 v8; // r12
  __int64 v9; // rax
  unsigned int v10; // r14d
  __int64 v11; // r9
  unsigned int *v12; // rcx
  unsigned __int64 v13; // r13
  unsigned __int64 v14; // r14
  unsigned __int128 v15; // rax
  __int64 v16; // rax
  __int64 v17; // r15
  __int64 v18; // rax

  v5 = *(_QWORD *)(a3 + 64);
  if ( v5 != 0 )
  {
    v6 = (*(__int64 (__fastcall **)(__int64, __int64))(*(_QWORD *)v5 + 512LL))(v5, 4096);
    if ( v6 == 0 )
      return (unsigned int)-536870200;
    v7 = v6;
    v8 = (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)v6 + 280LL))(v6);
    v9 = (*(__int64 (__fastcall **)(_QWORD))(**(_QWORD **)(a3 + 64) + 456LL))(*(_QWORD *)(a3 + 64));
    v10 = -536870206;
    if ( *(_DWORD *)(a3 + 40) != 4 )
    {
LABEL_17:
      (*(void (__fastcall **)(__int64))(*(_QWORD *)v7 + 40LL))(v7);
      return v10;
    }
    v11 = v9;
  }
  else
  {
    v10 = -536870206;
    if ( *(_DWORD *)(a3 + 40) != 4 )
      return v10;
    v11 = *(unsigned int *)(a3 + 56);
    v8 = *(_QWORD *)(a3 + 48);
    v7 = 0;
  }
  v12 = *(unsigned int **)(a3 + 32);
  v13 = *((_QWORD *)v12 + 2);
  v14 = *((_QWORD *)v12 + 3);
  v15 = v13 * (unsigned __int128)v14;
  if ( !is_mul_ok(v13, v14) )
  {
    MEMORY[0x1030C](
      qword_14994000,
      off_149CD098,
      17,
      "%s: total size overflow (%llu * %llu)\n",
      "static IOReturn IOGPUDeviceUserClient::s_submit_command_buffers(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)",
      v13,
      *((_QWORD *)v12 + 3));
    goto LABEL_15;
  }
  if ( v11 != (_QWORD)v15 )
  {
    MEMORY[0x1030C](
      qword_14994000,
      off_149CD098,
      17,
      "%s: bad structureInputSize (%lld != %llu)\n",
      "static IOReturn IOGPUDeviceUserClient::s_submit_command_buffers(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)");
    goto LABEL_15;
  }
  v16 = sub_149AFE68(*(_QWORD *)(a1 + 288), *v12, *((_QWORD *)&v15 + 1));
  if ( v16 == 0 )
  {
LABEL_15:
    v10 = -536870206;
    goto LABEL_16;
  }
  v17 = v16;
  v18 = *(unsigned int *)(*(_QWORD *)(v16 + 1328) + 688LL);
  if ( v14 != v18 )
  {
    MEMORY[0x1030C](
      qword_14994000,
      off_149CD098,
      17,
      "%s: cmdBufArgSize does not match config (%llu != %u)\n",
      "static IOReturn IOGPUDeviceUserClient::s_submit_command_buffers(IOGPUDeviceUserClient *, void *, IOExternalMethodArguments *)",
      v14,
      v18);
    v10 = -536870206;
    if ( v7 != 0 )
      (*(void (__fastcall **)(__int64))(*(_QWORD *)v7 + 40LL))(v7);
    v7 = v17;
    goto LABEL_17;
  }
  v10 = sub_149BAEBA(v17, v8, v13, v14);
  (*(void (__fastcall **)(__int64))(*(_QWORD *)v17 + 40LL))(v17);
LABEL_16:
  if ( v7 != 0 )
    goto LABEL_17;
  return v10;
}
```

