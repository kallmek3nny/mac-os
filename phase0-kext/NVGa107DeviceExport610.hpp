// SPDX-License-Identifier: MIT
// GA107 Fixed-Width Userspace Device Export ABI, Metal 3 / Vulkan Hardware
// Limit Table Derivation & Zero-Allocation IORegistry Property Map Exporter.
//
// Converts a completed 9-stage NVGa107HardwareProfile610 into:
//   1. NVGa107DeviceDescriptor610: fixed-width, explicitly padded ABI-locked
//      POD struct (identical layout on x86_64 macOS & Windows) for IOUserClient
//      userspace queries (nv3050-ctl / Metal plugin)
//   2. NVGa107MetalLimits610: hardware-derived Metal/Vulkan feature & limit
//      table (working set size, max buffer length, SM 8.6 threadgroup limits,
//      headless muxless status, Gen 2 raytracing, BC compression, MRT 8)
//   3. NVGa107IorPropertyTable610: zero-allocation typed property list for
//      Apple IOService::setProperty publication into IORegistry!
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_DEVICE_EXPORT610_HPP
#define NV_GA107_DEVICE_EXPORT610_HPP

#include "NVGa107FullProbeReport610.hpp"

#define NV_GA107_DEVICE_EXPORT_ABI_VERSION             1u
#define NV_GA107_IOR_MAX_PROPERTIES                    24u
#define NV_GA107_IOR_KEY_MAX_BYTES                     40u
#define NV_GA107_IOR_STR_MAX_BYTES                     64u

// Fixed-width explicitly padded POD exported over IOUserClient struct-out!
struct NVGa107DeviceDescriptor610 {
    NVU32 abiVersion;
    NVU32 probeVerdict;
    NVU32 completedStagesMask;
    NVU32 flags; // bit0=isGa107, bit1=eccHealthy, bit2=fullDuplexCe, bit3=l2Caching, bit4=uefiPresent

    NVGspWprU64 registryId;
    NVGspWprU64 totalUsableVramBytes;
    NVGspWprU64 gspCarveoutBytes;
    NVGspWprU64 postTimeMs;

    NVU32 architecture;
    NVU32 implementation;
    NVU32 revision;
    NVU32 vbiosRevision;

    NVU32 boardId;
    NVU32 gpcCount;
    NVU32 tpcCount;
    NVU32 sm86Count;

    NVU32 cudaCores;
    NVU32 ropOpsPerClock;
    NVU32 l2LtcCount;
    NVU32 l2LtsCount;

    NVU32 mmuVaBitCount;
    NVU32 bigPageSize;
    NVU32 systemDmaAddrBits;
    NVU32 pcieCurrentGen;

    NVU32 pcieCurrentWidth;
    NVU32 pcieMaxGen;
    NVU32 pcieMaxWidth;
    NVU32 pcieSysmemAtomicsMask;

    NVU32 asyncUploadCopyIdx;
    NVU32 asyncPrimeReadCopyIdx;
    NVU32 blocklinearCopyIdx;
    NVU32 enabledIntrVectorCount;

    char marketingName[64];
    char shortName[64];
    char uuidString[48]; // 41 used + 7 zero pad for exact 8-byte alignment
    char chipSku[16];    // 9 used + 7 zero pad
};

static_assert(sizeof(NVGa107DeviceDescriptor610) == 336u, "NVGa107DeviceDescriptor610 ABI size locked at 336 bytes");

#define NV_DEV_DESC_FLAG_IS_GA107                      (1u << 0)
#define NV_DEV_DESC_FLAG_ECC_HEALTHY                   (1u << 1)
#define NV_DEV_DESC_FLAG_FULL_DUPLEX_CE                (1u << 2)
#define NV_DEV_DESC_FLAG_L2_CACHING                    (1u << 3)
#define NV_DEV_DESC_FLAG_UEFI_PRESENT                  (1u << 4)

struct NVGa107MetalLimits610 {
    NVGspWprU64 recommendedMaxWorkingSetSize; // 75% of usable GDDR6 VRAM
    NVGspWprU64 maxBufferLength;              // min(2 GiB, 50% of usable VRAM)
    NVU32 maxThreadsPerThreadgroup;           // 1024 (SM 8.6)
    NVU32 maxThreadgroupMemoryLength;         // 49152 (48 KiB default)
    NVU32 maxThreadgroupMemoryLengthOptIn;    // 101376 (99 KiB SM 8.6 max)
    NVU32 maxColorAttachments;                // 8 (clc797.h MRT 0..7)
    NVU32 maxTextureWidth2D;                  // 32768
    NVU32 maxViewports;                       // 16
    bool isHeadless;                          // true: muxless GA107 routes display via iGPU PRIME
    bool hasUnifiedMemory;                    // false: discrete GDDR6
    bool isLowPower;                          // false: discrete dGPU
    bool isRemovable;                         // false: soldered mobile dGPU
    bool supportsBCTextureCompression;        // true
    bool supports32BitFloatFiltering;         // true
    bool supportsNonUniformThreadgroups;      // true
    bool supportsRaytracing;                  // true on Ampere GA107 (Gen 2 RT cores)
    bool supportsFunctionPointers;            // true
    bool valid;
};

enum NVGa107IorPropType610 : NVU32 {
    NV_IOR_PROP_NONE   = 0u,
    NV_IOR_PROP_UINT64 = 1u,
    NV_IOR_PROP_BOOL   = 2u,
    NV_IOR_PROP_STRING = 3u
};

struct NVGa107IorProperty610 {
    NVGa107IorPropType610 type;
    char key[NV_GA107_IOR_KEY_MAX_BYTES];
    NVGspWprU64 u64Value;
    bool boolValue;
    char strValue[NV_GA107_IOR_STR_MAX_BYTES];
};

struct NVGa107IorPropertyTable610 {
    NVU32 count;
    NVGa107IorProperty610 entries[NV_GA107_IOR_MAX_PROPERTIES];
    bool valid;
};

static inline void nvGa107CopyCStr(const char *src, char *dst, NVU32 dstCap)
{
    if (!dst || !dstCap) return;
    NVU32 i = 0u;
    if (src) {
        for (; i + 1u < dstCap && src[i] != '\0'; ++i) dst[i] = src[i];
    }
    dst[i] = '\0';
}

// Export a completed 9-stage NVGa107HardwareProfile610 into fixed-width 336-byte ABI POD!
// Fails closed if the probe did not complete all 9 stages!
static inline bool nvGa107BuildDeviceDescriptor610(
    const NVGa107HardwareProfile610 *prof, NVGa107DeviceDescriptor610 *out)
{
    if (!prof || !out) return false;
    *out = {};
    if (prof->completedStagesMask != NV_PROBE_STAGE_ALL_MASK) return false;

    out->abiVersion = NV_GA107_DEVICE_EXPORT_ABI_VERSION;
    out->probeVerdict = static_cast<NVU32>(prof->verdict);
    out->completedStagesMask = prof->completedStagesMask;
    NVU32 fl = 0u;
    if (prof->arch.isAmpereGa107)           fl |= NV_DEV_DESC_FLAG_IS_GA107;
    if (prof->ecc.memoryHealthy)            fl |= NV_DEV_DESC_FLAG_ECC_HEALTHY;
    if (prof->fullDuplexPrimeCeReady)       fl |= NV_DEV_DESC_FLAG_FULL_DUPLEX_CE;
    if (prof->l2Info.l2EnabledAndCaching)   fl |= NV_DEV_DESC_FLAG_L2_CACHING;
    if (prof->bios.uefiPresent)             fl |= NV_DEV_DESC_FLAG_UEFI_PRESENT;
    out->flags = fl;

    out->registryId             = prof->identity.derivedRegistryId;
    out->totalUsableVramBytes   = prof->fbRegions.totalUsableBytes;
    out->gspCarveoutBytes       = prof->fbRegions.gspCarveoutBytes;
    out->postTimeMs             = prof->bios.postTimeMs;
    out->architecture           = prof->arch.architecture;
    out->implementation         = prof->arch.implementation;
    out->revision               = prof->arch.revision;
    out->vbiosRevision          = prof->bios.vbiosRevision;
    out->boardId                = prof->bios.boardId;
    out->gpcCount               = prof->gr.gpcCount;
    out->tpcCount               = prof->gr.totalTpcCount;
    out->sm86Count              = prof->gr.estimatedSm86Count;
    out->cudaCores              = prof->gr.estimatedCudaCores;
    out->ropOpsPerClock         = prof->gr.ropOpsPerClock;
    out->l2LtcCount             = prof->ltcTopo.totalLtcCount;
    out->l2LtsCount             = prof->ltcTopo.totalLtsCount;
    out->mmuVaBitCount          = prof->mmuVaCaps.vaBitCount;
    out->bigPageSize            = prof->mmuVaCaps.bigPageSize;
    out->systemDmaAddrBits      = prof->systemDmaAddrBits;
    out->pcieCurrentGen         = prof->pcieLink.currentGen;
    out->pcieCurrentWidth       = prof->pcieLink.currentWidth;
    out->pcieMaxGen             = prof->pcieLink.maxGen;
    out->pcieMaxWidth           = prof->pcieLink.maxWidth;
    out->pcieSysmemAtomicsMask  = prof->pcieAtomics.reqSysmemCaps;
    out->asyncUploadCopyIdx     = prof->ceTopo.asyncUploadCopyIdx;
    out->asyncPrimeReadCopyIdx  = prof->ceTopo.asyncPrimeReadCopyIdx;
    out->blocklinearCopyIdx     = prof->ceTopo.blocklinearCopyIdx;
    out->enabledIntrVectorCount = prof->intrPlan.enabledVectorCount;

    nvGa107CopyCStr(prof->identity.marketingName, out->marketingName, sizeof(out->marketingName));
    nvGa107CopyCStr(prof->identity.shortName, out->shortName, sizeof(out->shortName));
    nvGa107CopyCStr(prof->identity.uuidString, out->uuidString, sizeof(out->uuidString));
    nvGa107CopyCStr(prof->bios.chipSku, out->chipSku, sizeof(out->chipSku));
    return true;
}

// Derive Metal 3 / Vulkan feature & limit table from exported GA107 device descriptor!
static inline bool nvGa107DeriveMetalLimits610(
    const NVGa107DeviceDescriptor610 *desc, NVGa107MetalLimits610 *out)
{
    if (!desc || !out) return false;
    *out = {};
    if (desc->abiVersion != NV_GA107_DEVICE_EXPORT_ABI_VERSION ||
        desc->totalUsableVramBytes == 0ull || desc->sm86Count == 0u)
        return false;

    const NVGspWprU64 twoGiB = 2ull * 1024ull * 1024ull * 1024ull;
    const NVGspWprU64 halfVram = desc->totalUsableVramBytes / 2ull;
    out->recommendedMaxWorkingSetSize    = (desc->totalUsableVramBytes / 4ull) * 3ull;
    out->maxBufferLength                 = (halfVram < twoGiB) ? halfVram : twoGiB;
    out->maxThreadsPerThreadgroup        = 1024u;
    out->maxThreadgroupMemoryLength      = 49152u;
    out->maxThreadgroupMemoryLengthOptIn = 101376u;
    out->maxColorAttachments             = 8u;
    out->maxTextureWidth2D               = 32768u;
    out->maxViewports                    = 16u;
    out->isHeadless                      = true;  // Muxless laptop RTX 3050 Mobile -> PRIME offload!
    out->hasUnifiedMemory                = false;
    out->isLowPower                      = false;
    out->isRemovable                     = false;
    out->supportsBCTextureCompression    = true;
    out->supports32BitFloatFiltering     = true;
    out->supportsNonUniformThreadgroups  = true;
    out->supportsRaytracing              = (desc->flags & NV_DEV_DESC_FLAG_IS_GA107) != 0u;
    out->supportsFunctionPointers        = true;
    out->valid                           = true;
    return true;
}

static inline bool nvGa107IorAddU64(NVGa107IorPropertyTable610 *t, const char *k, NVGspWprU64 v)
{
    if (!t || !k || t->count >= NV_GA107_IOR_MAX_PROPERTIES) return false;
    auto &e = t->entries[t->count++];
    e = {}; e.type = NV_IOR_PROP_UINT64; e.u64Value = v;
    nvGa107CopyCStr(k, e.key, sizeof(e.key));
    return true;
}

static inline bool nvGa107IorAddBool(NVGa107IorPropertyTable610 *t, const char *k, bool v)
{
    if (!t || !k || t->count >= NV_GA107_IOR_MAX_PROPERTIES) return false;
    auto &e = t->entries[t->count++];
    e = {}; e.type = NV_IOR_PROP_BOOL; e.boolValue = v;
    nvGa107CopyCStr(k, e.key, sizeof(e.key));
    return true;
}

static inline bool nvGa107IorAddStr(NVGa107IorPropertyTable610 *t, const char *k, const char *v)
{
    if (!t || !k || !v || t->count >= NV_GA107_IOR_MAX_PROPERTIES) return false;
    auto &e = t->entries[t->count++];
    e = {}; e.type = NV_IOR_PROP_STRING;
    nvGa107CopyCStr(k, e.key, sizeof(e.key));
    nvGa107CopyCStr(v, e.strValue, sizeof(e.strValue));
    return true;
}

// Build flat zero-allocation IORegistry property table for IOService::setProperty publication!
static inline bool nvGa107BuildIorPropertyTable610(
    const NVGa107DeviceDescriptor610 *desc, NVGa107IorPropertyTable610 *out)
{
    if (!desc || !out) return false;
    *out = {};
    if (desc->abiVersion != NV_GA107_DEVICE_EXPORT_ABI_VERSION ||
        desc->completedStagesMask != NV_PROBE_STAGE_ALL_MASK)
        return false;

    const auto verdict = static_cast<NVGa107ProbeVerdict610>(desc->probeVerdict);
    nvGa107IorAddStr(out,  "NVProbeVerdict",         nvGa107ProbeVerdictName610(verdict));
    nvGa107IorAddStr(out,  "NVMarketingName",        desc->marketingName);
    nvGa107IorAddStr(out,  "NVGpuUuid",              desc->uuidString);
    nvGa107IorAddStr(out,  "NVChipSku",              desc->chipSku);
    nvGa107IorAddU64(out,  "NVRegistryId",           desc->registryId);
    nvGa107IorAddU64(out,  "NVVbiosRevision",        desc->vbiosRevision);
    nvGa107IorAddU64(out,  "NVUsableVramBytes",      desc->totalUsableVramBytes);
    nvGa107IorAddU64(out,  "NVGspCarveoutBytes",     desc->gspCarveoutBytes);
    nvGa107IorAddU64(out,  "NVSm86Count",            desc->sm86Count);
    nvGa107IorAddU64(out,  "NVCudaCores",            desc->cudaCores);
    nvGa107IorAddU64(out,  "NVL2LtcCount",           desc->l2LtcCount);
    nvGa107IorAddU64(out,  "NVMmuVaBitCount",        desc->mmuVaBitCount);
    nvGa107IorAddU64(out,  "NVPcieGen",              desc->pcieCurrentGen);
    nvGa107IorAddU64(out,  "NVPcieWidth",            desc->pcieCurrentWidth);
    nvGa107IorAddU64(out,  "NVAsyncUploadCopyIdx",   desc->asyncUploadCopyIdx);
    nvGa107IorAddU64(out,  "NVAsyncPrimeCopyIdx",    desc->asyncPrimeReadCopyIdx);
    nvGa107IorAddBool(out, "NVIsAmpereGa107",        (desc->flags & NV_DEV_DESC_FLAG_IS_GA107) != 0u);
    nvGa107IorAddBool(out, "NVEccMemoryHealthy",     (desc->flags & NV_DEV_DESC_FLAG_ECC_HEALTHY) != 0u);
    nvGa107IorAddBool(out, "NVFullDuplexPrimeCe",    (desc->flags & NV_DEV_DESC_FLAG_FULL_DUPLEX_CE) != 0u);
    nvGa107IorAddBool(out, "NVHeadlessMuxless",      true);
    out->valid = (out->count == 20u);
    return out->valid;
}

#endif // NV_GA107_DEVICE_EXPORT610_HPP
