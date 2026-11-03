// Host tests for NVPushbuffer.hpp. No IOKit, GPU, MMIO, channel allocation or
// submission required: every check reads caller-owned words only.
#include <cstdio>
#include <cstring>
#include "NVPushbuffer.hpp"

static int gChecks=0,gFailures=0;
static void check(const char *label,bool ok){++gChecks;if(!ok){++gFailures;std::printf("  FAIL %s\n",label);}}
static void checkU32(const char *label,NVPbU32 got,NVPbU32 want){++gChecks;if(got!=want){++gFailures;std::printf("  FAIL %s: got 0x%08X want 0x%08X\n",label,got,want);}}
static void checkU64(const char *label,NVPbU64 got,NVPbU64 want){++gChecks;if(got!=want){++gFailures;std::printf("  FAIL %s: got 0x%016llX want 0x%016llX\n",label,got,want);}}
static void checkCase(const char *name,const char *what,bool ok){char label[160];std::snprintf(label,sizeof(label),"%s: %s",name,what);check(label,ok);}
static void checkCaseU32(const char *name,const char *what,NVPbU32 got,NVPbU32 want){char label[160];std::snprintf(label,sizeof(label),"%s: %s",name,what);checkU32(label,got,want);}

static const NVPbU32 kTestWords=64u;
static const NVPbU32 kSentinelBase=0xa5a50000u;
static const NVPbU64 kVaTop49=0x2000000000000ull;
static NVPbU32 gBuf[kTestWords];

static void freshStream(NVPbStream *s,NVPbU32 capacity)
{
    for(NVPbU32 i=0;i<kTestWords;++i)gBuf[i]=kSentinelBase+i;
    nvPbStreamInit(s,gBuf,capacity);
}
static bool untouchedFrom(NVPbU32 first)
{
    for(NVPbU32 i=first;i<kTestWords;++i)if(gBuf[i]!=kSentinelBase+i)return false;
    return true;
}
static bool sameWords(const NVPbU32 *a,const NVPbU32 *b,NVPbU32 n){return std::memcmp(a,b,sizeof(NVPbU32)*n)==0;}
static void checkWords(const char *label,const NVPbU32 *got,const NVPbU32 *want,NVPbU32 n)
{
    for(NVPbU32 i=0;i<n;++i){
        ++gChecks;
        if(got[i]!=want[i]){++gFailures;std::printf("  FAIL %s word %u: got 0x%08X want 0x%08X\n",label,i,got[i],want[i]);}
    }
}

static void testSourceBackedConstants(void)
{
    std::printf("\n1. source-backed C56F/C7B5 constants\n");
    checkU32("AMPERE_CHANNEL_GPFIFO_A class",NV_PB_CLASS_AMPERE_CHANNEL_GPFIFO_A,0x0000c56fu);
    checkU32("AMPERE_DMA_COPY_B class",NV_PB_CLASS_AMPERE_DMA_COPY_B,0x0000c7b5u);
    checkU32("SEC_OP INC_METHOD",NV_PB_SEC_OP_INC_METHOD,1u);
    checkU32("SEC_OP NON_INC_METHOD",NV_PB_SEC_OP_NON_INC_METHOD,3u);
    checkU32("SEC_OP IMMD_DATA_METHOD",NV_PB_SEC_OP_IMMD_DATA_METHOD,4u);
    checkU32("SEC_OP ONE_INC",NV_PB_SEC_OP_ONE_INC,5u);
    checkU32("SEC_OP END_PB_SEGMENT",NV_PB_SEC_OP_END_PB_SEGMENT,7u);
    checkU32("GP entry size",NV_PB_GP_ENTRY_SIZE,8u);
    checkU32("LAUNCH_DMA",NV_PB_C7B5_LAUNCH_DMA,0x300u);
    checkU32("OFFSET_IN_UPPER",NV_PB_C7B5_OFFSET_IN_UPPER,0x400u);
    checkU32("OFFSET_IN_LOWER",NV_PB_C7B5_OFFSET_IN_LOWER,0x404u);
    checkU32("OFFSET_OUT_UPPER",NV_PB_C7B5_OFFSET_OUT_UPPER,0x408u);
    checkU32("OFFSET_OUT_LOWER",NV_PB_C7B5_OFFSET_OUT_LOWER,0x40cu);
    checkU32("LINE_LENGTH_IN",NV_PB_C7B5_LINE_LENGTH_IN,0x418u);
    checkU32("SET_REMAP_CONST_B",NV_PB_C7B5_SET_REMAP_CONST_B,0x704u);
    checkU32("SET_REMAP_COMPONENTS",NV_PB_C7B5_SET_REMAP_COMPONENTS,0x708u);
    checkU32("DATA_TRANSFER_TYPE PIPELINED",NV_PB_C7B5_LAUNCH_PIPELINED,0x1u);
    checkU32("DATA_TRANSFER_TYPE NON_PIPELINED",NV_PB_C7B5_LAUNCH_NON_PIPELINED,0x2u);
    checkU32("FLUSH_ENABLE TRUE",NV_PB_C7B5_LAUNCH_FLUSH_ENABLE,0x4u);
    checkU32("SRC_MEMORY_LAYOUT PITCH",NV_PB_C7B5_LAUNCH_SRC_PITCH,0x80u);
    checkU32("DST_MEMORY_LAYOUT PITCH",NV_PB_C7B5_LAUNCH_DST_PITCH,0x100u);
    checkU32("REMAP_ENABLE TRUE",NV_PB_C7B5_LAUNCH_REMAP_ENABLE,0x400u);
    checkU32("DISABLE_PLC TRUE",NV_PB_C7B5_LAUNCH_DISABLE_PLC,0x04000000u);
    checkU32("REMAP DST_X CONST_B",NV_PB_C7B5_REMAP_DST_X_CONST_B,0x5u);
    checkU32("REMAP COMPONENT_SIZE FOUR",NV_PB_C7B5_REMAP_COMPONENT_SIZE_FOUR,0x30000u);
    checkU64("C7B5 49-bit source VA",NV_PB_C7B5_SRC_VA_LIMIT,kVaTop49);
    checkU64("C7B5 49-bit dest VA",NV_PB_C7B5_DST_VA_LIMIT,kVaTop49);
    checkU64("GP 40-bit pushbuffer VA",NV_PB_GP_VA_LIMIT,0x10000000000ull);
}

static void testMethodHeaders(void)
{
    std::printf("\n2. method headers: increasing, non-increasing, increment-once, immediate\n");
    NVPbStream s;
    freshStream(&s,16u);
    const NVPbU32 a[2]={0x11111111u,0x22222222u};
    const NVPbU32 b[3]={0x33333333u,0x44444444u,0x55555555u};
    const NVPbU32 c[2]={0x66666666u,0x77777777u};
    checkU32("INC push",nvPbPushInc(&s,4u,0x0400u,a,2u),NV_PB_OK);
    checkU32("NON_INC push",nvPbPushNonInc(&s,2u,0x040cu,b,3u),NV_PB_OK);
    checkU32("ONE_INC push",nvPbPushOneInc(&s,1u,0x0400u,c,2u),NV_PB_OK);
    checkU32("IMMD push",nvPbPushImmd(&s,3u,0x0080u,0x0abcu),NV_PB_OK);
    checkU32("END_PB_SEGMENT push",nvPbPushEndSegment(&s),NV_PB_OK);
    const NVPbU32 want[12]={
        0x20028100u,0x11111111u,0x22222222u,
        0x60034103u,0x33333333u,0x44444444u,0x55555555u,
        0xa0022100u,0x66666666u,0x77777777u,
        0x8abc6020u,
        0xe0000000u
    };
    checkU32("words used",s.used,12u);
    checkU32("stream status",s.status,NV_PB_OK);
    checkWords("header stream",gBuf,want,12u);
    check("nothing past used",untouchedFrom(12u));
    checkU32("field maxima",nvPbHeader(NV_PB_SEC_OP_INC_METHOD,7u,0x3ffcu,0x1fffu),0x3fffefffu);
}

struct NVPbMethodCase {
    const char *label;
    NVPbU32 secOp;
    NVPbU32 subch;
    NVPbU32 byteAddr;
    bool    nullData;
    NVPbU32 count;
    NVPbU32 want;
};

static void testMethodRefusals(void)
{
    std::printf("\n3. method refusals write nothing and stick; boundary controls pass\n");
    static const NVPbU32 kData[4]={0x01010101u,0x02020202u,0x03030303u,0x04040404u};
    static const NVPbMethodCase kCases[]={
        {"subchannel 8",            NV_PB_SEC_OP_INC_METHOD,    8u,0x0300u,false,1u,     NV_PB_BAD_SUBCHANNEL},
        {"unaligned method",        NV_PB_SEC_OP_INC_METHOD,    0u,0x0302u,false,1u,     NV_PB_BAD_METHOD_ADDRESS},
        {"method past 0x3FFC",      NV_PB_SEC_OP_INC_METHOD,    0u,0x4000u,false,1u,     NV_PB_BAD_METHOD_ADDRESS},
        {"count 0",                 NV_PB_SEC_OP_INC_METHOD,    0u,0x0300u,false,0u,     NV_PB_BAD_COUNT},
        {"count 0x2000",            NV_PB_SEC_OP_NON_INC_METHOD,0u,0x0300u,false,0x2000u,NV_PB_BAD_COUNT},
        {"null data",               NV_PB_SEC_OP_INC_METHOD,    0u,0x0300u,true, 1u,     NV_PB_NULL_INPUT},
        {"INC steps past window",   NV_PB_SEC_OP_INC_METHOD,    0u,0x3ffcu,false,2u,     NV_PB_BAD_METHOD_ADDRESS},
        {"ONE_INC steps past",      NV_PB_SEC_OP_ONE_INC,       0u,0x3ffcu,false,2u,     NV_PB_BAD_METHOD_ADDRESS},
        {"subchannel beats count",  NV_PB_SEC_OP_INC_METHOD,    9u,0x0300u,false,0u,     NV_PB_BAD_SUBCHANNEL},
        {"address beats null data", NV_PB_SEC_OP_INC_METHOD,    0u,0x0301u,true, 1u,     NV_PB_BAD_METHOD_ADDRESS},
        {"INC ends at 0x3FFC",      NV_PB_SEC_OP_INC_METHOD,    0u,0x3ff8u,false,2u,     NV_PB_OK},
        {"NON_INC repeats 0x3FFC",  NV_PB_SEC_OP_NON_INC_METHOD,0u,0x3ffcu,false,4u,     NV_PB_OK},
        {"ONE_INC ends at 0x3FFC",  NV_PB_SEC_OP_ONE_INC,       0u,0x3ff8u,false,4u,     NV_PB_OK},
        {"ONE_INC single at 0x3FFC",NV_PB_SEC_OP_ONE_INC,       0u,0x3ffcu,false,1u,     NV_PB_OK},
        {"subchannel 7",            NV_PB_SEC_OP_INC_METHOD,    7u,0x0300u,false,1u,     NV_PB_OK},
    };
    const NVPbU32 n=(NVPbU32)(sizeof(kCases)/sizeof(kCases[0]));
    for(NVPbU32 i=0;i<n;++i){
        const NVPbMethodCase &c=kCases[i];
        NVPbStream s;
        freshStream(&s,16u);
        const NVPbU32 got=nvPbPushMethods(&s,c.secOp,c.subch,c.byteAddr,c.nullData?nullptr:kData,c.count);
        checkCaseU32(c.label,"status",got,c.want);
        if(c.want==NV_PB_OK){
            checkCaseU32(c.label,"run length",s.used,c.count+1u);
            checkCaseU32(c.label,"header",gBuf[0],nvPbHeader(c.secOp,c.subch,c.byteAddr,c.count));
            checkCase(c.label,"data copied",sameWords(gBuf+1,kData,c.count));
            checkCase(c.label,"nothing past run",untouchedFrom(c.count+1u));
        }else{
            checkCaseU32(c.label,"failure is sticky",s.status,c.want);
            checkCaseU32(c.label,"no word written",s.used,0u);
            checkCase(c.label,"buffer untouched",untouchedFrom(0u));
            checkCaseU32(c.label,"later valid push reports first failure",nvPbPushImmd(&s,0u,0x0100u,1u),c.want);
            checkCase(c.label,"later push writes nothing",untouchedFrom(0u)&&s.used==0u);
        }
    }
}

static void testImmediateCapacityAndNull(void)
{
    std::printf("\n4. immediate range, capacity and null streams\n");
    NVPbStream s;
    freshStream(&s,4u);
    checkU32("IMMD 0x1FFF accepted",nvPbPushImmd(&s,0u,0x0000u,0x1fffu),NV_PB_OK);
    checkU32("IMMD max header",gBuf[0],0x9fff0000u);
    freshStream(&s,4u);
    checkU32("IMMD 0x2000 refused",nvPbPushImmd(&s,0u,0x0000u,0x2000u),NV_PB_BAD_IMMEDIATE);
    check("IMMD refusal untouched",untouchedFrom(0u)&&s.used==0u);
    freshStream(&s,4u);
    checkU32("IMMD subchannel 8",nvPbPushImmd(&s,8u,0x0000u,1u),NV_PB_BAD_SUBCHANNEL);
    freshStream(&s,4u);
    checkU32("IMMD unaligned method",nvPbPushImmd(&s,0u,0x0002u,1u),NV_PB_BAD_METHOD_ADDRESS);

    const NVPbU32 two[2]={0xdeadbeefu,0xfeedfaceu};
    freshStream(&s,2u);
    checkU32("INC of 2 needs 3 words",nvPbPushInc(&s,0u,0x0300u,two,2u),NV_PB_CAPACITY);
    check("capacity refusal untouched",untouchedFrom(0u)&&s.used==0u);
    checkU32("capacity is sticky",nvPbPushEndSegment(&s),NV_PB_CAPACITY);
    freshStream(&s,3u);
    checkU32("INC of 2 fits 3 words",nvPbPushInc(&s,0u,0x0300u,two,2u),NV_PB_OK);
    checkU32("full stream refuses END",nvPbPushEndSegment(&s),NV_PB_CAPACITY);
    checkU32("full stream keeps used",s.used,3u);
    check("nothing past capacity",untouchedFrom(3u));
    freshStream(&s,0u);
    checkU32("zero capacity refuses IMMD",nvPbPushImmd(&s,0u,0x0000u,0u),NV_PB_CAPACITY);

    checkU32("null stream INC",nvPbPushInc(nullptr,0u,0x0300u,two,1u),NV_PB_NULL_OUTPUT);
    checkU32("null stream IMMD",nvPbPushImmd(nullptr,0u,0x0300u,1u),NV_PB_NULL_OUTPUT);
    checkU32("null stream END",nvPbPushEndSegment(nullptr),NV_PB_NULL_OUTPUT);
    checkU32("null stream init",nvPbStreamInit(nullptr,gBuf,4u),NV_PB_NULL_OUTPUT);
    NVPbStream n;
    checkU32("null words init",nvPbStreamInit(&n,nullptr,8u),NV_PB_NULL_OUTPUT);
    checkU32("null words capacity",n.capacity,0u);
    checkU32("null words push",nvPbPushImmd(&n,0u,0x0300u,1u),NV_PB_NULL_OUTPUT);

    static NVPbU32 big[0x2000u];
    static const NVPbU32 bigData[0x1fffu]={};
    NVPbStream b;
    nvPbStreamInit(&b,big,0x1fffu);
    checkU32("max count needs 0x2000 words",nvPbPushNonInc(&b,0u,0x0300u,bigData,0x1fffu),NV_PB_CAPACITY);
    nvPbStreamInit(&b,big,0x2000u);
    checkU32("max count accepted",nvPbPushNonInc(&b,0u,0x0300u,bigData,0x1fffu),NV_PB_OK);
    checkU32("max count header",big[0],0x7fff00c0u);
    checkU32("max count used",b.used,0x2000u);
}

struct NVPbGpCase {
    const char *label;
    NVPbU64 va;
    NVPbU32 lengthWords;
    NVPbU32 want;
};

static void testGpEntries(void)
{
    std::printf("\n5. GP entries\n");
    NVPbGpEntry e={0u,0u};
    checkU32("entry encodes",nvPbEncodeGpEntry(0x00000012345678a0ull,12u,false,&e),NV_PB_OK);
    checkU32("ENTRY0 GET = VA[31:2]",e.entry0,0x345678a0u);
    checkU32("ENTRY1 GET_HI and LENGTH",e.entry1,0x00003012u);
    checkU32("sync entry encodes",nvPbEncodeGpEntry(0x00000012345678a0ull,12u,true,&e),NV_PB_OK);
    checkU32("ENTRY1 SYNC WAIT",e.entry1,0x80003012u);
    checkU32("last word below 40 bits",nvPbEncodeGpEntry(NV_PB_GP_VA_LIMIT-4ull,1u,false,&e),NV_PB_OK);
    checkU32("top ENTRY0",e.entry0,0xfffffffcu);
    checkU32("top ENTRY1",e.entry1,0x000004ffu);
    checkU32("max LENGTH",nvPbEncodeGpEntry(0x1000ull,NV_PB_GP_LENGTH_MAX,true,&e),NV_PB_OK);
    checkU32("max LENGTH ENTRY1",e.entry1,0xfffffc00u);

    static const NVPbGpCase kCases[]={
        {"zero VA",                     0ull,                    4u,       NV_PB_ZERO_ADDRESS},
        {"unaligned VA",                0x1002ull,               4u,       NV_PB_UNALIGNED},
        {"zero length (control entry)", 0x1000ull,               0u,       NV_PB_ZERO_LENGTH},
        {"LENGTH past 21 bits",         0x1000ull,               0x200000u,NV_PB_RANGE},
        {"VA at 40-bit limit",          NV_PB_GP_VA_LIMIT,       1u,       NV_PB_RANGE},
        {"run crosses 40-bit limit",    NV_PB_GP_VA_LIMIT-4ull,  2u,       NV_PB_RANGE},
        {"unaligned beats zero length", 0x1001ull,               0u,       NV_PB_UNALIGNED},
    };
    const NVPbU32 n=(NVPbU32)(sizeof(kCases)/sizeof(kCases[0]));
    for(NVPbU32 i=0;i<n;++i){
        const NVPbGpCase &c=kCases[i];
        NVPbGpEntry out={0xdeadbeefu,0xdeadbeefu};
        checkCaseU32(c.label,"status",nvPbEncodeGpEntry(c.va,c.lengthWords,true,&out),c.want);
        checkCase(c.label,"refusal zeroes the entry",out.entry0==0u&&out.entry1==0u);
    }
    checkU32("null entry",nvPbEncodeGpEntry(0x1000ull,4u,false,nullptr),NV_PB_NULL_OUTPUT);
}

static void testCopyExact(void)
{
    std::printf("\n6. one linear copy: exact C7B5 method stream\n");
    NVPbStream s;
    freshStream(&s,kTestWords);
    const NVPbCopyRequest r={0x0000123456789abcull,0x0000001234500000ull,0x2000ull,4u};
    NVPbU32 launches=99u;
    checkU32("copy encodes",nvPbEncodeCopy(&s,&r,&launches),NV_PB_OK);
    checkU32("one launch",launches,1u);
    checkU32("nine words",s.used,9u);
    const NVPbU32 want[9]={
        0x20048100u,0x00001234u,0x56789abcu,0x00000012u,0x34500000u,
        0x20018106u,0x00002000u,
        0x200180c0u,0x04000186u
    };
    checkWords("copy stream",gBuf,want,9u);
    check("nothing past the copy",untouchedFrom(9u));
    checkU64("word count matches stream",nvPbCopyWordCount(r.byteCount),(NVPbU64)s.used);
    check("copy launch leaves REMAP off",(gBuf[8]&NV_PB_C7B5_LAUNCH_REMAP_ENABLE)==0u);
    check("copy launch is VIRTUAL on both sides",(gBuf[8]&0x00003000u)==0u);
    check("copy launch has no semaphore or interrupt",(gBuf[8]&0x00000078u)==0u);

    // Comparator controls: the true stream matches, and one flipped bit in
    // any word does not.
    check("comparator accepts the true stream",sameWords(gBuf,want,9u));
    for(NVPbU32 i=0;i<9u;++i){
        NVPbU32 mutated[9];
        std::memcpy(mutated,want,sizeof(mutated));
        mutated[i]^=1u<<i;
        check("comparator sees a one-bit mutation",!sameWords(gBuf,mutated,9u));
    }
}

static void testCopySplit(void)
{
    std::printf("\n7. linear copy splits at 0xFFFFFFFF bytes\n");
    checkU64("0 bytes, 0 launches",nvPbCopyLaunchCount(0u),0u);
    checkU64("0 bytes, 0 words",nvPbCopyWordCount(0u),0u);
    checkU64("0xFFFFFFFF bytes, 1 launch",nvPbCopyLaunchCount(0xffffffffull),1u);
    checkU64("2^32 bytes, 2 launches",nvPbCopyLaunchCount(0x100000000ull),2u);
    checkU64("2*0xFFFFFFFF bytes, 2 launches",nvPbCopyLaunchCount(0x1fffffffeull),2u);
    checkU64("2*0xFFFFFFFF+1 bytes, 3 launches",nvPbCopyLaunchCount(0x1ffffffffull),3u);
    checkU64("3 launches, 27 words",nvPbCopyWordCount(0x1ffffffffull),27u);

    NVPbStream s;
    freshStream(&s,kTestWords);
    const NVPbCopyRequest r={0x0000000000010000ull,0x0000000200000000ull,0x100000000ull,0u};
    NVPbU32 launches=0u;
    checkU32("2^32-byte copy encodes",nvPbEncodeCopy(&s,&r,&launches),NV_PB_OK);
    checkU32("two launches",launches,2u);
    checkU32("eighteen words",s.used,18u);
    const NVPbU32 want[18]={
        0x20040100u,0x00000000u,0x00010000u,0x00000002u,0x00000000u,
        0x20010106u,0xffffffffu,
        0x200100c0u,0x04000182u,
        0x20040100u,0x00000001u,0x0000ffffu,0x00000002u,0xffffffffu,
        0x20010106u,0x00000001u,
        0x200100c0u,0x04000185u
    };
    checkWords("split stream",gBuf,want,18u);
    check("nothing past the split",untouchedFrom(18u));
    checkU32("first launch NON_PIPELINED",gBuf[8]&0x3u,NV_PB_C7B5_LAUNCH_NON_PIPELINED);
    checkU32("first launch does not flush",gBuf[8]&NV_PB_C7B5_LAUNCH_FLUSH_ENABLE,0u);
    checkU32("second launch PIPELINED",gBuf[17]&0x3u,NV_PB_C7B5_LAUNCH_PIPELINED);
    checkU32("last launch flushes",gBuf[17]&NV_PB_C7B5_LAUNCH_FLUSH_ENABLE,NV_PB_C7B5_LAUNCH_FLUSH_ENABLE);
}

struct NVPbCopyCase {
    const char *label;
    NVPbU64 srcVa;
    NVPbU64 dstVa;
    NVPbU64 byteCount;
    NVPbU32 ceSubchannel;
    NVPbU32 want;
};

static void testCopyAddressEdges(void)
{
    std::printf("\n8. linear copy refusals and 49-bit address edges\n");
    static const NVPbCopyCase kCases[]={
        {"zero bytes",                   0x1000ull,         0x2000ull,         0ull,     0u,NV_PB_ZERO_LENGTH},
        {"zero source",                  0ull,              0x2000ull,         4ull,     0u,NV_PB_ZERO_ADDRESS},
        {"zero dest",                    0x1000ull,         0ull,              4ull,     0u,NV_PB_ZERO_ADDRESS},
        {"subchannel 8",                 0x1000ull,         0x2000ull,         4ull,     8u,NV_PB_BAD_SUBCHANNEL},
        {"source at 2^49",               kVaTop49,          0x2000ull,         4ull,     0u,NV_PB_RANGE},
        {"dest at 2^49",                 0x1000ull,         kVaTop49,          4ull,     0u,NV_PB_RANGE},
        {"source run crosses 2^49",      kVaTop49-0x1000ull,0x2000ull,         0x1001ull,0u,NV_PB_RANGE},
        {"dest run crosses 2^49",        0x1000ull,         kVaTop49-0x1000ull,0x1001ull,0u,NV_PB_RANGE},
        {"subchannel beats zero bytes",  0x1000ull,         0x2000ull,         0ull,     9u,NV_PB_BAD_SUBCHANNEL},
        {"zero bytes beats zero source", 0ull,              0x2000ull,         0ull,     0u,NV_PB_ZERO_LENGTH},
        {"zero address beats range",     0ull,              kVaTop49,          4ull,     0u,NV_PB_ZERO_ADDRESS},
        {"last source page",             kVaTop49-0x1000ull,0x2000ull,         0x1000ull,0u,NV_PB_OK},
        {"last dest page",               0x1000ull,         kVaTop49-0x1000ull,0x1000ull,0u,NV_PB_OK},
        {"byte-granular addresses",      0x1001ull,         0x2003ull,         3ull,     7u,NV_PB_OK},
    };
    const NVPbU32 n=(NVPbU32)(sizeof(kCases)/sizeof(kCases[0]));
    for(NVPbU32 i=0;i<n;++i){
        const NVPbCopyCase &c=kCases[i];
        const NVPbCopyRequest r={c.srcVa,c.dstVa,c.byteCount,c.ceSubchannel};
        NVPbStream s;
        freshStream(&s,kTestWords);
        NVPbU32 launches=77u;
        checkCaseU32(c.label,"status",nvPbEncodeCopy(&s,&r,&launches),c.want);
        if(c.want==NV_PB_OK){
            checkCaseU32(c.label,"one launch",launches,1u);
            checkCaseU32(c.label,"nine words",s.used,9u);
            checkCaseU32(c.label,"source upper",gBuf[1],(NVPbU32)(c.srcVa>>32));
            checkCaseU32(c.label,"source lower",gBuf[2],(NVPbU32)c.srcVa);
            checkCaseU32(c.label,"dest upper",gBuf[3],(NVPbU32)(c.dstVa>>32));
            checkCaseU32(c.label,"dest lower",gBuf[4],(NVPbU32)c.dstVa);
            checkCaseU32(c.label,"LINE_LENGTH_IN bytes",gBuf[6],(NVPbU32)c.byteCount);
        }else{
            checkCaseU32(c.label,"failure is sticky",s.status,c.want);
            checkCaseU32(c.label,"launches reset",launches,0u);
            checkCase(c.label,"nothing written",untouchedFrom(0u)&&s.used==0u);
        }
    }
    NVPbStream s;
    freshStream(&s,kTestWords);
    const NVPbCopyRequest top={kVaTop49-0x1000ull,0x2000ull,0x1000ull,0u};
    checkU32("top source copy",nvPbEncodeCopy(&s,&top,nullptr),NV_PB_OK);
    checkU32("source upper keeps all 17 bits",gBuf[1],0x0001ffffu);
}

static void testCopyCapacityAndSticky(void)
{
    std::printf("\n9. linear copy capacity, sticky failure and null pointers\n");
    NVPbStream s;
    NVPbU32 launches=55u;
    const NVPbCopyRequest one={0x1000ull,0x2000ull,0x40ull,0u};
    freshStream(&s,8u);
    checkU32("8 words for a 9-word copy",nvPbEncodeCopy(&s,&one,&launches),NV_PB_CAPACITY);
    check("capacity writes nothing",untouchedFrom(0u)&&s.used==0u);
    checkU32("capacity resets launches",launches,0u);
    freshStream(&s,9u);
    checkU32("exactly 9 words",nvPbEncodeCopy(&s,&one,nullptr),NV_PB_OK);
    checkU32("exact fit used",s.used,9u);

    const NVPbCopyRequest two={0x1000ull,0x2000ull,0x100000000ull,0u};
    freshStream(&s,17u);
    launches=55u;
    checkU32("17 words for an 18-word split",nvPbEncodeCopy(&s,&two,&launches),NV_PB_CAPACITY);
    check("split is all-or-nothing",untouchedFrom(0u)&&s.used==0u);
    checkU32("split refusal resets launches",launches,0u);

    const NVPbCopyRequest bad={0x1000ull,0x2000ull,0x40ull,8u};
    freshStream(&s,kTestWords);
    checkU32("bad request fails the stream",nvPbEncodeCopy(&s,&bad,nullptr),NV_PB_BAD_SUBCHANNEL);
    launches=55u;
    checkU32("valid copy after failure reports it",nvPbEncodeCopy(&s,&one,&launches),NV_PB_BAD_SUBCHANNEL);
    check("sticky failure writes nothing",untouchedFrom(0u)&&s.used==0u);
    checkU32("sticky failure resets launches",launches,0u);

    launches=55u;
    checkU32("null stream",nvPbEncodeCopy(nullptr,&one,&launches),NV_PB_NULL_OUTPUT);
    checkU32("null stream resets launches",launches,0u);
    freshStream(&s,kTestWords);
    checkU32("null request",nvPbEncodeCopy(&s,nullptr,nullptr),NV_PB_NULL_INPUT);
    checkU32("null request sticks",s.status,NV_PB_NULL_INPUT);

    freshStream(&s,kTestWords);
    checkU32("IMMD before copy",nvPbPushImmd(&s,0u,0x0100u,1u),NV_PB_OK);
    checkU32("copy appends",nvPbEncodeCopy(&s,&one,nullptr),NV_PB_OK);
    checkU32("appended used",s.used,10u);
    checkU32("appended copy header",gBuf[1],0x20040100u);
}

struct NVPbFillCase {
    const char *label;
    NVPbU64 dstVa;
    NVPbU64 elementCount;
    NVPbU32 elementSize;
    NVPbU32 value;
    NVPbU32 ceSubchannel;
    NVPbU32 want;
};

static void testFill(void)
{
    std::printf("\n10. one fill: exact C7B5 remap stream, split and refusals\n");
    NVPbStream s;
    freshStream(&s,kTestWords);
    const NVPbFillRequest f4={0x0000001234500000ull,0x1000ull,4u,0xcafef00du,4u};
    NVPbU32 launches=0u;
    checkU32("4-byte fill encodes",nvPbEncodeFill(&s,&f4,&launches),NV_PB_OK);
    checkU32("one fill launch",launches,1u);
    checkU32("ten words",s.used,10u);
    const NVPbU32 want4[10]={
        0x200281c1u,0xcafef00du,0x00030005u,
        0x20028102u,0x00000012u,0x34500000u,
        0x20018106u,0x00001000u,
        0x200180c0u,0x04000586u
    };
    checkWords("4-byte fill stream",gBuf,want4,10u);
    check("nothing past the fill",untouchedFrom(10u));
    checkU32("fill and copy launches differ only in REMAP_ENABLE",gBuf[9]^0x04000186u,NV_PB_C7B5_LAUNCH_REMAP_ENABLE);

    freshStream(&s,kTestWords);
    const NVPbFillRequest f1={0x10000ull,0x100000000ull,1u,0xabu,0u};
    checkU32("2^32-byte fill encodes",nvPbEncodeFill(&s,&f1,&launches),NV_PB_OK);
    checkU32("two fill launches",launches,2u);
    checkU32("seventeen words",s.used,17u);
    const NVPbU32 want1[17]={
        0x200201c1u,0x000000abu,0x00000005u,
        0x20020102u,0x00000000u,0x00010000u,
        0x20010106u,0xffffffffu,
        0x200100c0u,0x04000582u,
        0x20020102u,0x00000001u,0x0000ffffu,
        0x20010106u,0x00000001u,
        0x200100c0u,0x04000586u
    };
    checkWords("split 1-byte fill stream",gBuf,want1,17u);
    check("nothing past the split fill",untouchedFrom(17u));

    static const NVPbFillCase kCases[]={
        {"element size 2",          0x1000ull,          4ull,     2u,0u,    0u,NV_PB_BAD_ELEMENT_SIZE},
        {"byte value 0x100",        0x1000ull,          4ull,     1u,0x100u,0u,NV_PB_VALUE_RANGE},
        {"zero elements",           0x1000ull,          0ull,     4u,0u,    0u,NV_PB_ZERO_LENGTH},
        {"zero dest",               0ull,               4ull,     4u,0u,    0u,NV_PB_ZERO_ADDRESS},
        {"4-byte fill unaligned",   0x1002ull,          4ull,     4u,0u,    0u,NV_PB_UNALIGNED},
        {"dest at 2^49",            kVaTop49,           4ull,     1u,0u,    0u,NV_PB_RANGE},
        {"run crosses 2^49",        kVaTop49-0x1000ull, 0x401ull, 4u,0u,    0u,NV_PB_RANGE},
        {"subchannel 8",            0x1000ull,          4ull,     4u,0u,    8u,NV_PB_BAD_SUBCHANNEL},
        {"last 4-byte page",        kVaTop49-0x1000ull, 0x400ull, 4u,0u,    0u,NV_PB_OK},
        {"byte fill at odd address",0x1001ull,          3ull,     1u,0xffu, 0u,NV_PB_OK},
    };
    const NVPbU32 n=(NVPbU32)(sizeof(kCases)/sizeof(kCases[0]));
    for(NVPbU32 i=0;i<n;++i){
        const NVPbFillCase &c=kCases[i];
        const NVPbFillRequest r={c.dstVa,c.elementCount,c.elementSize,c.value,c.ceSubchannel};
        freshStream(&s,kTestWords);
        launches=77u;
        checkCaseU32(c.label,"status",nvPbEncodeFill(&s,&r,&launches),c.want);
        if(c.want==NV_PB_OK){
            checkCaseU32(c.label,"ten words",s.used,10u);
            checkCaseU32(c.label,"one launch",launches,1u);
        }else{
            checkCaseU32(c.label,"failure is sticky",s.status,c.want);
            checkCaseU32(c.label,"launches reset",launches,0u);
            checkCase(c.label,"nothing written",untouchedFrom(0u)&&s.used==0u);
        }
    }
    freshStream(&s,9u);
    checkU32("9 words for a 10-word fill",nvPbEncodeFill(&s,&f4,nullptr),NV_PB_CAPACITY);
    check("fill capacity writes nothing",untouchedFrom(0u)&&s.used==0u);
}

// ---- Field-level golden vectors cited to the vendored NVIDIA class headers
// (t-22f56f). Every hi:lo range and value below is copied from the cited line
// of reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/
//   clc56f.h  AMPERE_CHANNEL_GPFIFO_A, cited "C56F:<line>"
//   clc7b5.h  AMPERE_DMA_COPY_B,       cited "C7B5:<line>"
// the channel and copy classes t-877382 verified for GA107
// (g_gpu_class_list.c:1260-1266, cited at NVPushbuffer.hpp:18). The ranges are
// written out here instead of taken from NVPushbuffer.hpp's shifts and masks,
// so a wrong shift or mask in the encoder fails against the class header, not
// against itself. Bits no #define names are listed as gaps and must read 0;
// every table must tile bits 31:0 exactly once.
struct NVPbField {
    const char *name;
    NVPbU32 hi;
    NVPbU32 lo;
    NVPbU32 want;
    const char *cite;
};

static NVPbU32 fieldOf(NVPbU32 word,NVPbU32 hi,NVPbU32 lo)
{
    const NVPbU32 width=hi-lo+1u;
    const NVPbU32 mask=width>=32u?0xffffffffu:((1u<<width)-1u);
    return (word>>lo)&mask;
}
static NVPbU32 fieldMask(NVPbU32 hi,NVPbU32 lo){return fieldOf(0xffffffffu,hi,lo)<<lo;}
static NVPbU32 assembleFields(const NVPbField *f,NVPbU32 n)
{
    NVPbU32 w=0u;
    for(NVPbU32 i=0;i<n;++i)w|=f[i].want<<f[i].lo;
    return w;
}
static bool fieldsMatch(NVPbU32 word,const NVPbField *f,NVPbU32 n)
{
    for(NVPbU32 i=0;i<n;++i)if(fieldOf(word,f[i].hi,f[i].lo)!=f[i].want)return false;
    return true;
}
static void checkFields(const char *word,NVPbU32 got,const NVPbField *f,NVPbU32 n)
{
    NVPbU32 seen=0u;
    bool overlap=false;
    for(NVPbU32 i=0;i<n;++i){
        const NVPbU32 m=fieldMask(f[i].hi,f[i].lo);
        if((seen&m)!=0u)overlap=true;
        seen|=m;
    }
    checkCase(word,"cited fields tile bits 31:0 once",!overlap&&seen==0xffffffffu);
    for(NVPbU32 i=0;i<n;++i){
        char label[200];
        std::snprintf(label,sizeof(label),"%s %s %u:%u (%s)",word,f[i].name,f[i].hi,f[i].lo,f[i].cite);
        checkU32(label,fieldOf(got,f[i].hi,f[i].lo),f[i].want);
    }
}

// One C56F method-header form, cited to its own ADDRESS/SUBCHANNEL/COUNT/OPCODE
// block rather than the generic DMA_METHOD_* lines.
struct NVPbForm {
    const char *name;
    NVPbU32 opcode;         // <FORM>_OPCODE_VALUE
    const char *addrCite;   // <FORM>_ADDRESS 11:0
    const char *subchCite;  // <FORM>_SUBCHANNEL 15:13
    const char *countName;
    const char *countCite;  // <FORM>_COUNT or IMMD_DATA 28:16
    const char *opCite;     // <FORM>_OPCODE 31:29 and its _OPCODE_VALUE
};
static const NVPbForm kFormInc   ={"INC",    1u,"C56F:310","C56F:311","COUNT",    "C56F:312","C56F:313-314"};
static const NVPbForm kFormNonInc={"NON_INC",3u,"C56F:317","C56F:318","COUNT",    "C56F:319","C56F:320-321"};
static const NVPbForm kFormOneInc={"ONE_INC",5u,"C56F:324","C56F:325","COUNT",    "C56F:326","C56F:327-328"};
static const NVPbForm kFormImmd  ={"IMMD",   4u,"C56F:333","C56F:334","IMMD_DATA","C56F:335","C56F:336-337"};
static const NVPbU32 kHeaderFieldCount=5u;

static void formFields(NVPbField *f,const NVPbForm &form,NVPbU32 subch,NVPbU32 dwordAddr,
                       NVPbU32 countOrData,const char *addrCite)
{
    f[0]={"ADDRESS",11u,0u,dwordAddr,addrCite!=nullptr?addrCite:form.addrCite};
    f[1]={"gap (bit 12, named only by pre-Volta ADDRESS_OLD 12:2)",12u,12u,0u,"C56F:287-288"};
    f[2]={"SUBCHANNEL",15u,13u,subch,form.subchCite};
    f[3]={form.countName,28u,16u,countOrData,form.countCite};
    f[4]={"OPCODE",31u,29u,form.opcode,form.opCite};
}
static NVPbU32 pushForm(NVPbStream *s,const NVPbForm *form,NVPbU32 subch,NVPbU32 byteAddr,
                        const NVPbU32 *data,NVPbU32 countOrData)
{
    if(form==&kFormInc)return nvPbPushInc(s,subch,byteAddr,data,countOrData);
    if(form==&kFormNonInc)return nvPbPushNonInc(s,subch,byteAddr,data,countOrData);
    if(form==&kFormOneInc)return nvPbPushOneInc(s,subch,byteAddr,data,countOrData);
    return nvPbPushImmd(s,subch,byteAddr,countOrData);
}

static const NVPbField kEndFields[]={
    {"gap (ENDSEG names only its OPCODE)",28u,0u,0u,"C56F:350"},
    {"ENDSEG_OPCODE",31u,29u,7u,"C56F:350-351"},
};
static const NVPbU32 kEndFieldCount=(NVPbU32)(sizeof(kEndFields)/sizeof(kEndFields[0]));

struct NVPbFormCase {
    const NVPbForm *form;
    NVPbU32 subch;
    NVPbU32 byteAddr;
    NVPbU32 countOrData;
    NVPbU32 golden;  // assembled by hand from the cited ranges
};
static const NVPbFormCase kFormCases[]={
    {&kFormInc,   6u,0x0704u,2u,     0x2002c1c1u},
    {&kFormNonInc,7u,0x3ffcu,4u,     0x6004efffu},
    {&kFormOneInc,0u,0x0418u,3u,     0xa0030106u},
    {&kFormImmd,  5u,0x0300u,0x1555u,0x9555a0c0u},
};
static const NVPbU32 kFormCaseCount=(NVPbU32)(sizeof(kFormCases)/sizeof(kFormCases[0]));
static const NVPbU32 kFormData[4]={0x0badf00du,0x1badf00du,0x2badf00du,0x3badf00du};

static void checkGp(const char *label,NVPbU64 va,NVPbU32 lengthWords,NVPbU32 want0,NVPbU32 want1)
{
    NVPbGpEntry e={0xdeadbeefu,0xdeadbeefu};
    const NVPbU32 st=nvPbEncodeGpEntry(va,lengthWords,false,&e);
    ++gChecks;
    if(st!=NV_PB_OK||e.entry0!=want0||e.entry1!=want1){
        ++gFailures;
        std::printf("  FAIL %s: status %u, got %08X:%08X want %08X:%08X\n",label,st,e.entry1,e.entry0,want1,want0);
    }
}

// OPERAND 31:0 (C56F:271) and OPCODE 7:0 (C56F:280) overlay these words only
// for LENGTH-0 control entries, which the encoder refuses (section 5).
static const NVPbField kGpEntry0Fields[]={
    {"FETCH UNCONDITIONAL",0u,0u,0u,"C56F:267-268"},
    {"gap (bit 1, below GET)",1u,1u,0u,"C56F:267-270"},
    {"GET = VA[31:2]",31u,2u,0x337bc049u,"C56F:270"},
};
static const NVPbField kGpEntry1Fields[]={
    {"GET_HI = VA[39:32]",7u,0u,0xabu,"C56F:272"},
    {"gap (bit 8)",8u,8u,0u,"C56F:272-273"},
    {"LEVEL MAIN",9u,9u,0u,"C56F:273-274"},
    {"LENGTH in words",30u,10u,0x155555u,"C56F:276"},
    {"SYNC WAIT",31u,31u,1u,"C56F:277,279"},
};
static const NVPbU32 kGpEntry0FieldCount=(NVPbU32)(sizeof(kGpEntry0Fields)/sizeof(kGpEntry0Fields[0]));
static const NVPbU32 kGpEntry1FieldCount=(NVPbU32)(sizeof(kGpEntry1Fields)/sizeof(kGpEntry1Fields[0]));

static void testGpEntryFields(void)
{
    std::printf("\n11. GP entry: every C56F ENTRY0/ENTRY1 field, cited\n");
    checkU32("cited ENTRY0 fields assemble 0xCDEF0124",assembleFields(kGpEntry0Fields,kGpEntry0FieldCount),0xcdef0124u);
    checkU32("cited ENTRY1 fields assemble 0xD55554AB",assembleFields(kGpEntry1Fields,kGpEntry1FieldCount),0xd55554abu);
    NVPbGpEntry e={0u,0u};
    checkU32("golden entry encodes",nvPbEncodeGpEntry(0x000000abcdef0124ull,0x155555u,true,&e),NV_PB_OK);
    checkU32("golden ENTRY0",e.entry0,0xcdef0124u);
    checkU32("golden ENTRY1",e.entry1,0xd55554abu);
    checkFields("ENTRY0",e.entry0,kGpEntry0Fields,kGpEntry0FieldCount);
    checkFields("ENTRY1",e.entry1,kGpEntry1Fields,kGpEntry1FieldCount);
    checkU32("no-wait entry encodes",nvPbEncodeGpEntry(0x000000abcdef0124ull,0x155555u,false,&e),NV_PB_OK);
    checkU32("SYNC PROCEED 31:31 (C56F:277-278)",fieldOf(e.entry1,31u,31u),0u);
    checkU32("PROCEED changes only SYNC",e.entry1,0x555554abu);

    // Walking ones: each VA or LENGTH bit lands where its cited range puts it
    // and nowhere else.
    const NVPbU32 kGetLo=2u;      // GET 31:2     (C56F:270)
    const NVPbU32 kLengthLo=10u;  // LENGTH 30:10 (C56F:276)
    char label[120];
    for(NVPbU32 b=kGetLo;b<32u;++b){
        std::snprintf(label,sizeof(label),"VA bit %u -> ENTRY0 GET bit %u (C56F:270)",b,b);
        checkGp(label,1ull<<b,1u,1u<<b,1u<<kLengthLo);
    }
    for(NVPbU32 b=0u;b<8u;++b){
        std::snprintf(label,sizeof(label),"VA bit %u -> ENTRY1 GET_HI bit %u (C56F:272)",32u+b,b);
        checkGp(label,1ull<<(32u+b),1u,0u,(1u<<b)|(1u<<kLengthLo));
    }
    for(NVPbU32 b=0u;b<21u;++b){
        std::snprintf(label,sizeof(label),"LENGTH bit %u -> ENTRY1 bit %u (C56F:276)",b,kLengthLo+b);
        checkGp(label,0x1000ull,1u<<b,0x1000u,1u<<(kLengthLo+b));
    }

    // Negative controls: a flipped FETCH, LEVEL or SYNC bit fails the cited
    // fields, and an unmasked 2^21-word LENGTH would carry into SYNC.
    check("cited ENTRY1 fields accept the golden word",fieldsMatch(0xd55554abu,kGpEntry1Fields,kGpEntry1FieldCount));
    check("LEVEL SUBROUTINE is rejected (C56F:275)",!fieldsMatch(0xd55554abu|(1u<<9),kGpEntry1Fields,kGpEntry1FieldCount));
    check("SYNC flipped to PROCEED is rejected (C56F:278)",!fieldsMatch(0xd55554abu&0x7fffffffu,kGpEntry1Fields,kGpEntry1FieldCount));
    check("FETCH CONDITIONAL is rejected (C56F:269)",!fieldsMatch(0xcdef0124u|1u,kGpEntry0Fields,kGpEntry0FieldCount));
    const NVPbU32 naiveLength=0x200000u<<kLengthLo;
    checkU32("unmasked LENGTH 2^21 reads back as LENGTH 0",fieldOf(naiveLength,30u,10u),0u);
    checkU32("unmasked LENGTH 2^21 sets SYNC WAIT",fieldOf(naiveLength,31u,31u),1u);
    checkU32("so LENGTH 2^21 is refused",nvPbEncodeGpEntry(0x1000ull,0x200000u,false,&e),NV_PB_RANGE);
}

static NVPbU32 gWalkWords[0x1001u];
static const NVPbU32 kWalkData[0x1000u]={};

static void testHeaderFormFields(void)
{
    std::printf("\n12. method-header forms: golden words and every C56F field, cited\n");
    NVPbStream s;
    for(NVPbU32 i=0;i<kFormCaseCount;++i){
        const NVPbFormCase &c=kFormCases[i];
        const bool immd=c.form==&kFormImmd;
        freshStream(&s,16u);
        checkCaseU32(c.form->name,"push",pushForm(&s,c.form,c.subch,c.byteAddr,kFormData,c.countOrData),NV_PB_OK);
        checkCaseU32(c.form->name,"golden header",gBuf[0],c.golden);
        NVPbField f[kHeaderFieldCount];
        formFields(f,*c.form,c.subch,c.byteAddr>>2,c.countOrData,nullptr);
        checkCaseU32(c.form->name,"cited fields assemble the golden header",assembleFields(f,kHeaderFieldCount),c.golden);
        checkFields(c.form->name,gBuf[0],f,kHeaderFieldCount);
        const NVPbU32 words=immd?1u:c.countOrData+1u;
        checkCaseU32(c.form->name,"run length",s.used,words);
        checkCase(c.form->name,"payload follows the header",immd||sameWords(gBuf+1,kFormData,c.countOrData));
        checkCase(c.form->name,"nothing past the run",untouchedFrom(words));
    }
    freshStream(&s,4u);
    checkU32("END_PB_SEGMENT push",nvPbPushEndSegment(&s),NV_PB_OK);
    checkU32("cited END_PB_SEGMENT fields assemble 0xE0000000",assembleFields(kEndFields,kEndFieldCount),0xe0000000u);
    checkFields("END_PB_SEGMENT",gBuf[0],kEndFields,kEndFieldCount);

    // Walking ones through the real push paths: each field bit lands at the
    // bit its cited range gives and touches nothing else.
    const NVPbU32 kSubchLo=13u;  // SUBCHANNEL 15:13      (C56F:311)
    const NVPbU32 kCountLo=16u;  // COUNT/IMMD_DATA 28:16 (C56F:319, :335)
    const NVPbU32 one=0x5a5a5a5au;
    char label[120];
    for(NVPbU32 b=0u;b<12u;++b){
        freshStream(&s,4u);
        nvPbPushInc(&s,0u,4u<<b,&one,1u);
        std::snprintf(label,sizeof(label),"INC dword address bit %u -> header bit %u (C56F:310)",b,b);
        checkU32(label,gBuf[0],0x20010000u|(1u<<b));
    }
    for(NVPbU32 b=0u;b<3u;++b){
        freshStream(&s,4u);
        nvPbPushInc(&s,1u<<b,0u,&one,1u);
        std::snprintf(label,sizeof(label),"INC subchannel bit %u -> header bit %u (C56F:311)",b,kSubchLo+b);
        checkU32(label,gBuf[0],0x20010000u|(1u<<(kSubchLo+b)));
    }
    for(NVPbU32 b=0u;b<13u;++b){
        freshStream(&s,4u);
        nvPbPushImmd(&s,0u,0u,1u<<b);
        std::snprintf(label,sizeof(label),"IMMD data bit %u -> header bit %u (C56F:335)",b,kCountLo+b);
        checkU32(label,gBuf[0],0x80000000u|(1u<<(kCountLo+b)));
    }
    for(NVPbU32 b=0u;b<13u;++b){
        NVPbStream w;
        nvPbStreamInit(&w,gWalkWords,0x1001u);
        nvPbPushNonInc(&w,0u,0x0300u,kWalkData,1u<<b);
        std::snprintf(label,sizeof(label),"NON_INC count bit %u -> header bit %u (C56F:319)",b,kCountLo+b);
        checkU32(label,gWalkWords[0],0x600000c0u|(1u<<(kCountLo+b)));
    }
}

static const NVPbField kCopyLaunchFields[]={
    {"DATA_TRANSFER_TYPE NON_PIPELINED",1u,0u,2u,"C7B5:85,88"},
    {"FLUSH_ENABLE TRUE",2u,2u,1u,"C7B5:89,91"},
    {"SEMAPHORE_TYPE NONE",4u,3u,0u,"C7B5:95-96"},
    {"INTERRUPT_TYPE NONE",6u,5u,0u,"C7B5:102-103"},
    {"SRC_MEMORY_LAYOUT PITCH",7u,7u,1u,"C7B5:106,108"},
    {"DST_MEMORY_LAYOUT PITCH",8u,8u,1u,"C7B5:109,111"},
    {"MULTI_LINE_ENABLE FALSE",9u,9u,0u,"C7B5:112-113"},
    {"REMAP_ENABLE FALSE",10u,10u,0u,"C7B5:115-116"},
    {"FORCE_RMWDISABLE FALSE",11u,11u,0u,"C7B5:118-119"},
    {"SRC_TYPE VIRTUAL",12u,12u,0u,"C7B5:121-122"},
    {"DST_TYPE VIRTUAL",13u,13u,0u,"C7B5:124-125"},
    {"SEMAPHORE_REDUCTION (no semaphore)",17u,14u,0u,"C7B5:127"},
    {"SEMAPHORE_REDUCTION_SIGN (no semaphore)",18u,18u,0u,"C7B5:144"},
    {"SEMAPHORE_REDUCTION_ENABLE FALSE",19u,19u,0u,"C7B5:147-148"},
    {"gap (bits 21:20)",21u,20u,0u,"C7B5:147-150"},
    {"VPRMODE VPR_NONE",23u,22u,0u,"C7B5:150-151"},
    {"RESERVED_START_OF_COPY",24u,24u,0u,"C7B5:153"},
    {"FLUSH_TYPE SYS",25u,25u,0u,"C7B5:92-93"},
    {"DISABLE_PLC TRUE",26u,26u,1u,"C7B5:154,156"},
    {"SEMAPHORE_PAYLOAD_SIZE (no semaphore)",27u,27u,0u,"C7B5:157"},
    {"RESERVED_ERR_CODE",31u,28u,0u,"C7B5:160"},
};
static const NVPbU32 kLaunchFieldCount=(NVPbU32)(sizeof(kCopyLaunchFields)/sizeof(kCopyLaunchFields[0]));
static const NVPbU32 kLaunchRemapIndex=7u;

static const NVPbField kRemap4Fields[]={
    {"DST_X CONST_B",2u,0u,5u,"C7B5:182,188"},
    {"gap (bit 3)",3u,3u,0u,"C7B5:182-190"},
    {"DST_Y SRC_X (unused with NUM_DST ONE)",6u,4u,0u,"C7B5:190-191"},
    {"gap (bit 7)",7u,7u,0u,"C7B5:190-198"},
    {"DST_Z SRC_X (unused)",10u,8u,0u,"C7B5:198-199"},
    {"gap (bit 11)",11u,11u,0u,"C7B5:198-206"},
    {"DST_W SRC_X (unused)",14u,12u,0u,"C7B5:206-207"},
    {"gap (bit 15)",15u,15u,0u,"C7B5:206-214"},
    {"COMPONENT_SIZE FOUR",17u,16u,3u,"C7B5:214,218"},
    {"gap (bits 19:18)",19u,18u,0u,"C7B5:214-219"},
    {"NUM_SRC_COMPONENTS ONE",21u,20u,0u,"C7B5:219-220"},
    {"gap (bits 23:22)",23u,22u,0u,"C7B5:219-224"},
    {"NUM_DST_COMPONENTS ONE",25u,24u,0u,"C7B5:224-225"},
    {"gap (bits 31:26)",31u,26u,0u,"C7B5:224-228"},
};
static const NVPbU32 kRemapFieldCount=(NVPbU32)(sizeof(kRemap4Fields)/sizeof(kRemap4Fields[0]));
static const NVPbU32 kRemapSizeIndex=8u;

static void checkMethodWord(const char *word,NVPbU32 got,NVPbU32 subch,NVPbU32 method,
                            NVPbU32 count,const char *methodCite)
{
    NVPbField f[kHeaderFieldCount];
    formFields(f,kFormInc,subch,method>>2,count,methodCite);
    checkFields(word,got,f,kHeaderFieldCount);
}
static void checkValueWord(const char *word,NVPbU32 got,const char *name,NVPbU32 want,const char *cite)
{
    const NVPbField f[1]={{name,31u,0u,want,cite}};
    checkFields(word,got,f,1u);
}
static void checkUpperWord(const char *word,NVPbU32 got,const char *name,NVPbU32 want,const char *cite)
{
    const NVPbField f[2]={{name,16u,0u,want,cite},{"gap (above UPPER 16:0)",31u,17u,0u,cite}};
    checkFields(word,got,f,2u);
}

static void testLaunchDmaFields(void)
{
    std::printf("\n13. one linear copy and one fill: every word decoded against cited C7B5 fields\n");
    checkU32("cited copy LAUNCH_DMA fields assemble 0x04000186",
             assembleFields(kCopyLaunchFields,kLaunchFieldCount),0x04000186u);
    NVPbField fillLaunch[kLaunchFieldCount];
    for(NVPbU32 i=0;i<kLaunchFieldCount;++i)fillLaunch[i]=kCopyLaunchFields[i];
    fillLaunch[kLaunchRemapIndex].name="REMAP_ENABLE TRUE";
    fillLaunch[kLaunchRemapIndex].want=1u;
    fillLaunch[kLaunchRemapIndex].cite="C7B5:115,117";
    checkU32("cited fill LAUNCH_DMA fields assemble 0x04000586",
             assembleFields(fillLaunch,kLaunchFieldCount),0x04000586u);
    checkU32("cited SET_REMAP_COMPONENTS fields assemble 0x00030005",
             assembleFields(kRemap4Fields,kRemapFieldCount),0x00030005u);

    NVPbStream s;
    freshStream(&s,kTestWords);
    const NVPbCopyRequest r={0x0000123456789abcull,0x0000001234500000ull,0x2000ull,4u};
    checkU32("cited copy encodes",nvPbEncodeCopy(&s,&r,nullptr),NV_PB_OK);
    checkU32("cited copy is 9 words",s.used,9u);
    checkMethodWord("copy word 0",gBuf[0],4u,0x0400u,4u,"C56F:310; OFFSET_IN_UPPER 0x400 C7B5:161");
    checkUpperWord("copy word 1",gBuf[1],"OFFSET_IN_UPPER UPPER",0x1234u,"C7B5:162");
    checkValueWord("copy word 2",gBuf[2],"OFFSET_IN_LOWER VALUE",0x56789abcu,"C7B5:164");
    checkUpperWord("copy word 3",gBuf[3],"OFFSET_OUT_UPPER UPPER",0x12u,"C7B5:166");
    checkValueWord("copy word 4",gBuf[4],"OFFSET_OUT_LOWER VALUE",0x34500000u,"C7B5:168");
    checkMethodWord("copy word 5",gBuf[5],4u,0x0418u,1u,"C56F:310; LINE_LENGTH_IN 0x418 C7B5:173");
    checkValueWord("copy word 6",gBuf[6],"LINE_LENGTH_IN VALUE (bytes)",0x2000u,"C7B5:174");
    checkMethodWord("copy word 7",gBuf[7],4u,0x0300u,1u,"C56F:310; LAUNCH_DMA 0x300 C7B5:84");
    checkFields("copy LAUNCH_DMA",gBuf[8],kCopyLaunchFields,kLaunchFieldCount);

    freshStream(&s,kTestWords);
    const NVPbFillRequest f4={0x0000001234500000ull,0x1000ull,4u,0xcafef00du,4u};
    checkU32("cited 4-byte fill encodes",nvPbEncodeFill(&s,&f4,nullptr),NV_PB_OK);
    checkU32("cited 4-byte fill is 10 words",s.used,10u);
    checkMethodWord("fill word 0",gBuf[0],4u,0x0704u,2u,"C56F:310; SET_REMAP_CONST_B 0x704 C7B5:179");
    checkValueWord("fill word 1",gBuf[1],"SET_REMAP_CONST_B V",0xcafef00du,"C7B5:180");
    checkFields("fill SET_REMAP_COMPONENTS",gBuf[2],kRemap4Fields,kRemapFieldCount);
    checkMethodWord("fill word 3",gBuf[3],4u,0x0408u,2u,"C56F:310; OFFSET_OUT_UPPER 0x408 C7B5:165");
    checkUpperWord("fill word 4",gBuf[4],"OFFSET_OUT_UPPER UPPER",0x12u,"C7B5:166");
    checkValueWord("fill word 5",gBuf[5],"OFFSET_OUT_LOWER VALUE",0x34500000u,"C7B5:168");
    checkMethodWord("fill word 6",gBuf[6],4u,0x0418u,1u,"C56F:310; LINE_LENGTH_IN 0x418 C7B5:173");
    checkValueWord("fill word 7",gBuf[7],"LINE_LENGTH_IN VALUE (elements)",0x1000u,"C7B5:174");
    checkMethodWord("fill word 8",gBuf[8],4u,0x0300u,1u,"C56F:310; LAUNCH_DMA 0x300 C7B5:84");
    checkFields("fill LAUNCH_DMA",gBuf[9],fillLaunch,kLaunchFieldCount);

    NVPbField remap1[kRemapFieldCount];
    for(NVPbU32 i=0;i<kRemapFieldCount;++i)remap1[i]=kRemap4Fields[i];
    remap1[kRemapSizeIndex].name="COMPONENT_SIZE ONE";
    remap1[kRemapSizeIndex].want=0u;
    remap1[kRemapSizeIndex].cite="C7B5:214-215";
    freshStream(&s,kTestWords);
    const NVPbFillRequest f1={0x10000ull,3ull,1u,0xabu,0u};
    checkU32("cited 1-byte fill encodes",nvPbEncodeFill(&s,&f1,nullptr),NV_PB_OK);
    checkFields("1-byte fill SET_REMAP_COMPONENTS",gBuf[2],remap1,kRemapFieldCount);
}

struct NVPbRefusalCase {
    const char *label;
    const NVPbForm *form;
    NVPbU32 subch;
    NVPbU32 countOrData;
    NVPbU32 want;
};

static void testNegativeControls(void)
{
    std::printf("\n14. negative controls: flipped opcode, overflowed count, wrong subchannel\n");
    // Flipped opcode: every other SEC_OP value fails each form's cited fields.
    for(NVPbU32 i=0;i<kFormCaseCount;++i){
        const NVPbFormCase &c=kFormCases[i];
        NVPbField f[kHeaderFieldCount];
        formFields(f,*c.form,c.subch,c.byteAddr>>2,c.countOrData,nullptr);
        checkCase(c.form->name,"cited fields accept the golden header",fieldsMatch(c.golden,f,kHeaderFieldCount));
        for(NVPbU32 v=0u;v<8u;++v){
            if(v==c.form->opcode)continue;
            char what[64];
            std::snprintf(what,sizeof(what),"SEC_OP flipped to %u is rejected",v);
            checkCase(c.form->name,what,!fieldsMatch((c.golden&0x1fffffffu)|(v<<29),f,kHeaderFieldCount));
        }
    }
    for(NVPbU32 v=0u;v<7u;++v){
        char what[64];
        std::snprintf(what,sizeof(what),"SEC_OP flipped to %u is rejected",v);
        checkCase("END_PB_SEGMENT",what,!fieldsMatch(v<<29,kEndFields,kEndFieldCount));
    }

    // Overflowed count and wrong subchannel. nvPbHeader masks every field, so
    // an out-of-range value reaching it would alias to a valid-looking header;
    // unmasked, it would carry into the next C56F field. The push paths must
    // refuse it first.
    const NVPbU32 naiveImmd=(4u<<29)|(0x2000u<<16);
    checkU32("unmasked IMMD data 0x2000 carries into SEC_OP: reads ONE_INC (C56F:306)",fieldOf(naiveImmd,31u,29u),5u);
    const NVPbU32 naiveSubch=(1u<<29)|(2u<<16)|(8u<<13)|0x00c0u;
    checkU32("unmasked subchannel 8 reads back as subchannel 0 (C56F:311)",fieldOf(naiveSubch,15u,13u),0u);
    checkU32("unmasked subchannel 8 turns COUNT 2 into 3 (C56F:312)",fieldOf(naiveSubch,28u,16u),3u);
    checkU32("nvPbHeader masks COUNT 0x2001 to 1",nvPbHeader(1u,0u,0x0300u,0x2001u),nvPbHeader(1u,0u,0x0300u,1u));
    checkU32("nvPbHeader masks subchannel 8 to 0",nvPbHeader(1u,8u,0x0300u,1u),nvPbHeader(1u,0u,0x0300u,1u));

    static const NVPbRefusalCase kRefusals[]={
        {"INC count 0x2000",               &kFormInc,   0u,         0x2000u,    NV_PB_BAD_COUNT},
        {"INC count 0x2001 (masks to 1)",  &kFormInc,   0u,         0x2001u,    NV_PB_BAD_COUNT},
        {"ONE_INC count 0x2000",           &kFormOneInc,0u,         0x2000u,    NV_PB_BAD_COUNT},
        {"NON_INC count 0xFFFFFFFF",       &kFormNonInc,0u,         0xffffffffu,NV_PB_BAD_COUNT},
        {"IMMD data 0x2001 (masks to 1)",  &kFormImmd,  0u,         0x2001u,    NV_PB_BAD_IMMEDIATE},
        {"IMMD data 0xFFFFFFFF",           &kFormImmd,  0u,         0xffffffffu,NV_PB_BAD_IMMEDIATE},
        {"NON_INC subchannel 8",           &kFormNonInc,8u,         1u,         NV_PB_BAD_SUBCHANNEL},
        {"ONE_INC subchannel 8",           &kFormOneInc,8u,         1u,         NV_PB_BAD_SUBCHANNEL},
        {"INC subchannel 0xF (masks to 7)",&kFormInc,   0xfu,       1u,         NV_PB_BAD_SUBCHANNEL},
        {"IMMD subchannel 0xFFFFFFFF",     &kFormImmd,  0xffffffffu,1u,         NV_PB_BAD_SUBCHANNEL},
    };
    const NVPbU32 nRefusals=(NVPbU32)(sizeof(kRefusals)/sizeof(kRefusals[0]));
    NVPbStream s;
    for(NVPbU32 i=0;i<nRefusals;++i){
        const NVPbRefusalCase &c=kRefusals[i];
        freshStream(&s,kTestWords);
        checkCaseU32(c.label,"status",pushForm(&s,c.form,c.subch,0x0300u,kFormData,c.countOrData),c.want);
        checkCaseU32(c.label,"failure is sticky",s.status,c.want);
        checkCase(c.label,"nothing written",untouchedFrom(0u)&&s.used==0u);
    }

    // Wrong subchannel in a valid range: the same copy on subchannel 5 instead
    // of 4 differs only in SUBCHANNEL of its three headers, and both the exact
    // stream compare and the cited fields catch it.
    const NVPbCopyRequest copy4={0x0000123456789abcull,0x0000001234500000ull,0x2000ull,4u};
    NVPbCopyRequest copy5=copy4;
    copy5.ceSubchannel=5u;
    NVPbU32 a[9]={},b[9]={};
    NVPbStream sa,sb;
    nvPbStreamInit(&sa,a,9u);
    nvPbStreamInit(&sb,b,9u);
    checkU32("subchannel-4 copy encodes",nvPbEncodeCopy(&sa,&copy4,nullptr),NV_PB_OK);
    checkU32("subchannel-5 copy encodes",nvPbEncodeCopy(&sb,&copy5,nullptr),NV_PB_OK);
    bool onlyHeaders=true;
    for(NVPbU32 i=0;i<9u;++i){
        const bool header=i==0u||i==5u||i==7u;
        if((a[i]^b[i])!=(header?(1u<<13):0u))onlyHeaders=false;
    }
    check("subchannel 5 vs 4 differs only in SUBCHANNEL 15:13 of the 3 headers (C56F:311)",onlyHeaders);
    check("exact-stream compare rejects the wrong subchannel",!sameWords(a,b,9u));
    NVPbField f[kHeaderFieldCount];
    formFields(f,kFormInc,4u,0x0400u>>2,4u,nullptr);
    check("cited subchannel-4 fields accept the right header",fieldsMatch(a[0],f,kHeaderFieldCount));
    check("cited subchannel-4 fields reject the subchannel-5 header",!fieldsMatch(b[0],f,kHeaderFieldCount));

    const NVPbCopyRequest copyC={0x1000ull,0x2000ull,0x40ull,0xcu};
    freshStream(&s,kTestWords);
    checkU32("copy subchannel 0xC (masks to 4) refused",nvPbEncodeCopy(&s,&copyC,nullptr),NV_PB_BAD_SUBCHANNEL);
    check("copy subchannel refusal writes nothing",untouchedFrom(0u)&&s.used==0u);
    const NVPbFillRequest fillF={0x1000ull,4ull,4u,0u,0xffffffffu};
    freshStream(&s,kTestWords);
    checkU32("fill subchannel 0xFFFFFFFF refused",nvPbEncodeFill(&s,&fillF,nullptr),NV_PB_BAD_SUBCHANNEL);
    check("fill subchannel refusal writes nothing",untouchedFrom(0u)&&s.used==0u);
}

int main(void)
{
    std::printf("NVPushbuffer.hpp -- C56F method/GP encoding and C7B5 copy/fill streams\n");
    testSourceBackedConstants();
    testMethodHeaders();
    testMethodRefusals();
    testImmediateCapacityAndNull();
    testGpEntries();
    testCopyExact();
    testCopySplit();
    testCopyAddressEdges();
    testCopyCapacityAndSticky();
    testFill();
    testGpEntryFields();
    testHeaderFormFields();
    testLaunchDmaFields();
    testNegativeControls();
    std::printf("\n%d checks, %d failures\n",gChecks,gFailures);
    return gFailures?1:0;
}
