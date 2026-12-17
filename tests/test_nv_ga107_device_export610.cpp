// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107DeviceExport610.hpp:
//   - Fixed-width 336-byte ABI-locked NVGa107DeviceDescriptor610 export
//   - Fail-closed refusal of incomplete (< 9-stage) hardware profiles
//   - Metal 3 / Vulkan feature & limit table derivation (working set, max buffer,
//     headless muxless, SM 8.6 threadgroup limits, Gen 2 RT cores)
//   - Zero-allocation 20-entry typed IORegistry property table export!
#include "NVGa107DeviceExport610.hpp"
#include <cstdio>
#include <cstring>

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

static NVGa107HardwareProfile610 makeHealthyGa107Profile()
{
    NVGa107HardwareProfile610 p = {};
    p.verdict = NV_PROBE_VERDICT_GO_FULL_GA107;
    p.lastStatus = NV_GSP_RM610_OK;
    p.completedStagesMask = NV_PROBE_STAGE_ALL_MASK;
    p.fullDuplexPrimeCeReady = true;

    p.arch = {NV_GA107_MC_ARCH_GA100, NV_GA107_MC_IMPL_GA107, 0xa1u, 0u, true, true};
    std::strcpy(p.identity.marketingName, "NVIDIA GeForce RTX 3050 Laptop GPU");
    std::strcpy(p.identity.shortName, "GA107");
    std::strcpy(p.identity.uuidString, "GPU-10de25a2-aabb-ccdd-0123-456789abcdef");
    p.identity.derivedRegistryId = 0x10de112233445566ull;
    p.identity.namesValid = p.identity.uuidValid = true;

    p.bios.vbiosRevision = 0x94073e00u; p.bios.boardId = 0x02a0u; p.bios.postTimeMs = 145ull;
    p.bios.uefiPresent = true; std::strcpy(p.bios.chipSku, "GN20-P0"); p.bios.valid = true;
    p.ecc = {false, false, false, true, true};

    p.gr.gpcCount = 2u; p.gr.totalTpcCount = 8u; p.gr.estimatedSm86Count = 16u;
    p.gr.estimatedCudaCores = 2048u; p.gr.ropOpsPerClock = 32u; p.gr.valid = true;

    p.l2Info.l2EnabledAndCaching = true; p.l2Info.valid = true;
    p.fbRegions.totalUsableBytes = 3800ull * 1024ull * 1024ull; // ~3.71 GiB usable on 4 GiB mobile
    p.fbRegions.gspCarveoutBytes = 256ull * 1024ull * 1024ull;
    p.fbRegions.valid = true;
    p.ltcTopo.totalLtcCount = 4u; p.ltcTopo.totalLtsCount = 8u; p.ltcTopo.valid = true;

    p.mmuVaCaps.vaBitCount = 49u; p.mmuVaCaps.bigPageSize = 65536u; p.mmuVaCaps.valid = true;
    p.systemDmaAddrBits = 47u;

    p.pcieLink.currentGen = 4u; p.pcieLink.currentWidth = 8u;
    p.pcieLink.maxGen = 4u; p.pcieLink.maxWidth = 8u; p.pcieLink.valid = true;
    p.pcieAtomics.reqSysmemCaps = NV_GA107_PCIE_ATOMICS_FETCHADD_64 | NV_GA107_PCIE_ATOMICS_CAS_64;
    p.pcieAtomics.valid = true;

    p.ceTopo.asyncUploadCopyIdx = 2u; p.ceTopo.asyncPrimeReadCopyIdx = 3u; p.ceTopo.blocklinearCopyIdx = 4u;
    p.ceTopo.valid = true;
    p.intrPlan.enabledVectorCount = 5u; p.intrPlan.valid = true;
    return p;
}

static const NVGa107IorProperty610 *findProp(const NVGa107IorPropertyTable610 &t, const char *k)
{
    for (NVU32 i = 0u; i < t.count; ++i) {
        if (std::strcmp(t.entries[i].key, k) == 0) return &t.entries[i];
    }
    return nullptr;
}

int main()
{
    const auto prof = makeHealthyGa107Profile();
    NVGa107DeviceDescriptor610 desc = {};

    // 1. ABI-locked descriptor size == 336 bytes & exports healthy GA107 cleanly!
    checkBool("NVGa107DeviceDescriptor610 size==336 B & builds cleanly from 9-stage GA107 profile",
              sizeof(NVGa107DeviceDescriptor610) == 336u &&
              nvGa107BuildDeviceDescriptor610(&prof, &desc) &&
              desc.abiVersion == NV_GA107_DEVICE_EXPORT_ABI_VERSION &&
              desc.probeVerdict == NV_PROBE_VERDICT_GO_FULL_GA107);

    // 2. All 5 hardware capability flags set on healthy GA107!
    const NVU32 allFlags = NV_DEV_DESC_FLAG_IS_GA107 | NV_DEV_DESC_FLAG_ECC_HEALTHY |
                           NV_DEV_DESC_FLAG_FULL_DUPLEX_CE | NV_DEV_DESC_FLAG_L2_CACHING |
                           NV_DEV_DESC_FLAG_UEFI_PRESENT;
    checkBool("descriptor flags set IS_GA107|ECC_HEALTHY|FULL_DUPLEX_CE|L2_CACHING|UEFI_PRESENT",
              desc.flags == allFlags);

    // 3. Identity, SKU, floorplan, VRAM, MMU, PCIe & CE fields copied bit-accurately!
    checkBool("descriptor preserves marketing name, UUID, SKU, 2048 CUDA cores, 49-bit VA, Gen4 x8, COPY2/3/4",
              std::strcmp(desc.marketingName, "NVIDIA GeForce RTX 3050 Laptop GPU") == 0 &&
              std::strcmp(desc.shortName, "GA107") == 0 &&
              std::strcmp(desc.uuidString, "GPU-10de25a2-aabb-ccdd-0123-456789abcdef") == 0 &&
              std::strcmp(desc.chipSku, "GN20-P0") == 0 &&
              desc.registryId == 0x10de112233445566ull && desc.cudaCores == 2048u &&
              desc.l2LtcCount == 4u && desc.mmuVaBitCount == 49u &&
              desc.pcieCurrentGen == 4u && desc.pcieCurrentWidth == 8u &&
              desc.asyncUploadCopyIdx == 2u && desc.asyncPrimeReadCopyIdx == 3u && desc.blocklinearCopyIdx == 4u);

    // 4. Incomplete probe (missing stage 8) refused cleanly (no partial fabrication!).
    auto partial = prof; partial.completedStagesMask &= ~NV_PROBE_STAGE_INTR_VECTORS_BIT;
    NVGa107DeviceDescriptor610 badDesc = {};
    checkBool("incomplete (<9 stage) profile refused by nvGa107BuildDeviceDescriptor610",
              !nvGa107BuildDeviceDescriptor610(&partial, &badDesc));

    // 5. Metal 3 / Vulkan limits derived accurately for 4 GiB RTX 3050 Mobile GA107!
    NVGa107MetalLimits610 ml = {};
    checkBool("Metal limits derive 75% working set, <=2 GiB maxBuffer, 1024 threads, 48/99 KiB shmem, headless & RT",
              nvGa107DeriveMetalLimits610(&desc, &ml) && ml.valid &&
              ml.recommendedMaxWorkingSetSize == (desc.totalUsableVramBytes / 4ull) * 3ull &&
              ml.maxBufferLength == desc.totalUsableVramBytes / 2ull &&
              ml.maxThreadsPerThreadgroup == 1024u && ml.maxThreadgroupMemoryLength == 49152u &&
              ml.maxThreadgroupMemoryLengthOptIn == 101376u && ml.maxColorAttachments == 8u &&
              ml.maxTextureWidth2D == 32768u && ml.maxViewports == 16u &&
              ml.isHeadless && !ml.hasUnifiedMemory && !ml.isLowPower && !ml.isRemovable &&
              ml.supportsBCTextureCompression && ml.supportsRaytracing);

    // 6. High-VRAM (8 GiB) GPU clamps maxBufferLength strictly at 2 GiB!
    auto desc8G = desc; desc8G.totalUsableVramBytes = 8ull * 1024ull * 1024ull * 1024ull;
    checkBool("8 GiB usable VRAM clamps Metal maxBufferLength strictly to 2 GiB",
              nvGa107DeriveMetalLimits610(&desc8G, &ml) &&
              ml.maxBufferLength == 2ull * 1024ull * 1024ull * 1024ull);

    // 7. Non-GA107 descriptor clears supportsRaytracing cleanly!
    auto descNonGa107 = desc; descNonGa107.flags &= ~NV_DEV_DESC_FLAG_IS_GA107;
    checkBool("non-GA107 descriptor sets supportsRaytracing == false",
              nvGa107DeriveMetalLimits610(&descNonGa107, &ml) && !ml.supportsRaytracing);

    // 8. Wrong ABI version or 0 VRAM or 0 SM count refused by nvGa107DeriveMetalLimits610!
    auto badAbi = desc; badAbi.abiVersion = 99u;
    auto zeroVram = desc; zeroVram.totalUsableVramBytes = 0ull;
    auto zeroSm = desc; zeroSm.sm86Count = 0u;
    checkBool("wrong ABI version, 0 VRAM, or 0 SM count refused by Metal limits derivation",
              !nvGa107DeriveMetalLimits610(&badAbi, &ml) &&
              !nvGa107DeriveMetalLimits610(&zeroVram, &ml) &&
              !nvGa107DeriveMetalLimits610(&zeroSm, &ml));

    // 9. Zero-allocation IORegistry property table publishes exact 20 typed keys!
    NVGa107IorPropertyTable610 ior = {};
    checkBool("nvGa107BuildIorPropertyTable610 builds exact 20 typed IORegistry entries",
              nvGa107BuildIorPropertyTable610(&desc, &ior) && ior.valid && ior.count == 20u);

    // 10. Verify string properties in IORegistry table!
    const auto *pVer = findProp(ior, "NVProbeVerdict");
    const auto *pNm  = findProp(ior, "NVMarketingName");
    const auto *pUid = findProp(ior, "NVGpuUuid");
    const auto *pSku = findProp(ior, "NVChipSku");
    checkBool("IORegistry string properties publish verdict, marketing name, UUID & SKU",
              pVer && pVer->type == NV_IOR_PROP_STRING && std::strcmp(pVer->strValue, "GO_FULL_GA107") == 0 &&
              pNm && pNm->type == NV_IOR_PROP_STRING && std::strcmp(pNm->strValue, "NVIDIA GeForce RTX 3050 Laptop GPU") == 0 &&
              pUid && pUid->type == NV_IOR_PROP_STRING && std::strcmp(pUid->strValue, "GPU-10de25a2-aabb-ccdd-0123-456789abcdef") == 0 &&
              pSku && pSku->type == NV_IOR_PROP_STRING && std::strcmp(pSku->strValue, "GN20-P0") == 0);

    // 11. Verify uint64 properties in IORegistry table!
    const auto *pCuda = findProp(ior, "NVCudaCores");
    const auto *pVram = findProp(ior, "NVUsableVramBytes");
    const auto *pGen  = findProp(ior, "NVPcieGen");
    const auto *pWid  = findProp(ior, "NVPcieWidth");
    const auto *pVa   = findProp(ior, "NVMmuVaBitCount");
    checkBool("IORegistry uint64 properties publish CUDA cores, VRAM, PCIe Gen4/x8 & 49-bit VA",
              pCuda && pCuda->type == NV_IOR_PROP_UINT64 && pCuda->u64Value == 2048ull &&
              pVram && pVram->u64Value == desc.totalUsableVramBytes &&
              pGen && pGen->u64Value == 4ull && pWid && pWid->u64Value == 8ull &&
              pVa && pVa->u64Value == 49ull);

    // 12. Verify boolean properties in IORegistry table!
    const auto *pGa  = findProp(ior, "NVIsAmpereGa107");
    const auto *pEcc = findProp(ior, "NVEccMemoryHealthy");
    const auto *pCe  = findProp(ior, "NVFullDuplexPrimeCe");
    const auto *pHd  = findProp(ior, "NVHeadlessMuxless");
    checkBool("IORegistry bool properties publish GA107, ECC health, full-duplex CE & headless muxless",
              pGa && pGa->type == NV_IOR_PROP_BOOL && pGa->boolValue &&
              pEcc && pEcc->boolValue && pCe && pCe->boolValue && pHd && pHd->boolValue);

    // 13. All 20 IORegistry property keys are strictly unique!
    bool allUnique = true;
    for (NVU32 i = 0u; i < ior.count; ++i) {
        for (NVU32 j = 0u; j < i; ++j) {
            if (std::strcmp(ior.entries[i].key, ior.entries[j].key) == 0) allUnique = false;
        }
    }
    checkBool("all 20 exported IORegistry property keys are strictly unique", allUnique);

    // 14. IORegistry table refuses wrong ABI version or incomplete stage mask!
    auto badMaskDesc = desc; badMaskDesc.completedStagesMask = 0x7fu;
    checkBool("IORegistry table refuses wrong ABI version or incomplete stage mask",
              !nvGa107BuildIorPropertyTable610(&badAbi, &ior) &&
              !nvGa107BuildIorPropertyTable610(&badMaskDesc, &ior));

    // 15. Unhealthy ECC profile clears ECC flag in descriptor & publishes NVEccMemoryHealthy=false!
    auto eccBad = prof; eccBad.ecc.memoryHealthy = false; eccBad.verdict = NV_PROBE_VERDICT_DEGRADED_ECC_REPAIR;
    NVGa107DeviceDescriptor610 eccDesc = {};
    NVGa107IorPropertyTable610 eccIor = {};
    checkBool("unhealthy ECC profile clears ECC flag & publishes DEGRADED_ECC_REPAIR + NVEccMemoryHealthy=false",
              nvGa107BuildDeviceDescriptor610(&eccBad, &eccDesc) &&
              (eccDesc.flags & NV_DEV_DESC_FLAG_ECC_HEALTHY) == 0u &&
              nvGa107BuildIorPropertyTable610(&eccDesc, &eccIor) &&
              findProp(eccIor, "NVEccMemoryHealthy") && !findProp(eccIor, "NVEccMemoryHealthy")->boolValue &&
              std::strcmp(findProp(eccIor, "NVProbeVerdict")->strValue, "DEGRADED_ECC_REPAIR") == 0);

    // 16. IORegistry table capacity guard refuses 25th property cleanly!
    NVGa107IorPropertyTable610 fullIor = {}; fullIor.count = NV_GA107_IOR_MAX_PROPERTIES;
    checkBool("IORegistry property table refuses overflow past 24 entries",
              !nvGa107IorAddU64(&fullIor, "OverflowKey", 1ull) &&
              !nvGa107IorAddBool(&fullIor, "OverflowBool", true) &&
              !nvGa107IorAddStr(&fullIor, "OverflowStr", "x"));

    // 17. String copy truncates overlong string cleanly with NUL terminator!
    char smallBuf[6] = {};
    nvGa107CopyCStr("ABCDEFGHIJK", smallBuf, sizeof(smallBuf));
    checkBool("nvGa107CopyCStr truncates overlong strings safely with NUL terminator",
              std::strcmp(smallBuf, "ABCDE") == 0);

    // 18. Single-CE degraded profile clears FULL_DUPLEX_CE flag cleanly.
    auto singleCe = prof; singleCe.fullDuplexPrimeCeReady = false; singleCe.verdict = NV_PROBE_VERDICT_DEGRADED_SINGLE_CE;
    NVGa107DeviceDescriptor610 scDesc = {};
    checkBool("single-CE degraded profile clears FULL_DUPLEX_CE flag",
              nvGa107BuildDeviceDescriptor610(&singleCe, &scDesc) &&
              (scDesc.flags & NV_DEV_DESC_FLAG_FULL_DUPLEX_CE) == 0u);

    // 19. Copy Engine upload/PRIME indices exported in IORegistry table match descriptor!
    nvGa107BuildIorPropertyTable610(&desc, &ior);
    checkBool("IORegistry exports NVAsyncUploadCopyIdx==2 & NVAsyncPrimeCopyIdx==3",
              findProp(ior, "NVAsyncUploadCopyIdx") && findProp(ior, "NVAsyncUploadCopyIdx")->u64Value == 2ull &&
              findProp(ior, "NVAsyncPrimeCopyIdx") && findProp(ior, "NVAsyncPrimeCopyIdx")->u64Value == 3ull);

    // 20. Null pointers refused across all export helpers!
    checkBool("null pointers refused cleanly across all NVGa107DeviceExport610 helpers",
              !nvGa107BuildDeviceDescriptor610(nullptr, &desc) &&
              !nvGa107BuildDeviceDescriptor610(&prof, nullptr) &&
              !nvGa107DeriveMetalLimits610(nullptr, &ml) &&
              !nvGa107DeriveMetalLimits610(&desc, nullptr) &&
              !nvGa107BuildIorPropertyTable610(nullptr, &ior) &&
              !nvGa107BuildIorPropertyTable610(&desc, nullptr));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
