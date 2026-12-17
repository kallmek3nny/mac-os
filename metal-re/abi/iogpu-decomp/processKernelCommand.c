/* Recovered by IDA 9.4 + Hex-Rays from IOGPUFamily's
 * IOGPUCommandQueue::processKernelCommand (0x149bbe10), via tools/decompile.py.
 *
 * This is machine output, not source: keep it as evidence rather than editing it. The
 * hand-written reading of it lives in docs/06-kernel-command-stream.md, and the generated
 * declarations in abi/include/IntelMTLTokens.h are the IOGPU counterpart's Intel medieval
 * equivalent. Names like MEMORY[0x1030C] are imported stubs the decompiler could not resolve.
 */
unsigned __int64 __fastcall sub_149BBE10(unsigned __int64 a1, int *a2, __int64 a3)
{
  int v4; // r12d
  _DWORD *v5; // rax
  unsigned __int64 v6; // r15
  __int64 v7; // rcx
  unsigned int v9; // r13d
  __int64 v10; // r14
  unsigned __int64 result; // rax
  __int64 v12; // rax
  __int64 v13; // r15
  unsigned int v14; // r14d
  __int64 *v15; // r14
  __int64 v16; // rdx
  __int64 v17; // r12
  unsigned __int64 v18; // r15
  __int64 v19; // rax
  __int64 v20; // r15
  __int64 v21; // rax
  __int64 v22; // r12
  __int64 v23; // rsi
  __int64 v24; // r14
  unsigned __int64 v25; // r15
  __int64 v26; // rbx
  __int64 v28; // r15
  __int64 v29; // r13
  unsigned int v30; // r15d
  __int64 v31; // rax
  __int64 v32; // r12
  __int64 v33; // rax
  __int64 v34; // rax
  __int64 v35; // r13
  __int64 v36; // r14
  __int64 v37; // rbx
  __int64 v38; // rax
  __int64 v39; // rax
  __int64 v40; // r12
  __int64 v41; // r13
  __int64 v42; // rbx
  __int64 v43; // rax
  __int64 v44; // rax
  const void *v45[8]; // [rsp+8h] [rbp-88h] BYREF
  __int64 v46; // [rsp+48h] [rbp-48h] BYREF
  __int64 v47; // [rsp+50h] [rbp-40h]
  unsigned int v48; // [rsp+5Ch] [rbp-34h]
  unsigned __int64 v49; // [rsp+60h] [rbp-30h]

  v4 = *a2;
  v5 = a2 + 2;
  v6 = a3 - (_QWORD)(a2 + 2);
  v7 = (unsigned int)(*a2 - 2);
  switch ( *a2 )
  {
    case 2:
      if ( v6 > 7 )
        JUMPOUT(0x1002A);
      result = MEMORY[0x1030C](
                 qword_14994000,
                 off_149CD098,
                 17,
                 "%s:kIOGPUKernelCommandCollectTimeStamp: Insufficient bytes (%llu) for sIOGPUKernelCommandDebugSleepArgs (%lu)\n",
                 "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                 v6,
                 8);
      goto LABEL_44;
    case 3:
    case 11:
    case 12:
    case 13:
      sub_149ACB5C(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 344LL), 4, a3, v7);
      if ( v6 <= 0xF )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandSignalSharedEvent: Insufficient bytes (%llu) for sIOGPUKernelCommandSignalOrWai"
                   "tEventArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   16);
        goto LABEL_44;
      }
      v9 = a2[2];
      v10 = *((_QWORD *)a2 + 2);
      v45[0] = nullptr;
      if ( (unsigned int)MEMORY[0x11200](*(_QWORD *)(*(_QWORD *)(a1 + 1152) + 40LL), v9, v45) != 0
        || (v19 = MEMORY[0x1007E](v45[0], *(_QWORD *)off_149CD038)) == 0 )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandSignalSharedEvent: bad event port name: %d obj: %p\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v9,
                   v45[0]);
        goto LABEL_5;
      }
      v20 = v19;
      v21 = MEMORY[0x11290](v19);
      if ( v4 == 13 )
      {
        result = MEMORY[0x11248](v21, v10);
      }
      else if ( v4 == 12 )
      {
        result = MEMORY[0x1128A](v21);
        if ( result != 0 )
          *(_DWORD *)(a1 + 1312) = 18;
      }
      else
      {
        v40 = sub_149A0632(v21, v10, *(_QWORD *)(a1 + 1328), a1);
        if ( v40 != 0 )
        {
          sub_1499E01A(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 320LL), a1 + 1240, a1 + 1176);
          sub_1499DDB6(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 320LL), a1 + 1176, v40 + 112);
          sub_149A0DC4(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 336LL), a1, v40);
        }
        else
        {
          MEMORY[0x1030C](
            qword_14994000,
            off_149CD098,
            17,
            "%s:kIOGPUKernelCommandSignalSharedEvent: couldn't allocate signal object\n",
            "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)");
          *(_DWORD *)(a1 + 1312) = 8;
        }
        v41 = *(_QWORD *)(a1 + 1048);
        v42 = *(_QWORD *)(a1 + 1360);
        v43 = MEMORY[0x11290](v20);
        v44 = MEMORY[0x11284](v43);
        result = MEMORY[0x101CE](2231959760LL, v42, v41, v44, v10, 0);
        if ( v40 != 0 )
          result = (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)v40 + 40LL))(v40);
      }
      goto LABEL_6;
    case 4:
      if ( v6 <= 0xF )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandSignalSharedEvent: Insufficient bytes (%llu) for sIOGPUKernelCommandSignalOrWai"
                   "tEventArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   16);
        goto LABEL_44;
      }
      v17 = (unsigned int)a2[2];
      v18 = *((_QWORD *)a2 + 2);
      v45[0] = nullptr;
      if ( (unsigned int)MEMORY[0x11200](*(_QWORD *)(*(_QWORD *)(a1 + 1152) + 40LL), (unsigned int)v17, v45, v7) != 0
        || (v34 = MEMORY[0x1007E](v45[0], *(_QWORD *)off_149CD038)) == 0 )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandWaitSharedEvent: bad event port name: %d obj: %p\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v17,
                   v45[0]);
LABEL_5:
        *(_DWORD *)(a1 + 1312) = 10;
      }
      else
      {
        v49 = v34;
        v35 = MEMORY[0x11290](v34);
        if ( (unsigned __int8)sub_149A0F26(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 336LL), a1, v35) == 0 )
        {
          *(_DWORD *)(a1 + 1312) = 2;
          MEMORY[0x1030C](
            qword_14994000,
            off_149CD098,
            17,
            "Cmd queue %p sleep port_name %d value: %08llx timed out waiting for prior signals!\n",
            (const void *)a1,
            v17,
            v18);
        }
        result = MEMORY[0x1128A](v35);
        if ( result < v18 )
        {
          v46 = 0;
          MEMORY[0x100D8]((unsigned int)a2[3], 1000000000, &v46);
          MEMORY[0x101CE](2231959765LL, *(_QWORD *)(a1 + 1360), *(_QWORD *)(a1 + 1048), v17, v18, 0);
          if ( (unsigned __int8)MEMORY[0x11242](v35, v18, v46) == 0 )
          {
            *(_DWORD *)(a1 + 1312) = 2;
            MEMORY[0x1030C](
              qword_14994000,
              off_149CD098,
              17,
              "Cmd queue %p sleep port_name %d value: %08llx timed out!\n",
              (const void *)a1,
              v17,
              v18);
          }
          v36 = *(_QWORD *)(a1 + 1048);
          v37 = *(_QWORD *)(a1 + 1360);
          v38 = MEMORY[0x11290](v49);
          v39 = MEMORY[0x11284](v38);
          result = MEMORY[0x101CE](2231959766LL, v37, v36, v39, v18, 0);
        }
      }
LABEL_6:
      if ( v45[0] != nullptr )
      {
        v12 = *(_QWORD *)v45[0];
        return (*(__int64 (**)(void))(v12 + 40))();
      }
      return result;
    case 5:
      sub_149ACB5C(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 344LL), 4, a3, v7);
      if ( v6 > 0xF )
      {
        v23 = (unsigned int)a2[2];
        v24 = *((_QWORD *)a2 + 2);
        result = sub_149AFD92(*(_QWORD *)(a1 + 1160), v23);
        if ( result != 0 )
        {
          v25 = result;
          sub_1499E01A(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 320LL), a1 + 1240, a1 + 1176);
          sub_149C0412(v25, a1 + 1176, v24);
        }
      }
      else
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandSignalSharedEvent: Insufficient bytes (%llu) for sIOGPUKernelCommandSignalOrWai"
                   "tEventArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   16);
      }
      goto LABEL_44;
    case 6:
    case 10:
      if ( v6 <= 0xF )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandSignalSharedEvent: Insufficient bytes (%llu) for sIOGPUKernelCommandSignalOrWai"
                   "tEventArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   16);
        goto LABEL_44;
      }
      v13 = *((_QWORD *)a2 + 2);
      v14 = a2[3];
      result = sub_149AFD92(*(_QWORD *)(a1 + 1160), (unsigned int)a2[2]);
      if ( result == 0 )
        goto LABEL_44;
      v49 = result;
      v48 = v14;
      v47 = v13;
      memset(v45, 0, sizeof(v45));
      sub_1499CD44(v45);
      v46 = 0;
      v15 = (__int64 *)v49;
      MEMORY[0x100D8](v48, 1000000000, &v46);
      if ( (unsigned __int8)sub_149C04B8(v15, v47, v45, v46, *(_QWORD *)(a1 + 1360), *(_QWORD *)(a1 + 1048)) != 0 )
      {
        if ( v4 == 6 )
          v16 = a1 + 1240;
        else
          v16 = *(_QWORD *)(a1 + 1304) + 112LL;
        sub_1499E01A(*(_QWORD *)(*(_QWORD *)(a1 + 1328) + 320LL), v45, v16);
      }
      else
      {
        *(_DWORD *)(a1 + 1312) = 2;
      }
      v12 = *v15;
      return (*(__int64 (**)(void))(v12 + 40))();
    case 8:
      if ( v6 <= 3 )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandPurgeResources: Insufficient bytes (%llu) for sIOGPUKernelCommandPurgeResourcesArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   4);
        goto LABEL_44;
      }
      v49 = a1;
      v26 = (unsigned int)*v5;
      result = 4 * v26 + 4;
      if ( v6 >= result )
      {
        if ( v26 == 0 )
          return result;
        v29 = 0;
        while ( 1 )
        {
          v30 = a2[v29 + 3];
          v31 = sub_149AF8F4(*(_QWORD *)(v49 + 1160), v30, a3, v7);
          if ( v31 == 0 )
            break;
          v32 = v31;
          v33 = sub_149A4BD0(v31);
          if ( v33 != 0 )
            *(_BYTE *)(v33 + 18) &= ~8u;
          result = (*(__int64 (__fastcall **)(__int64))(*(_QWORD *)v32 + 40LL))(v32);
          if ( v26 == ++v29 )
            return result;
        }
        MEMORY[0x1030C](
          qword_14994000,
          off_149CD098,
          17,
          "%s:kIOGPUKernelCommandPurgeResources: Invalid resourceID %08x\n",
          "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
          v30);
      }
      else
      {
        MEMORY[0x1030C](
          qword_14994000,
          off_149CD098,
          17,
          "%s:kIOGPUKernelCommandPurgeResources: Insufficient bytes (%llu) or size overflow for sIOGPUKernelCommandPurgeR"
          "esourcesArgs (%lu)\n",
          "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
          v6,
          4 * v26 + 4);
      }
      result = v49;
      *(_DWORD *)(v49 + 1312) = 10;
      return result;
    case 9:
      if ( v6 > 7 )
        __asm { jmp     rax }
      result = MEMORY[0x1030C](
                 qword_14994000,
                 off_149CD098,
                 17,
                 "%s:kIOGPUKernelCommandSetProtectionOptions: Insufficient bytes (%llu) for sIOGPUKernelCommandSetProtect"
                 "ionOptionsArgs (%lu)\n",
                 "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                 v6,
                 8);
      goto LABEL_44;
    case 14:
      if ( v6 <= 3 )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandResponsibleTaskIDs: Insufficient bytes (%llu) for sIOGPUKernelCommandResponsibl"
                   "eTaskIDArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   4);
        goto LABEL_44;
      }
      v22 = (unsigned int)*v5;
      result = 4 * v22 + 4;
      if ( v6 < result )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandResponsibleTaskIDs: Insufficient bytes (%llu) or size overflow for sIOGPUKernel"
                   "CommandResponsibleTaskIDArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   4 * v22 + 4);
        goto LABEL_44;
      }
      if ( v22 == 0 )
        return result;
      v28 = 0;
      while ( 1 )
      {
        result = sub_149A03DC(*(_QWORD *)(a1 + 1304), (unsigned int)a2[v28 + 3], a3, v7);
        if ( (_BYTE)result == 0 )
          break;
        if ( v22 == ++v28 )
          return result;
      }
      result = MEMORY[0x1030C](
                 qword_14994000,
                 off_149CD098,
                 17,
                 "%s:kIOGPUKernelCommandResponsibleTaskIDs: Submit Fence failed to add PID\n",
                 "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)");
      *(_DWORD *)(a1 + 1312) = 1;
      return result;
    case 15:
      if ( v6 <= 0xA3 )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandSetResourceGroups: Insufficient bytes (%llu) for sIOGPUKernelCommandSetResource"
                   "GroupsArgs (%lu)\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                   v6,
                   164);
LABEL_44:
        *(_DWORD *)(a1 + 1312) = 10;
        return result;
      }
      if ( *v5 >= 0x29u )
      {
        result = MEMORY[0x1030C](
                   qword_14994000,
                   off_149CD098,
                   17,
                   "%s:kIOGPUKernelCommandSetResourceGroups: group count (%u) invalid\n",
                   "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)");
        goto LABEL_44;
      }
      result = sub_149BC8D4(a1, (unsigned int)*v5, a2 + 3, v7);
      if ( (_BYTE)result == 0 )
        *(_DWORD *)(a1 + 1312) = 10;
      return result;
    default:
      result = MEMORY[0x1030C](
                 qword_14994000,
                 off_149CD098,
                 17,
                 "%s: Invalid eIOGPUKernelCommands enum (command_id=%u command_size=%llubytes)\n",
                 "virtual void IOGPUCommandQueue::processKernelCommand(const sIOGPUKernelCommand *, const sIOGPUKernelCommand *)",
                 v4,
                 a3 - (_QWORD)(a2 + 2));
      goto LABEL_44;
  }
}
