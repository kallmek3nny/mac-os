// Host-only golden tests for the production Tiger Lake BCS0 fill encoder.
#include <cstdio>
#include <cstring>
#include "IntelGtBlitter.hpp"
#include "IntelGtBlitABI.h"

static int checks=0;
static int failures=0;
static void checkTrue(bool ok,const char *what) {
    ++checks;
    if (!ok) { std::printf("FAIL: %s\n",what); ++failures; }
}
static void checkU32(unsigned int got,unsigned int want,const char *what) {
    ++checks;
    if (got!=want) {
        std::printf("FAIL: %s got=%08x want=%08x\n",what,got,want);
        ++failures;
    }
}

static void testAbi() {
    std::puts("1. fixed fill ABI");
    checkU32(IGGT_FILL32_SELECTOR,1u,"fill selector");
    checkU32(IGGT_FILL32_ABI_VERSION,1u,"fill ABI version");
    checkU32(IGGT_FILL32_MAX_BYTES,65536u,"fill ABI byte ceiling");
    checkTrue(sizeof(IgGtFill32Request)==5u*sizeof(unsigned int),"fill request stays pointer-free/fixed");
    checkTrue(sizeof(IgGtFill32Response)==IGGT_FILL32_MAX_BYTES,"fill response is exact fixed surface span");
}

static void testGoldenFill() {
    std::puts("2. exact fenced XY_COLOR_BLT image");
    unsigned int batch[16];
    for (auto &v:batch) v=0xdeadbeefu;
    const GTBlitSurface32 dst={0x00012000u,4096u,256u};
    checkTrue(gtEncodeFill32(batch,16,dst,64u,8u,0xaabbccddu,0x00013000u,0x12345678u),
          "golden fill accepted");
    const unsigned int want[16]={
        0x54300005u, // XY_COLOR_BLT + RGBA writes + 7-DW length
        0x03f00100u, // COLOR_COPY + 32bpp + pitch 256
        0x00000000u, // top-left 0,0
        0x00080040u, // bottom-right x=64,y=8
        0x00012000u,0x00000000u, // destination PPGTT address
        0xaabbccddu, // fill colour
        0x00000000u, // alignment NOOP
        0x13004002u, // MI_FLUSH_DW + post-sync STORE_DWORD + PPGTT
        0x00013000u,0x00000000u,0x12345678u,
        0x05000000u, // MI_BATCH_BUFFER_END
        0x00000000u,0x00000000u,0x00000000u
    };
    for (unsigned int i=0;i<16;++i) {
        char label[48];
        std::snprintf(label,sizeof(label),"golden dword %u",i);
        checkU32(batch[i],want[i],label);
    }
}

static void checkAtomicRefusal(const GTBlitSurface32 &dst,unsigned int width,
                                unsigned int height,unsigned int fence,
                                unsigned int sequence,unsigned int capacity,
                                const char *what) {
    unsigned int batch[16];
    for (auto &v:batch) v=0x5a5aa5a5u;
    unsigned int before[16];
    std::memcpy(before,batch,sizeof(batch));
    checkTrue(!gtEncodeFill32(batch,capacity,dst,width,height,0x11223344u,fence,sequence),what);
    checkTrue(std::memcmp(batch,before,sizeof(batch))==0,"refusal leaves batch untouched");
}

static void testRefusals() {
    std::puts("3. atomic refusal edges");
    const GTBlitSurface32 good={0x00012000u,4096u,256u};
    checkAtomicRefusal(good,64u,8u,0x00013004u,1u,16u,"unaligned fence refused");
    checkAtomicRefusal(good,64u,8u,0x00013000u,0u,16u,"zero sequence refused");
    checkAtomicRefusal(good,64u,8u,0x00012000u,1u,16u,"overlapping fence refused");
    checkAtomicRefusal(good,64u,8u,0x00013000u,1u,15u,"short batch refused");
    const GTBlitSurface32 shortDst={0x00012000u,1024u,256u};
    checkAtomicRefusal(shortDst,64u,8u,0x00013000u,1u,16u,"short destination refused");
    const GTBlitSurface32 badPitch={0x00012000u,4096u,252u};
    checkAtomicRefusal(badPitch,64u,8u,0x00013000u,1u,16u,"row wider than pitch refused");
    // The remaining guards in gtEncodeFill32 all run before the BLT image is
    // built, so each must refuse without touching the caller's batch.
    checkAtomicRefusal(good,0u,8u,0x00013000u,1u,16u,"zero width refused");
    checkAtomicRefusal(good,64u,0u,0x00013000u,1u,16u,"zero height refused");
    checkAtomicRefusal(good,16385u,8u,0x00013000u,1u,16u,"width over 16384 refused");
    checkAtomicRefusal(good,64u,16385u,0x00013000u,1u,16u,"height over 16384 refused");
    const GTBlitSurface32 oddAddress={0x00012002u,4096u,256u};
    checkAtomicRefusal(oddAddress,64u,8u,0x00013000u,1u,16u,"unaligned destination refused");
    const GTBlitSurface32 oddPitch={0x00012000u,4096u,258u};
    checkAtomicRefusal(oddPitch,64u,8u,0x00013000u,1u,16u,"unaligned pitch refused");
    // Eight 32 KiB rows fit in this span; only the pitch ceiling refuses.
    const GTBlitSurface32 widePitch={0x00100000u,0x00040000u,32768u};
    checkAtomicRefusal(widePitch,64u,8u,0x00013000u,1u,16u,"pitch over 32767 refused");
    const GTBlitSurface32 past4G={0xfffff000u,8192u,256u};
    checkAtomicRefusal(past4G,64u,8u,0x00013000u,1u,16u,"surface past 4 GiB refused");
    const GTBlitSurface32 abovePage={0x00012800u,4096u,256u};
    checkAtomicRefusal(abovePage,64u,8u,0x00012000u,1u,16u,"fence overlapping from below refused");
    checkTrue(!gtEncodeFill32(nullptr,16,good,64u,8u,0x11223344u,0x00013000u,1u),
              "null batch refused");
}

static void testFenceBoundary() {
    std::puts("4. half-open fence boundary");
    // A fence page ending exactly where the surface starts does not overlap it.
    const GTBlitSurface32 dst={0x00012000u,4096u,256u};
    unsigned int batch[16];
    for (auto &v:batch) v=0xdeadbeefu;
    checkTrue(gtEncodeFill32(batch,16,dst,64u,8u,0xaabbccddu,0x00011000u,1u),
              "fence ending at surface start accepted");
    checkU32(batch[9],0x00011000u,"abutting fence address encoded");
}

// 2026-12-03. The three properties the audit added to these encoders, each
// from bare literals: a rectangle is addressed by COORDINATES against an
// aligned base; a base that is not cacheline aligned is refused; and the two
// copy commands are distinct packets with distinct envelopes.
static void testCoordinatesAndEnvelopes() {
    std::puts("5. coordinates, cacheline bases and the two copy commands");
    unsigned int batch[16];
    for (auto &v:batch) v=0xdeadbeefu;
    auto untouched=[&batch]{ for (auto v:batch) if (v!=0xdeadbeefu) return false; return true; };

    // A 1920x1080 scanout window at the borrowed base, 7680 bytes per row.
    const GTBlitSurface32 scanout={0x00200000u,2025u*4096u,7680u};
    checkTrue(gtEncodeFill32(batch,16,scanout,128u,64u,0xffffffffu,0x00013000u,7u,37u,500u),
              "fill at (37,500) accepted against the window base");
    checkU32(batch[0],0x54300005u,"fill header unchanged");
    checkU32(batch[1],0x03f01e00u,"fill BR13: COLOR_COPY, 32bpp, pitch 7680");
    checkU32(batch[2],(500u<<16)|37u,"fill top-left is the rectangle's real (x,y)");
    checkU32(batch[3],((500u+64u)<<16)|(37u+128u),"fill bottom-right is exclusive");
    checkU32(batch[4],0x00200000u,"fill base is the window base, not a rebased pixel address");
    checkU32(batch[4]&63u,0u,"fill base is cacheline aligned for an x that is not a multiple of 16");
    for (auto &v:batch) v=0xdeadbeefu;

    const GTBlitSurface32 misaligned={0x00200000u+37u*4u,4096u,256u};
    checkTrue(!gtEncodeFill32(batch,16,misaligned,8u,8u,1u,0x00013000u,1u),
              "fill refuses a base that is dword- but not cacheline-aligned");
    checkTrue(!gtEncodeFill32(batch,16,scanout,128u,64u,1u,0x00013000u,1u,1920u-127u,0u),
              "fill refuses x + width past the row");
    checkTrue(!gtEncodeFill32(batch,16,scanout,128u,64u,1u,0x00013000u,1u,0u,1080u-63u),
              "fill refuses y + height past the surface");
    checkTrue(!gtEncodeFill32(batch,16,scanout,16u,16u,1u,0x00013000u,1u,32760u,0u),
              "fill refuses a right edge past the signed coordinate field");
    checkTrue(!gtEncodeFill32(batch,16,scanout,16u,16u,1u,0x00013000u,1u,0xfffffff0u,0u),
              "fill x + width cannot wrap");
    checkTrue(untouched(),"every fill refusal leaves the batch untouched");
    checkTrue(gtEncodeFill32(batch,16,scanout,1u,1u,1u,0x00013000u,1u,1919u,1079u),
              "fill of the last pixel accepted");
    for (auto &v:batch) v=0xdeadbeefu;

    // The legacy copy: staging page to the window at (5,7), source pitch 52.
    const GTBlitSurface32 staging={0x00011000u,4096u,52u};
    checkTrue(gtEncodeCopy32(batch,16,staging,scanout,13u,7u,0x00013000u,9u,5u,7u),
              "legacy copy with an odd pitch and unaligned x accepted");
    checkU32(batch[0],0x54F00008u,"XY_SRC_COPY_BLT: client 2, opcode 0x53, RGBA writes, length 8");
    checkU32(batch[1],0x03CC1e00u,"BR13: SRC_COPY rop, 32bpp, destination pitch 7680");
    checkU32(batch[2],(7u<<16)|5u,"destination top-left");
    checkU32(batch[3],((7u+7u)<<16)|(5u+13u),"destination bottom-right");
    checkU32(batch[4],0x00200000u,"destination base");
    checkU32(batch[5],0u,"destination base high");
    checkU32(batch[6],0u,"source origin");
    checkU32(batch[7],52u,"source pitch, not an OWord multiple");
    checkU32(batch[8],0x00011000u,"source base");
    checkU32(batch[9],0u,"source base high");
    checkU32(batch[10],0x13004002u,"fence: MI_FLUSH_DW, 4 dwords, post-sync store");
    checkU32(batch[11],0x00013000u,"fence address");
    checkU32(batch[12],0u,"fence address high");
    checkU32(batch[13],9u,"fence value");
    checkU32(batch[14],0x05000000u,"MI_BATCH_BUFFER_END");
    checkU32(batch[15],0u,"MI_NOOP pad");
    for (auto &v:batch) v=0xdeadbeefu;
    const GTBlitSurface32 tiny={0x00011000u,4096u,4u}, tinyDst={0x00012000u,4096u,4u};
    checkTrue(gtEncodeCopy32(batch,16,tiny,tinyDst,1u,1u,0x00013000u,1u),
              "the tool's first self-test case (1x1, pitch 4) is inside the legacy envelope");
    checkU32(batch[0],0x54F00008u,"and it is the legacy command");
    for (auto &v:batch) v=0xdeadbeefu;
    const GTBlitSurface32 oddBase={0x00011004u,4092u,52u};
    checkTrue(!gtEncodeCopy32(batch,16,oddBase,scanout,13u,7u,0x00013000u,9u),
              "legacy copy refuses an unaligned source base");
    const GTBlitSurface32 oddDst={0x00200004u,4096u,256u};
    checkTrue(!gtEncodeCopy32(batch,16,staging,oddDst,13u,7u,0x00013000u,9u),
              "legacy copy refuses an unaligned destination base");
    checkTrue(!gtEncodeCopy32(batch,16,staging,scanout,13u,7u,0x00013000u,9u,1920u-12u,0u),
              "legacy copy refuses a destination past the row");
    checkTrue(!gtEncodeCopy32(batch,16,staging,scanout,13u,7u,0x00013000u,0u),
              "legacy copy refuses sequence zero");
    checkTrue(untouched(),"every legacy copy refusal leaves the batch untouched");

    // The fast copy: only inside its documented linear envelope.
    const GTBlitSurface32 src={0x00011000u,4096u,128u}, dst={0x00012000u,4096u,128u};
    checkTrue(gtEncodeFastCopy32(batch,16,src,dst,32u,32u,0x00013000u,0x47544350u),
              "the boot self-test geometry is inside the fast-copy envelope");
    const unsigned int boot[16]={
        0x50800008u, // GEN9_XY_FAST_COPY_BLT, linear, 10 dwords
        0x03000080u, // 32bpp, destination pitch 128
        0x00000000u,0x00200020u,
        0x00012000u,0x00000000u,
        0x00000000u,0x00000080u,
        0x00011000u,0x00000000u,
        0x13004002u,0x00013000u,0x00000000u,0x47544350u,
        0x05000000u,0x00000000u
    };
    for (unsigned int i=0;i<16;++i) {
        char label[64];
        std::snprintf(label,sizeof(label),"boot self-test batch dword %u is byte-identical",i);
        checkU32(batch[i],boot[i],label);
    }
    for (auto &v:batch) v=0xdeadbeefu;
    checkTrue(!gtEncodeFastCopy32(batch,16,tiny,tinyDst,1u,1u,0x00013000u,1u),
              "fast copy refuses pitch 4 (not an OWord multiple)");
    const GTBlitSurface32 pitch52s={0x00011000u,4096u,52u}, pitch52d={0x00012000u,4096u,52u};
    checkTrue(!gtEncodeFastCopy32(batch,16,pitch52s,pitch52d,13u,7u,0x00013000u,1u),
              "fast copy refuses pitch 52");
    const GTBlitSurface32 srcOk={0x00011000u,4096u,128u}, dstBad={0x00012000u,4096u,52u};
    checkTrue(!gtEncodeFastCopy32(batch,16,srcOk,dstBad,13u,7u,0x00013000u,1u),
              "fast copy checks the destination pitch as well as the source's");
    const GTBlitSurface32 srcOff={0x00011010u,4080u,128u};
    checkTrue(!gtEncodeFastCopy32(batch,16,srcOff,dst,8u,8u,0x00013000u,1u),
              "fast copy refuses a 16-byte-aligned but not cacheline-aligned base");
    checkTrue(untouched(),"every fast copy refusal leaves the batch untouched");

    // The IRQ variant is the fast copy with MI_USER_INTERRUPT before the end.
    checkTrue(gtEncodeFastCopy32Irq(batch,16,src,dst,32u,32u,0x00013000u,5u),"IRQ fast copy accepted");
    checkU32(batch[0],0x50800008u,"IRQ variant is still the fast copy");
    checkU32(batch[14],0x01000000u,"MI_USER_INTERRUPT follows the fence");
    checkU32(batch[15],0x05000000u,"MI_BATCH_BUFFER_END follows the interrupt");
    for (auto &v:batch) v=0xdeadbeefu;
    checkTrue(!gtEncodeFastCopy32Irq(batch,16,tiny,tinyDst,1u,1u,0x00013000u,1u),
              "IRQ variant inherits the envelope");
    checkTrue(untouched(),"IRQ refusal leaves the batch untouched");
}

int main() {
    testAbi();
    testGoldenFill();
    testRefusals();
    testFenceBoundary();
    testCoordinatesAndEnvelopes();
    std::printf("\n%d checks, %d failures\n",checks,failures);
    return failures ? 1 : 0;
}
