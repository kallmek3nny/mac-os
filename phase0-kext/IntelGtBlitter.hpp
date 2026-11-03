// SPDX-License-Identifier: MIT
// Production Gen12 blitter command encoder; no IOKit or host shim dependency.
#ifndef IntelGtBlitter_hpp
#define IntelGtBlitter_hpp
// Header-only since t-01a7b0: every definition below is inline, so no
// phase0-kext translation unit holds pure encoder logic, and tests/ compile
// the same encoder the kext does. Bodies and signatures are unchanged from
// the former source file. gtEncodeFill32 builds its XY_COLOR_BLT with
// IntelGtBlt.hpp, which is itself dependency-free (its only include is the
// quoted sibling IntelGtCmd.hpp).
#include "IntelGtBlt.hpp"
using GTBlitU32 = unsigned int;
using GTBlitU64 = unsigned long long;
struct GTBlitSurface32 {
    GTBlitU32 address; // private PPGTT byte address, not a CPU/physical pointer
    GTBlitU32 bytes;
    GTBlitU32 pitch;
};

// Bounds helpers for the encoders below (formerly file-local in
// that source file).
inline
bool fits(const GTBlitSurface32 &s, GTBlitU32 width, GTBlitU32 height) {
    if (!s.bytes || !s.pitch || s.pitch>32767 || (s.pitch & 3) || (s.address & 3)) return false;
    GTBlitU64 row=(GTBlitU64)width*4;
    GTBlitU64 used=(GTBlitU64)(height-1)*s.pitch+row;
    return row<=s.pitch && used<=s.bytes && (GTBlitU64)s.address+s.bytes<=0x100000000ULL;
}
inline
bool fenceSeparate(const GTBlitSurface32 &s, GTBlitU32 fence) {
    const GTBlitU64 surfaceEnd=(GTBlitU64)s.address+s.bytes;
    const GTBlitU64 fenceEnd=(GTBlitU64)fence+4096ull;
    return fenceEnd<=0x100000000ULL &&
           !((GTBlitU64)fence<surfaceEnd && (GTBlitU64)s.address<fenceEnd);
}

// Emits a ten-DW fast copy, a four-DW flushing GPU fence, BBE and a NOOP.
// The caller owns both surfaces and the page-aligned fence allocation.
inline
bool gtEncodeCopy32(GTBlitU32 *b, GTBlitU32 capacity,
                    const GTBlitSurface32 &src, const GTBlitSurface32 &dst,
                    GTBlitU32 width, GTBlitU32 height,
                    GTBlitU32 fence, GTBlitU32 sequence) {
    if (!b || capacity<16 || !width || !height || width>16384 || height>16384 ||
        !sequence || (fence & 4095) || !fits(src,width,height) || !fits(dst,width,height)) return false;
    GTBlitU64 srcEnd=(GTBlitU64)src.address+src.bytes;
    GTBlitU64 dstEnd=(GTBlitU64)dst.address+dst.bytes;
    if ((src.address<dstEnd && dst.address<srcEnd) ||
        !fenceSeparate(src,fence) || !fenceSeparate(dst,fence)) return false;
    b[0]=(2u<<29)|(0x42u<<22)|8; // GEN9_XY_FAST_COPY_BLT, linear
    b[1]=(3u<<24)|dst.pitch; // 32 bpp
    b[2]=0; b[3]=(height<<16)|width;
    b[4]=dst.address; b[5]=0; b[6]=0; b[7]=src.pitch;
    b[8]=src.address; b[9]=0;
    // Do not OR 2 into MI_FLUSH_DW's existing length=1: that encodes 5 DW!
    b[10]=(0x26u<<23)|(1u<<14)|2; // 4 DW, post-sync STORE_DWORD, private PPGTT
    b[11]=fence; b[12]=0; b[13]=sequence;
    b[14]=(0x0au<<23); b[15]=0;
    return true;
}

// Emits one source-backed XY_COLOR_BLT for a 32-bpp linear destination,
// followed by the same private-PPGTT flushing fence used by copySurface32.
// The fixed 16-DW image contains only driver-owned GPU addresses.
inline
bool gtEncodeFill32(GTBlitU32 *b, GTBlitU32 capacity,
                    const GTBlitSurface32 &dst,
                    GTBlitU32 width, GTBlitU32 height, GTBlitU32 color,
                    GTBlitU32 fence, GTBlitU32 sequence) {
    if (!b || capacity<16 || !width || !height || width>16384 || height>16384 ||
        !sequence || (fence & 4095) || !fits(dst,width,height) ||
        !fenceSeparate(dst,fence)) return false;

    // Build into a temporary image so a source-backed BLT refusal cannot leave
    // a partially executable batch in driver-owned command memory.
    GTBlitU32 tmp[16]={};
    IGU32 blitWords=0;
    const IGU32 verdict=igGtbWriteColorBlit(
        tmp,16,(IGU64)dst.address,dst.pitch,
        0,0,width,height,color,IG_GTB_DEPTH_32_I915_0x03000000,&blitWords);
    if (!igGtbBlitSucceeded(verdict) || blitWords!=IG_GTB_XY_COLOR_BLT_DWORDS_POLICY_7)
        return false;

    // The BLT packet is seven dwords. Pad once so the flushing fence starts on
    // a qword boundary, then use the exact fence contract already proven by the
    // synchronous copy path. MI_NOOP is zero.
    tmp[7]=0;
    tmp[8]=(0x26u<<23)|(1u<<14)|2; // MI_FLUSH_DW, post-sync STORE_DWORD, PPGTT
    tmp[9]=fence;
    tmp[10]=0;
    tmp[11]=sequence;
    tmp[12]=(0x0au<<23); // MI_BATCH_BUFFER_END
    tmp[13]=0;
    tmp[14]=0;
    tmp[15]=0;

    for (GTBlitU32 i=0;i<16;++i) b[i]=tmp[i];
    return true;
}

// GT-2 (t-b13634), iggt-bringup=5 only: the same two batches with
// MI_USER_INTERRUPT placed directly after the MI_FLUSH_DW fence store and
// before MI_BATCH_BUFFER_END, so BCS0 raises GT_RENDER_USER_INTERRUPT
// (reference/i915/i915_reg.h:578, the bit gen11_gt_irq_postinstall() enables
// at intel_gt_irq.c:264) only after the fence dword has been written.
// gtEncodeCopy32() and gtEncodeFill32() above are not changed, so stages 1-4
// emit byte-identical batches. Each variant composes the original into a
// temporary image, refuses if its tail is not the expected layout, and only
// then copies all 16 dwords out, so a refusal never touches command memory.
// MI_USER_INTERRUPT is MI_INSTR(0x02, 0) (reference/i915/intel_gpu_commands.h:45):
// one dword, opcode 0x02 in bits 28:23.
const GTBlitU32 kGtMiUserInterrupt=(0x02u<<23);
// MI_BATCH_BUFFER_END exactly as the encoders above emit it.
const GTBlitU32 kGtMiBatchBufferEnd=(0x0au<<23);

// GT-2 (t-b13634), iggt-bringup=5 only: the same batches as gtEncodeCopy32 /
// gtEncodeFill32 with MI_USER_INTERRUPT inserted after the MI_FLUSH_DW fence
// store and before MI_BATCH_BUFFER_END, so BCS0 raises its user interrupt only
// after the fence dword lands. Still a fixed 16-DW image. Returns false without
// touching batch if the base encoder refuses or its tail is not the expected
// layout. Stages 1-4 keep using the original encoders unchanged.
inline
bool gtEncodeCopy32Irq(GTBlitU32 *b, GTBlitU32 capacity,
                       const GTBlitSurface32 &src, const GTBlitSurface32 &dst,
                       GTBlitU32 width, GTBlitU32 height,
                       GTBlitU32 fence, GTBlitU32 sequence) {
    if (!b || capacity<16) return false;
    GTBlitU32 tmp[16]={};
    if (!gtEncodeCopy32(tmp,16,src,dst,width,height,fence,sequence)) return false;
    // gtEncodeCopy32(): fence store at [10..13], MI_BATCH_BUFFER_END at [14],
    // MI_NOOP pad at [15]. The variant still ends at 16 dwords.
    if (tmp[14]!=kGtMiBatchBufferEnd || tmp[15]!=0) return false;
    tmp[14]=kGtMiUserInterrupt;
    tmp[15]=kGtMiBatchBufferEnd;
    for (GTBlitU32 i=0;i<16;++i) b[i]=tmp[i];
    return true;
}

inline
bool gtEncodeFill32Irq(GTBlitU32 *b, GTBlitU32 capacity,
                       const GTBlitSurface32 &dst,
                       GTBlitU32 width, GTBlitU32 height, GTBlitU32 color,
                       GTBlitU32 fence, GTBlitU32 sequence) {
    if (!b || capacity<16) return false;
    GTBlitU32 tmp[16]={};
    if (!gtEncodeFill32(tmp,16,dst,width,height,color,fence,sequence)) return false;
    // gtEncodeFill32(): fence store at [8..11], MI_BATCH_BUFFER_END at [12],
    // MI_NOOP at [13..15].
    if (tmp[12]!=kGtMiBatchBufferEnd || tmp[13]!=0 || tmp[14]!=0 || tmp[15]!=0)
        return false;
    tmp[12]=kGtMiUserInterrupt;
    tmp[13]=kGtMiBatchBufferEnd;
    for (GTBlitU32 i=0;i<16;++i) b[i]=tmp[i];
    return true;
}
#endif
