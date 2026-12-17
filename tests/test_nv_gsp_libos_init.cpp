// Host tests for NVGspLibosInit.hpp. No IOKit, mailbox or hardware required.
#include <cstdio>
#include <cstring>
#include <cstddef>
#include <vector>
#include "NVGspLibosInit.hpp"
#include "nv_libos_test_fixture.hpp"

static int gChecks=0, gFailures=0;
static void check(const char *label, bool ok) {
    ++gChecks; if (!ok) { ++gFailures; std::printf("  FAIL %s\n",label); }
}
static void checkU32(const char *label, NVGspLibosU32 got, NVGspLibosU32 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%08x want 0x%08x\n",label,got,want); }
}
static void checkU64(const char *label, NVGspLibosU64 got, NVGspLibosU64 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%016llx want 0x%016llx\n",label,got,want); }
}

static NVGspLibosMemoryRegion region(const char *id, NVGspLibosU64 pa, NVGspLibosU64 bytes) {
    NVGspLibosMemoryRegion r={};
    r.id8=nvGspGenerateInitArgId(id);
    r.pa=pa;
    r.size=bytes;
    r.kind=NV_GSP_LIBOS_REGION_CONTIGUOUS;
    r.loc=NV_GSP_LIBOS_REGION_LOC_SYSMEM;
    return r;
}

static void testAbi(void) {
    std::printf("\n1. LibOS region-list ABI and GA107 mailbox registers\n");
    checkU32("region sizeof",(NVGspLibosU32)sizeof(NVGspLibosMemoryRegion),32u);
    checkU32("list bytes",NV_GSP_LIBOS_INIT_LIST_BYTES,4096u);
    checkU32("max regions",NV_GSP_LIBOS_INIT_MAX_REGIONS,128u);
    checkU32("mailbox0",NV_GSP_LIBOS_MAILBOX0_REG_TU102,0x00110040u);
    checkU32("mailbox1",NV_GSP_LIBOS_MAILBOX1_REG_TU102,0x00110044u);
    checkU64("RMARGS id",NV_GSP_LIBOS_RMARGS_ID,0x0000524d41524753ull);
    checkU32("id offset",(NVGspLibosU32)offsetof(NVGspLibosMemoryRegion,id8),0u);
    checkU32("pa offset",(NVGspLibosU32)offsetof(NVGspLibosMemoryRegion,pa),8u);
    checkU32("size offset",(NVGspLibosU32)offsetof(NVGspLibosMemoryRegion,size),16u);
    checkU32("kind offset",(NVGspLibosU32)offsetof(NVGspLibosMemoryRegion,kind),24u);
    checkU32("loc offset",(NVGspLibosU32)offsetof(NVGspLibosMemoryRegion,loc),25u);
}

static void testAppendAfterExistingRegions(void) {
    std::printf("\n2. RMARGS appends after existing dense LibOS regions\n");
    NVGspLibosMemoryRegion list[NV_GSP_LIBOS_INIT_MAX_REGIONS]={};
    list[0]=region("LOG0",0x10000000ull,0x2000ull);
    list[1]=region("LOG1",0x20000000ull,0x3000ull);
    const NVGspLibosMemoryRegion before0=list[0], before1=list[1];

    NVGspLibosInitPlan p={};
    checkU32("verdict",nvGspApplyRmArgsRegion(list,sizeof(list),0x0000001234500000ull,4096ull,&p),NV_GSP_LIBOS_INIT_OK);
    checkU32("index",p.rmArgsIndex,2u);
    checkU32("terminator",p.terminatorIndex,3u);
    checkU32("before count",p.regionsBeforeRmArgs,2u);
    checkU32("used bytes",p.usedBytesAfterAppend,96u);
    check("prefix 0 preserved",std::memcmp(&list[0],&before0,sizeof(before0))==0);
    check("prefix 1 preserved",std::memcmp(&list[1],&before1,sizeof(before1))==0);
    checkU64("rmargs id",list[2].id8,NV_GSP_LIBOS_RMARGS_ID);
    checkU64("rmargs address",list[2].pa,0x0000001234500000ull);
    checkU64("rmargs size",list[2].size,4096ull);
    checkU32("rmargs kind",list[2].kind,NV_GSP_LIBOS_REGION_CONTIGUOUS);
    checkU32("rmargs loc",list[2].loc,NV_GSP_LIBOS_REGION_LOC_SYSMEM);
    check("terminator remains zero",nvGspLibosRegionEmpty(list[3]));
}

static void testEmptyList(void) {
    std::printf("\n3. empty list places RMARGS in slot zero and leaves slot one zero\n");
    NVGspLibosMemoryRegion list[NV_GSP_LIBOS_INIT_MAX_REGIONS]={};
    NVGspLibosInitPlan p={};
    checkU32("verdict",nvGspApplyRmArgsRegion(list,sizeof(list),0x40000000ull,4096ull,&p),NV_GSP_LIBOS_INIT_OK);
    checkU32("index",p.rmArgsIndex,0u);
    checkU32("terminator",p.terminatorIndex,1u);
    checkU64("slot0 id",list[0].id8,NV_GSP_LIBOS_RMARGS_ID);
    check("slot1 empty",nvGspLibosRegionEmpty(list[1]));
}

static void testRefusalsAtomic(void) {
    std::printf("\n4. malformed lists and RMARGS inputs refuse atomically\n");
    NVGspLibosMemoryRegion list[NV_GSP_LIBOS_INIT_MAX_REGIONS]={};
    list[0]=region("LOG0",0x10000000ull,0x1000ull);
    NVGspLibosMemoryRegion before[NV_GSP_LIBOS_INIT_MAX_REGIONS];
    std::memcpy(before,list,sizeof(list));
    NVGspLibosInitPlan p;
    std::memset(&p,0xa5,sizeof(p));
    const NVGspLibosInitPlan beforePlan=p;

    checkU32("misaligned address",nvGspApplyRmArgsRegion(list,sizeof(list),0x1234500080ull,4096ull,&p),NV_GSP_LIBOS_INIT_BAD_RMARGS_ADDRESS);
    check("misaligned list atomic",std::memcmp(list,before,sizeof(list))==0);
    check("misaligned plan atomic",std::memcmp(&p,&beforePlan,sizeof(p))==0);
    checkU32("zero address",nvGspApplyRmArgsRegion(list,sizeof(list),0ull,4096ull,&p),NV_GSP_LIBOS_INIT_BAD_RMARGS_ADDRESS);
    checkU32("bad size",nvGspApplyRmArgsRegion(list,sizeof(list),0x1234500000ull,8192ull,&p),NV_GSP_LIBOS_INIT_BAD_RMARGS_SIZE);
    checkU32("short list",nvGspApplyRmArgsRegion(list,4095u,0x1234500000ull,4096ull,&p),NV_GSP_LIBOS_INIT_LIST_TOO_SHORT);
    checkU32("null list",nvGspApplyRmArgsRegion(nullptr,sizeof(list),0x1234500000ull,4096ull,&p),NV_GSP_LIBOS_INIT_NULL_LIST);
    checkU32("null plan",nvGspApplyRmArgsRegion(list,sizeof(list),0x1234500000ull,4096ull,nullptr),NV_GSP_LIBOS_INIT_NULL_OUTPUT);

    NVGspLibosMemoryRegion duplicate[NV_GSP_LIBOS_INIT_MAX_REGIONS]={};
    duplicate[0]=region("RMARGS",0x50000000ull,4096ull);
    NVGspLibosMemoryRegion duplicateBefore[NV_GSP_LIBOS_INIT_MAX_REGIONS];
    std::memcpy(duplicateBefore,duplicate,sizeof(duplicate));
    checkU32("duplicate RMARGS",nvGspApplyRmArgsRegion(duplicate,sizeof(duplicate),0x60000000ull,4096ull,&p),NV_GSP_LIBOS_INIT_DUPLICATE_RMARGS);
    check("duplicate atomic",std::memcmp(duplicate,duplicateBefore,sizeof(duplicate))==0);

    NVGspLibosMemoryRegion sparse[NV_GSP_LIBOS_INIT_MAX_REGIONS]={};
    sparse[0]=region("LOG0",0x10000000ull,4096ull);
    sparse[2]=region("LOG2",0x20000000ull,4096ull);
    checkU32("sparse",nvGspApplyRmArgsRegion(sparse,sizeof(sparse),0x60000000ull,4096ull,&p),NV_GSP_LIBOS_INIT_SPARSE_LIST);

    NVGspLibosMemoryRegion full[NV_GSP_LIBOS_INIT_MAX_REGIONS]={};
    for (NVGspLibosU32 i=0u;i<NV_GSP_LIBOS_INIT_MAX_REGIONS-1u;++i) {
        full[i]=region("LOG",0x10000000ull+(NVGspLibosU64)i*0x1000ull,4096ull);
        full[i].id8+=(NVGspLibosU64)i+1ull;
    }
    checkU32("no terminator after append",nvGspApplyRmArgsRegion(full,sizeof(full),0x70000000ull,4096ull,&p),NV_GSP_LIBOS_INIT_LIST_FULL);
}

static void testMailboxPlan(void) {
    std::printf("\n5. TU102/GA107 mailbox handoff is low dword then high dword\n");
    NVGspLibosMailboxPlan p={};
    const NVGspLibosU64 addr=0x00000012abcdf000ull;
    checkU32("verdict",nvGspPlanLibosMailboxWrites(addr,&p),NV_GSP_LIBOS_MAILBOX_OK);
    checkU64("address",p.listGpuAddress,addr);
    checkU32("write0 reg",p.writes[0].reg,0x00110040u);
    checkU32("write0 value",p.writes[0].value,0xabcdf000u);
    checkU32("write1 reg",p.writes[1].reg,0x00110044u);
    checkU32("write1 value",p.writes[1].value,0x00000012u);

    NVGspLibosMailboxPlan poison;
    std::memset(&poison,0xa5,sizeof(poison));
    const NVGspLibosMailboxPlan before=poison;
    checkU32("misaligned",nvGspPlanLibosMailboxWrites(addr+1ull,&poison),NV_GSP_LIBOS_MAILBOX_BAD_ADDRESS);
    check("mailbox atomic",std::memcmp(&poison,&before,sizeof(poison))==0);
    checkU32("zero",nvGspPlanLibosMailboxWrites(0ull,&poison),NV_GSP_LIBOS_MAILBOX_BAD_ADDRESS);
    checkU32("null",nvGspPlanLibosMailboxWrites(addr,nullptr),NV_GSP_LIBOS_MAILBOX_NULL_OUTPUT);
}

static void testVerdicts(void) {
    std::printf("\n6. verdict families\n");
    for (NVGspLibosU32 v=0u;v<NV_GSP_LIBOS_INIT_LIMIT;++v) {
        check("init named",std::strcmp(nvGspLibosInitVerdictName(v),"unknown")!=0);
        check("init success",nvGspLibosInitSucceeded(v)==(v==NV_GSP_LIBOS_INIT_OK));
    }
    for (NVGspLibosU32 v=0u;v<NV_GSP_LIBOS_MAILBOX_LIMIT;++v) {
        check("mailbox named",std::strcmp(nvGspLibosMailboxVerdictName(v),"unknown")!=0);
        check("mailbox success",nvGspLibosMailboxSucceeded(v)==(v==NV_GSP_LIBOS_MAILBOX_OK));
    }
}

static void testColdBoot610Backing(void) {
    constexpr unsigned pageBytes = 4096;
    NVGspCachedArgs610Input args = {};
    checkU32("cold queue layout", nvGspBuildQueuePlan610(0, &args.queue), NV_GSP_QUEUE_PLAN_OK);
    std::vector<NVGspLibosU64> pages(args.queue.pageTableEntryCount);
    for (std::size_t i = 0; i < pages.size(); ++i)
        pages[i] = 0x123456780000ull + 0x3000ull * i;
    args.queueTableAddress = pages.front();

    NVGspLibosMemoryRegion list[NV_GSP_LIBOS_INIT_MAX_REGIONS] = {};
    std::vector<unsigned char> rmArgs(pageBytes + 1, 0xa5);
    std::vector<unsigned char> shared(args.queue.sharedBytes + 1, 0xa5);
    NVGspLibos610Backing backing = {list, sizeof(list), 0x135002000ull,
        rmArgs.data(), pageBytes, 0x246001000ull, shared.data(), args.queue.sharedBytes,
        pages.data(), args.queue.pageTableEntryCount, {}};
    NVLibosTestLogs logs;
    logs.bind(backing);
    NVGspLibosMailboxPlan mailbox = {};
    const auto untouchedRmArgs = rmArgs;
    const auto untouchedShared = shared;
    NVGspLibosMemoryRegion untouchedList[NV_GSP_LIBOS_INIT_MAX_REGIONS];
    std::memcpy(untouchedList, list, sizeof(list));
    const auto refuses = [&](const char *label, const NVGspCachedArgs610Input &requested,
                             const NVGspLibos610Backing &memory, NVGspLibos610Status expected) {
        checkU32(label, nvGspStageLibos610(requested, memory, &mailbox), expected);
        check("refusal preserves all backing and mailbox", rmArgs == untouchedRmArgs && shared == untouchedShared &&
              !mailbox.listGpuAddress && std::memcmp(list, untouchedList, sizeof(list)) == 0 &&
              logs.buffers[0].front() == 0xa5 && logs.buffers[NV_GSP_LIBOS_610_LOG_COUNT - 1].back() == 0xa5);
    };
    auto wrongArgs = args;
    wrongArgs.queueTableAddress = pages[1];
    refuses("RMARGS cannot name a different queue table", wrongArgs, backing, NV_GSP_LIBOS_610_ERR_QUEUE);
    wrongArgs = args;
    for (auto field : {&NVGspCachedArgs610Input::profiler, &NVGspCachedArgs610Input::stateMonitor,
                       &NVGspCachedArgs610Input::bindata}) {
        wrongArgs.*field = {pages.back(), pageBytes};
        refuses("optional mapping without ownership is refused", wrongArgs, backing, NV_GSP_LIBOS_610_ERR_RMARGS);
        wrongArgs.*field = {};
    }
    auto wrongBacking = backing;
    wrongBacking.rmArgs = shared.data() + pageBytes;
    refuses("aliased CPU pages refused", args, wrongBacking, NV_GSP_LIBOS_610_ERR_ALIAS);
    wrongBacking = backing;
    wrongBacking.rmArgsAddress = pages.back();
    refuses("queue page cannot alias RMARGS in the device domain", args, wrongBacking, NV_GSP_LIBOS_610_ERR_QUEUE);
    wrongBacking = backing;
    wrongBacking.sharedBytes--;
    refuses("truncated queue backing refused", args, wrongBacking, NV_GSP_LIBOS_610_ERR_QUEUE);
    wrongBacking.sharedBytes += 2;
    refuses("queue backing must cover exactly the mapped pages", args, wrongBacking, NV_GSP_LIBOS_610_ERR_QUEUE);
    wrongBacking = backing;
    wrongBacking.logs[0].address = pages[1];
    refuses("log extent cannot overlap the queue", args, wrongBacking, NV_GSP_LIBOS_610_ERR_LOG);
    wrongBacking = backing;
    wrongBacking.logs[7].cpu = logs.buffers[0].data();
    refuses("last log cannot alias earlier storage", args, wrongBacking, NV_GSP_LIBOS_610_ERR_LOG);

    checkU32("cold backing staged", nvGspStageLibos610(args, backing, &mailbox), NV_GSP_LIBOS_610_OK);
    checkU64("mailboxes name the staged list", ((NVGspLibosU64)mailbox.writes[1].value << 32) |
             mailbox.writes[0].value, backing.listAddress);
    const char *const names[] = {"LOGINIT", "LOGINTR", "LOGRM", "LOGMNOC", "LOGDBG", "LOGROOT", "LOGRMON", "LOGKRNL"};
    for (unsigned i = 0; i < sizeof(names) / sizeof(*names); ++i) {
        const auto &log = backing.logs[i];
        const unsigned bytes = i == 5 || i == 6 ? 0x1000u : 0x10000u;
        check("GA107 log order, extent and ring initialization", list[i].id8 == nvGspGenerateInitArgId(names[i]) &&
              list[i].pa == log.address && list[i].size == bytes && nvGspReadLe64(log.cpu) == 0 &&
              nvGspReadLe64(log.cpu + 8) == log.address && log.cpu[bytes - 1] == 0);
    }
    checkU64("RMARGS entry names its mapped page", list[8].pa, backing.rmArgsAddress);
    checkU64("RMARGS entry covers full page", list[8].size, pageBytes);
    check("RMARGS identity and terminator", list[8].id8 == nvGspGenerateInitArgId("RMARGS") && nvGspLibosRegionEmpty(list[9]));
    const auto readAddress = [](const unsigned char *bytes) {
        return ((NVGspLibosU64)nvGspReadLe32(bytes + 4) << 32) | nvGspReadLe32(bytes);
    };
    checkU64("RMARGS points at table entry zero", readAddress(rmArgs.data()), readAddress(shared.data()));
    bool tableMatches = true;
    for (std::size_t i = 0; i < pages.size(); ++i)
        tableMatches &= readAddress(shared.data() + i * 8) == pages[i];
    check("all queue IOVAs serialized in mapping order", tableMatches);
    const auto *command = shared.data() + args.queue.commandQueueOffset;
    check("cold command header ready for completion", nvGspReadLe32(command + 4) == 0x40000 &&
          nvGspReadLe32(command + 12) == 63 && nvGspReadLe32(command + 16) == 0 &&
          nvGspReadLe32(command + 28) == pageBytes);
    check("padding and status queue start cleared", rmArgs[pageBytes - 1] == 0 &&
          shared[pageBytes - 1] == 0 && shared[args.queue.statusQueueOffset] == 0 && shared[shared.size() - 2] == 0);
    check("bytes past mapped spans preserved", rmArgs.back() == 0xa5 && shared.back() == 0xa5);
    check("canonical backing matches", nvGspLibos610BackingMatches(args.queue, backing));
    for (unsigned offset : {88u, 104u, 120u, 136u}) {
        rmArgs[offset] = 1;
        check("changed optional mapping is refused", !nvGspLibos610BackingMatches(args.queue, backing));
        rmArgs[offset] = 0;
    }
}

int main(void) {
    std::printf("NVGspLibosInit.hpp -- LibOS region list + mailbox handoff\n");
    testAbi();
    testAppendAfterExistingRegions();
    testEmptyList();
    testRefusalsAtomic();
    testMailboxPlan();
    testVerdicts();
    testColdBoot610Backing();
    std::printf("\n%d checks, %d failures\n",gChecks,gFailures);
    return gFailures?1:0;
}
