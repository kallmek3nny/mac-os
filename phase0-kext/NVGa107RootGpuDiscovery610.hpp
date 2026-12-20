// SPDX-License-Identifier: MIT
// GA107 610.57.04 NV01_ROOT (hClient) GPU Enumeration, Init Status, PCIe
// Address Cross-Check, Hardware UUID Retrieval, and GSP-RM System Features /
// Build Version Discovery (`ctrl0000gpu.h`, `ctrl0000system.h`) over RM_CONTROL.
//
// All command IDs, LP64 struct sizes, and field offsets verified directly
// against reference/open-gpu-kernel-modules using Clang
// `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV0000_CTRL_CMD_GPU_GET_ATTACHED_IDS       (0x00000201): 128 B (gpuIds[32])
//   - NV0000_CTRL_CMD_GPU_GET_INIT_STATUS        (0x00000203): 8 B   (gpuId@0, status@4)
//   - NV0000_CTRL_CMD_GPU_GET_ID_INFO_V2         (0x00000205): 32 B
//       gpuId@0, gpuFlags@4, deviceInstance@8, subDeviceInstance@12,
//       sliStatus@16, boardId@20, gpuInstance@24, numaId@28
//   - NV0000_CTRL_CMD_GPU_GET_PROBED_IDS         (0x00000214): 384 B
//       gpuIds[32]@0, excludedGpuIds[32]@128, gpuFlags[32]@256
//   - NV0000_CTRL_CMD_GPU_GET_PCI_INFO           (0x0000021b): 12 B  (gpuId@0, domain@4, bus@8, slot@10)
//   - NV0000_CTRL_CMD_GPU_GET_UUID_FROM_GPU_ID   (0x00000275): 268 B (gpuId@0, flags@4, uuid[256]@8, len@264)
//   - NV0000_CTRL_CMD_SYSTEM_GET_FEATURES        (0x000001f0): 4 B   (featuresMask@0)
//   - NV0000_CTRL_CMD_SYSTEM_GET_BUILD_VERSION_V2(0x0000013e): 1032 B (off-stack workspace!).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_ROOT_GPU_DISCOVERY610_HPP
#define NV_GA107_ROOT_GPU_DISCOVERY610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV0000 Root Client RM_CONTROL command IDs.
#define NV0000_CTRL_CMD_SYSTEM_GET_BUILD_VERSION_V2_610    0x0000013eu
#define NV0000_CTRL_CMD_SYSTEM_GET_FEATURES_610            0x000001f0u
#define NV0000_CTRL_CMD_GPU_GET_ATTACHED_IDS_610           0x00000201u
#define NV0000_CTRL_CMD_GPU_GET_INIT_STATUS_610            0x00000203u
#define NV0000_CTRL_CMD_GPU_GET_ID_INFO_V2_610             0x00000205u
#define NV0000_CTRL_CMD_GPU_GET_PROBED_IDS_610             0x00000214u
#define NV0000_CTRL_CMD_GPU_GET_PCI_INFO_610               0x0000021bu
#define NV0000_CTRL_CMD_GPU_GET_UUID_FROM_GPU_ID_610       0x00000275u

// Verified LP64 wire payload sizes.
#define NV_GA107_ROOT_MAX_GPUS                             32u
#define NV_GA107_ROOT_INVALID_GPU_ID                       0xffffffffu
#define NV_GA107_ROOT_ATTACHED_IDS_BYTES                   128u
#define NV_GA107_ROOT_INIT_STATUS_BYTES                    8u
#define NV_GA107_ROOT_ID_INFO_V2_BYTES                     32u
#define NV_GA107_ROOT_PROBED_IDS_BYTES                     384u
#define NV_GA107_ROOT_PCI_INFO_BYTES                       12u
#define NV_GA107_ROOT_UUID_MAX_BYTES                       256u
#define NV_GA107_ROOT_UUID_PARAMS_BYTES                    268u
#define NV_GA107_ROOT_SYS_FEATURES_BYTES                   4u
#define NV_GA107_ROOT_BUILD_VER_STR_BYTES                  256u
#define NV_GA107_ROOT_BUILD_VER_V2_BYTES                   1032u

// Verified ctrl0000gpu.h gpuFlags bit masks.
#define NV_GA107_GPU_ID_FLAG_IN_USE                        (1u << 0)
#define NV_GA107_GPU_ID_FLAG_LINKED_SLI                    (1u << 1)
#define NV_GA107_GPU_ID_FLAG_MOBILE                        (1u << 2)
#define NV_GA107_GPU_ID_FLAG_BOOT_MASTER                   (1u << 3)
#define NV_GA107_GPU_ID_FLAG_SOC                           (1u << 5)
#define NV_GA107_GPU_ID_FLAG_ATS_ENABLED                   (1u << 6)

// Verified ctrl0000gpu.h UUID query flags.
#define NV_GA107_UUID_FMT_ASCII                            0x00u
#define NV_GA107_UUID_FMT_BINARY                           0x02u
#define NV_GA107_UUID_TYPE_SHA1                            0x00u
#define NV_GA107_UUID_TYPE_SHA256                          (1u << 2)

// Verified ctrl0000system.h system feature flags.
#define NV_GA107_SYS_FEAT_SLI                              (1u << 0)
#define NV_GA107_SYS_FEAT_UUID_MEM_SHARING                 (1u << 3)
#define NV_GA107_SYS_FEAT_RM_TEST_ONLY                     (1u << 4)

// Off-stack caller-owned workspace for 384 B / 1032 B NV0000 control payloads.
struct NVGa107RootDiscoveryWorkspace610 {
    unsigned char inBuf[NV_GA107_ROOT_BUILD_VER_V2_BYTES];
    unsigned char outBuf[NV_GA107_ROOT_BUILD_VER_V2_BYTES];
};

struct NVGa107RootGpuIdList610 {
    NVU32 gpuIds[NV_GA107_ROOT_MAX_GPUS];
    NVU32 count;
    NVU32 excludedCount;
    bool valid;
};

struct NVGa107RootGpuInfo610 {
    NVU32 gpuId;
    NVU32 gpuFlags;
    NVU32 deviceInstance;
    NVU32 subDeviceInstance;
    NVU32 sliStatus;
    NVU32 boardId;
    NVU32 gpuInstance;
    NVU32 numaIdRaw;
    bool inUse;
    bool mobile;
    bool bootMaster;
    bool soc;
    bool atsEnabled;
    NVU32 socType;
    NVU32 initRmStatus;
    NVU32 pciDomain;
    NVU32 pciBus;
    NVU32 pciSlot;
    bool initStatusValid;
    bool pciInfoValid;
    bool valid;
};

struct NVGa107RootGpuUuid610 {
    unsigned char bytes[NV_GA107_ROOT_UUID_MAX_BYTES];
    NVU32 length;
    bool isBinary;
    bool isSha256;
    bool valid;
};

struct NVGa107RootSystemBuild610 {
    NVU32 featuresMask;
    bool sliSupported;
    bool uuidMemSharingSupported;
    char driverVersion[64];
    char versionString[64];
    char driverBranch[64];
    NVU32 changelistNumber;
    NVU32 officialChangelistNumber;
    bool featuresValid;
    bool buildValid;
};

static inline void nvGa107RootZero(unsigned char *p, NVU32 n)
{
    for (NVU32 i = 0u; i < n; ++i) p[i] = 0u;
}

static inline NVU32 nvGa107RootGet16(const unsigned char *p)
{
    return static_cast<NVU32>(p[0]) | (static_cast<NVU32>(p[1]) << 8);
}

static inline void nvGa107RootCopyCstr(char *dst, NVU32 dstCap, const unsigned char *src, NVU32 srcCap)
{
    if (!dst || !dstCap) return;
    NVU32 i = 0u;
    const NVU32 lim = (dstCap - 1u < srcCap) ? (dstCap - 1u) : srcCap;
    while (i < lim && src[i] != 0u) {
        dst[i] = static_cast<char>(src[i]);
        ++i;
    }
    dst[i] = '\0';
}

// Query probed or attached GPU ID list on hClient (0x00000214 = 384 B, 0x00000201 = 128 B).
static inline NVGspRm610Status nvGa107RootQueryGpuIds610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, bool queryProbed,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *ws, NVGa107RootDiscoveryWorkspace610 *discWs,
    NVGa107RootGpuIdList610 *out)
{
    if (!session || !core || !core->rootAllocated || !io || !timing || !budget ||
        !shared || !ws || !discWs || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    const NVU32 cmd = queryProbed ? NV0000_CTRL_CMD_GPU_GET_PROBED_IDS_610 : NV0000_CTRL_CMD_GPU_GET_ATTACHED_IDS_610;
    const NVU32 payBytes = queryProbed ? NV_GA107_ROOT_PROBED_IDS_BYTES : NV_GA107_ROOT_ATTACHED_IDS_BYTES;
    nvGa107RootZero(discWs->inBuf, payBytes);
    nvGa107RootZero(discWs->outBuf, payBytes);
    const NVGspRmControl610Request req = {
        core->hClient, core->hClient, cmd, NV_GSP_RM_RPC_FLAGS_NONE, discWs->inBuf, payBytes
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, discWs->outBuf, payBytes, &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < payBytes) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    for (NVU32 i = 0u; i < NV_GA107_ROOT_MAX_GPUS; ++i) {
        const NVU32 id = nvGspRm610Get32(discWs->outBuf + i * 4u);
        if (id == NV_GA107_ROOT_INVALID_GPU_ID) break;
        out->gpuIds[out->count++] = id;
    }
    if (queryProbed) {
        for (NVU32 i = 0u; i < NV_GA107_ROOT_MAX_GPUS; ++i) {
            const NVU32 ex = nvGspRm610Get32(discWs->outBuf + 128u + i * 4u);
            if (ex == NV_GA107_ROOT_INVALID_GPU_ID) break;
            ++out->excludedCount;
        }
    }
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query GPU ID Info V2 (0x205), Init Status (0x203), and PCI Info (0x21b) on hClient.
static inline NVGspRm610Status nvGa107RootQueryGpuInfoAndPci610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 gpuId,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107RootGpuInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || gpuId == NV_GA107_ROOT_INVALID_GPU_ID ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char idIn[NV_GA107_ROOT_ID_INFO_V2_BYTES] = {};
    unsigned char idOut[NV_GA107_ROOT_ID_INFO_V2_BYTES] = {};
    nvGspRm610Put32(idIn + 0u, gpuId);
    const NVGspRmControl610Request idReq = {
        core->hClient, core->hClient, NV0000_CTRL_CMD_GPU_GET_ID_INFO_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, idIn, sizeof(idIn)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &idReq, idOut, sizeof(idOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(idOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->gpuId             = nvGspRm610Get32(idOut + 0u);
    out->gpuFlags          = nvGspRm610Get32(idOut + 4u);
    out->deviceInstance    = nvGspRm610Get32(idOut + 8u);
    out->subDeviceInstance = nvGspRm610Get32(idOut + 12u);
    out->sliStatus         = nvGspRm610Get32(idOut + 16u);
    out->boardId           = nvGspRm610Get32(idOut + 20u);
    out->gpuInstance       = nvGspRm610Get32(idOut + 24u);
    out->numaIdRaw         = nvGspRm610Get32(idOut + 28u);
    out->inUse             = (out->gpuFlags & NV_GA107_GPU_ID_FLAG_IN_USE) != 0u;
    out->mobile            = (out->gpuFlags & NV_GA107_GPU_ID_FLAG_MOBILE) != 0u;
    out->bootMaster        = (out->gpuFlags & NV_GA107_GPU_ID_FLAG_BOOT_MASTER) != 0u;
    out->soc               = (out->gpuFlags & NV_GA107_GPU_ID_FLAG_SOC) != 0u;
    out->atsEnabled        = (out->gpuFlags & NV_GA107_GPU_ID_FLAG_ATS_ENABLED) != 0u;
    out->socType           = (out->gpuFlags >> 7) & 0x3u;
    out->valid             = true;

    unsigned char stIn[NV_GA107_ROOT_INIT_STATUS_BYTES] = {};
    unsigned char stOut[NV_GA107_ROOT_INIT_STATUS_BYTES] = {};
    nvGspRm610Put32(stIn + 0u, gpuId);
    const NVGspRmControl610Request stReq = {
        core->hClient, core->hClient, NV0000_CTRL_CMD_GPU_GET_INIT_STATUS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, stIn, sizeof(stIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &stReq, stOut, sizeof(stOut), &hdr, &rpc);
    if (st == NV_GSP_RM610_OK && hdr.paramsSize >= sizeof(stOut)) {
        out->initRmStatus = nvGspRm610Get32(stOut + 4u);
        out->initStatusValid = true;
    }

    unsigned char pcIn[NV_GA107_ROOT_PCI_INFO_BYTES] = {};
    unsigned char pcOut[NV_GA107_ROOT_PCI_INFO_BYTES] = {};
    nvGspRm610Put32(pcIn + 0u, gpuId);
    const NVGspRmControl610Request pcReq = {
        core->hClient, core->hClient, NV0000_CTRL_CMD_GPU_GET_PCI_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, pcIn, sizeof(pcIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &pcReq, pcOut, sizeof(pcOut), &hdr, &rpc);
    if (st == NV_GSP_RM610_OK && hdr.paramsSize >= sizeof(pcOut)) {
        out->pciDomain = nvGspRm610Get32(pcOut + 4u);
        out->pciBus    = nvGa107RootGet16(pcOut + 8u);
        out->pciSlot   = nvGa107RootGet16(pcOut + 10u);
        out->pciInfoValid = true;
    }

    return NV_GSP_RM610_OK;
}

// Query GPU Hardware UUID (binary 16B/32B or ASCII string) via 0x00000275 (268 B, off-stack).
static inline NVGspRm610Status nvGa107RootQueryGpuUuid610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 gpuId, bool binaryFormat, bool sha256Type,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *ws, NVGa107RootDiscoveryWorkspace610 *discWs,
    NVGa107RootGpuUuid610 *out)
{
    if (!session || !core || !core->rootAllocated || gpuId == NV_GA107_ROOT_INVALID_GPU_ID ||
        !io || !timing || !budget || !shared || !ws || !discWs || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    nvGa107RootZero(discWs->inBuf, NV_GA107_ROOT_UUID_PARAMS_BYTES);
    nvGa107RootZero(discWs->outBuf, NV_GA107_ROOT_UUID_PARAMS_BYTES);
    nvGspRm610Put32(discWs->inBuf + 0u, gpuId);
    const NVU32 flags = (binaryFormat ? NV_GA107_UUID_FMT_BINARY : NV_GA107_UUID_FMT_ASCII) |
                        (sha256Type ? NV_GA107_UUID_TYPE_SHA256 : NV_GA107_UUID_TYPE_SHA1);
    nvGspRm610Put32(discWs->inBuf + 4u, flags);

    const NVGspRmControl610Request req = {
        core->hClient, core->hClient, NV0000_CTRL_CMD_GPU_GET_UUID_FROM_GPU_ID_610,
        NV_GSP_RM_RPC_FLAGS_NONE, discWs->inBuf, NV_GA107_ROOT_UUID_PARAMS_BYTES
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, discWs->outBuf, NV_GA107_ROOT_UUID_PARAMS_BYTES, &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < NV_GA107_ROOT_UUID_PARAMS_BYTES) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 len = nvGspRm610Get32(discWs->outBuf + 264u);
    if (!len || len > NV_GA107_ROOT_UUID_MAX_BYTES)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;
    for (NVU32 i = 0u; i < len; ++i) out->bytes[i] = discWs->outBuf[8u + i];
    out->length = len;
    out->isBinary = binaryFormat;
    out->isSha256 = sha256Type;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query NV01_ROOT System Features (0x1f0, 4 B) & Build Version V2 (0x13e, 1032 B off-stack).
static inline NVGspRm610Status nvGa107RootQuerySystemBuild610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmBootstrap610Workspace *ws, NVGa107RootDiscoveryWorkspace610 *discWs,
    NVGa107RootSystemBuild610 *out)
{
    if (!session || !core || !core->rootAllocated || !io || !timing || !budget ||
        !shared || !ws || !discWs || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char fIn[NV_GA107_ROOT_SYS_FEATURES_BYTES] = {};
    unsigned char fOut[NV_GA107_ROOT_SYS_FEATURES_BYTES] = {};
    const NVGspRmControl610Request fReq = {
        core->hClient, core->hClient, NV0000_CTRL_CMD_SYSTEM_GET_FEATURES_610,
        NV_GSP_RM_RPC_FLAGS_NONE, fIn, sizeof(fIn)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &fReq, fOut, sizeof(fOut), &hdr, &rpc);
    if (st == NV_GSP_RM610_OK && hdr.paramsSize >= sizeof(fOut)) {
        out->featuresMask = nvGspRm610Get32(fOut + 0u);
        out->sliSupported = (out->featuresMask & NV_GA107_SYS_FEAT_SLI) != 0u;
        out->uuidMemSharingSupported = (out->featuresMask & NV_GA107_SYS_FEAT_UUID_MEM_SHARING) != 0u;
        out->featuresValid = true;
    }

    nvGa107RootZero(discWs->inBuf, NV_GA107_ROOT_BUILD_VER_V2_BYTES);
    nvGa107RootZero(discWs->outBuf, NV_GA107_ROOT_BUILD_VER_V2_BYTES);
    const NVGspRmControl610Request bReq = {
        core->hClient, core->hClient, NV0000_CTRL_CMD_SYSTEM_GET_BUILD_VERSION_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, discWs->inBuf, NV_GA107_ROOT_BUILD_VER_V2_BYTES
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &bReq, discWs->outBuf, NV_GA107_ROOT_BUILD_VER_V2_BYTES, &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < NV_GA107_ROOT_BUILD_VER_V2_BYTES) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    nvGa107RootCopyCstr(out->driverVersion, sizeof(out->driverVersion), discWs->outBuf + 0u, NV_GA107_ROOT_BUILD_VER_STR_BYTES);
    nvGa107RootCopyCstr(out->versionString, sizeof(out->versionString), discWs->outBuf + 256u, NV_GA107_ROOT_BUILD_VER_STR_BYTES);
    nvGa107RootCopyCstr(out->driverBranch, sizeof(out->driverBranch), discWs->outBuf + 512u, NV_GA107_ROOT_BUILD_VER_STR_BYTES);
    out->changelistNumber = nvGspRm610Get32(discWs->outBuf + 1024u);
    out->officialChangelistNumber = nvGspRm610Get32(discWs->outBuf + 1028u);
    out->buildValid = true;
    return NV_GSP_RM610_OK;
}

#endif // NV_GA107_ROOT_GPU_DISCOVERY610_HPP
