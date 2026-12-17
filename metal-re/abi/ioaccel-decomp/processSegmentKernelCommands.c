/* IOAccelCommandQueue::processSegmentKernelCommands -- the walk that dispatches every
 * kernel command, recovered from IOAcceleratorFamily2 (macOS 15.7.9, 24G830) at 0x148898xx.
 *
 * Recovered with IDA 9.4 + Hex-Rays through idalib from the image spliced out of the
 * shipping container by tools/macho_splice.py. This file is a citation, not a build input:
 * docs/11-intel-mtl-token-stream.md quotes the four rejections below and the error code
 * they set, and the point of keeping the text here is that a quoted rule can be checked
 * against what the decompiler actually produced.
 *
 * The four conditions are the whole validation a kernel command gets before a handler
 * runs: 8 bytes present for the header, no pointer overflow, declared size at least 8,
 * next command inside the buffer, and size a multiple of 4. Nothing compares the declared
 * size with the offsets a handler will dereference -- see docs/11 on token 0x10001.
 */

__int64 __fastcall IOAccelCommandQueue::processSegmentKernelCommands(_DWORD *a1, __int64 a2, _DWORD *a3, _BYTE *a4)
{
  _DWORD *v5; // r10
  unsigned int v8; // r9d
  _DWORD *v9; // r12
  __int64 result; // rax

  if ( a3 < (_DWORD *)a4 )
  {
    v5 = a3;
    while ( 1 )
    {
      if ( a1[388] != 0 )
        return result;
      if ( v5 + 2 > (_DWORD *)a4 )
        break;
      v8 = v5[1];
      v9 = (_DWORD *)((char *)v5 + v8);
      if ( __CFADD__(v5, v8) || v8 < 8 || v9 > (_DWORD *)a4 || (v8 & 3) != 0 )
      {
        result = MEMORY[0x1030C](
                   qword_14843000,
                   off_148AD0B8,
                   17,
                   "%s: Invalid command_size (%u) min=%lu currentCommand=%p kernelCommandEnd=%p\n",
                   "virtual void IOAccelCommandQueue::processSegmentKernelCommands(IOAccelSegmentResourceList *, const sI"
                   "OAccelKernelCommand *, const sIOAccelKernelCommand *)",
                   v8,
                   8,
                   v5,
                   a4);
        goto LABEL_13;
      }
      result = (*(__int64 (__fastcall **)(_DWORD *, __int64, _DWORD *, _DWORD *))(*(_QWORD *)a1 + 2568LL))(
                 a1,
                 a2,
                 v5,
                 v9);
      v5 = v9;
      if ( v9 >= (_DWORD *)a4 )
        return result;
    }
    result = MEMORY[0x1030C](
               qword_14843000,
               off_148AD0B8,
               17,
               "%s: Insufficient space (%lu) to hold sIOAccelKernelCommand (%lu)\n",
               "virtual void IOAccelCommandQueue::processSegmentKernelCommands(IOAccelSegmentResourceList *, const sIOAcc"
               "elKernelCommand *, const sIOAccelKernelCommand *)",
               a4 - (_BYTE *)v5,
               8);
LABEL_13:
    a1[388] = 10;
  }
  return result;
}
