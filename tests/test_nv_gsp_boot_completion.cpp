// SPDX-License-Identifier: MIT
// Host execution only. The prefix is actually run against synthetic callbacks;
// Synthetic device facts also drive the 610.57.04 payload encoders through
// the same completion runner.
#include "NVGspBootCompletionRunner.hpp"
#include "NVGspInitPayload610.hpp"
#include "nv_fwsec_test_fixture.hpp"
#include "nv_libos_test_fixture.hpp"
#include "nv_bootloader_test_fixture.hpp"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <vector>

#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

static int gChecks = 0, gFailures = 0;
static void checkBool(const char *label, bool good)
{
    ++gChecks;
    if (!good) { ++gFailures; std::printf("FAIL: %s\n", label); }
}
static void checkStatus(const char *label, NVGspBootCompletionStatus got, NVGspBootCompletionStatus want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures; std::printf("FAIL: %s got=%s want=%s\n", label,
            nvGspBootCompletionStatusName(got), nvGspBootCompletionStatusName(want));
    }
}
static unsigned get(const unsigned char *p)
{
    return unsigned(p[0]) | unsigned(p[1]) << 8 | unsigned(p[2]) << 16 | unsigned(p[3]) << 24;
}
static void put(unsigned char *p, unsigned value)
{
    for (unsigned i = 0; i != 4; ++i) p[i] = static_cast<unsigned char>(value >> (8 * i));
}
static unsigned checksum(const std::vector<unsigned char> &bytes, unsigned length)
{
    unsigned sum = 0;
    for (unsigned i = 0; i < ((length + 7u) & ~7u); i += 4) sum ^= get(bytes.data() + i);
    return sum;
}
static void fixChecksum(std::vector<unsigned char> &bytes)
{
    put(bytes.data() + 8, 0);
    put(bytes.data() + 8, checksum(bytes, 16 + get(bytes.data() + 24)));
}
// Independent 610.57.04 golden wire layout: message_queue_priv.h:52-67 and
// g_rpc-message-header.h:41-52. No production frame/normalizer is used here.
static std::vector<unsigned char> record(unsigned function = 0x1001, unsigned sequence = 0,
    unsigned transport = 0, unsigned result = 0, const std::vector<unsigned char> &payload = {0})
{
    const unsigned length = 48 + static_cast<unsigned>(payload.size());
    std::vector<unsigned char> bytes((length + 4095u) & ~4095u, 0);
    put(bytes.data(), 0xc0000001); put(bytes.data() + 4, 0x2510de7e);
    put(bytes.data() + 12, transport);
    put(bytes.data() + 16, 0x03000000); put(bytes.data() + 20, 0x43505256);
    put(bytes.data() + 24, length - 16); put(bytes.data() + 28, function);
    put(bytes.data() + 32, result); put(bytes.data() + 36, 0);
    put(bytes.data() + 40, sequence); put(bytes.data() + 44, 0);
    if (!payload.empty()) std::memcpy(bytes.data() + 48, payload.data(), payload.size());
    fixChecksum(bytes);
    return bytes;
}

struct PrefixModel {
    std::map<unsigned, unsigned> regs = {{0x1103c0,0xa5a50020},{0x111668,0x111},
        {0x110624,0x10000010},{0x110600,0xa5a50112},
        {0x8403c0,0x55660002},{0x841668,0x111},{0x840624,0x90},{0x840600,0x115}};
    unsigned long long now = 100;
    bool fwStarted = false, secStarted = false, gspScrubStuck = false;
    unsigned fwError = 0, secError = 0, gspResets = 0;
    static NVU32 read(void *ctx, NVU32 reg)
    {
        auto &s = *static_cast<PrefixModel *>(ctx);
        if (reg == 0x1100f4) return 0x80000400u | (s.gspScrubStuck && s.gspResets >= 2 ? 0x1000u : 0u);
        if (reg == 0x8400f4) return 0x80000400;
        if ((reg == 0x111668 || reg == 0x841668) && s.regs[reg] == 0) return 1;
        if (reg == 0x110118 || reg == 0x840118) return 2;
        if (reg == 0x110100) return 0x40u | (s.fwStarted ? 0x10u : 0u);
        if (reg == 0x840100) return 0x40u | (s.secStarted ? 0x10u : 0u);
        if (reg == 0x1438) return s.fwError << 16;
        if (reg == 0x1fa828) return s.fwStarted ? 0x10 : 0;
        if (reg == 0x1fa824) return s.fwStarted ? 0x0123400f : 0;
        return s.regs[reg];
    }
    static void write(void *ctx, NVU32 reg, NVU32 value)
    {
        auto &s = *static_cast<PrefixModel *>(ctx); s.regs[reg] = value;
        if (reg == 0x1103c0 && (value & 1u)) ++s.gspResets;
        if (reg == 0x110130) s.fwStarted = true;
        if (reg == 0x840130) { s.secStarted = true; s.regs[0x840040] = s.secError; s.regs[0x840044] = 0x99; }
    }
    static bool time(void *ctx, unsigned long long *out) { *out = static_cast<PrefixModel *>(ctx)->now; return true; }
    static void delay(void *ctx, NVU32 us) { static_cast<PrefixModel *>(ctx)->now += us; }
};
struct Baseline {
    fwsec_test::Fixture fw;
    std::vector<unsigned char> booter, privateBooter;
    NVBootloaderTestFixture bootloader;
    NVGspBootPrefixInput input = {};
    NVGspBootPrefixBudget budget = {};
    NVGspBootPrefixResult prefix = {};
};
static NVGspBootPrefixResult runPrefix(const Baseline &b, unsigned fwError = 0, unsigned secError = 0, bool badGsp = false)
{
    PrefixModel model; model.fwError = fwError; model.secError = secError; model.gspScrubStuck = badGsp;
    NVGspBootIo io = {PrefixModel::read, PrefixModel::write, &model, true};
    NVGspRunTiming timing = {PrefixModel::time, PrefixModel::delay, &model};
    NVGspBootPrefixResult result = {};
    nvGspRunNormalBootPrefix(&b.input, &io, &timing, &b.budget, &result);
    return result;
}
static Baseline makeBaseline()
{
    Baseline b; b.fw = fwsec_test::make(checkBool); b.input.fwsec = b.fw.plan;
    auto &binding = b.input.bindings;
    const bool loaderReady = b.bootloader.load(NV_FIRMWARE_DIR "/bootloader-570.144.bin");
    checkBool("real read-only WPR bootloader opened", loaderReady);
    if (!loaderReady) return b;
    binding.bootloader = b.bootloader.bind(binding.wprImageInput, 0x30000000);
    NVGspGa107WprInput wi = {};
    wi.fbSize = 0x124000000ull; wi.vgaWorkspaceOffset = 0x123500000ull;
    wi.bootloaderSize = b.bootloader.plan.sourceBytes; wi.radix3ElfSize = 0x400000;
    NVGspGa107WprPlan layout = {};
    checkBool("prefix WPR fixture planned", nvGspPlanGa107ColdBootWpr(&wi, &layout) == NV_GSP_GA107_WPR_POLICY_OK);
    auto &w = binding.wprImageInput;
    w.layout = layout.layout; w.framebufferBytes = wi.fbSize;
    w.radix3ElfGpuAddress = 0x40000000; w.radix3ElfBytes = wi.radix3ElfSize;
    w.vgaWorkspaceOffset = wi.vgaWorkspaceOffset; w.vgaWorkspaceBytes = wi.fbSize - wi.vgaWorkspaceOffset;
    checkBool("prefix metadata fixture built", nvGspBuildColdBootWprMeta(&w, &binding.wprMetadata) == NV_GSP_WPR_IMAGE_OK);
    binding.wprMetadataDmaAddress = 0x234560000ull; binding.wprMetadataMappingBytes = 0x1000;
    binding.libosListDmaAddress = 0x345670000ull; binding.libosListMappingBytes = 0x1000;
    checkBool("prefix preparation fixture built", nvGspPlanGa107BootPrepare(0x177000a1,
        binding.libosListDmaAddress, 1000, &b.input.gsp) == NV_GSP_PREP_OK);
    std::ifstream file(NV_FIRMWARE_DIR "/booter_load-570.144.bin", std::ios::binary);
    checkBool("real read-only Booter fixture opened", file.good());
    b.booter.assign(std::istreambuf_iterator<char>(file), {});
    if (b.booter.empty()) return b;
    NVGspBooterHsPlan hs = {};
    checkBool("Booter fixture parsed", nvGspPlanBooterHs(b.booter.data(), b.booter.size(), &hs) == 0);
    NVGspBooterFuseObservation obs = {};
    obs.ucodeId = NV_GSP_GA107_BOOTER_HS_UCODE_ID;
    obs.registerOffset = NV_GSP_GA107_SEC2_UCODE_VERSION_BASE_REG +
        (obs.ucodeId - NV_GSP_GA107_SEC2_UCODE_FIRST_ID) * NV_GSP_GA107_SEC2_UCODE_VERSION_STRIDE;
    obs.rawFuse = 0; obs.fuseVersion = nvGspBooterFuseVersionFromMask(0); obs.valid = true;
    b.privateBooter.resize(hs.firmwareBytes);
    NVGspBooterFusePatchPlan patch = {};
    checkBool("Booter fixture private copy patched", nvGspBuildObservedBooterPrivateImage(b.booter.data(), b.booter.size(),
        &obs, b.privateBooter.data(), b.privateBooter.size(), &patch) == 0);
    NVGspBooterSec2Inputs in = {};
    in.firmwareDmaAddress = 0x223456780000ull; in.firmwareDmaBytes = b.privateBooter.size();
    in.wprMetaDmaBytes = binding.wprMetadataMappingBytes; in.chipId0 = 0x177000a1;
    in.imemCapacityBytes = in.dmemCapacityBytes = 0x10000;
    in.bareMetalSilicon = in.firmwareCoherentSysmem = in.firmwareGpuContiguous = in.wprMetaGpuContiguous = true;
    checkBool("SEC2 fixture planned", nvGspPlanGa107BooterSec2(b.booter.data(), b.booter.size(), &obs,
        b.privateBooter.data(), b.privateBooter.size(), binding.wprMetadataDmaAddress, &in, &b.input.sec2) == 0);
    b.budget.fwsec = {500,8,b.input.fwsec.stepCount}; b.budget.gsp = {500,8,28};
    b.budget.sec2 = {1000000,8,b.input.sec2.stepCount}; b.budget.maxElapsedUs = 10000000;
    b.prefix = runPrefix(b);
    checkBool("prefix was actually executed by production coordinator", b.prefix.status == NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION);
    checkBool("tail admission accepts actual successful prefix", nvGspBootCompletionPrefixValid(b.prefix));
    return b;
}

struct Event {
    char kind;
    unsigned offset, bytes, value;
};
struct Model {
    NVGspQueuePlan layout = {};
    std::vector<unsigned char> shared, tx, rx, info, registry;
    NVGspLibosMemoryRegion list[NV_GSP_LIBOS_INIT_MAX_REGIONS] = {};
    unsigned char rmArgs[NV_GSP_CACHED_ARGS_PAGE_BYTES] = {};
    std::vector<NVGspLibosU64> queuePages;
    NVGspLibos610Backing backing = {};
    NVLibosTestLogs logs;
    std::vector<std::vector<unsigned char>> records;
    std::vector<Event> journal;
    std::vector<unsigned char> dispatchedPayload;
    NVGspBootCompletionAttempt attempt = {};
    unsigned ioCalls = 0, timeCalls = 0, headReads = 0, linkReads = 0, serviceCalls = 0;
    unsigned failIo = 0, shortIo = 0, stubIo = 0, spoofReadIo = 0, rollbackAfterIo = 0;
    unsigned failClock = 0, rollbackClock = 0, jumpAfterIo = 0;
    unsigned long long jumpUs = 0, now = 0;
    unsigned cpuctl = 0x80, mailbox = 0;
    unsigned linkNotReadyReads = 0, delayRecordReads = 0, partialHeadReads = 0;
    unsigned healthUnavailableAt = 0, unhealthyAt = 0;
    unsigned producer = 0, visibleProducer = 0, producerCount = 63, entryOffset = 4096;
    std::size_t nextRecord = 0;
    bool activeRecord = false, freezeDelay = false, forceHead = false;
    unsigned forcedHead = 0;
    bool badPayload = false;
    const NVGspInitPayload610Expected *expectedPayloads = nullptr;
    NVGspBootCompletionInput *mutateInput = nullptr;
    NVGspBootCompletionIo *mutateIo = nullptr;
    NVGspBootCompletionBudget *mutateBudget = nullptr;

    explicit Model(const Baseline &b, unsigned statusBytes = 0)
    {
        nvGspBootCompletionQueueLayout(statusBytes, &layout);
        shared.assign(layout.sharedBytes, 0); tx.assign(65536, 0xcd); rx.assign(65536, 0xcd);
        info.resize(37); for (unsigned i = 0; i < info.size(); ++i) info[i] = static_cast<unsigned char>(0x90u + i);
        registry.assign(8, 0); put(registry.data(), 8);
        now = b.prefix.lastClockSample + 10;
        queuePages.resize(layout.pageTableEntryCount);
        for (std::size_t i = 0; i < queuePages.size(); ++i)
            queuePages[i] = 0x678900000ull + i * 0x3000ull;
        const auto listAddress = b.input.bindings.libosListDmaAddress;
        backing = {list, sizeof(list), listAddress, rmArgs, sizeof(rmArgs), listAddress + 4096,
            shared.data(), layout.sharedBytes, queuePages.data(), layout.pageTableEntryCount, {}};
        logs.bind(backing);
        NVGspCachedArgs610Input args = {};
        args.queue = layout;
        args.queueTableAddress = queuePages.front();
        NVGspLibosMailboxPlan listMailbox = {};
        if (nvGspStageLibos610(args, backing, &listMailbox) != NV_GSP_LIBOS_610_OK)
            checkBool("completion fixture cold backing staged", false);
        producerCount = layout.statusQueueBytes / 4096 - 1;
        const unsigned status[] = {0,layout.statusQueueBytes,4096,producerCount,0,1,32,4096};
        for (unsigned i = 0; i != 8; ++i) put(shared.data() + layout.statusQueueOffset + 4 * i, status[i]);
        records.push_back(record());
    }
    NVGspBootCompletionInput input(const Baseline &b)
    {
        NVGspBootCompletionInput p = {};
        p.prefix = &b.prefix; p.preparation = &b.input.gsp; p.bootloader = b.bootloader.container.data();
        p.bootloaderBytes = p.bootloaderCapacity = static_cast<NVU32>(b.bootloader.container.size());
        p.systemInfo = {info.data(), static_cast<NVU32>(info.size()), static_cast<NVU32>(info.size())};
        p.registry = {registry.data(), static_cast<NVU32>(registry.size()), static_cast<NVU32>(registry.size())};
        p.layout = layout; p.shared = shared.data(); p.sharedCapacity = static_cast<NVU32>(shared.size());
        p.txScratch = tx.data(); p.txCapacity = static_cast<NVU32>(tx.size());
        p.rxScratch = rx.data(); p.rxCapacity = static_cast<NVU32>(rx.size()); p.attempt = &attempt;
        p.backing = &backing;
        return p;
    }
    static NVGspBootCompletionBudget budget() { return {100,10,100,200,10000000}; }
    bool event(char kind, unsigned offset = 0, unsigned bytes = 0, unsigned value = 0)
    {
        journal.push_back({kind,offset,bytes,value}); ++ioCalls;
        if (ioCalls == rollbackAfterIo) now = 1;
        if (ioCalls == jumpAfterIo) now += jumpUs;
        if (mutateInput) { *mutateInput = {}; mutateInput = nullptr; }
        if (mutateIo) { *mutateIo = {}; mutateIo = nullptr; }
        if (mutateBudget) { *mutateBudget = {}; mutateBudget = nullptr; }
        return ioCalls == failIo;
    }
    static NVU32 read32(void *ctx, NVU32 reg, NVU32 *out)
    {
        auto &s = *static_cast<Model *>(ctx);
        if (s.event('r',reg,4)) return 0x44;
        if (s.ioCalls == s.stubIo) return 0;
        *out = reg == 0x111388 ? s.cpuctl : s.mailbox;
        return 0;
    }
    static NVU32 write32(void *ctx, NVU32 reg, NVU32 value)
    {
        auto &s = *static_cast<Model *>(ctx); return s.event('w',reg,4,value) ? 0x44 : 0;
    }
    void produce()
    {
        ++headReads;
        if (headReads <= delayRecordReads) return;
        if (!activeRecord && nextRecord < records.size()) {
            const auto &raw = records[nextRecord++];
            const unsigned elements = static_cast<unsigned>(raw.size()) / 4096;
            for (unsigned i = 0; i < elements; ++i) {
                unsigned slot = (producer + i) % producerCount;
                std::memcpy(shared.data() + layout.statusQueueOffset + entryOffset + slot * 4096,
                            raw.data() + i * 4096, 4096);
            }
            visibleProducer = (producer + 1) % producerCount;
            producer = (producer + elements) % producerCount; activeRecord = true;
        }
        if (headReads > partialHeadReads) visibleProducer = producer;
        put(shared.data() + layout.statusQueueOffset + 16, forceHead ? forcedHead : visibleProducer);
    }
    static NVU32 readQueue(void *ctx, const unsigned char *base, NVU32 off,
                          unsigned char *out, NVU32 count, NVU32 *done)
    {
        auto &s = *static_cast<Model *>(ctx);
        if (s.event('R',off,count)) return 0x44;
        if (s.ioCalls == s.stubIo) return 0;
        if (s.ioCalls == s.spoofReadIo) { *done = count; return 0; }
        if (off == s.layout.statusQueueOffset + 16 && count == 4) s.produce();
        unsigned actual = count - (s.ioCalls == s.shortIo ? 1u : 0u);
        if (off == s.layout.statusQueueOffset && count == 32 && ++s.linkReads <= s.linkNotReadyReads)
            std::memset(out, 0, actual);
        else std::memcpy(out, base + off, actual);
        *done = actual; return 0;
    }
    static NVU32 writeQueue(void *ctx, unsigned char *base, NVU32 off,
                           const unsigned char *in, NVU32 count, NVU32 *done)
    {
        auto &s = *static_cast<Model *>(ctx);
        const bool fail = s.event('W',off,count,count == 4 ? get(in) : 0);
        const unsigned actual = fail ? count / 2 : count - (s.ioCalls == s.shortIo ? 1u : 0u);
        if (s.ioCalls == s.stubIo) return 0;
        std::memcpy(base + off, in, actual); *done = actual;
        if (!fail && actual == count && off == s.layout.commandQueueOffset + 32 && count == 4 &&
            s.activeRecord && get(in) == s.producer) s.activeRecord = false;
        return fail ? 0x44 : 0;
    }
    static NVU32 fence(void *ctx, NVGspBootCompletionFence kind)
    {
        auto &s = *static_cast<Model *>(ctx); return s.event('F',static_cast<unsigned>(kind)) ? 0x44 : 0;
    }
    static NVU32 validate(void *ctx, NVU32 function, const unsigned char *data, NVU32 bytes)
    {
        auto &s = *static_cast<Model *>(ctx);
        if (s.event('V',function,bytes)) return 0x44;
        if (s.expectedPayloads)
            return nvGspValidateInitPayload610(*s.expectedPayloads,function,data,bytes);
        const auto &expected = function == 72 ? s.info : s.registry;
        return s.badPayload || bytes != expected.size() || std::memcmp(data,expected.data(),bytes) ? 0x55 : 0;
    }
    static NVU32 dispatch(void *ctx, const NVGspRpcResponsePlan *response, const unsigned char *data, NVU32 bytes)
    {
        auto &s = *static_cast<Model *>(ctx);
        if (s.event('D',response->function,bytes,response->sequence)) return 0x44;
        if (response->recordBytes != 48 + bytes || response->rpcBytes != 32 + bytes) return 0x99;
        s.dispatchedPayload.assign(data,data + bytes); return 0;
    }
    static NVU32 service(void *ctx, NVGspBootCompletionHealth *out)
    {
        auto &s = *static_cast<Model *>(ctx); ++s.serviceCalls;
        if (s.event('H')) return 0x44;
        if (s.serviceCalls == s.healthUnavailableAt) return 0;
        *out = s.serviceCalls == s.unhealthyAt ? NV_GSP_COMPLETION_RESET_REQUIRED : NV_GSP_COMPLETION_HEALTHY;
        return 0;
    }
    static bool time(void *ctx, unsigned long long *out)
    {
        auto &s = *static_cast<Model *>(ctx); ++s.timeCalls;
        if (s.timeCalls == s.failClock) return false;
        *out = s.timeCalls == s.rollbackClock ? 1 : s.now; return true;
    }
    static void delay(void *ctx, NVU32 us)
    {
        auto &s = *static_cast<Model *>(ctx); if (!s.freezeDelay) s.now += us;
    }
    NVGspBootCompletionIo io() { return {read32,write32,readQueue,writeQueue,fence,validate,dispatch,service,this,true}; }
    NVGspRunTiming timing() { return {time,delay,this}; }
    std::size_t find(char kind, unsigned off, unsigned occurrence = 1) const
    {
        for (std::size_t i = 0; i < journal.size(); ++i)
            if (journal[i].kind == kind && journal[i].offset == off && --occurrence == 0) return i;
        return journal.size();
    }
};
static NVGspBootCompletionResult run(const Baseline &b, Model &m, NVGspBootCompletionStatus expected,
                                    const NVGspBootCompletionBudget *overrideBudget = nullptr,
                                    const NVGspBootPrefixResult *freshPrefix = nullptr)
{
    auto p = m.input(b); auto io = m.io(); auto timing = m.timing();
    if (freshPrefix) p.prefix = freshPrefix;
    const auto limits = overrideBudget ? *overrideBudget : Model::budget();
    NVGspBootCompletionResult result = {};
    result.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE; result.initDoneObserved = result.initDoneConsumed = true;
    checkStatus("runner return", nvGspRunBootCompletion(&p,&io,&timing,&limits,&result), expected);
    checkStatus("fresh result status", result.status, expected);
    return result;
}

static void testNormal(const Baseline &b)
{
    Model m(b);
    const auto prefix = runPrefix(b);
    checkBool("prefix published the prepared LibOS list", prefix.gsp.libosMailboxIssuedMask == 3 &&
              prefix.gsp.libosListAddressIssued == m.backing.listAddress);
    const auto r = run(b,m,NV_GSP_COMPLETION_OBSERVED_INIT_DONE,nullptr,&prefix);
    const auto *loader = b.bootloader.container.data();
    const unsigned appVersion = get(loader + get(loader + 12) + 28);
    const unsigned cmd = m.layout.commandQueueOffset, status = m.layout.statusQueueOffset;
    const std::vector<Event> expected = {
        {'V',72,37,0},{'V',73,8,0},{'F',0,0,0},{'R',cmd,32,0},
        {'W',cmd+4096,4096,0},{'F',1,0,0},{'W',cmd+16,4,1},{'w',0x110c00,4,0},
        {'W',cmd+8192,4096,0},{'F',1,0,0},{'W',cmd+16,4,2},{'w',0x110c00,4,0},
        {'w',0x110080,4,appVersion},{'r',0x111388,4,0},
        {'F',0,0,0},{'R',status,32,0},{'F',1,0,0},{'W',cmd+32,4,0},
        {'F',0,0,0},{'R',status+16,4,0},{'R',status+4096,4096,0},
        {'F',1,0,0},{'W',cmd+32,4,1},{'H',0,0,0}};
    checkBool("complete source-ordered journal length", m.journal.size() == expected.size());
    for (std::size_t i = 0; i < expected.size() && i < m.journal.size(); ++i) {
        const auto &e = expected[i], &a = m.journal[i];
        checkBool("complete source-ordered journal operation", a.kind == e.kind && a.offset == e.offset &&
            a.bytes == e.bytes && a.value == e.value);
    }
    for (unsigned i = 0; i < 2; ++i) {
        const auto &payload = i ? m.registry : m.info;
        const auto *raw = m.shared.data() + cmd + 4096 * (i + 1);
        checkBool("610 real outer header, separate transport sequence", get(raw) == 0xc0000001 &&
            get(raw+4) == 0x2510de7e && get(raw+12) == i && get(raw+16) == 0x03000000);
        checkBool("610 async RPC sequences both zero, exact lengths and pending fields", get(raw+20) == 0x43505256 &&
            get(raw+24) == 32 + payload.size() && get(raw+28) == 72 + i && get(raw+32) == ~0u &&
            get(raw+36) == ~0u && get(raw+40) == 0 && get(raw+44) == 0);
        checkBool("caller payload arrives byte-exact after 48 bytes", !std::memcmp(raw+48,payload.data(),payload.size()));
        std::vector<unsigned char> copy(raw,raw+4096);
        checkBool("independent checksum closes to zero", checksum(copy,48 + static_cast<unsigned>(payload.size())) == 0);
        bool zeroPadding = true;
        for (std::size_t j = 48 + payload.size(); j < 4096; ++j) zeroPadding = zeroPadding && raw[j] == 0;
        checkBool("entire exposed element padding is initialized", zeroPadding);
    }
    checkBool("success is an observed consumed successful event", r.initDoneObserved && r.initDoneSuccessful &&
        r.initDoneConsumed && r.response.function == 0x1001 && r.response.sequence == 0 && r.response.rpcResult == 0 &&
        r.responseVerdict == NV_GSP_RPC_RESPONSE_MATCHED_SUCCESS && r.recordsConsumed == 1 && r.stage == NV_GSP_COMPLETION_END);
    checkBool("source sends before OS, startup and status link", r.sentRpcCount == 2 && r.txHeadIssuedMask == 3 &&
        r.txHeadPublishedMask == 3 && r.txNotifiedMask == 3 && r.falconOsWritten && r.statusLinked && r.cpuStarted);
    checkBool("active startup short-circuits mailbox read", r.riscvSampled && !r.mailboxSampled && m.find('r',0x110040) == m.journal.size());
    checkBool("success retains exposed backing and all prefix evidence", r.retainQueueBacking && r.retainPayloadResources &&
        r.prefix.retainLibosList && r.prefix.retainWprReferencedBacking && !r.quarantineQueue && !r.quarantinePayloadResources &&
        !std::memcmp(&r.prefix,&prefix,sizeof(prefix)));
    checkBool("one-shot consumed and actual clock accounting", m.attempt.used && r.clockCalls == m.timeCalls &&
        r.clockIssue == NV_GSP_PREFIX_CLOCK_NONE && r.elapsedUs == 0);
}

static void testEveryIoFailure(const Baseline &b)
{
    // Include a boot-safe asynchronous event so the journal also covers dispatch.
    Model good(b); good.info.assign(8000,0x51); good.registry.assign(7000,0x61);
    good.records = {record(0x100c,0,0,0,std::vector<unsigned char>(4096,0x21)), record(0x1001,0,1)};
    run(b,good,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    for (unsigned i = 1; i <= good.journal.size(); ++i) {
        const auto &op = good.journal[i-1];
        Model m(b); m.info = good.info; m.registry = good.registry; m.records = good.records; m.failIo = i;
        const auto expected = op.kind == 'V' ? NV_GSP_COMPLETION_ERR_PAYLOAD :
            op.kind == 'D' ? NV_GSP_COMPLETION_ERR_DISPATCH : NV_GSP_COMPLETION_ERR_IO;
        const auto r = run(b,m,expected);
        checkBool("every IO failure stops at the exact failed callback", m.ioCalls == i && r.nativeStatus == 0x44);
        checkBool("IO failure preserves prefix and queue retention", r.prefix.status == NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION &&
            r.retainQueueBacking && r.quarantineQueue);
        unsigned sent = 0;
        for (unsigned j = 0; j + 1 < i; ++j)
            if (good.journal[j].kind == 'w' && good.journal[j].offset == 0x110c00) ++sent;
        checkBool("failed send never advances the next RPC milestone", r.sentRpcCount == sent);
        if (op.kind == 'W')
            checkBool("failed shared write preserves partial-copy diagnostics", r.transferredBytes == op.bytes / 2 &&
                r.requestedBytes == op.bytes && r.lastOffset == op.offset);
        if (op.kind == 'D')
            checkBool("dispatch failure records already-consumed unrelated message", r.recordsConsumed == 1 &&
                r.asyncDispatched == 0 && !r.initDoneObserved);
    }
    for (unsigned i = 1; i <= good.journal.size(); ++i) {
        const auto &op = good.journal[i-1];
        if (op.kind != 'R' && op.kind != 'W') continue;
        Model m(b); m.info = good.info; m.registry = good.registry; m.records = good.records; m.shortIo = i;
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_SHORT_IO);
        checkBool("all short reads/writes fail even with native success", m.ioCalls == i && r.nativeStatus == 0 &&
            r.transferredBytes + 1 == r.requestedBytes);
        checkBool("short transfer has no subsequent callback or completion", r.status != NV_GSP_COMPLETION_OBSERVED_INIT_DONE &&
            r.quarantineQueue);
    }
    Model first(b); first.failIo = 5;
    const auto partial = run(b,first,NV_GSP_COMPLETION_ERR_IO);
    checkBool("partial first payload copy conservatively retains referenced resources", partial.retainPayloadResources &&
        partial.quarantinePayloadResources && partial.sentRpcCount == 0 && partial.txElementsWritten[0] == 0 &&
        partial.txHeadIssuedMask == 0 && !partial.falconOsIssued);
    Model second(b); second.info.assign(8000,0x71); second.failIo = 6;
    const auto two = run(b,second,NV_GSP_COMPLETION_ERR_IO);
    checkBool("partial multi-element first send preserves completed element count", two.txElementsWritten[0] == 1 &&
        two.sentRpcCount == 0 && two.txHeadIssuedMask == 0 && two.transferredBytes == 2048);
}

static void refuse(Model &m, NVGspBootCompletionInput p, const NVGspBootCompletionIo &io,
    const NVGspRunTiming &timing, const NVGspBootCompletionBudget &budget, NVGspBootCompletionStatus expected)
{
    NVGspBootCompletionResult r = {}; r.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE; r.initDoneObserved = true;
    const auto before = r;
    const auto shared = m.shared, tx = m.tx, rx = m.rx;
    const bool used = m.attempt.used;
    checkStatus("atomic preflight refusal", nvGspRunBootCompletion(&p,&io,&timing,&budget,&r), expected);
    checkBool("preflight performs zero callbacks, including time", m.ioCalls == 0 && m.timeCalls == 0);
    checkBool("preflight preserves output, buffers and one-shot state", !std::memcmp(&before,&r,sizeof(r)) &&
        m.shared == shared && m.tx == tx && m.rx == rx && m.attempt.used == used);
}
static void refuse(Model &m, NVGspBootCompletionInput p, NVGspBootCompletionStatus expected)
{
    refuse(m,p,m.io(),m.timing(),Model::budget(),expected);
}
static void testPreflight(const Baseline &b)
{
    for (unsigned i = 0; i < 10; ++i) {
        Model m(b); auto p = m.input(b); auto io = m.io(); auto timing = m.timing();
        switch (i) {
        case 0: io.read32 = nullptr; break;
        case 1: io.write32 = nullptr; break;
        case 2: io.readQueue = nullptr; break;
        case 3: io.writeQueue = nullptr; break;
        case 4: io.fence = nullptr; break;
        case 5: io.validatePayload = nullptr; break;
        case 6: io.dispatchEvent = nullptr; break;
        case 7: io.service = nullptr; break;
        case 8: timing.nowUs = nullptr; break;
        case 9: timing.delayUs = nullptr; break;
        }
        refuse(m,p,io,timing,Model::budget(),NV_GSP_COMPLETION_ERR_CALLBACK);
    }
    for (unsigned i = 0; i < 12; ++i) {
        Model m(b); auto p = m.input(b);
        switch (i) {
        case 0: p.systemInfo.data = nullptr; break;
        case 1: p.systemInfo.bytes = 0; break;
        case 2: --p.systemInfo.capacity; break;
        case 3: p.systemInfo.bytes = p.systemInfo.capacity = 65536; break;
        case 4: p.registry.data = nullptr; break;
        case 5: p.registry.bytes = 0; break;
        case 6: --p.registry.capacity; break;
        case 7: p.registry.bytes = p.registry.capacity = 65536; break;
        case 8: p.bootloader = nullptr; break;
        case 9: p.bootloaderBytes = 0; break;
        case 10: --p.bootloaderCapacity; break;
        case 11: p.bootloaderBytes = 8; break;
        }
        // Oversize spans are real allocations so alias checking is meaningful.
        std::vector<unsigned char> oversized(65536,0);
        if (i == 3) p.systemInfo.data = oversized.data();
        if (i == 7) p.registry.data = oversized.data();
        refuse(m,p,i < 8 ? NV_GSP_COMPLETION_ERR_PAYLOAD : NV_GSP_COMPLETION_ERR_BOOTLOADER);
    }
    for (unsigned i = 0; i < 6; ++i) {
        Model m(b); auto p = m.input(b);
        if (i == 0) p.shared = nullptr;
        if (i == 1) --p.sharedCapacity;
        if (i == 2) p.txScratch = nullptr;
        if (i == 3) p.txCapacity = 4095;
        if (i == 4) p.rxScratch = nullptr;
        if (i == 5) --p.rxCapacity;
        refuse(m,p,NV_GSP_COMPLETION_ERR_CAPACITY);
    }
    for (unsigned i = 0; i < 5; ++i) {
        Model m(b); auto p = m.input(b);
        if (i == 0) p.layout.queueElementHeaderBytes = 24; // older helper's wire format
        if (i == 1) ++p.layout.maxRpcBytes;
        if (i == 2) p.layout.commandQueueBytes = 4096;
        if (i == 3) --p.layout.sharedBytes;
        if (i == 4) p.layout.statusQueueOffset = p.layout.commandQueueOffset;
        refuse(m,p,NV_GSP_COMPLETION_ERR_LAYOUT);
    }
    for (unsigned i = 0; i < 9; ++i) {
        Model m(b); auto limits = Model::budget();
        if (i == 0) limits.pollIntervalUs = 0;
        if (i == 1) limits.pollIntervalUs = 301;
        if (i == 2) limits.defaultRpcTimeoutUs = 0;
        if (i == 3) limits.defaultRpcTimeoutUs = ~0u;
        if (i == 4) limits.maxStatusAttempts = 0;
        if (i == 5) limits.maxReceiveAttempts = 0;
        if (i == 6) limits.maxStatusAttempts = 1000001;
        if (i == 7) limits.maxReceiveAttempts = 1000001;
        if (i == 8) limits.maxElapsedUs = 0;
        refuse(m,m.input(b),m.io(),m.timing(),limits,NV_GSP_COMPLETION_ERR_BUDGET);
    }
    for (unsigned i = 0; i < 3; ++i) {
        Model m(b); auto p = m.input(b);
        if (i == 0) p.prefix = nullptr;
        if (i == 1) p.preparation = nullptr;
        if (i == 2) p.attempt = nullptr;
        refuse(m,p,NV_GSP_COMPLETION_ERR_INPUT);
    }
    Model prep(b); auto p = prep.input(b); auto badPrep = b.input.gsp;
    badPrep.chipId0 = 0; p.preparation = &badPrep;
    refuse(prep,p,NV_GSP_COMPLETION_ERR_PREPARATION);
    checkBool("replacement preparation differs only in low address word",
        nvGspPlanGa107BootPrepare(b.input.gsp.chipId0, b.input.bindings.libosListDmaAddress + 4096,
                                 1000, &badPrep) == NV_GSP_PREP_OK);
    refuse(prep,p,NV_GSP_COMPLETION_ERR_PREPARATION);
    Model desc(b); p = desc.input(b); auto detachedLoader = b.bootloader.container;
    p.bootloader = detachedLoader.data();
    refuse(desc,p,NV_GSP_COMPLETION_ERR_BOOTLOADER);
    auto report = b.prefix;
    report.bootloaderContainer = detachedLoader.data();
    p.prefix = &report;
    put(detachedLoader.data() + get(detachedLoader.data() + 12) + 28, 1);
    refuse(desc,p,NV_GSP_COMPLETION_ERR_BOOTLOADER);
    for (unsigned i = 0; i < 7; ++i) {
        Model m(b); p = m.input(b);
        auto otherShared = m.shared;
        if (i == 0) p.backing = nullptr;
        if (i == 1) m.list[NV_GSP_LIBOS_610_LOG_COUNT].pa += 4096;
        if (i == 2) ++m.rmArgs[8];
        if (i == 3) std::swap(m.queuePages[1], m.queuePages[2]);
        if (i == 4) p.shared = otherShared.data();
        if (i == 5) m.backing.listAddress += 4096;
        if (i == 6) std::swap(m.list[0], m.list[1]);
        refuse(m,p,NV_GSP_COMPLETION_ERR_BACKING);
    }
    for (unsigned i = 0; i < 4; ++i) {
        Model m(b); p = m.input(b);
        if (i == 0) p.rxScratch = p.txScratch;
        if (i == 1) { p.systemInfo.data = p.txScratch; p.systemInfo.capacity = p.txCapacity; }
        if (i == 2) p.txScratch = p.shared;
        if (i == 3) p.attempt = reinterpret_cast<NVGspBootCompletionAttempt *>(p.rxScratch);
        refuse(m,p,NV_GSP_COMPLETION_ERR_ALIAS);
    }
    Model outAlias(b); p = outAlias.input(b); auto io = outAlias.io(); auto timing = outAlias.timing(); auto limits = Model::budget();
    checkStatus("result may not overlap raw RX storage", nvGspRunBootCompletion(&p,&io,&timing,&limits,
        reinterpret_cast<NVGspBootCompletionResult *>(p.rxScratch)), NV_GSP_COMPLETION_ERR_ALIAS);
    checkBool("alias refusal has zero callbacks", outAlias.ioCalls == 0 && outAlias.timeCalls == 0);
    NVGspBootCompletionResult out = {};
    checkStatus("null input", nvGspRunBootCompletion(nullptr,&io,&timing,&limits,&out), NV_GSP_COMPLETION_ERR_INPUT);
    checkStatus("null IO", nvGspRunBootCompletion(&p,nullptr,&timing,&limits,&out), NV_GSP_COMPLETION_ERR_INPUT);
    checkStatus("null clock", nvGspRunBootCompletion(&p,&io,nullptr,&limits,&out), NV_GSP_COMPLETION_ERR_INPUT);
    checkStatus("null budget", nvGspRunBootCompletion(&p,&io,&timing,nullptr,&out), NV_GSP_COMPLETION_ERR_INPUT);
    checkStatus("null output", nvGspRunBootCompletion(&p,&io,&timing,&limits,nullptr), NV_GSP_COMPLETION_ERR_INPUT);
}

static void testPrefixAndOwnership(const Baseline &b)
{
    const auto failedFw = runPrefix(b,7,0), failedGsp = runPrefix(b,0,0,true), failedSec = runPrefix(b,0,3);
    checkBool("actual failed FWSEC prefix never reaches later children", failedFw.status == NV_GSP_PREFIX_ERR_FWSEC && !failedFw.gspAttempted);
    checkBool("actual failed preparation prefix never reaches SEC2", failedGsp.status == NV_GSP_PREFIX_ERR_GSP && !failedGsp.sec2Attempted);
    checkBool("actual failed SEC2 prefix preserves LibOS exposure", failedSec.status == NV_GSP_PREFIX_ERR_SEC2 && failedSec.quarantineLibos);
    for (const auto *prefix : {&failedFw,&failedGsp,&failedSec}) {
        Model m(b); auto p = m.input(b); p.prefix = prefix;
        refuse(m,p,NV_GSP_COMPLETION_ERR_PREFIX);
    }
    for (unsigned i = 0; i < 8; ++i) {
        Model m(b); auto p = m.input(b); auto prefix = b.prefix;
        if (i == 0) { prefix = {}; prefix.status = NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION; }
        if (i == 1) prefix.gsp.libosMailboxIssuedMask = 1;
        if (i == 2) prefix.sec2.haltWithinBudget = false;
        if (i == 3) prefix.fwsec.completion = NV_FWSEC_COMPLETION_PENDING;
        if (i == 4) prefix.quarantineLibos = true;
        if (i == 5) prefix.clockIssue = NV_GSP_PREFIX_CLOCK_BACKWARDS;
        if (i == 6) prefix.fwsec.quarantineGsp = true;
        if (i == 7) prefix.sec2.quarantineSec2 = true;
        p.prefix = &prefix; refuse(m,p,NV_GSP_COMPLETION_ERR_PREFIX);
    }
    Model disabled(b); auto p = disabled.input(b); auto io = disabled.io(); io.allowWrites = false;
    auto timing = disabled.timing(); auto limits = Model::budget(); NVGspBootCompletionResult r = {};
    r.initDoneObserved = r.initDoneConsumed = true;
    checkStatus("disabled entire tail", nvGspRunBootCompletion(&p,&io,&timing,&limits,&r), NV_GSP_COMPLETION_DISABLED);
    checkBool("disabled tail never calls anything or trusts stale success", disabled.ioCalls == 0 && disabled.timeCalls == 0 &&
        !r.initDoneObserved && !r.initDoneConsumed && !disabled.attempt.used && r.retainQueueBacking &&
        r.prefix.retainLibosList && !r.quarantineQueue);
    Model reused(b); run(b,reused,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    const auto ioBefore = reused.ioCalls, timeBefore = reused.timeCalls;
    p = reused.input(b); io = reused.io(); timing = reused.timing();
    checkStatus("one-shot prevents repeated tail over old queue records", nvGspRunBootCompletion(&p,&io,&timing,&limits,&r), NV_GSP_COMPLETION_ERR_REUSED);
    checkBool("reuse has no callbacks", reused.ioCalls == ioBefore && reused.timeCalls == timeBefore);
    Model noCold(b); put(noCold.shared.data()+noCold.layout.commandQueueOffset+16,1);
    const auto cold = run(b,noCold,NV_GSP_COMPLETION_ERR_COLD_QUEUE);
    checkBool("dirty command queue refused before first send", !cold.writeQueueCalls && !cold.write32Calls && !cold.falconOsIssued);
    Model invalidPayload(b); invalidPayload.badPayload = true;
    const auto invalid = run(b,invalidPayload,NV_GSP_COMPLETION_ERR_PAYLOAD);
    checkBool("semantic validator refusal precedes queue access", invalid.validationCalls == 1 && invalid.nativeStatus == 0x55 &&
        invalid.readQueueCalls == 0 && invalid.writeQueueCalls == 0);
    Model secondPayload(b); secondPayload.failIo = 2;
    const auto second = run(b,secondPayload,NV_GSP_COMPLETION_ERR_PAYLOAD);
    checkBool("both payload validators run before either send", second.validationCalls == 2 && second.writeQueueCalls == 0 && second.readQueueCalls == 0);
    Model mutation(b); p = mutation.input(b); io = mutation.io(); timing = mutation.timing(); limits = Model::budget();
    mutation.mutateInput = &p; mutation.mutateIo = &io; mutation.mutateBudget = &limits;
    checkStatus("configuration is snapshotted before first callback", nvGspRunBootCompletion(&p,&io,&timing,&limits,&r),
        NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("snapshot test really changed caller configuration", p.shared == nullptr && io.read32 == nullptr && limits.maxElapsedUs == 0);
}

static void testStartup(const Baseline &b)
{
    Model suspended(b); suspended.cpuctl = 0; suspended.mailbox = 0x80000021;
    const auto s = run(b,suspended,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("real mailbox observation can establish source suspended path", s.mailboxSampled && s.mailbox0 == 0x80000021 &&
        s.cpuStarted && suspended.find('r',0x111388) < suspended.find('r',0x110040) &&
        suspended.find('r',0x110040) < suspended.find('R',suspended.layout.statusQueueOffset));
    Model inactive(b); inactive.cpuctl = 0; inactive.mailbox = 0x21;
    const auto n = run(b,inactive,NV_GSP_COMPLETION_ERR_NOT_STARTED);
    checkBool("inactive CPU stops before status linking", n.sentRpcCount == 2 && n.falconOsWritten && !n.statusAttempts &&
        !n.statusLinked && n.quarantinePayloadResources);
    Model unreadable(b); unreadable.cpuctl = ~0u;
    const auto u = run(b,unreadable,NV_GSP_COMPLETION_ERR_READ);
    checkBool("all-ones CPU read is not ACTIVE", !u.cpuStarted && !u.statusAttempts && !u.mailboxSampled);
    Model unreadMailbox(b); unreadMailbox.cpuctl = 0; unreadMailbox.mailbox = ~0u;
    const auto v = run(b,unreadMailbox,NV_GSP_COMPLETION_ERR_READ);
    checkBool("all-ones mailbox read is not suspended", !v.cpuStarted && !v.statusAttempts);
    Model failedMailbox(b); failedMailbox.cpuctl = 0; failedMailbox.failIo = 15;
    const auto f = run(b,failedMailbox,NV_GSP_COMPLETION_ERR_IO);
    checkBool("mailbox IO failure stops at startup", f.stage == NV_GSP_COMPLETION_CPU_STARTED && failedMailbox.ioCalls == 15);
}

static void testInvalidRecords(const Baseline &b)
{
    struct Mutation { unsigned offset, value; bool checksum; NVGspBootCompletionStatus status; unsigned verdict; };
    const Mutation mutations[] = {
        {0,0xc0000002,true,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_BAD_MCTP},
        {4,0x2510dd7e,true,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_BAD_NVDM},
        {16,0x04000000,true,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_BAD_VERSION},
        {20,0,true,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_BAD_SIGNATURE},
        {32,~0u,true,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_RESULT_PENDING},
        {40,9,true,NV_GSP_COMPLETION_ERR_RPC_SEQUENCE,NV_GSP_RPC_RESPONSE_ASYNC_EVENT},
        {12,1,true,NV_GSP_COMPLETION_ERR_TRANSPORT_SEQUENCE,NV_GSP_RPC_RESPONSE_NOT_ATTEMPTED},
        {8,0,false,NV_GSP_COMPLETION_ERR_CHECKSUM,NV_GSP_RPC_RESPONSE_NOT_ATTEMPTED},
        {24,31,false,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_BAD_LENGTH},
        {24,65513,false,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_BAD_RECORD_SIZE},
        {24,~0u,false,NV_GSP_COMPLETION_ERR_RECORD,NV_GSP_RPC_RESPONSE_BAD_RECORD_SIZE},
        {48,2,true,NV_GSP_COMPLETION_ERR_INIT_PAYLOAD,NV_GSP_RPC_RESPONSE_MATCHED_SUCCESS}
    };
    for (const auto &bad : mutations) {
        Model m(b); put(m.records[0].data()+bad.offset,bad.value);
        if (bad.checksum) fixChecksum(m.records[0]);
        const auto r = run(b,m,bad.status);
        checkBool("record rejection retains exact response diagnosis", r.responseVerdict == bad.verdict);
        checkBool("invalid/stale/pending record is never consumed or completed", r.recordsConsumed == 0 &&
            !r.consumeIssued && !r.initDoneObserved && !r.initDoneConsumed && r.rxReadPtr == 0 &&
            r.nextRxTransportSequence == 0 && r.quarantineQueue && r.quarantinePayloadResources);
        checkBool("bad record stops before dispatch and post-receive health", r.dispatchCalls == 0 && r.serviceCalls == 0);
    }
    Model emptyPayload(b); emptyPayload.records[0] = record(0x1001,0,0,0,{});
    const auto missing = run(b,emptyPayload,NV_GSP_COMPLETION_ERR_INIT_PAYLOAD);
    checkBool("header-only success cannot invent bIsD3Hot", missing.response.rpcBytes == 32 && !missing.initDoneObserved && !missing.recordsConsumed);
    Model error(b); error.records[0] = record(0x1001,0,0,7,{});
    put(error.records[0].data()+36,0x9876); fixChecksum(error.records[0]);
    const auto e = run(b,error,NV_GSP_COMPLETION_ERR_INIT_STATUS);
    checkBool("real init error is observed and consumed but cannot complete", e.initDoneObserved && e.initDoneConsumed &&
        !e.initDoneSuccessful && e.response.rpcResult == 7 && e.response.rpcResultPrivate == 0x9876 &&
        e.responseVerdict == NV_GSP_RPC_RESPONSE_MATCHED_ERROR && e.recordsConsumed == 1 && e.quarantineQueue);
    Model privateStatus(b); put(privateStatus.records[0].data()+36,~0u); fixChecksum(privateStatus.records[0]);
    const auto priv = run(b,privateStatus,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("rpc_result_private is preserved, not confused with init status", priv.response.rpcResultPrivate == ~0u && priv.initDoneSuccessful);
    Model oldWire(b); put(oldWire.records[0].data(),0x4d435450); put(oldWire.records[0].data()+24,0x03000000);
    const auto old = run(b,oldWire,NV_GSP_COMPLETION_ERR_RECORD);
    checkBool("legacy envelope is not accidentally executed as 610 wire", old.rxRpcBytes == 0x03000000 && !old.recordsConsumed);
    Model good(b); run(b,good,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    const auto rawRead = static_cast<unsigned>(good.find('R',good.layout.statusQueueOffset+4096)) + 1;
    Model stub(b); stub.stubIo = rawRead;
    const auto noBytes = run(b,stub,NV_GSP_COMPLETION_ERR_SHORT_IO);
    checkBool("success-returning read stub supplies no completion evidence", noBytes.transferredBytes == 0 && !noBytes.initDoneObserved);
    Model spoof(b); spoof.spoofReadIo = rawRead;
    std::memcpy(spoof.rx.data(),spoof.records[0].data(),4096);
    const auto staleScratch = run(b,spoof,NV_GSP_COMPLETION_ERR_RECORD);
    checkBool("even a lying byte count cannot reuse stale valid RX scratch", staleScratch.rxRpcBytes == ~0u && !staleScratch.initDoneObserved);
    Model mmioStub(b); mmioStub.stubIo = 14;
    const auto mm = run(b,mmioStub,NV_GSP_COMPLETION_ERR_READ);
    checkBool("MMIO success without a supplied value cannot establish ACTIVE", !mm.cpuStarted && !mm.statusAttempts);
    Model unobserved(b); unobserved.records.clear(); unobserved.freezeDelay = true;
    std::memcpy(unobserved.rx.data(),record().data(),4096);
    auto limits = Model::budget(); limits.maxReceiveAttempts = 3;
    const auto absent = run(b,unobserved,NV_GSP_COMPLETION_ERR_ITERATIONS,&limits);
    checkBool("stale output and scratch success are irrelevant without a queue record", !absent.initDoneObserved &&
        absent.recordsObserved == 0 && absent.receiveAttempts == 3);
}

static void testAsyncAndSequence(const Baseline &b)
{
    for (unsigned fn : {0x1006u,0x100cu,0x101au,0x101cu,0x1020u,0x1026u,0x1027u}) {
        Model m(b); m.records = {record(fn,0,0,7,{7,9,11}), record(0x1001,0,1,0,{1})};
        const auto r = run(b,m,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
        checkBool("boot-safe unrelated record with sequence zero is dispatched", r.asyncDispatched == 1 &&
            r.dispatchCalls == 1 && r.recordsConsumed == 2 && r.nextRxTransportSequence == 2 &&
            m.dispatchedPayload == std::vector<unsigned char>({7,9,11}) && r.d3Hot);
        const auto d = m.find('D',fn), next = m.find('R',m.layout.statusQueueOffset+16,2);
        checkBool("unrelated dispatch precedes next receive and follows retirement", d < next &&
            m.journal[d].value == 0 && m.find('W',m.layout.commandQueueOffset+32,2) < d);
    }
    for (unsigned fn : {72u,73u,0x1002u,0x1003u,0x1009u,0x1030u,~0u}) {
        Model m(b); m.records = {record(fn), record(0x1001,0,1)};
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_EVENT);
        checkBool("non-boot-safe traffic is not silently ignored or accepted as init", !r.initDoneObserved &&
            !r.recordsConsumed && !r.dispatchCalls && m.nextRecord == 1);
    }
    for (unsigned transport : {0u,2u,~0u}) {
        Model m(b); m.records = {record(0x100c,0,0,0,{1}), record(0x1001,0,transport)};
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_TRANSPORT_SEQUENCE);
        checkBool("duplicate/skipped/out-of-order transport cannot advance RX", r.recordsConsumed == 1 &&
            r.asyncDispatched == 1 && r.nextRxTransportSequence == 1 && r.lastTransportSequence == transport &&
            !r.initDoneObserved && r.rxReadPtr == 1);
    }
    Model wrongRpc(b); wrongRpc.records = {record(0x1001,5,0),record(0x1001,0,1)};
    const auto w = run(b,wrongRpc,NV_GSP_COMPLETION_ERR_RPC_SEQUENCE);
    checkBool("function-only recognizer cannot unlock 610 boot completion", w.response.function == 0x1001 &&
        w.response.sequence == 5 && !w.recordsConsumed && wrongRpc.nextRecord == 1);
    Model noisy(b); noisy.records.clear();
    for (unsigned i = 0; i < 6; ++i) noisy.records.push_back(record(0x100c,0,i));
    auto limits = Model::budget(); limits.maxReceiveAttempts = 4;
    const auto noise = run(b,noisy,NV_GSP_COMPLETION_ERR_ITERATIONS,&limits);
    checkBool("infinite unrelated stream is bounded even with a frozen clock", noise.asyncDispatched == 4 &&
        noise.recordsConsumed == 4 && noise.receiveAttempts == 4 && !noise.initDoneObserved);
    Model unhealthy(b); unhealthy.unhealthyAt = 1;
    const auto h = run(b,unhealthy,NV_GSP_COMPLETION_ERR_HEALTH);
    checkBool("health failure after a consumed success record still fails the tail", h.initDoneObserved && h.initDoneSuccessful &&
        h.initDoneConsumed && h.quarantineQueue);
    Model unknownHealth(b); unknownHealth.healthUnavailableAt = 1;
    const auto unknown = run(b,unknownHealth,NV_GSP_COMPLETION_ERR_HEALTH);
    checkBool("health callback must supply its observation", unknown.initDoneConsumed && unknown.serviceCalls == 1);
}

static void testQueueGeometryAndPartial(const Baseline &b)
{
    Model pending(b); pending.records = {record(0x100c,0,0,0,std::vector<unsigned char>(4096,0x61)), record(0x1001,0,1)};
    pending.partialHeadReads = 2;
    const auto ready = run(b,pending,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("partial record is retried without premature RX retirement", ready.partialRecords == 2 &&
        ready.recordsConsumed == 2 && ready.rxReadPtr == 3 && ready.delayCalls == 2 && ready.asyncDispatched == 1);
    const auto firstConsume = pending.find('W',pending.layout.commandQueueOffset+32,2);
    checkBool("partial reads cannot advance tail before all elements arrive", pending.find('R',pending.layout.statusQueueOffset+16,3) < firstConsume);
    Model neverComplete(b); neverComplete.records = pending.records; neverComplete.partialHeadReads = 100;
    const auto timeout = run(b,neverComplete,NV_GSP_COMPLETION_ERR_INIT_TIMEOUT);
    checkBool("partial RX timeout preserves exact progress and tail", timeout.partialRecords == 4 && timeout.rxRecordElements == 2 &&
        timeout.rxElementsRead == 1 && timeout.rxAvailable == 1 && !timeout.recordsConsumed && !timeout.consumeIssued);
    Model large(b); large.info.assign(65480,0x31); large.registry.assign(65480,0x62);
    large.records = {record(0x100c,0,0,0,std::vector<unsigned char>(65480,0x21)), record(0x1001,0,1)};
    const auto big = run(b,large,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("both maximum supported sends reserve slots before linking", big.txElementsWritten[0] == 16 &&
        big.txElementsWritten[1] == 16 && big.txWritePtr == 32 && big.sentRpcCount == 2 && big.delayCalls == 0);
    checkBool("maximum supported RX reassembles all sixteen pages", big.recordsConsumed == 2 && big.rxReadPtr == 17 &&
        large.dispatchedPayload.size() == 65480 && large.dispatchedPayload.front() == 0x21 && large.dispatchedPayload.back() == 0x21);
    Model wrap(b,65536); wrap.records.clear();
    for (unsigned i = 0; i < 8; ++i) wrap.records.push_back(record(0x100c,0,i,0,std::vector<unsigned char>(4096,0x41)));
    wrap.records.push_back(record(0x1001,0,8));
    const auto wrapped = run(b,wrap,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("610 shared RX pointers wrap modulo peer count, not monotonically", wrapped.rxMessageCount == 15 &&
        wrapped.rxReadPtr == 2 && wrapped.recordsConsumed == 9 && wrapped.nextRxTransportSequence == 9);
    checkBool("wrapped multi-page read actually used the first physical slot again", wrap.find('R',wrap.layout.statusQueueOffset+4096,2) < wrap.journal.size());
    Model peerOffset(b); peerOffset.entryOffset = 128;
    put(peerOffset.shared.data()+peerOffset.layout.statusQueueOffset+24,64);
    put(peerOffset.shared.data()+peerOffset.layout.statusQueueOffset+28,128);
    const auto peer = run(b,peerOffset,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("peer entry offsets are observed, not silently replaced by canonical geometry", peer.rxEntryOffset == 128 &&
        peerOffset.find('R',peerOffset.layout.statusQueueOffset+128) < peerOffset.journal.size());
    for (unsigned badHead : {63u,~0u}) {
        Model m(b); m.forceHead = true; m.forcedHead = badHead;
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_RX_POINTER);
        checkBool("invalid modulo pointer fails instead of normalizing stale cached state", r.rxHead == badHead &&
            !r.rxElementsRead && !r.recordsConsumed);
    }
    const unsigned badHeader[][2] = {{0,1},{4,0x20000},{8,2048},{12,0},{20,0},{24,~0u},{28,~0u},{16,63}};
    for (const auto &bad : badHeader) {
        Model m(b); put(m.shared.data()+m.layout.statusQueueOffset+bad[0],bad[1]);
        auto limits = Model::budget(); limits.maxStatusAttempts = 2;
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_ITERATIONS,&limits);
        checkBool("invalid/incomplete peer metadata cannot link or publish RX", r.lastLinkVerdict == NV_GSP_QUEUE_INIT_BAD_RX_HEADER &&
            !r.statusTailIssued && !r.statusLinked && !r.receiveAttempts && r.statusAttempts == 2);
    }
}

static void testClocksAndTimeouts(const Baseline &b)
{
    Model good(b); run(b,good,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    for (unsigned i = 1; i <= good.ioCalls; ++i) {
        Model m(b); m.rollbackAfterIo = i;
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_CLOCK);
        checkBool("clock rollback after every IO blocks the next operation", m.ioCalls == i &&
            r.clockIssue == NV_GSP_PREFIX_CLOCK_BACKWARDS && r.lastClockSample == 1 && r.quarantineQueue);
    }
    for (unsigned i = 1; i <= good.timeCalls; ++i) {
        Model m(b); m.failClock = i;
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_CLOCK);
        checkBool("every unavailable clock sample stops the attempt", m.timeCalls == i && r.clockCalls == i &&
            r.clockIssue == NV_GSP_PREFIX_CLOCK_UNAVAILABLE && r.quarantineQueue);
        const auto command = m.layout.commandQueueOffset;
        unsigned headWrites = 0, tailWrites = 0;
        bool copied = false;
        for (const auto &event : m.journal) {
            if (event.kind != 'W') continue;
            if (event.offset == command + 16) ++headWrites;
            if (event.offset == command + 32) ++tailWrites;
            if (event.offset >= command + 4096 && event.offset < m.layout.statusQueueOffset) copied = true;
        }
        checkBool("clock refusal reports only writes that reached the callback",
            r.txHeadIssuedMask == (1u << headWrites) - 1 && r.statusTailIssued == (tailWrites != 0) &&
            r.consumeIssued == (tailWrites > 1) && r.retainPayloadResources == copied);
    }
    Model prior(b); prior.now = b.prefix.lastClockSample - 1;
    const auto lower = run(b,prior,NV_GSP_COMPLETION_ERR_CLOCK);
    checkBool("monotonic time spans the prefix-to-tail boundary", prior.ioCalls == 0 && lower.clockIssue == NV_GSP_PREFIX_CLOCK_BACKWARDS);
    for (unsigned at : {5u,8u,12u,13u,16u,21u,24u}) {
        Model m(b); m.jumpAfterIo = at; m.jumpUs = 11;
        auto limits = Model::budget(); limits.maxElapsedUs = 10;
        const auto r = run(b,m,NV_GSP_COMPLETION_ERR_CLOCK,&limits);
        checkBool("global deadline spans sends, OS, link and final consumption", m.ioCalls == at &&
            r.clockIssue == NV_GSP_PREFIX_CLOCK_DEADLINE && r.elapsedUs == 11);
    }
    Model exact(b); exact.jumpAfterIo = 24; exact.jumpUs = 10;
    auto limits = Model::budget(); limits.maxElapsedUs = 10;
    const auto edge = run(b,exact,NV_GSP_COMPLETION_OBSERVED_INIT_DONE,&limits);
    checkBool("exact global deadline is inclusive", edge.elapsedUs == 10);
    Model statusTimeout(b); statusTimeout.linkNotReadyReads = 100;
    limits = Model::budget(); limits.pollIntervalUs = 500000; limits.defaultRpcTimeoutUs = 1000000;
    const auto st = run(b,statusTimeout,NV_GSP_COMPLETION_ERR_STATUS_TIMEOUT,&limits);
    checkBool("source status-queue deadline is four seconds", st.statusAttempts == 8 && st.waitElapsedUs == 4000000 &&
        st.serviceCalls == 7 && !st.receiveAttempts && !st.statusTailIssued);
    Model statusFrozen(b); statusFrozen.linkNotReadyReads = 100; statusFrozen.freezeDelay = true;
    limits = Model::budget(); limits.maxStatusAttempts = 3;
    const auto sf = run(b,statusFrozen,NV_GSP_COMPLETION_ERR_ITERATIONS,&limits);
    checkBool("frozen status clock remains iteration-bounded", sf.statusAttempts == 3 && sf.waitElapsedUs == 0 && !sf.statusLinked);
    Model retryLink(b); retryLink.linkNotReadyReads = 2;
    const auto link = run(b,retryLink,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("link retries execute actual full-fence/read/health attempts", link.statusAttempts == 3 && link.serviceCalls == 3 && link.delayCalls == 2);
    Model empty(b); empty.records.clear();
    const auto noInit = run(b,empty,NV_GSP_COMPLETION_ERR_INIT_TIMEOUT);
    checkBool("init timeout derives from 1.5 times actual caller default", noInit.waitElapsedUs == 300 &&
        noInit.receiveAttempts == 4 && noInit.serviceCalls == 4 && !noInit.initDoneObserved);
    Model frozen(b); frozen.records.clear(); frozen.freezeDelay = true;
    limits = Model::budget(); limits.maxReceiveAttempts = 3;
    const auto fr = run(b,frozen,NV_GSP_COMPLETION_ERR_ITERATIONS,&limits);
    checkBool("frozen receive clock cannot hang", fr.receiveAttempts == 3 && fr.delayCalls == 2 && fr.waitElapsedUs == 0);
    Model lateHeader(b); lateHeader.jumpAfterIo = 16; lateHeader.jumpUs = 4000001;
    const auto lateLink = run(b,lateHeader,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("source link success wins before its stage timeout check", lateLink.statusLinked && lateLink.elapsedUs == 4000001);
    Model lateEvent(b); lateEvent.jumpAfterIo = 21; lateEvent.jumpUs = 301;
    const auto lateDone = run(b,lateEvent,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    checkBool("source final observed event wins over stage timeout within global budget", lateDone.initDoneConsumed && lateDone.waitElapsedUs == 301);
    Model failedHealth(b); failedHealth.linkNotReadyReads = 100; failedHealth.unhealthyAt = 1;
    const auto fh = run(b,failedHealth,NV_GSP_COMPLETION_ERR_HEALTH);
    checkBool("unhealthy GSP aborts status retries", fh.statusAttempts == 1 && !fh.statusLinked);
    Model deadlineBeforeHealth(b); deadlineBeforeHealth.linkNotReadyReads = 100; deadlineBeforeHealth.unhealthyAt = 1;
    limits = Model::budget(); limits.pollIntervalUs = 4000000; limits.defaultRpcTimeoutUs = 4000000;
    const auto dh = run(b,deadlineBeforeHealth,NV_GSP_COMPLETION_ERR_STATUS_TIMEOUT,&limits);
    checkBool("source status timeout outranks health in same iteration", dh.serviceCalls == 0 && dh.waitElapsedUs == 4000000);
}

static void testInitPayload610(const Baseline &b)
{
    const NVGspSystemInfo610Facts facts = {
        0x25a210de, 0x13141462, 0x030200a1, 0x12345678, 0xab, 0x1e, 0,
        0x81000000, 0x1000000, 0x180000000, 0x190000000,
        0x0000800000000000, 4096, 0x0123456789abcdef, 0x12345678,
        true, false, true
    };
    std::vector<unsigned char> system(953,0xcd);
    const auto buildSystem = [&system](const NVGspSystemInfo610Facts &value, NVU32 capacity) {
        return nvGspBuildSystemInfo610(value,system.data(),capacity);
    };
    const auto initialSystem = system;
    checkBool("short system buffer is atomic",
        buildSystem(facts,951) == NV_GSP_INIT_PAYLOAD_SIZE && system == initialSystem);
    auto bad = facts;
    bad.pciId ^= 1u << 16;
    checkBool("system payload rejects sibling PCI id",
        buildSystem(bad,952) == NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS && system == initialSystem);
    bad = facts; bad.pciFunction = 1;
    checkBool("system payload only supports the GA107 function zero",
        buildSystem(bad,952) == NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS);
    bad = facts; bad.bar0Bytes = 0x88fff;
    checkBool("PCI mirror must fit the physical BAR0 extent",
        buildSystem(bad,952) == NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS);
    bad = facts; bad.bar3 = facts.bar0 + 4096;
    checkBool("another BAR cannot start inside BAR0",
        buildSystem(bad,952) == NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS);
    bad = facts; bad.bar0 = ~0ull & ~0xfffull;
    checkBool("BAR0 extent cannot wrap",
        buildSystem(bad,952) == NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS);
    bad = facts; bad.hostPageSize = 16384;
    checkBool("system builder is scoped to the x86_64 page size",
        buildSystem(bad,952) == NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS && system == initialSystem);
    checkBool("610 system info is exactly 952 bytes",
        buildSystem(facts,952) == NV_GSP_INIT_PAYLOAD_OK && system[952] == 0xcd);
    system.resize(952);
    std::vector<unsigned char> expectedSystem(952,0);
    const unsigned words[][2] = {
        {0,0x81000000}, {8,0x80000000}, {12,1}, {16,0x90000000}, {20,1},
        {32,0xab1e}, {36,0x12345678}, {76,0x8000}, {80,0x88000}, {84,0x1000},
        {88,0x25a210de}, {92,0x13141462}, {96,0xa1}, {124,0x00010001},
        {836,4}, {848,0x89abcdef}, {852,0x01234567}, {900,0x12345678}, {920,4096}
    };
    for (const auto &word : words) put(expectedSystem.data()+word[0],word[1]);
    checkBool("system info fields and all zero padding agree byte for byte", system == expectedSystem);

    const unsigned char blob[] = {0x99,0,0xff};
    const unsigned char text[] = {'v',0};
    NVGspRegistry610Entry entries[] = {
        {"A",2,NV_GSP_REGISTRY_610_DWORD,0x12345678,nullptr,0},
        {"Blob",5,NV_GSP_REGISTRY_610_BINARY,0,blob,3},
        {"Text",5,NV_GSP_REGISTRY_610_STRING,0,text,2}
    };
    const std::vector<unsigned char> wireRegistry = {
        73,0,0,0, 3,0,0,0,
        56,0,0,0, 1,0,0,0, 0x78,0x56,0x34,0x12, 4,0,0,0,
        58,0,0,0, 2,0,0,0, 63,0,0,0, 3,0,0,0,
        66,0,0,0, 3,0,0,0, 71,0,0,0, 2,0,0,0,
        'A',0, 'B','l','o','b',0, 0x99,0,0xff, 'T','e','x','t',0, 'v',0
    };
    std::vector<unsigned char> registry(74,0xcd);
    const auto initialRegistry = registry;
    NVU32 written = 0xbad;
    checkBool("empty registry cannot fulfill normal boot",
        nvGspBuildRegistry610(entries,0,registry.data(),74,&written) == NV_GSP_INIT_PAYLOAD_ARGUMENT && written == 0xbad);
    checkBool("measure registry without a destination",
        nvGspBuildRegistry610(entries,3,nullptr,0,&written) == NV_GSP_INIT_PAYLOAD_OK && written == 73);
    written = 0xbad;
    checkBool("short registry buffer is atomic",
        nvGspBuildRegistry610(entries,3,registry.data(),72,&written) == NV_GSP_INIT_PAYLOAD_SIZE &&
        written == 0xbad && registry == initialRegistry);
    entries[2].dataBytes = 1;
    checkBool("unterminated string entry is atomic",
        nvGspBuildRegistry610(entries,3,registry.data(),74,&written) == NV_GSP_INIT_PAYLOAD_REGISTRY_ENTRY &&
        written == 0xbad && registry == initialRegistry);
    entries[2].dataBytes = 2;
    entries[1].data = registry.data();
    checkBool("source blob cannot alias output",
        nvGspBuildRegistry610(entries,3,registry.data(),74,&written) == NV_GSP_INIT_PAYLOAD_ALIAS &&
        written == 0xbad && registry == initialRegistry);
    entries[1].data = blob;
    entries[1].dataBytes = ~0u;
    checkBool("oversized blob is rejected before accessing data",
        nvGspBuildRegistry610(entries,3,registry.data(),74,&written) == NV_GSP_INIT_PAYLOAD_SIZE);
    entries[1].dataBytes = 3;
    checkBool("registry encoder matches independent wire fixture",
        nvGspBuildRegistry610(entries,3,registry.data(),74,&written) == NV_GSP_INIT_PAYLOAD_OK &&
        written == 73 && registry[73] == 0xcd && !std::memcmp(registry.data(),wireRegistry.data(),73));
    registry.resize(written);

    const NVGspInitPayload610Expected expected = {system.data(),registry.data(),written};
    Model good(b); good.info = system; good.registry = registry; good.expectedPayloads = &expected;
    const auto ok = run(b,good,NV_GSP_COMPLETION_OBSERVED_INIT_DONE);
    const auto *cmd = good.shared.data() + good.layout.commandQueueOffset;
    checkBool("610 encoders reach both real record paths with verified payloads",
        ok.validationCalls == 2 && ok.sentRpcCount == 2 && ok.rxHeaderOffset == 32u &&
        !std::memcmp(cmd+4096+48,expectedSystem.data(),952) &&
        !std::memcmp(cmd+8192+48,wireRegistry.data(),73));
    Model tampered(b); tampered.info = system; tampered.registry = registry; tampered.expectedPayloads = &expected;
    tampered.registry[30] ^= 1;
    const auto refused = run(b,tampered,NV_GSP_COMPLETION_ERR_PAYLOAD);
    checkBool("bad second payload prevents both sends and every GPU write",
        refused.validationCalls == 2 && !refused.sentRpcCount && !refused.write32Calls && !refused.writeQueueCalls);
    checkBool("validation requires independent buffers",
        nvGspValidateInitPayload610(expected,72,system.data(),952) == NV_GSP_INIT_PAYLOAD_ALIAS);
}

int main()
{
    const auto b = makeBaseline();
    if (b.prefix.status == NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION) {
        testNormal(b);
        testEveryIoFailure(b);
        testPreflight(b);
        testPrefixAndOwnership(b);
        testStartup(b);
        testInvalidRecords(b);
        testAsyncAndSequence(b);
        testQueueGeometryAndPartial(b);
        testClocksAndTimeouts(b);
        testInitPayload610(b);
    }
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
