// SPDX-License-Identifier: MIT
// Pure LibOS memory-region-list + TU102/GA107 boot-args mailbox contract.
#ifndef NV_GSP_LIBOS_INIT_HPP
#define NV_GSP_LIBOS_INIT_HPP

#include "NVGspCachedArgs.hpp"
#include "NVGspFwContainer.hpp"
#include "NVGspQueueTx.hpp"

using NVGspLibosU8  = unsigned char;
using NVGspLibosU32 = unsigned int;
using NVGspLibosU64 = unsigned long long;

// NVIDIA open RM, libos_init_args.h and kernel_gsp_tu102.c.
#define NV_GSP_LIBOS_INIT_LIST_BYTES              4096u
#define NV_GSP_LIBOS_INIT_REGION_BYTES            32u
#define NV_GSP_LIBOS_INIT_MAX_REGIONS             128u
#define NV_GSP_LIBOS_MAILBOX0_REG_TU102           0x00110040u
#define NV_GSP_LIBOS_MAILBOX1_REG_TU102           0x00110044u

#define NV_GSP_LIBOS_INIT_NOT_ATTEMPTED           0u
#define NV_GSP_LIBOS_INIT_OK                      1u
#define NV_GSP_LIBOS_INIT_NULL_LIST               2u
#define NV_GSP_LIBOS_INIT_NULL_OUTPUT             3u
#define NV_GSP_LIBOS_INIT_LIST_TOO_SHORT          4u
#define NV_GSP_LIBOS_INIT_BAD_RMARGS_ADDRESS      5u
#define NV_GSP_LIBOS_INIT_BAD_RMARGS_SIZE         6u
#define NV_GSP_LIBOS_INIT_DUPLICATE_RMARGS        7u
#define NV_GSP_LIBOS_INIT_SPARSE_LIST             8u
#define NV_GSP_LIBOS_INIT_LIST_FULL               9u
#define NV_GSP_LIBOS_INIT_LIMIT                   10u

#define NV_GSP_LIBOS_MAILBOX_NOT_ATTEMPTED        0u
#define NV_GSP_LIBOS_MAILBOX_OK                   1u
#define NV_GSP_LIBOS_MAILBOX_NULL_OUTPUT          2u
#define NV_GSP_LIBOS_MAILBOX_BAD_ADDRESS          3u
#define NV_GSP_LIBOS_MAILBOX_LIMIT                4u

struct NVGspLibosInitPlan {
    NVGspLibosU32 rmArgsIndex;
    NVGspLibosU32 terminatorIndex;
    NVGspLibosU32 regionsBeforeRmArgs;
    NVGspLibosU32 usedBytesAfterAppend;
    NVGspLibosMemoryRegion rmArgsRegion;
};

struct NVGspLibosMailboxWrite {
    NVGspLibosU32 reg;
    NVGspLibosU32 value;
};

struct NVGspLibosMailboxPlan {
    NVGspLibosU64 listGpuAddress;
    NVGspLibosMailboxWrite writes[2];
};

static inline bool nvGspLibosInitSucceeded(NVGspLibosU32 verdict)
{
    return verdict == NV_GSP_LIBOS_INIT_OK;
}

static inline const char *nvGspLibosInitVerdictName(NVGspLibosU32 verdict)
{
    switch (verdict) {
        case NV_GSP_LIBOS_INIT_NOT_ATTEMPTED:      return "not-attempted";
        case NV_GSP_LIBOS_INIT_OK:                 return "ok";
        case NV_GSP_LIBOS_INIT_NULL_LIST:          return "null-list";
        case NV_GSP_LIBOS_INIT_NULL_OUTPUT:        return "null-output";
        case NV_GSP_LIBOS_INIT_LIST_TOO_SHORT:     return "list-too-short";
        case NV_GSP_LIBOS_INIT_BAD_RMARGS_ADDRESS: return "bad-rmargs-address";
        case NV_GSP_LIBOS_INIT_BAD_RMARGS_SIZE:    return "bad-rmargs-size";
        case NV_GSP_LIBOS_INIT_DUPLICATE_RMARGS:   return "duplicate-rmargs";
        case NV_GSP_LIBOS_INIT_SPARSE_LIST:        return "sparse-list";
        case NV_GSP_LIBOS_INIT_LIST_FULL:          return "list-full";
        default:                                    return "unknown";
    }
}

static inline bool nvGspLibosMailboxSucceeded(NVGspLibosU32 verdict)
{
    return verdict == NV_GSP_LIBOS_MAILBOX_OK;
}

static inline const char *nvGspLibosMailboxVerdictName(NVGspLibosU32 verdict)
{
    switch (verdict) {
        case NV_GSP_LIBOS_MAILBOX_NOT_ATTEMPTED: return "not-attempted";
        case NV_GSP_LIBOS_MAILBOX_OK:            return "ok";
        case NV_GSP_LIBOS_MAILBOX_NULL_OUTPUT:   return "null-output";
        case NV_GSP_LIBOS_MAILBOX_BAD_ADDRESS:   return "bad-address";
        default:                                  return "unknown";
    }
}

static inline bool nvGspLibosRegionEmpty(const NVGspLibosMemoryRegion &r)
{
    if (r.id8 || r.pa || r.size || r.kind || r.loc) return false;
    for (NVGspLibosU32 i = 0u; i < sizeof(r.padding); ++i)
        if (r.padding[i] != 0u) return false;
    return true;
}

// NVIDIA zeroes the entire 4 KiB LibOS init page and then fills entries in
// increasing index order. Preserve that dense-list contract: once the first
// zero entry is observed, every later entry must also be zero. Keep one zero
// entry after RMARGS as an explicit conservative terminator rather than filling
// all 128 slots.
static inline NVGspLibosU32 nvGspPlanAppendRmArgsRegion(
    const NVGspLibosMemoryRegion *list,
    NVGspLibosU32 listBytes,
    NVGspLibosU64 rmArgsGpuAddress,
    NVGspLibosU64 rmArgsBytes,
    NVGspLibosInitPlan *out)
{
    if (!list) return NV_GSP_LIBOS_INIT_NULL_LIST;
    if (!out) return NV_GSP_LIBOS_INIT_NULL_OUTPUT;
    if (listBytes < NV_GSP_LIBOS_INIT_LIST_BYTES)
        return NV_GSP_LIBOS_INIT_LIST_TOO_SHORT;
    if (!rmArgsGpuAddress ||
        (rmArgsGpuAddress & (NV_GSP_QUEUE_PAGE_BYTES - 1u)) != 0ull)
        return NV_GSP_LIBOS_INIT_BAD_RMARGS_ADDRESS;
    if (rmArgsBytes != NV_GSP_CACHED_ARGS_PAGE_BYTES)
        return NV_GSP_LIBOS_INIT_BAD_RMARGS_SIZE;

    NVGspLibosU32 firstEmpty = NV_GSP_LIBOS_INIT_MAX_REGIONS;
    bool sawEmpty = false;
    for (NVGspLibosU32 i = 0u; i < NV_GSP_LIBOS_INIT_MAX_REGIONS; ++i) {
        const bool empty = nvGspLibosRegionEmpty(list[i]);
        if (list[i].id8 == NV_GSP_LIBOS_RMARGS_ID && !empty)
            return NV_GSP_LIBOS_INIT_DUPLICATE_RMARGS;
        if (empty) {
            if (!sawEmpty) firstEmpty = i;
            sawEmpty = true;
        }
        else if (sawEmpty) {
            return NV_GSP_LIBOS_INIT_SPARSE_LIST;
        }
    }

    // Reserve one zero slot following RMARGS. Open RM starts from a zeroed page;
    // retaining that sentinel means future runtime code never needs to infer an
    // implicit count from a fully populated 4 KiB array.
    if (firstEmpty >= NV_GSP_LIBOS_INIT_MAX_REGIONS - 1u)
        return NV_GSP_LIBOS_INIT_LIST_FULL;

    NVGspLibosInitPlan staged = {};
    staged.rmArgsIndex = firstEmpty;
    staged.terminatorIndex = firstEmpty + 1u;
    staged.regionsBeforeRmArgs = firstEmpty;
    staged.usedBytesAfterAppend = (firstEmpty + 1u) * NV_GSP_LIBOS_INIT_REGION_BYTES;
    staged.rmArgsRegion.id8 = NV_GSP_LIBOS_RMARGS_ID;
    staged.rmArgsRegion.pa = rmArgsGpuAddress;
    staged.rmArgsRegion.size = rmArgsBytes;
    staged.rmArgsRegion.kind = NV_GSP_LIBOS_REGION_CONTIGUOUS;
    staged.rmArgsRegion.loc = NV_GSP_LIBOS_REGION_LOC_SYSMEM;
    for (NVGspLibosU32 i = 0u; i < sizeof(staged.rmArgsRegion.padding); ++i)
        staged.rmArgsRegion.padding[i] = 0u;
    *out = staged;
    return NV_GSP_LIBOS_INIT_OK;
}

static inline NVGspLibosU32 nvGspApplyRmArgsRegion(
    NVGspLibosMemoryRegion *list,
    NVGspLibosU32 listBytes,
    NVGspLibosU64 rmArgsGpuAddress,
    NVGspLibosU64 rmArgsBytes,
    NVGspLibosInitPlan *outPlan)
{
    if (!list) return NV_GSP_LIBOS_INIT_NULL_LIST;
    if (!outPlan) return NV_GSP_LIBOS_INIT_NULL_OUTPUT;

    NVGspLibosInitPlan staged = {};
    const NVGspLibosU32 verdict = nvGspPlanAppendRmArgsRegion(
        list, listBytes, rmArgsGpuAddress, rmArgsBytes, &staged);
    if (verdict != NV_GSP_LIBOS_INIT_OK)
        return verdict;

    list[staged.rmArgsIndex] = staged.rmArgsRegion;
    *outPlan = staged;
    return NV_GSP_LIBOS_INIT_OK;
}

// TU102's GSP bootstrap HAL is also used for GA10x. Open RM writes the GPU
// address of pLibosInitArgumentsDescriptor to MAILBOX0 (low 32) then MAILBOX1
// (high 32). This helper only plans those writes; it never performs MMIO.
static inline NVGspLibosU32 nvGspPlanLibosMailboxWrites(
    NVGspLibosU64 listGpuAddress,
    NVGspLibosMailboxPlan *out)
{
    if (!out) return NV_GSP_LIBOS_MAILBOX_NULL_OUTPUT;
    if (!listGpuAddress ||
        (listGpuAddress & (NV_GSP_QUEUE_PAGE_BYTES - 1u)) != 0ull)
        return NV_GSP_LIBOS_MAILBOX_BAD_ADDRESS;

    NVGspLibosMailboxPlan staged = {};
    staged.listGpuAddress = listGpuAddress;
    staged.writes[0].reg = NV_GSP_LIBOS_MAILBOX0_REG_TU102;
    staged.writes[0].value = (NVGspLibosU32)(listGpuAddress & 0xffffffffull);
    staged.writes[1].reg = NV_GSP_LIBOS_MAILBOX1_REG_TU102;
    staged.writes[1].value = (NVGspLibosU32)(listGpuAddress >> 32);
    *out = staged;
    return NV_GSP_LIBOS_MAILBOX_OK;
}

// GA107 bare-metal LibOS 3 release defaults. The order is the allocation
// order in kernel_gsp.c, with LOGKRNL following the task logs.
struct NVGspLibos610LogSpec { const char *name; NVGspLibosU32 bytes; };
static constexpr NVGspLibos610LogSpec NV_GSP_LIBOS_610_LOGS[] = {
    {"LOGINIT", 0x10000}, {"LOGINTR", 0x10000}, {"LOGRM", 0x10000},
    {"LOGMNOC", 0x10000}, {"LOGDBG", 0x10000}, {"LOGROOT", 0x1000},
    {"LOGRMON", 0x1000}, {"LOGKRNL", 0x10000}
};
constexpr unsigned NV_GSP_LIBOS_610_LOG_COUNT = sizeof(NV_GSP_LIBOS_610_LOGS) / sizeof(*NV_GSP_LIBOS_610_LOGS);

struct NVGspLibos610Log {
    NVGspLibosU8 *cpu;
    NVGspLibosU64 address;
    NVGspLibosU32 bytes;
};

struct NVGspLibos610Backing {
    NVGspLibosMemoryRegion *list;
    NVGspLibosU32 listBytes;
    NVGspLibosU64 listAddress;
    NVGspLibosU8 *rmArgs;
    NVGspLibosU32 rmArgsBytes;
    NVGspLibosU64 rmArgsAddress;
    NVGspLibosU8 *shared;
    NVGspLibosU32 sharedBytes;
    const NVGspLibosU64 *queuePages; // Device addresses in shared descriptor order.
    NVGspLibosU32 queuePageCount;
    NVGspLibos610Log logs[NV_GSP_LIBOS_610_LOG_COUNT];
};

enum NVGspLibos610Status {
    NV_GSP_LIBOS_610_OK,
    NV_GSP_LIBOS_610_ERR_BACKING,
    NV_GSP_LIBOS_610_ERR_ALIAS,
    NV_GSP_LIBOS_610_ERR_LIST,
    NV_GSP_LIBOS_610_ERR_QUEUE,
    NV_GSP_LIBOS_610_ERR_RMARGS,
    NV_GSP_LIBOS_610_ERR_LOG
};

// Page starts are aligned. An address inside the log extent aliases it.
static inline bool nvGspLibos610LogContains(const NVGspLibos610Log &log, NVGspLibosU64 address)
{
    return address >= log.address && address - log.address < log.bytes;
}

static inline bool nvGspLibos610LogsValid(const NVGspLibos610Backing &b,
                                         const NVGspLibosMailboxPlan *output = nullptr,
                                         const NVGspCachedArgs610Input *args = nullptr)
{
    for (unsigned i = 0; i < NV_GSP_LIBOS_610_LOG_COUNT; ++i) {
        const auto &log = b.logs[i];
        if (!log.cpu || !log.address || log.bytes != NV_GSP_LIBOS_610_LOGS[i].bytes ||
            (log.address & (NV_GSP_QUEUE_PAGE_BYTES - 1u)) || log.bytes - 1u > ~0ull - log.address ||
            nvGspLibos610LogContains(log, b.listAddress) || nvGspLibos610LogContains(log, b.rmArgsAddress) ||
            nvGspFwOutputAliases(log.cpu, log.bytes, b.list, b.listBytes) ||
            nvGspFwOutputAliases(log.cpu, log.bytes, b.rmArgs, b.rmArgsBytes) ||
            nvGspFwOutputAliases(log.cpu, log.bytes, b.shared, b.sharedBytes) ||
            nvGspFwOutputAliases(log.cpu, log.bytes, b.queuePages, b.queuePageCount * sizeof(*b.queuePages)) ||
            nvGspFwOutputAliases(log.cpu, log.bytes, &b, sizeof(b)) ||
            (output && nvGspFwOutputAliases(log.cpu, log.bytes, output, sizeof(*output))) ||
            (args && nvGspFwOutputAliases(log.cpu, log.bytes, args, sizeof(*args)))) return false;
        for (unsigned j = 0; j < i; ++j) {
            const auto &earlier = b.logs[j];
            if (nvGspFwOutputAliases(log.cpu, log.bytes, earlier.cpu, earlier.bytes) ||
                nvGspLibos610LogContains(log, earlier.address) || nvGspLibos610LogContains(earlier, log.address))
                return false;
        }
        for (NVGspLibosU32 j = 0; j < b.queuePageCount; ++j)
            if (nvGspLibos610LogContains(log, b.queuePages[j])) return false;
    }
    return true;
}

// Stage cold 610 LibOS 3 logs, queue and arguments in caller-owned mappings.
// Publish and synchronize the completed pages together before issuing MMIO.
static inline NVGspLibos610Status nvGspStageLibos610(
    const NVGspCachedArgs610Input &args, const NVGspLibos610Backing &backing,
    NVGspLibosMailboxPlan *mailbox)
{
    struct CpuSpan { const void *pointer; NVGspLibosU64 bytes; };
    const auto &queue = args.queue;
    if (!mailbox || !backing.list || backing.listBytes != NV_GSP_LIBOS_INIT_LIST_BYTES ||
        !backing.rmArgs || backing.rmArgsBytes != NV_GSP_CACHED_ARGS_PAGE_BYTES ||
        !backing.shared || !backing.queuePages)
        return NV_GSP_LIBOS_610_ERR_BACKING;
    if (!nvGspQueuePlan610Valid(queue) || !nvGspQueueMemoryLayoutValid(&queue) ||
        backing.sharedBytes != queue.sharedBytes ||
        backing.queuePageCount != queue.pageTableEntryCount)
        return NV_GSP_LIBOS_610_ERR_QUEUE;

    const CpuSpan writable[] = {{backing.list, NV_GSP_LIBOS_INIT_LIST_BYTES},
        {backing.rmArgs, NV_GSP_CACHED_ARGS_PAGE_BYTES}, {backing.shared, queue.sharedBytes},
        {mailbox, sizeof(*mailbox)}};
    const CpuSpan readable[] = {{&args, sizeof(args)}, {&backing, sizeof(backing)},
        {backing.queuePages, backing.queuePageCount * sizeof(*backing.queuePages)}};
    for (unsigned i = 0; i < sizeof(writable) / sizeof(writable[0]); ++i) {
        for (const auto &source : readable)
            if (nvGspFwOutputAliases(writable[i].pointer, writable[i].bytes, source.pointer, source.bytes))
                return NV_GSP_LIBOS_610_ERR_ALIAS;
        for (unsigned j = 0; j < i; ++j)
            if (nvGspFwOutputAliases(writable[i].pointer, writable[i].bytes, writable[j].pointer, writable[j].bytes))
                return NV_GSP_LIBOS_610_ERR_ALIAS;
    }

    NVGspLibosMailboxPlan stagedMailbox = {};
    if (nvGspPlanLibosMailboxWrites(backing.listAddress, &stagedMailbox) != NV_GSP_LIBOS_MAILBOX_OK ||
        !backing.rmArgsAddress || (backing.rmArgsAddress & (NV_GSP_QUEUE_PAGE_BYTES - 1u)) ||
        backing.listAddress == backing.rmArgsAddress)
        return NV_GSP_LIBOS_610_ERR_LIST;

    NVGspMsgqTxHeaderPlan tx = {};
    if (nvGspValidateQueuePageAddresses(backing.queuePages, backing.queuePageCount) != NV_GSP_QUEUE_MEMORY_OK ||
        args.queueTableAddress != backing.queuePages[0] ||
        nvGspBuildMsgqTxHeader(queue.commandQueueBytes, &tx) != NV_GSP_QUEUE_TX_OK)
        return NV_GSP_LIBOS_610_ERR_QUEUE;
    for (NVGspLibosU32 i = 0; i < backing.queuePageCount; ++i) {
        const auto address = backing.queuePages[i];
        if (!address || address == backing.listAddress || address == backing.rmArgsAddress)
            return NV_GSP_LIBOS_610_ERR_QUEUE;
    }
    if (!nvGspLibos610LogsValid(backing, mailbox, &args)) return NV_GSP_LIBOS_610_ERR_LOG;

    // This owner has no retained mappings for the optional RMARGS regions.
    if (args.profiler.pa || args.profiler.size || args.stateMonitor.pa || args.stateMonitor.size ||
        args.bindata.pa || args.bindata.size)
        return NV_GSP_LIBOS_610_ERR_RMARGS;

    // The encoder refuses before modifying RMARGS. After it succeeds the
    // remaining stores have no refusal path.
    if (nvGspBuildCachedArgs610(args, backing.rmArgs, backing.rmArgsBytes) != NV_GSP_CACHED_ARGS_610_OK)
        return NV_GSP_LIBOS_610_ERR_RMARGS;
    for (NVGspLibosU32 i = NV_GSP_CACHED_ARGS_610_BYTES; i < NV_GSP_CACHED_ARGS_PAGE_BYTES; ++i)
        backing.rmArgs[i] = 0;
    for (NVGspLibosU32 i = 0; i < queue.sharedBytes; ++i)
        backing.shared[i] = 0;
    for (NVGspLibosU32 i = 0; i < backing.queuePageCount; ++i)
        for (unsigned byte = 0; byte < NV_GSP_QUEUE_PTE_BYTES; ++byte)
            backing.shared[i * NV_GSP_QUEUE_PTE_BYTES + byte] = (NVGspLibosU8)(backing.queuePages[i] >> (byte * 8u));
    for (unsigned i = 0; i < NV_GSP_MSGQ_TX_HEADER_DWORDS; ++i)
        for (unsigned byte = 0; byte < 4; ++byte)
            backing.shared[queue.commandQueueOffset + i * 4 + byte] = (NVGspLibosU8)(tx.dwords[i] >> (byte * 8u));
    for (unsigned i = 0; i < NV_GSP_LIBOS_INIT_MAX_REGIONS; ++i)
        backing.list[i] = {};
    for (unsigned i = 0; i < NV_GSP_LIBOS_610_LOG_COUNT; ++i) {
        const auto &log = backing.logs[i];
        for (NVGspLibosU32 byte = 0; byte < log.bytes; ++byte) log.cpu[byte] = 0;
        for (unsigned byte = 0; byte < 8; ++byte) log.cpu[8 + byte] = (NVGspLibosU8)(log.address >> (byte * 8u));
        backing.list[i] = {nvGspGenerateInitArgId(NV_GSP_LIBOS_610_LOGS[i].name), log.address, log.bytes,
            NV_GSP_LIBOS_REGION_CONTIGUOUS, NV_GSP_LIBOS_REGION_LOC_SYSMEM, {}};
    }
    backing.list[NV_GSP_LIBOS_610_LOG_COUNT] = {NV_GSP_LIBOS_RMARGS_ID,
        backing.rmArgsAddress, NV_GSP_CACHED_ARGS_PAGE_BYTES,
        NV_GSP_LIBOS_REGION_CONTIGUOUS, NV_GSP_LIBOS_REGION_LOC_SYSMEM, {}};
    *mailbox = stagedMailbox;
    return NV_GSP_LIBOS_610_OK;
}

// Recheck the immutable firmware lookup chain. The queue headers and rings
// can already contain firmware-owned state by the time completion runs.
static inline bool nvGspLibos610BackingMatches(const NVGspQueuePlan &queue,
                                                const NVGspLibos610Backing &backing)
{
    if (!backing.list || backing.listBytes != NV_GSP_LIBOS_INIT_LIST_BYTES ||
        !backing.rmArgs || backing.rmArgsBytes != NV_GSP_CACHED_ARGS_PAGE_BYTES ||
        !backing.listAddress || !backing.rmArgsAddress || backing.listAddress == backing.rmArgsAddress ||
        ((backing.listAddress | backing.rmArgsAddress) & (NV_GSP_QUEUE_PAGE_BYTES - 1u)) ||
        !nvGspQueueMemoryLayoutValid(&queue) || !backing.shared || backing.sharedBytes != queue.sharedBytes ||
        !backing.queuePages || backing.queuePageCount != queue.pageTableEntryCount)
        return false;

    const auto queuePageBytes = backing.queuePageCount * sizeof(*backing.queuePages);
    if (nvGspFwOutputAliases(backing.list, backing.listBytes, backing.rmArgs, backing.rmArgsBytes) ||
        nvGspFwOutputAliases(backing.list, backing.listBytes, backing.shared, backing.sharedBytes) ||
        nvGspFwOutputAliases(backing.rmArgs, backing.rmArgsBytes, backing.shared, backing.sharedBytes) ||
        nvGspFwOutputAliases(backing.shared, backing.sharedBytes, backing.queuePages, queuePageBytes) ||
        nvGspFwOutputAliases(backing.list, backing.listBytes, backing.queuePages, queuePageBytes) ||
        nvGspFwOutputAliases(backing.rmArgs, backing.rmArgsBytes, backing.queuePages, queuePageBytes) ||
        nvGspValidateQueuePageAddresses(backing.queuePages, backing.queuePageCount) != NV_GSP_QUEUE_MEMORY_OK ||
        !nvGspLibos610LogsValid(backing))
        return false;

    for (unsigned i = 0; i <= NV_GSP_LIBOS_610_LOG_COUNT; ++i) {
        const bool rmArgs = i == NV_GSP_LIBOS_610_LOG_COUNT;
        const auto &region = backing.list[i];
        const auto id = rmArgs ? NV_GSP_LIBOS_RMARGS_ID : nvGspGenerateInitArgId(NV_GSP_LIBOS_610_LOGS[i].name);
        const auto address = rmArgs ? backing.rmArgsAddress : backing.logs[i].address;
        const auto size = rmArgs ? NV_GSP_CACHED_ARGS_PAGE_BYTES : backing.logs[i].bytes;
        if (region.id8 != id || region.pa != address || region.size != size ||
            region.kind != NV_GSP_LIBOS_REGION_CONTIGUOUS || region.loc != NV_GSP_LIBOS_REGION_LOC_SYSMEM)
            return false;
        for (const auto byte : region.padding) if (byte) return false;
    }
    for (unsigned i = NV_GSP_LIBOS_610_LOG_COUNT + 1; i < NV_GSP_LIBOS_INIT_MAX_REGIONS; ++i)
        if (!nvGspLibosRegionEmpty(backing.list[i])) return false;

    const auto *args = backing.rmArgs;
    if (nvGspReadLe64(args) != backing.queuePages[0] || nvGspReadLe64(args + 8) != queue.pageTableEntryCount ||
        nvGspReadLe64(args + 16) != queue.commandQueueOffset || nvGspReadLe64(args + 24) != queue.statusQueueOffset ||
        nvGspReadLe64(args + 32) != queue.queueElementHeaderBytes || nvGspReadLe64(args + 40) != queue.queueElementMinBytes ||
        nvGspReadLe64(args + 48) != queue.queueElementMaxBytes || nvGspReadLe32(args + 56) != queue.queueHeaderAlignBytes ||
        nvGspReadLe32(args + 60) != queue.queueElementAlignShift)
        return false;
    // Four address/size pairs (profiler, sysmem heap, state monitor, bindata).
    for (unsigned i = 88; i < NV_GSP_CACHED_ARGS_610_BYTES; ++i)
        if (args[i]) return false;
    for (NVGspLibosU32 i = 0; i < backing.queuePageCount; ++i) {
        const auto address = backing.queuePages[i];
        if (!address || address == backing.listAddress || address == backing.rmArgsAddress ||
            nvGspReadLe64(backing.shared + i * NV_GSP_QUEUE_PTE_BYTES) != address) return false;
    }
    return true;
}

#endif // NV_GSP_LIBOS_INIT_HPP
