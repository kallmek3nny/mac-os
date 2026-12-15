// SPDX-License-Identifier: MIT
#pragma once
#include "IntelGtResource.hpp"

namespace IntelGtConnection {
// 25G342 IOAccelCommandQueueSubmitArgs, one pair of command and segment
// buffers. Only the IOAccelerator notification path interprets the cookies.
struct Submission {
    U32 flags,count,commands,segments;
    U64 scheduled,completed;
};
static_assert(sizeof(Submission)==32,"single submission");

struct Range { U32 id, offset; };
struct Transfer {
    Range src, dst;
    U32 length, fill;
};
struct BlitPlan {
    enum : U32 { Limit=32, MaxBytes=128*1024 };
    U32 count;
    Transfer ops[Limit];
};

inline U32 readWord(const unsigned char *p) {
    U32 word;
    __builtin_memcpy(&word,p,sizeof(word));
    return word;
}

// Based on the Intel plug-in's v2 segment list, with 88-byte records and
// resource references in units of eight. Resolve each use against an owned
// buffer. Data in the two driver-internal buffers is never executed here.
template<class SizeOf> bool planBlits(const void *list, U64 listBytes, const void *commands,
                                     U64 commandBytes, SizeOf sizeOf, BlitPlan &plan) {
    plan.count=0;
    if (!list || !commands || listBytes<40) return false;
    const auto *header=static_cast<const unsigned char *>(list);
    const auto *cmd=static_cast<const unsigned char *>(commands);
    U32 count=readWord(header+32), end=readWord(header+28);
    if (readWord(header)!=2 || readWord(header+4) || readWord(header+8)!=1 ||
        readWord(header+16)!=3 || readWord(header+20) || readWord(header+24) ||
        count<3 || count>MaxResources || count!=readWord(header+36) ||
        40+count*88>listBytes || readWord(header+12)!=(0x80000000u|(40+count*88)) ||
        end>commandBytes || end<68 || end%4) return false;
    auto resolve=[&](U32 ref, U32 offset, U32 length, bool write, Range &range) {
        if (ref%8 || ref/8<2 || ref/8>=count || !length || length>BlitPlan::MaxBytes ||
            length%32 || offset%4) return false;
        const auto *entry=header+40+(ref/8)*88;
        const U32 id=readWord(entry), access=readWord(entry+72);
        if (!id || id==readWord(header+40) || id==readWord(header+128) ||
            (access!=0x15 && (write || access!=0x14))) return false;
        const U64 bytes=sizeOf(id);
        if (!bytes || bytes!=readWord(entry+24) || readWord(entry+28) ||
            offset>bytes || length>bytes-offset) return false;
        range={id,offset};
        return true;
    };
    // The supported path has no inline Gen11 batch outside the blit tokens.
    if (readWord(cmd)!=0x10000 || readWord(cmd+4)!=28) return false;
    for (unsigned i=8;i<28;i+=4) if (readWord(cmd+i)) return false;
    U32 n=0, pos=28;
    while (end-pos>=8) {
        auto word=[&](U32 offset) { return readWord(cmd+pos+offset); };
        const U32 token=word(0), size=word(4);
        if (size>end-pos || size<12 || word(8)) return false;
        if (token==0x10001) {
            if (size!=40 || size!=end-pos || !n || word(12)!=56 || word(16)!=1) return false;
            for (U32 i=20;i<40;i+=4) if (word(i)) return false;
            plan.count=n;
            return true;
        }
        if (n==BlitPlan::Limit) return false;
        Transfer op={};
        if (token==0x30002 && size==48) {
            // One contiguous 32-bit fill rectangle, no partial leading row.
            if (word(20)!=16384 || word(28)!=4 || word(32) || word(36) || !word(40) ||
                word(40)>4096 || !word(44) || word(44)>8 || (word(44)>1 && word(40)!=4096)) return false;
            op.fill=word(16);
            op.length=word(40)*word(44)*4;
            if (!resolve(word(12),word(24),op.length,true,op.dst)) return false;
        } else if (token==0x30003 && size==112) {
            // One linear source/destination pair. Other tiling and rectangle
            // layouts require a different stride calculation.
            for (U32 i=12;i<32;i+=4) if (word(i)) return false;
            for (U32 i=80;i<104;i+=4) if (word(i)) return false;
            const U32 width=word(104), height=word(108);
            if (!width || width>4096 || !height || height>32 || word(72)!=0x143 ||
                (word(76)>>16)!=1 || word(44)!=width || word(52)!=width ||
                word(60)!=width || word(68)!=width || word(48)!=height+1 || word(64)!=height+1) return false;
            op.length=width*height;
            if (!resolve(word(32),word(40),op.length,false,op.src) ||
                !resolve(word(36),word(56),op.length,true,op.dst) || op.src.id==op.dst.id) return false;
        } else return false;
        plan.ops[n++]=op;
        pos+=size;
    }
    return false;
}
} // namespace IntelGtConnection
