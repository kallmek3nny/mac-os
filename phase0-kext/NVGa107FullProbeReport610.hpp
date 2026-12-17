// SPDX-License-Identifier: MIT
// GA107 610.57.04 Unified Live Silicon Probe & Bring-Up Discovery Orchestrator:
// Runs the ordered 9-stage hardware capability & health discovery pipeline over
// an active GSP-RM 610 session using ONE off-stack workspace:
//   Stage 0: MC_GET_ARCH_INFO (verifies Ampere GA107 0x170/0x7)
//   Stage 1: GPU Name Strings & 16-byte SHA-1 UUID + 0x10de Metal registryID
//   Stage 2: Live VBIOS Revision/SKU/POST-Time/UEFI & ECC Repair/Memory Health
//   Stage 3: SM 8.6 GR Floorplan (GPC/TPC/SM/CUDA cores & ROPs)
//   Stage 4: Live L2 Cache Info, GDDR6 FB Region Map & FBP/LTC/LTS Slice Topology
//   Stage 5: GPU MMU 49-bit VA Caps & PCIe System DMA Physical Address Width
//   Stage 6: PCIe BIF FN0 Link Cap/Status (Gen4 x8) & PCIe REQ/CPL Atomics
//   Stage 7: Full-Duplex Copy Engine Topology (COPY0..5 -> Upload/PRIME/Blocklinear)
//   Stage 8: Live Interrupt Vector Tables -> exact TOP0 + LEAF(0..7) Enable Plan!
//
// Produces a deterministic NVGa107HardwareProfile610 with per-stage completion
// bitmask, exact failing stage on error, and final GO / DEGRADED / REFUSED verdict.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_FULL_PROBE_REPORT610_HPP
#define NV_GA107_FULL_PROBE_REPORT610_HPP

#include "NVGa107CeTopology610.hpp"
#include "NVGa107FbCacheFlush610.hpp"
#include "NVGa107Gc6Bios610.hpp"
#include "NVGa107GpuIdentityTimer610.hpp"
#include "NVGa107IntrVectors610.hpp"
#include "NVGa107MmuTlb610.hpp"
#include "NVGa107PcieLink610.hpp"

// Per-stage completion bitmask flags.
#define NV_PROBE_STAGE_MC_ARCH_BIT            (1u << 0)
#define NV_PROBE_STAGE_IDENTITY_UUID_BIT      (1u << 1)
#define NV_PROBE_STAGE_BIOS_ECC_BIT           (1u << 2)
#define NV_PROBE_STAGE_GR_FLOORPLAN_BIT       (1u << 3)
#define NV_PROBE_STAGE_FB_LTC_BIT             (1u << 4)
#define NV_PROBE_STAGE_MMU_DMA_BIT            (1u << 5)
#define NV_PROBE_STAGE_PCIE_BIF_BIT           (1u << 6)
#define NV_PROBE_STAGE_CE_TOPOLOGY_BIT        (1u << 7)
#define NV_PROBE_STAGE_INTR_VECTORS_BIT       (1u << 8)
#define NV_PROBE_STAGE_ALL_MASK               0x000001ffu

#define NV_PROBE_DEFAULT_FBP_MASK             0x00000003u // GA107 mobile: 2 FBPs (128-bit GDDR6)
#define NV_PROBE_DEFAULT_COPY_MASK            0x0000003fu // COPY0..COPY5

enum NVGa107ProbeVerdict610 : NVU32 {
    NV_PROBE_VERDICT_GO_FULL_GA107        = 0u, // All 9 stages passed, GA107 verified, ECC healthy, full-duplex CE!
    NV_PROBE_VERDICT_DEGRADED_NON_GA107   = 1u, // All 9 stages passed, but non-GA107 GPU silicon detected
    NV_PROBE_VERDICT_DEGRADED_ECC_REPAIR  = 2u, // All 9 stages passed, but ECC repair pending or unrepairable mem!
    NV_PROBE_VERDICT_DEGRADED_SINGLE_CE   = 3u, // All 9 stages passed, but upload & PRIME share one CE
    NV_PROBE_VERDICT_FAILED_RPC_STAGE     = 4u, // A discovery RPC failed; inspect failedStageBit & lastStatus
    NV_PROBE_VERDICT_ERR_ARGUMENT         = 5u
};

// Off-stack workspace holding all scratch buffers needed for the 9-stage probe.
struct NVGa107FullProbeWorkspace610 {
    NVGspRmBootstrap610Workspace rmWs;
    NVGa107DmaInfoWorkspace610 dmaWs;
};

struct NVGa107HardwareProfile610 {
    NVGa107ProbeVerdict610 verdict;
    NVGspRm610Status lastStatus;
    NVU32 completedStagesMask;
    NVU32 failedStageBit;
    bool fullDuplexPrimeCeReady;

    NVGa107McArchInfo610 arch;
    NVGa107GpuIdentity610 identity;
    NVGa107BiosSummary610 bios;
    NVGa107EccHealth610 ecc;
    NVGa107GrFloorplan610 gr;
    NVGa107GpuCacheInfo610 l2Info;
    NVGa107FbRegionMap610 fbRegions;
    NVGa107FbLtcTopology610 ltcTopo;
    NVGa107MmuVaCaps610 mmuVaCaps;
    NVU32 systemDmaAddrBits;
    NVGa107BifLinkStatus610 pcieLink;
    NVGa107PcieAtomics610 pcieAtomics;
    NVGa107CeTopology610 ceTopo;
    NVGa107IntrVectorTable610 intrVectors;
    NVGa107IntrEnablePlan610 intrPlan;
};

static inline const char *nvGa107ProbeVerdictName610(NVGa107ProbeVerdict610 v)
{
    switch (v) {
    case NV_PROBE_VERDICT_GO_FULL_GA107:       return "GO_FULL_GA107";
    case NV_PROBE_VERDICT_DEGRADED_NON_GA107:  return "DEGRADED_NON_GA107";
    case NV_PROBE_VERDICT_DEGRADED_ECC_REPAIR: return "DEGRADED_ECC_REPAIR";
    case NV_PROBE_VERDICT_DEGRADED_SINGLE_CE:  return "DEGRADED_SINGLE_CE";
    case NV_PROBE_VERDICT_FAILED_RPC_STAGE:    return "FAILED_RPC_STAGE";
    case NV_PROBE_VERDICT_ERR_ARGUMENT:        return "ERR_ARGUMENT";
    default:                                   return "UNKNOWN";
    }
}

// Run the complete 9-stage GA107 live silicon discovery pipeline!
static inline NVGa107ProbeVerdict610 nvGa107RunFullHardwareProbe610(
    NVGspRpc610Session *session,
    const NVGspRmCoreHandles610 *core,
    NVU32 fbpMask,
    NVU32 copyProbeMask,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared,
    NVU32 sharedCapacity,
    NVGa107FullProbeWorkspace610 *ws,
    NVGa107HardwareProfile610 *out)
{
    if (!out) return NV_PROBE_VERDICT_ERR_ARGUMENT;
    *out = {};
    nvGa107IntrVectorTableInit610(&out->intrVectors);

    if (!session || !core || !core->rootAllocated || !core->deviceAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws) {
        out->verdict = NV_PROBE_VERDICT_ERR_ARGUMENT;
        out->lastStatus = NV_GSP_RM610_ERR_ARGUMENT;
        return out->verdict;
    }

    const NVU32 effFbpMask = fbpMask ? fbpMask : NV_PROBE_DEFAULT_FBP_MASK;
    const NVU32 effCopyMask = copyProbeMask ? copyProbeMask : NV_PROBE_DEFAULT_COPY_MASK;

    // Stage 0: MC_GET_ARCH_INFO
    auto st = nvGa107QueryMcArchInfo610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->arch);
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_MC_ARCH_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_MC_ARCH_BIT;

    // Stage 1: GPU Name Strings + 16-byte SHA-1 UUID
    st = nvGa107QueryGpuNameStrings610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->identity);
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107QueryGpuUuid610(
            session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->identity);
    }
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_IDENTITY_UUID_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_IDENTITY_UUID_BIT;

    // Stage 2: VBIOS Summary & ECC Repair Health
    st = nvGa107QueryBiosSummary610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->bios);
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107QueryEccHealth610(
            session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->ecc);
    }
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_BIOS_ECC_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_BIOS_ECC_BIT;

    // Stage 3: SM 8.6 GR Floorplan (GPC/TPC/SM/CUDA/ROP)
    st = nvGa107QueryGrFloorplan610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->gr);
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_GR_FLOORPLAN_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_GR_FLOORPLAN_BIT;

    // Stage 4: L2 Cache Info + GDDR6 FB Regions + FBP/LTC/LTS Slice Topology
    st = nvGa107FbGetGpuCacheInfo610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->l2Info);
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107FbGetRegionInfo610(
            session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->fbRegions);
    }
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107FbGetLtcTopology610(
            session, core, effFbpMask, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->ltcTopo);
    }
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_FB_LTC_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_FB_LTC_BIT;

    // Stage 5: GPU MMU 49-bit VA Caps + System DMA Physical Address Width
    st = nvGa107DmaQueryVaCaps610(
        session, core, 0u, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->mmuVaCaps);
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107DmaQuerySystemAddressBits610(
            session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &ws->dmaWs, &out->systemDmaAddrBits);
    }
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_MMU_DMA_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_MMU_DMA_BIT;

    // Stage 6: PCIe BIF FN0 Link Cap/Status + PCIe REQ/CPL Atomics
    st = nvGa107BifQueryLinkConfigRegs610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->pcieLink);
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107BusQueryPcieAtomics610(
            session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->pcieAtomics);
    }
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_PCIE_BIF_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_PCIE_BIF_BIT;

    // Stage 7: Copy Engine Topology (COPY0..5)
    st = nvGa107DiscoverCeTopology610(
        session, core, effCopyMask, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->ceTopo);
    if (st != NV_GSP_RM610_OK) {
        out->lastStatus = st; out->failedStageBit = NV_PROBE_STAGE_CE_TOPOLOGY_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE; return out->verdict;
    }
    out->fullDuplexPrimeCeReady = (out->ceTopo.asyncUploadCopyIdx != NV_GA107_CE_INVALID_INDEX &&
                                   out->ceTopo.asyncPrimeReadCopyIdx != NV_GA107_CE_INVALID_INDEX &&
                                   out->ceTopo.asyncUploadCopyIdx != out->ceTopo.asyncPrimeReadCopyIdx);
    out->completedStagesMask |= NV_PROBE_STAGE_CE_TOPOLOGY_BIT;

    // Stage 8: Live Interrupt Vector Tables -> exact TOP0 + LEAF(0..7) Enable Plan
    st = nvGa107QueryEngineNotifVectors610(
        session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->intrVectors);
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107QueryStaticIntrTable610(
            session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->intrVectors);
    }
    if (st == NV_GSP_RM610_OK) {
        st = nvGa107QueryIntrSubtreeMap610(
            session, core, io, timing, budget, shared, sharedCapacity, &ws->rmWs, &out->intrVectors);
    }
    if (st != NV_GSP_RM610_OK || !nvGa107BuildIntrEnablePlan610(&out->intrVectors, &out->intrPlan)) {
        out->lastStatus = (st != NV_GSP_RM610_OK) ? st : NV_GSP_RM610_ERR_WIRE_FORMAT;
        out->failedStageBit = NV_PROBE_STAGE_INTR_VECTORS_BIT;
        out->verdict = NV_PROBE_VERDICT_FAILED_RPC_STAGE;
        return out->verdict;
    }
    out->completedStagesMask |= NV_PROBE_STAGE_INTR_VECTORS_BIT;
    out->lastStatus = NV_GSP_RM610_OK;

    // Priority-ordered final readiness verdict!
    if (!out->ecc.memoryHealthy) {
        out->verdict = NV_PROBE_VERDICT_DEGRADED_ECC_REPAIR;
    } else if (!out->arch.isAmpereGa107) {
        out->verdict = NV_PROBE_VERDICT_DEGRADED_NON_GA107;
    } else if (!out->fullDuplexPrimeCeReady) {
        out->verdict = NV_PROBE_VERDICT_DEGRADED_SINGLE_CE;
    } else {
        out->verdict = NV_PROBE_VERDICT_GO_FULL_GA107;
    }
    return out->verdict;
}

#endif // NV_GA107_FULL_PROBE_REPORT610_HPP
