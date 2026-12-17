// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107ContextManager610.hpp:
//   - Collision-free RM handle namespaces across 8 concurrent macOS processes
//   - Per-process isolated 40-bit GPU Virtual Address Spaces (identical VA in
//     Process A and Process B maps to distinct physical GDDR6 VRAM blocks!)
//   - Hard per-client GDDR6 VRAM quota enforcement (prevents one app OOMing another)
//   - Isolated fault/quarantine: Process A hangs -> quarantined -> Process B keeps
//     allocating & freeing cleanly -> Process A recovers via RC -> 0 leaked VRAM!
#include "NVGa107ContextManager610.hpp"
#include <cstdio>
#include <memory>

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

int main()
{
    auto vram = std::make_unique<NVGa107VramAllocator610>();
    NVGspStaticInfo610 si = {};
    si.fbLength = 0x100000000ull; si.numFbRegions = 1u;
    si.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
    nvGa107VramInitFromStaticInfo610(vram.get(), &si);

    auto mgr = std::make_unique<NVGa107ContextManager610>();
    const NVGspWprU64 quota256M = 256ull * 1024ull * 1024ull;

    // 1. Init succeeds with valid VRAM allocator & positive default quota.
    checkBool("NVGa107ContextManager610 initializes cleanly with 256 MiB per-client quota",
              nvGa107CtxMgrInit610(mgr.get(), vram.get(), quota256M) == NV_CTXMGR610_OK &&
              mgr->initialized && mgr->activeClientCount == 0u);

    // 2. Collision-free RM handle namespaces across all 8 client slots!
    bool handlesDisjoint = true;
    for (NVU32 i = 0u; i < NV_GA107_CTX_MGR_MAX_CLIENTS; ++i) {
        const auto hi = nvGa107MakeClientHandles610(i);
        for (NVU32 j = 0u; j < i; ++j) {
            const auto hj = nvGa107MakeClientHandles610(j);
            if (hi.hClient == hj.hClient || hi.hDevice == hj.hDevice ||
                hi.hVaspace == hj.hVaspace || hi.h3dTsg == hj.h3dTsg)
                handlesDisjoint = false;
        }
    }
    checkBool("all 8 client slots have strictly disjoint RM handle namespaces", handlesDisjoint);

    // 3. Create two concurrent macOS process contexts (App A pid=1001, App B pid=1002)!
    NVU32 ctxA = 99u, ctxB = 99u;
    checkBool("create two isolated process contexts (App A & App B)",
              nvGa107CtxMgrCreateContext610(mgr.get(), 1001u, 0ull, &ctxA) == NV_CTXMGR610_OK &&
              nvGa107CtxMgrCreateContext610(mgr.get(), 1002u, 0ull, &ctxB) == NV_CTXMGR610_OK &&
              ctxA == 0u && ctxB == 1u && mgr->activeClientCount == 2u);

    // 4. Isolated 40-bit GPU VA spaces + distinct physical GDDR6 blocks!
    NVU32 bufA = 99u, bufB = 99u;
    NVGspWprU64 vaA = 0ull, vaB = 0ull;
    const NVGspWprU64 sz64M = 64ull * 1024ull * 1024ull;
    checkBool("App A and App B allocate identical isolated 40-bit VA mapped to distinct physical GDDR6 blocks",
              nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxA, true, NV_GPUVA_ZONE_SURFACE, sz64M, 0x100000ull, &bufA, &vaA) == NV_CTXMGR610_OK &&
              nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxB, true, NV_GPUVA_ZONE_SURFACE, sz64M, 0x100000ull, &bufB, &vaB) == NV_CTXMGR610_OK &&
              vaA == NV_GA107_GPUVA_SURFACE_BASE && vaB == NV_GA107_GPUVA_SURFACE_BASE &&
              mgr->clients[ctxA].allocs[bufA].fbBase != mgr->clients[ctxB].allocs[bufB].fbBase &&
              vram->allocatedBytes == 2ull * sz64M);

    // 5. Per-client VRAM quota enforcement: App A trying to exceed 256 MiB fails with ERR_QUOTA!
    NVU32 bufQuota = 99u; NVGspWprU64 vaQuota = 0ull;
    checkBool("runaway App A allocation exceeding 256 MiB quota refused with ERR_QUOTA (App B unaffected)",
              nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxA, true, NV_GPUVA_ZONE_SURFACE, 200ull * 1024ull * 1024ull, 0ull, &bufQuota, &vaQuota) == NV_CTXMGR610_ERR_QUOTA &&
              vram->allocatedBytes == 2ull * sz64M);

    // 6. Sysmem-only (allocateVram=false) allocation does NOT consume VRAM quota!
    NVU32 sysA = 99u; NVGspWprU64 vaSysA = 0ull;
    checkBool("sysmem-only allocation in SHADER zone does not count against GDDR6 VRAM quota",
              nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxA, false, NV_GPUVA_ZONE_SHADER, 0x10000ull, 0ull, &sysA, &vaSysA) == NV_CTXMGR610_OK &&
              vaSysA == NV_GA107_GPUVA_SHADER_BASE &&
              mgr->clients[ctxA].vramUsedBytes == sz64M);

    // 7. Fault/Quarantine isolation: App A hangs -> ONLY App A quarantined; App B keeps working!
    checkBool("quarantining hung App A locks App A's 64 MiB VRAM while App B allocates & frees cleanly!",
              nvGa107CtxMgrQuarantineContext610(mgr.get(), ctxA) == NV_CTXMGR610_OK &&
              mgr->clients[ctxA].faulted && !mgr->clients[ctxB].faulted &&
              vram->quarantinedBytes == sz64M && vram->allocatedBytes == sz64M &&
              nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxA, false, NV_GPUVA_ZONE_POOL_CMD, 0x10000ull, 0ull, &bufQuota, &vaQuota) == NV_CTXMGR610_ERR_QUARANTINED &&
              nvGa107CtxMgrAllocBuffer610(mgr.get(), ctxB, true, NV_GPUVA_ZONE_SURFACE, sz64M, 0ull, &bufQuota, &vaQuota) == NV_CTXMGR610_OK &&
              nvGa107CtxMgrFreeBuffer610(mgr.get(), ctxB, bufQuota) == NV_CTXMGR610_OK);

    // 8. Quarantined App A cannot free buffers or destroy context before RC recovery!
    checkBool("quarantined App A refuses buffer free & context destroy before RC recovery",
              nvGa107CtxMgrFreeBuffer610(mgr.get(), ctxA, bufA) == NV_CTXMGR610_ERR_QUARANTINED &&
              nvGa107CtxMgrDestroyContext610(mgr.get(), ctxA) == NV_CTXMGR610_ERR_QUARANTINED &&
              mgr->clients[ctxA].active);

    // 9. RC recovery on App A restores its VRAM & VA cleanly -> App A destroys with 0 leaks!
    checkBool("RC recovery on App A unquarantines VRAM/VA and allows clean zero-leak context destroy",
              nvGa107CtxMgrRecoverContext610(mgr.get(), ctxA) == NV_CTXMGR610_OK &&
              !mgr->clients[ctxA].faulted && vram->quarantinedBytes == 0ull &&
              nvGa107CtxMgrDestroyContext610(mgr.get(), ctxA) == NV_CTXMGR610_OK &&
              !mgr->clients[ctxA].active && mgr->activeClientCount == 1u &&
              vram->allocatedBytes == sz64M);

    // 10. Destroy App B -> global GDDR6 VRAM returns to exact 0!
    checkBool("destroying App B returns 100% of global GDDR6 VRAM (0 allocated, 0 quarantined)",
              nvGa107CtxMgrDestroyContext610(mgr.get(), ctxB) == NV_CTXMGR610_OK &&
              mgr->activeClientCount == 0u &&
              vram->allocatedBytes == 0ull && vram->quarantinedBytes == 0ull);

    // 11. Fill all 8 context slots -> 9th client refused cleanly with ERR_FULL!
    NVU32 ids[8] = {};
    bool fill8Ok = true;
    for (NVU32 i = 0u; i < 8u; ++i) {
        if (nvGa107CtxMgrCreateContext610(mgr.get(), 2000u + i, 0ull, &ids[i]) != NV_CTXMGR610_OK)
            fill8Ok = false;
    }
    NVU32 extraId = 0u;
    checkBool("8 concurrent contexts fill manager; 9th returns ERR_FULL",
              fill8Ok && mgr->activeClientCount == 8u &&
              nvGa107CtxMgrCreateContext610(mgr.get(), 2099u, 0ull, &extraId) == NV_CTXMGR610_ERR_FULL);

    // 12. Destroy all 8 contexts cleanly.
    bool clear8Ok = true;
    for (NVU32 i = 0u; i < 8u; ++i) {
        if (nvGa107CtxMgrDestroyContext610(mgr.get(), ids[i]) != NV_CTXMGR610_OK) clear8Ok = false;
    }
    checkBool("all 8 contexts destroy cleanly leaving activeClientCount==0",
              clear8Ok && mgr->activeClientCount == 0u);

    // 13. Custom per-client quota (1 MiB) enforced strictly.
    NVU32 tinyCtx = 0u;
    nvGa107CtxMgrCreateContext610(mgr.get(), 3001u, 1024ull * 1024ull, &tinyCtx);
    checkBool("custom 1 MiB quota accepts 1 MiB and refuses additional 64 KiB",
              nvGa107CtxMgrAllocBuffer610(mgr.get(), tinyCtx, true, NV_GPUVA_ZONE_SURFACE, 1024ull * 1024ull, 0ull, &bufA, &vaA) == NV_CTXMGR610_OK &&
              nvGa107CtxMgrAllocBuffer610(mgr.get(), tinyCtx, true, NV_GPUVA_ZONE_SURFACE, 0x10000ull, 0ull, &bufB, &vaB) == NV_CTXMGR610_ERR_QUOTA &&
              nvGa107CtxMgrDestroyContext610(mgr.get(), tinyCtx) == NV_CTXMGR610_OK);

    // 14. Per-context 16-buffer table limit enforced cleanly!
    NVU32 fullCtx = 0u;
    nvGa107CtxMgrCreateContext610(mgr.get(), 3002u, 0ull, &fullCtx);
    bool alloc16Ok = true;
    for (NVU32 i = 0u; i < NV_GA107_CTX_MAX_BUFFERS; ++i) {
        NVU32 b = 0u; NVGspWprU64 v = 0ull;
        if (nvGa107CtxMgrAllocBuffer610(mgr.get(), fullCtx, false, NV_GPUVA_ZONE_POOL_CMD, 0x10000ull, 0ull, &b, &v) != NV_CTXMGR610_OK)
            alloc16Ok = false;
    }
    checkBool("17th buffer in one context returns ERR_FULL cleanly",
              alloc16Ok &&
              nvGa107CtxMgrAllocBuffer610(mgr.get(), fullCtx, false, NV_GPUVA_ZONE_POOL_CMD, 0x10000ull, 0ull, &bufA, &vaA) == NV_CTXMGR610_ERR_FULL &&
              nvGa107CtxMgrDestroyContext610(mgr.get(), fullCtx) == NV_CTXMGR610_OK);

    // 15. Unknown clientId & out-of-range bufIdx refused with ERR_NOT_FOUND.
    checkBool("unknown clientId & inactive bufIdx return ERR_NOT_FOUND",
              nvGa107CtxMgrAllocBuffer610(mgr.get(), 7u, false, NV_GPUVA_ZONE_SHADER, 0x10000ull, 0ull, &bufA, &vaA) == NV_CTXMGR610_ERR_NOT_FOUND &&
              nvGa107CtxMgrFreeBuffer610(mgr.get(), 7u, 0u) == NV_CTXMGR610_ERR_NOT_FOUND &&
              nvGa107CtxMgrQuarantineContext610(mgr.get(), 7u) == NV_CTXMGR610_ERR_NOT_FOUND &&
              nvGa107CtxMgrRecoverContext610(mgr.get(), 7u) == NV_CTXMGR610_ERR_NOT_FOUND &&
              nvGa107CtxMgrDestroyContext610(mgr.get(), 7u) == NV_CTXMGR610_ERR_NOT_FOUND);

    // 16. Zero processId refused on createContext.
    checkBool("processId == 0 refused with ERR_ARGUMENT",
              nvGa107CtxMgrCreateContext610(mgr.get(), 0u, 0ull, &ctxA) == NV_CTXMGR610_ERR_ARGUMENT);

    // 17. Uninitialized manager refused across all APIs.
    auto uninit = std::make_unique<NVGa107ContextManager610>();
    checkBool("uninitialized context manager returns ERR_STATE",
              nvGa107CtxMgrCreateContext610(uninit.get(), 1u, 0ull, &ctxA) == NV_CTXMGR610_ERR_STATE &&
              nvGa107CtxMgrAllocBuffer610(uninit.get(), 0u, false, NV_GPUVA_ZONE_SHADER, 0x10000ull, 0ull, &bufA, &vaA) == NV_CTXMGR610_ERR_STATE &&
              nvGa107CtxMgrFreeBuffer610(uninit.get(), 0u, 0u) == NV_CTXMGR610_ERR_STATE &&
              nvGa107CtxMgrDestroyContext610(uninit.get(), 0u) == NV_CTXMGR610_ERR_STATE);

    // 18. Init refuses uninitialized globalVram or zero quota.
    NVGa107VramAllocator610 emptyVram = {};
    checkBool("init refuses uninitialized globalVram or zero default quota",
              nvGa107CtxMgrInit610(uninit.get(), &emptyVram, quota256M) == NV_CTXMGR610_ERR_ARGUMENT &&
              nvGa107CtxMgrInit610(uninit.get(), vram.get(), 0ull) == NV_CTXMGR610_ERR_ARGUMENT);

    // 19. Null pointers refused across all context manager APIs.
    checkBool("null pointers refused cleanly across context manager APIs",
              nvGa107CtxMgrInit610(nullptr, vram.get(), quota256M) == NV_CTXMGR610_ERR_ARGUMENT &&
              nvGa107CtxMgrCreateContext610(mgr.get(), 1u, 0ull, nullptr) == NV_CTXMGR610_ERR_ARGUMENT &&
              nvGa107CtxMgrAllocBuffer610(mgr.get(), 0u, false, NV_GPUVA_ZONE_SHADER, 0x10000ull, 0ull, nullptr, &vaA) == NV_CTXMGR610_ERR_ARGUMENT &&
              nvGa107CtxMgrFreeBuffer610(nullptr, 0u, 0u) == NV_CTXMGR610_ERR_ARGUMENT &&
              nvGa107CtxMgrQuarantineContext610(nullptr, 0u) == NV_CTXMGR610_ERR_ARGUMENT &&
              nvGa107CtxMgrRecoverContext610(nullptr, 0u) == NV_CTXMGR610_ERR_ARGUMENT &&
              nvGa107CtxMgrDestroyContext610(nullptr, 0u) == NV_CTXMGR610_ERR_ARGUMENT);

    // 20. Final global VRAM state is strictly 0 allocated & 0 quarantined!
    checkBool("global GDDR6 VRAM allocator ends with 0 allocated & 0 quarantined bytes",
              vram->allocatedBytes == 0ull && vram->quarantinedBytes == 0ull);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
