// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107BootBacking.hpp:
//   - Single-owner provider-bound DMA reservation (15 contiguous + 2 paged slots)
//   - Complete rollback on mid-reservation allocation, alignment, or overlap error
//   - Direct binding to NVGspLibos610Backing (staging via nvGspStageLibos610)
//     and NVGa107NormalBootMapping
//   - Strict obligation-gated teardown pinning retained/quarantined slots and
//     the PCI provider (including independent PROM gate restore obligations).
#include "NVGa107BootBacking.hpp"
#include <cstdio>
#include <memory>
#include <set>
#include <vector>

static int gChecks = 0, gFailures = 0;

static bool checkBool(const char *label, bool ok)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
    return ok;
}

static bool checkStatus(const char *label, NVGa107BootBackingStatus got,
                        NVGa107BootBackingStatus want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s got=%s want=%s\n", label,
                    nvGa107BootBackingStatusName(got),
                    nvGa107BootBackingStatusName(want));
        return false;
    }
    return true;
}

struct MockMapping {
    std::vector<unsigned char> storage;
    NVGspWprU64 baseIova = 0ull;
    bool released = false;
};

struct MockDmaAllocator {
    int providerToken = 0x10de25a2;
    int providerRetains = 0;
    int providerReleases = 0;
    bool failProviderRetain = false;
    NVU32 allocCount = 0u;
    NVU32 failAllocAt = 0u;
    NVU32 misalignAt = 0u;
    NVU32 forceOverlapAt = 0u;
    NVU32 failSyncAt = 0u;
    NVU32 syncCalls = 0u;
    NVGspWprU64 nextIova = 0x100000000ull;
    NVGspWprU64 firstIova = 0ull;
    std::vector<std::unique_ptr<MockMapping>> mappings;
    std::set<void *> liveHandles;

    static NVU32 retainProvider(void *ctx, void *p)
    {
        auto &a = *static_cast<MockDmaAllocator *>(ctx);
        if (a.failProviderRetain || p != &a.providerToken) return 1u;
        ++a.providerRetains;
        return 0u;
    }

    static void releaseProvider(void *ctx, void *p)
    {
        auto &a = *static_cast<MockDmaAllocator *>(ctx);
        if (p == &a.providerToken) ++a.providerReleases;
    }

    static NVU32 allocMapContiguous(void *ctx, void *provider, NVGspWprU64 bytes,
                                    NVU32 alignment, void **handleOut,
                                    unsigned char **cpuOut, NVGspWprU64 *iovaOut)
    {
        auto &a = *static_cast<MockDmaAllocator *>(ctx);
        if (provider != &a.providerToken) return 1u;
        ++a.allocCount;
        if (a.failAllocAt && a.allocCount == a.failAllocAt) return 2u;

        auto m = std::make_unique<MockMapping>();
        m->storage.assign(static_cast<std::size_t>(bytes), 0u);
        const NVGspWprU64 aligned = (a.nextIova + alignment - 1ull) & ~(NVGspWprU64)(alignment - 1ull);
        NVGspWprU64 iova = aligned;
        if (a.misalignAt && a.allocCount == a.misalignAt) iova |= 1ull;
        if (a.forceOverlapAt && a.allocCount == a.forceOverlapAt) iova = a.firstIova;
        if (!a.firstIova) a.firstIova = iova;
        m->baseIova = iova;
        a.nextIova = aligned + ((bytes + 4095ull) & ~4095ull) + 0x10000ull;

        void *h = m.get();
        a.liveHandles.insert(h);
        *handleOut = h;
        *cpuOut = m->storage.data();
        *iovaOut = iova;
        a.mappings.push_back(std::move(m));
        return 0u;
    }

    static NVU32 allocMapPaged(void *ctx, void *provider, NVGspWprU64 bytes,
                               NVU32 maxPages, void **handleOut,
                               unsigned char **cpuOut, NVGspWprU64 *pagesOut,
                               NVU32 *pageCountOut)
    {
        auto &a = *static_cast<MockDmaAllocator *>(ctx);
        if (provider != &a.providerToken) return 1u;
        ++a.allocCount;
        if (a.failAllocAt && a.allocCount == a.failAllocAt) return 3u;

        const NVU32 pages = static_cast<NVU32>(bytes / NV_GSP_QUEUE_PAGE_BYTES);
        if (pages > maxPages) return 4u;
        auto m = std::make_unique<MockMapping>();
        m->storage.assign(static_cast<std::size_t>(bytes), 0u);
        for (NVU32 i = 0u; i < pages; ++i) {
            NVGspWprU64 pageIova = a.nextIova;
            if (a.forceOverlapAt && a.allocCount == a.forceOverlapAt && i == 0u)
                pageIova = a.firstIova;
            pagesOut[i] = pageIova;
            a.nextIova += 0x3000ull; // noncontiguous stride
        }
        void *h = m.get();
        a.liveHandles.insert(h);
        *handleOut = h;
        *cpuOut = m->storage.data();
        *pageCountOut = pages;
        a.mappings.push_back(std::move(m));
        return 0u;
    }

    static NVU32 syncOut(void *ctx, void *handle)
    {
        auto &a = *static_cast<MockDmaAllocator *>(ctx);
        ++a.syncCalls;
        if (!a.liveHandles.count(handle)) return 9u;
        if (a.failSyncAt && a.syncCalls == a.failSyncAt) return 10u;
        return 0u;
    }

    static void releaseMapping(void *ctx, void *handle)
    {
        auto &a = *static_cast<MockDmaAllocator *>(ctx);
        auto *m = static_cast<MockMapping *>(handle);
        m->released = true;
        a.liveHandles.erase(handle);
    }

    NVGa107DmaBackingOps ops()
    {
        return {retainProvider, releaseProvider, allocMapContiguous, allocMapPaged,
                syncOut, releaseMapping, this};
    }
};

static NVGa107BootBackingRequest makeRequest(
    MockDmaAllocator &alloc, NVGspQueuePlan &plan,
    std::vector<NVGspWprU64> &radix3Pages, std::vector<NVGspWprU64> &queuePages)
{
    nvGspBuildQueuePlan610(0u, &plan);
    radix3Pages.assign(16u, 0ull);
    queuePages.assign(plan.pageTableEntryCount, 0ull);
    return {
        &alloc.providerToken,
        0x800u,
        0xf000u,
        0x4000u,
        16u * NV_GSP_QUEUE_PAGE_BYTES,
        plan,
        radix3Pages.data(),
        static_cast<NVU32>(radix3Pages.size()),
        queuePages.data(),
        static_cast<NVU32>(queuePages.size())
    };
}

static void testRollbackAndValidationRefusals()
{
    NVGspQueuePlan plan = {};
    std::vector<NVGspWprU64> r3, qp;
    const NVGa107BootObligations clean = {};

    // 1. Provider retain failure leaves backing clean with zero allocations.
    {
        MockDmaAllocator alloc;
        alloc.failProviderRetain = true;
        const auto req = makeRequest(alloc, plan, r3, qp);
        const auto ops = alloc.ops();
        NVGa107BootBacking b = {};
        checkStatus("provider retain failure returns ERR_PROVIDER",
                    nvGa107BootBackingReserve(&b, &clean, &req, &ops),
                    NV_GA107_BACKING_ERR_PROVIDER);
        checkBool("provider retain failure leaked zero handles or provider refs",
                  !b.active && !b.providerRetained && alloc.liveHandles.empty() && !alloc.allocCount);
    }

    // 2. Mid-reservation alloc failure (at slot 10) rolls back slots 1..9 AND provider!
    {
        MockDmaAllocator alloc;
        alloc.failAllocAt = 10u;
        const auto req = makeRequest(alloc, plan, r3, qp);
        const auto ops = alloc.ops();
        NVGa107BootBacking b = {};
        checkStatus("mid-reservation allocation failure returns ERR_ALLOC_MAP",
                    nvGa107BootBackingReserve(&b, &clean, &req, &ops),
                    NV_GA107_BACKING_ERR_ALLOC_MAP);
        checkBool("mid-reservation rollback freed all 9 partial mappings and provider",
                  !b.active && !b.providerRetained && alloc.liveHandles.empty() &&
                  alloc.providerRetains == 1 && alloc.providerReleases == 1 &&
                  !nvGa107BootBackingAnyLive(b));
    }

    // 3. Misaligned IOVA rolls back everything cleanly.
    {
        MockDmaAllocator alloc;
        alloc.misalignAt = 3u;
        const auto req = makeRequest(alloc, plan, r3, qp);
        const auto ops = alloc.ops();
        NVGa107BootBacking b = {};
        checkStatus("misaligned IOVA refused with ERR_ALIGNMENT",
                    nvGa107BootBackingReserve(&b, &clean, &req, &ops),
                    NV_GA107_BACKING_ERR_ALIGNMENT);
        checkBool("alignment failure rolled back cleanly",
                  alloc.liveHandles.empty() && alloc.providerRetains == alloc.providerReleases);
    }

    // 4. Overlapping IOVA between contiguous and paged queue slot refused & rolled back.
    {
        MockDmaAllocator alloc;
        alloc.forceOverlapAt = 17u; // queueShared paged slot colliding with fwsec IOVA
        const auto req = makeRequest(alloc, plan, r3, qp);
        const auto ops = alloc.ops();
        NVGa107BootBacking b = {};
        checkStatus("paged queue IOVA overlapping contiguous FWSEC slot refused with ERR_OVERLAP",
                    nvGa107BootBackingReserve(&b, &clean, &req, &ops),
                    NV_GA107_BACKING_ERR_OVERLAP);
        checkBool("overlap failure rolled back all 17 mappings and provider",
                  alloc.liveHandles.empty() && alloc.providerRetains == 1 && alloc.providerReleases == 1);
    }

    // 5. Prior pinned obligations refuse starting a new generation before touching allocator.
    {
        MockDmaAllocator alloc;
        NVGa107BootObligations pinned = {};
        pinned.quarantineGsp = true;
        const auto req = makeRequest(alloc, plan, r3, qp);
        const auto ops = alloc.ops();
        NVGa107BootBacking b = {};
        checkStatus("prior GSP quarantine blocks new backing reservation",
                    nvGa107BootBackingReserve(&b, &pinned, &req, &ops),
                    NV_GA107_BACKING_ERR_PINNED);
        checkBool("blocked reservation made zero allocator calls",
                  !alloc.providerRetains && !alloc.allocCount);
    }
}

static void testReserveBindStageSyncAndObligationGatedTeardown()
{
    MockDmaAllocator alloc;
    NVGspQueuePlan plan = {};
    std::vector<NVGspWprU64> r3, qp;
    const auto req = makeRequest(alloc, plan, r3, qp);
    const auto ops = alloc.ops();
    const NVGa107BootObligations clean = {};

    NVGa107BootBacking b = {};
    checkStatus("full 17-slot reservation succeeds cleanly",
                nvGa107BootBackingReserve(&b, &clean, &req, &ops),
                NV_GA107_BACKING_OK);
    checkBool("all 17 slots live under generation 1 and single retained provider",
              b.active && b.generation == 1u && b.providerRetained &&
              alloc.providerRetains == 1 && alloc.providerReleases == 0 &&
              alloc.liveHandles.size() == 17u);

    // Double reserve while active is refused without leaking or overwriting.
    checkStatus("second reserve while active refused with ERR_BUSY",
                nvGa107BootBackingReserve(&b, &clean, &req, &ops),
                NV_GA107_BACKING_ERR_BUSY);

    // Direct binding into NVGspLibos610Backing stages cleanly with production nvGspStageLibos610!
    NVGspLibos610Backing libos = {};
    checkStatus("bind LibOS610 directly from owned backing succeeds",
                nvGa107BootBackingBindLibos610(&b, &libos),
                NV_GA107_BACKING_OK);
    NVGspCachedArgs610Input cachedArgs = {};
    cachedArgs.queue = plan;
    cachedArgs.queueTableAddress = b.queueShared.pages[0];
    NVGspLibosMailboxPlan mb = {};
    checkBool("production nvGspStageLibos610 succeeds over owned backing slots",
              nvGspStageLibos610(cachedArgs, libos, &mb) == NV_GSP_LIBOS_610_OK &&
              nvGspLibos610BackingMatches(plan, libos));

    NVGa107NormalBootMapping mapping = {};
    checkStatus("fill normal boot mapping directly from owned backing succeeds",
                nvGa107BootBackingFillMapping(&b, 0x177000a1u, 1000u, &mapping),
                NV_GA107_BACKING_OK);
    checkBool("filled mapping carries exact owned FWSEC, Booter, and WPR meta IOVAs",
              mapping.fwsecDmaAddress == b.fwsec.iova && mapping.booterDmaAddress == b.booter.iova &&
              mapping.wprMetaDmaAddress == b.wprMeta.iova && mapping.bareMetalSilicon);

    // Sync failure is reported cleanly without setting syncedForBoot.
    alloc.failSyncAt = 5u;
    checkStatus("sync failure returns ERR_SYNC",
                nvGa107BootBackingSyncForBoot(&b, &ops),
                NV_GA107_BACKING_ERR_SYNC);
    checkBool("failed sync left syncedForBoot false", !b.syncedForBoot);

    alloc.failSyncAt = 0u;
    alloc.syncCalls = 0u;
    checkStatus("full outbound sync succeeds across all 17 slots",
                nvGa107BootBackingSyncForBoot(&b, &ops),
                NV_GA107_BACKING_OK);
    checkBool("outbound sync covered all 17 owned handles",
              b.syncedForBoot && alloc.syncCalls == 17u);

    // Post-boot obligations: FWSEC, Booter, WPR metadata are retired (releasable);
    // WPR backing (signature, bootloader, radix3 = 3 slots), LibOS list (1),
    // LibOS backing (rmArgs + 8 logs = 9), and Queue shared (1) = 14 slots stay PINNED!
    NVGa107BootObligations postBoot = {};
    postBoot.retainWprReferencedBacking = true;
    postBoot.retainLibosList = true;
    postBoot.retainLibosReferencedBacking = true;
    postBoot.retainQueueBacking = true;
    postBoot.retainPayloadResources = true;

    NVGa107BootBackingReleaseReport rep = {};
    checkStatus("post-boot obligation-gated teardown succeeds",
                nvGa107BootBackingReleaseEligible(&b, &postBoot, &ops, &rep),
                NV_GA107_BACKING_OK);
    checkBool("teardown released only 3 staging slots and pinned 14 live slots + provider",
              rep.releasedSlots == 3u && rep.pinnedSlots == 14u &&
              !rep.providerReleased && rep.providerStillPinned &&
              !b.fwsec.live && !b.booter.live && !b.wprMeta.live &&
              b.signature.live && b.bootloader.live && b.radix3.live &&
              b.libosList.live && b.rmArgs.live && b.queueShared.live &&
              b.providerRetained && alloc.liveHandles.size() == 14u &&
              alloc.providerReleases == 0 && !b.active);

    // Calling releaseEligible again with the same obligations is a safe idempotent no-op.
    checkStatus("repeated releaseEligible while pinned is idempotent",
                nvGa107BootBackingReleaseEligible(&b, &postBoot, &ops, &rep),
                NV_GA107_BACKING_OK);
    checkBool("idempotent pass released zero additional slots and kept provider pinned",
              rep.releasedSlots == 0u && rep.pinnedSlots == 14u && rep.providerStillPinned);

    // Clear all DMA obligations EXCEPT independent promRestorePending:
    // all 14 remaining DMA slots release, BUT the PCI provider MUST stay pinned!
    NVGa107BootObligations promOnly = {};
    promOnly.promRestorePending = true;
    checkStatus("clearing DMA obligations while PROM restore pending releases 14 slots",
                nvGa107BootBackingReleaseEligible(&b, &promOnly, &ops, &rep),
                NV_GA107_BACKING_OK);
    checkBool("PROM restore keeps provider pinned even with zero live DMA slots",
              rep.releasedSlots == 14u && rep.pinnedSlots == 0u &&
              !rep.providerReleased && rep.providerStillPinned &&
              alloc.liveHandles.empty() && b.providerRetained && alloc.providerReleases == 0);

    // Once PROM restore clears too, provider finally releases and a fresh generation can reserve!
    checkStatus("clearing final PROM obligation releases PCI provider",
                nvGa107BootBackingReleaseEligible(&b, &clean, &ops, &rep),
                NV_GA107_BACKING_OK);
    checkBool("provider released cleanly and backing is ready for generation 2",
              rep.providerReleased && !rep.providerStillPinned && !b.providerRetained &&
              alloc.providerReleases == 1 && !nvGa107BootBackingAnyLive(b));

    checkStatus("generation 2 reserves cleanly after full retirement",
                nvGa107BootBackingReserve(&b, &clean, &req, &ops),
                NV_GA107_BACKING_OK);
    checkBool("generation counter incremented to 2", b.active && b.generation == 2u);
    checkStatus("full clean teardown releases all 17 slots and provider",
                nvGa107BootBackingReleaseEligible(&b, &clean, &ops, &rep),
                NV_GA107_BACKING_OK);
    checkBool("all 17 generation-2 slots and provider released cleanly",
              rep.releasedSlots == 17u && rep.pinnedSlots == 0u &&
              rep.providerReleased && alloc.liveHandles.empty() && alloc.providerReleases == 2);
}

int main()
{
    testRollbackAndValidationRefusals();
    testReserveBindStageSyncAndObligationGatedTeardown();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
