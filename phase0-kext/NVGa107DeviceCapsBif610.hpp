// SPDX-License-Identifier: MIT
// GA107 610.57.04 NV01_DEVICE (hDevice) Framebuffer Caps, Compbit Backing
// Store, PCIe BIF Reset / ASPM-CYA / Power Control Mask, and NVDEC/NVENC
// Hardware Capability Table Discovery (`ctrl0080fb.h`, `ctrl0080bif.h`,
// `ctrl0080nvdec.h`, `ctrl0080nvenc.h`) over RM_CONTROL (fn = 2).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV0080_CTRL_CMD_FB_GET_CAPS_V2                  (0x00801307): 3 B (capsTbl[3])
//   - NV0080_CTRL_CMD_FB_GET_COMPBIT_STORE_INFO       (0x00801306): 88 B
//       Size@0, Address@8, AddressSpace@16, MaxCompbitLine@20,
//       comptagsPerCacheLine@24, cacheLineSize@28, cacheLineSizePerSlice@32,
//       cacheLineFetchAlignment@36, backingStoreBase@40, backingStoreCbcBase@52,
//       comptaglineAllocationPolicy@56, privRegionStartOffset@64,
//       cbcCoveragePerSlice@72, cbcRegionSize@80
//   - NV0080_CTRL_CMD_BIF_RESET                       (0x00800102): 4 B (flags@0)
//   - NV0080_CTRL_CMD_BIF_ASPM_CYA_UPDATE             (0x00800105): 2 B (L0s@0, L1@1)
//   - NV0080_CTRL_CMD_BIF_GET_PCIE_POWER_CONTROL_MASK (0x00800106): 12 B
//   - NV0080_CTRL_CMD_NVDEC_GET_CAPS_V2               (0x00801c02): 12 B (caps[8]@0, inst@8)
//   - NV0080_CTRL_CMD_NVENC_GET_CAPS_V2               (0x00801b02): 12 B (caps[6]@0, inst@8).
//
// Note: NVDEC/NVENC helpers query only official RM capability tables; zero
// proprietary video codec pushbuffer methods are fabricated here.
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_DEVICE_CAPS_BIF610_HPP
#define NV_GA107_DEVICE_CAPS_BIF610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV0080 Device RM_CONTROL command IDs.
#define NV0080_CTRL_CMD_BIF_RESET_610                      0x00800102u
#define NV0080_CTRL_CMD_BIF_ASPM_CYA_UPDATE_610            0x00800105u
#define NV0080_CTRL_CMD_BIF_GET_PCIE_PWR_CTRL_MASK_610     0x00800106u
#define NV0080_CTRL_CMD_FB_GET_COMPBIT_STORE_INFO_610      0x00801306u
#define NV0080_CTRL_CMD_FB_GET_CAPS_V2_610                 0x00801307u
#define NV0080_CTRL_CMD_NVENC_GET_CAPS_V2_610              0x00801b02u
#define NV0080_CTRL_CMD_NVDEC_GET_CAPS_V2_610              0x00801c02u

// Verified LP64 wire payload sizes.
#define NV_GA107_DEV_FB_CAPS_V2_BYTES                      3u
#define NV_GA107_DEV_COMPBIT_STORE_BYTES                   88u
#define NV_GA107_DEV_BIF_RESET_BYTES                       4u
#define NV_GA107_DEV_BIF_ASPM_CYA_BYTES                    2u
#define NV_GA107_DEV_BIF_PWR_MASK_BYTES                    12u
#define NV_GA107_DEV_NVDEC_CAPS_V2_BYTES                   12u
#define NV_GA107_DEV_NVENC_CAPS_V2_BYTES                   12u

// Verified ctrl0080fb.h FB capability bits.
#define NV_GA107_FBCAP0_RENDER_TO_SYSMEM                   0x01u
#define NV_GA107_FBCAP0_BLOCKLINEAR                        0x02u
#define NV_GA107_FBCAP0_SCANOUT_FROM_SYSMEM                0x04u
#define NV_GA107_FBCAP0_CACHED_SYSMEM                      0x08u
#define NV_GA107_FBCAP0_SYSMEM_COMPRESSION                 0x20u
#define NV_GA107_FBCAP1_BLOCKLINEAR_GOBS_512               0x01u
#define NV_GA107_FBCAP1_GENERIC_PAGE_KIND                  0x80u
#define NV_GA107_FBCAP2_VIDMEM_ALLOCS_CLEARED              0x02u
#define NV_GA107_FBCAP2_DISABLE_PLC_GLOBALLY               0x04u
#define NV_GA107_FBCAP2_PARTIAL_UNMAP                      0x10u

// Verified ctrl0080fb.h compbit address spaces (0..2) & policies (0..3).
#define NV_GA107_CBC_ADDR_SPACE_UNKNOWN                    0u
#define NV_GA107_CBC_ADDR_SPACE_SYSMEM                     1u
#define NV_GA107_CBC_ADDR_SPACE_FBMEM                      2u

#define NV_GA107_CBC_POLICY_LEGACY                         0u
#define NV_GA107_CBC_POLICY_1TO1                           1u
#define NV_GA107_CBC_POLICY_1TO4                           2u
#define NV_GA107_CBC_POLICY_RAWMODE                        3u

// Verified ctrl0080bif.h GA107 Ampere supported reset types (1, 2, 3, 6).
#define NV_GA107_BIF_RESET_SW_RESET                        1u
#define NV_GA107_BIF_RESET_SBR                             2u
#define NV_GA107_BIF_RESET_FUNDAMENTAL                     3u
#define NV_GA107_BIF_RESET_PEX                             6u

struct NVGa107DeviceFbCaps610 {
    unsigned char rawTbl[3];
    bool renderToSysmem;
    bool blocklinear;
    bool scanoutFromSysmem;
    bool cachedSysmem;
    bool sysmemCompression;
    bool gobs512;
    bool genericPageKind;
    bool vidmemAllocsCleared;
    bool disablePlcGlobally;
    bool partialUnmap;
    bool valid;
};

struct NVGa107CompbitStoreInfo610 {
    NVGspWprU64 totalSizeBytes;
    NVGspWprU64 address;
    NVU32 addressSpace;
    NVU32 maxCompbitLine;
    NVU32 comptagsPerCacheLine;
    NVU32 cacheLineSize;
    NVU32 cacheLineSizePerSlice;
    NVU32 cacheLineFetchAlignment;
    NVGspWprU64 backingStoreBase;
    NVU32 backingStoreCbcBase;
    NVU32 allocationPolicy;
    NVU32 cbcCoveragePerSlice;
    NVGspWprU64 cbcRegionSizeBytes;
    bool valid;
};

struct NVGa107BifPowerMaskInfo610 {
    NVU32 pciePowerControlMask;
    NVU32 identifiedKeyOrder;
    NVU32 identifiedKeyLocation;
    bool valid;
};

struct NVGa107VideoCapsRaw610 {
    unsigned char nvdecCaps[8];
    unsigned char nvencCaps[6];
    bool nvdecValid;
    bool nvencValid;
};

static inline NVGspWprU64 nvGa107DcGet64(const unsigned char *p)
{
    return static_cast<NVGspWprU64>(nvGspRm610Get32(p + 0u)) |
           (static_cast<NVGspWprU64>(nvGspRm610Get32(p + 4u)) << 32);
}

static inline bool nvGa107BifResetTypeSupportedOnGa107(NVU32 resetType)
{
    return resetType == NV_GA107_BIF_RESET_SW_RESET ||
           resetType == NV_GA107_BIF_RESET_SBR ||
           resetType == NV_GA107_BIF_RESET_FUNDAMENTAL ||
           resetType == NV_GA107_BIF_RESET_PEX;
}

// Query NV01_DEVICE framebuffer capability table (0x00801307, 3 B on hDevice).
static inline NVGspRm610Status nvGa107DevQueryFbCapsV2610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107DeviceFbCaps610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_DEV_FB_CAPS_V2_BYTES] = {};
    unsigned char outBuf[NV_GA107_DEV_FB_CAPS_V2_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_FB_GET_CAPS_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->rawTbl[0] = outBuf[0]; out->rawTbl[1] = outBuf[1]; out->rawTbl[2] = outBuf[2];
    out->renderToSysmem      = (outBuf[0] & NV_GA107_FBCAP0_RENDER_TO_SYSMEM) != 0u;
    out->blocklinear         = (outBuf[0] & NV_GA107_FBCAP0_BLOCKLINEAR) != 0u;
    out->scanoutFromSysmem   = (outBuf[0] & NV_GA107_FBCAP0_SCANOUT_FROM_SYSMEM) != 0u;
    out->cachedSysmem        = (outBuf[0] & NV_GA107_FBCAP0_CACHED_SYSMEM) != 0u;
    out->sysmemCompression   = (outBuf[0] & NV_GA107_FBCAP0_SYSMEM_COMPRESSION) != 0u;
    out->gobs512             = (outBuf[1] & NV_GA107_FBCAP1_BLOCKLINEAR_GOBS_512) != 0u;
    out->genericPageKind     = (outBuf[1] & NV_GA107_FBCAP1_GENERIC_PAGE_KIND) != 0u;
    out->vidmemAllocsCleared = (outBuf[2] & NV_GA107_FBCAP2_VIDMEM_ALLOCS_CLEARED) != 0u;
    out->disablePlcGlobally  = (outBuf[2] & NV_GA107_FBCAP2_DISABLE_PLC_GLOBALLY) != 0u;
    out->partialUnmap        = (outBuf[2] & NV_GA107_FBCAP2_PARTIAL_UNMAP) != 0u;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query full Compbit Backing Store (CBC) layout on hDevice (0x00801306, 88 B).
static inline NVGspRm610Status nvGa107DevQueryCompbitStoreInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107CompbitStoreInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_DEV_COMPBIT_STORE_BYTES] = {};
    unsigned char outBuf[NV_GA107_DEV_COMPBIT_STORE_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_FB_GET_COMPBIT_STORE_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->totalSizeBytes          = nvGa107DcGet64(outBuf + 0u);
    out->address                 = nvGa107DcGet64(outBuf + 8u);
    out->addressSpace            = nvGspRm610Get32(outBuf + 16u);
    out->maxCompbitLine          = nvGspRm610Get32(outBuf + 20u);
    out->comptagsPerCacheLine    = nvGspRm610Get32(outBuf + 24u);
    out->cacheLineSize           = nvGspRm610Get32(outBuf + 28u);
    out->cacheLineSizePerSlice   = nvGspRm610Get32(outBuf + 32u);
    out->cacheLineFetchAlignment = nvGspRm610Get32(outBuf + 36u);
    out->backingStoreBase        = nvGa107DcGet64(outBuf + 40u);
    out->backingStoreCbcBase     = nvGspRm610Get32(outBuf + 52u);
    out->allocationPolicy        = nvGspRm610Get32(outBuf + 56u);
    out->cbcCoveragePerSlice     = nvGspRm610Get32(outBuf + 72u);
    out->cbcRegionSizeBytes      = nvGa107DcGet64(outBuf + 80u);

    if (out->addressSpace > NV_GA107_CBC_ADDR_SPACE_FBMEM ||
        out->allocationPolicy > NV_GA107_CBC_POLICY_RAWMODE ||
        (out->totalSizeBytes != 0ull &&
         (!out->cacheLineSize || (out->cacheLineSize & (out->cacheLineSize - 1u)) != 0u ||
          (out->backingStoreBase & 0x7ffu) != 0ull)))
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Guarded GA107 GPU BIF reset (0x00800102, 4 B on hDevice; requires explicit confirmReset == true!).
static inline NVGspRm610Status nvGa107DevBifReset610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 resetType, bool confirmReset,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !confirmReset || !nvGa107BifResetTypeSupportedOnGa107(resetType) ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_DEV_BIF_RESET_BYTES] = {};
    unsigned char outBuf[NV_GA107_DEV_BIF_RESET_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, resetType & 0x1fu);
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_BIF_RESET_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Update PCIe ASPM L0s / L1 CYA enable flags on hDevice (0x00800105, 2 B).
static inline NVGspRm610Status nvGa107DevBifUpdateAspmCya610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    bool enableL0s, bool enableL1,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_DEV_BIF_ASPM_CYA_BYTES] = {
        static_cast<unsigned char>(enableL0s ? 1u : 0u),
        static_cast<unsigned char>(enableL1 ? 1u : 0u)
    };
    unsigned char outBuf[NV_GA107_DEV_BIF_ASPM_CYA_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_BIF_ASPM_CYA_UPDATE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

// Query PCIe ASPM / RTD3 power-control mask on hDevice (0x00800106, 12 B).
static inline NVGspRm610Status nvGa107DevBifQueryPciePowerControlMask610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107BifPowerMaskInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_DEV_BIF_PWR_MASK_BYTES] = {};
    unsigned char outBuf[NV_GA107_DEV_BIF_PWR_MASK_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_BIF_GET_PCIE_PWR_CTRL_MASK_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->pciePowerControlMask  = nvGspRm610Get32(outBuf + 0u);
    out->identifiedKeyOrder    = nvGspRm610Get32(outBuf + 4u);
    out->identifiedKeyLocation = nvGspRm610Get32(outBuf + 8u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query NVDEC & NVENC hardware capability tables (0x00801c02 & 0x00801b02, 12 B each on hDevice).
static inline NVGspRm610Status nvGa107DevQueryVideoCapsRaw610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 nvdecInstanceId,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107VideoCapsRaw610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        nvdecInstanceId > 7u || !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char decIn[NV_GA107_DEV_NVDEC_CAPS_V2_BYTES] = {};
    unsigned char decOut[NV_GA107_DEV_NVDEC_CAPS_V2_BYTES] = {};
    nvGspRm610Put32(decIn + 8u, nvdecInstanceId);
    const NVGspRmControl610Request decReq = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_NVDEC_GET_CAPS_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, decIn, sizeof(decIn)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &decReq, decOut, sizeof(decOut), &hdr, &rpc);
    if (st == NV_GSP_RM610_OK && hdr.paramsSize >= sizeof(decOut)) {
        for (NVU32 i = 0u; i < 8u; ++i) out->nvdecCaps[i] = decOut[i];
        out->nvdecValid = true;
    }

    unsigned char encIn[NV_GA107_DEV_NVENC_CAPS_V2_BYTES] = {};
    unsigned char encOut[NV_GA107_DEV_NVENC_CAPS_V2_BYTES] = {};
    const NVGspRmControl610Request encReq = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_NVENC_GET_CAPS_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, encIn, sizeof(encIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &encReq, encOut, sizeof(encOut), &hdr, &rpc);
    if (st == NV_GSP_RM610_OK && hdr.paramsSize >= sizeof(encOut)) {
        for (NVU32 i = 0u; i < 6u; ++i) out->nvencCaps[i] = encOut[i];
        out->nvencValid = true;
    }

    return (out->nvdecValid || out->nvencValid) ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_RM_STATUS;
}

#endif // NV_GA107_DEVICE_CAPS_BIF610_HPP
