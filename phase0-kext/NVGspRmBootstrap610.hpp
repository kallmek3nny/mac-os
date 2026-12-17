// SPDX-License-Identifier: MIT
// Post-GSP_INIT_DONE 610.57.04 x86_64 LP64 GSP-RM wire codecs and bootstrap
// session over NVGspRpc610Session.hpp:
//   - GspStaticConfigInfo (1600 B) parser & WPR cross-check
//   - GSP_RM_ALLOC (fn 103, rpc_gsp_rm_alloc_v03_00, 32 B header + params)
//   - GSP_RM_CONTROL (fn 76, rpc_gsp_rm_control_v03_00, 40 B header + params)
//   - FREE (fn 10, rpc_free_v03_00, 16 B)
//   - Typed allocation/control param builders (Root, Device, Subdevice, VASpace,
//     Copy-Engine TSG, Copy Engine, CE_GET_CAPS_V2, GPFIFO_SCHEDULE)
//   - Core RM bootstrap and reverse-order teardown coordinator
//
// All sizes and field offsets are verified directly against 610.57.04 OpenRM
// headers under x86_64 LP64 (reference/open-gpu-kernel-modules/src/nvidia):
//   inc/kernel/gpu/gsp/gsp_static_config.h:80-167 (GspStaticConfigInfo = 1600 B)
//   generated/g_rpc-structures.h:162-167,1408-1437
//   generated/g_sdk-structures.h:261-267
//   src/kernel/vgpu/rpc.c:10659-11164
//   src/common/sdk/nvidia/inc/{nvos.h,class/cl*.h,ctrl/ctrl*.h}
//
// Dependency-free: no IOKit, no heap allocations, no direct MMIO.

#ifndef NV_GSP_RM_BOOTSTRAP610_HPP
#define NV_GSP_RM_BOOTSTRAP610_HPP

#include "NVGspRpc610Session.hpp"
#include "NVAmpereRmPlan.hpp"

// Verified 610.57.04 x86_64 LP64 wire sizes.
#define NV_GSP_STATIC_INFO_610_BYTES             1600u
#define NV_GSP_STATIC_INFO_610_MAX_FB_REGIONS    16u
#define NV_GSP_STATIC_INFO_610_FB_REGION_BYTES   56u
#define NV_GSP_STATIC_INFO_610_NAME_BYTES        64u
#define NV_GSP_STATIC_INFO_610_ENGINE_CAPS_WORDS 3u

#define NV_GSP_RM_ALLOC_610_HEADER_BYTES         32u
#define NV_GSP_RM_CONTROL_610_HEADER_BYTES       40u
#define NV_GSP_RM_FREE_610_BYTES                 16u

// rmapi.h:161-163.
#define NV_GSP_RM_RPC_FLAGS_NONE                 0u
#define NV_GSP_RM_RPC_FLAGS_COPYOUT_ON_ERROR     1u
#define NV_GSP_RM_RPC_FLAGS_SERIALIZED           2u

// SDK class IDs (nvos.h:186; cl0080.h:36; cl2080.h:36; cl90f1.h:33;
// cla06c.h:33; clc56f.h:43; clc7b5.h:33).
#define NV_GSP_RM_CLASS_ROOT_CLIENT              0x00000041u
#define NV_GSP_RM_CLASS_DEVICE_0                 0x00000080u
#define NV_GSP_RM_CLASS_SUBDEVICE_0              0x00002080u
#define NV_GSP_RM_CLASS_FERMI_VASPACE_A          0x000090f1u
#define NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A   0x0000a06cu
#define NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A  0x0000c56fu
#define NV_GSP_RM_CLASS_AMPERE_DMA_COPY_B        0x0000c7b5u

// SDK control commands (ctrl2080ce.h:78; ctrla06fgpfifo.h:66,96).
#define NV_GSP_RM_CTRL_CMD_CE_GET_CAPS_V2        0x20802a03u
#define NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE       0xa06f0103u
#define NV_GSP_RM_CTRL_CMD_GPFIFO_BIND           0xa06f0104u

// Verified 610.57.04 x86_64 LP64 alloc/control parameter sizes.
#define NV_GSP_RM_NV0000_ALLOC_PARAMS_BYTES      120u
#define NV_GSP_RM_NV0080_ALLOC_PARAMS_BYTES      56u
#define NV_GSP_RM_NV2080_ALLOC_PARAMS_BYTES      4u
#define NV_GSP_RM_VASPACE_ALLOC_PARAMS_BYTES     56u
#define NV_GSP_RM_TSG_ALLOC_PARAMS_BYTES         20u
#define NV_GSP_RM_CE_ALLOC_PARAMS_BYTES          8u
#define NV_GSP_RM_CE_GET_CAPS_V2_PARAMS_BYTES    8u
#define NV_GSP_RM_GPFIFO_SCHEDULE_PARAMS_BYTES   3u

// cl2080_notification.h:293,398; clb0b5sw.h:46.
#define NV_GSP_RM_ENGINE_TYPE_COPY0              0x00000009u
#define NV_GSP_RM_CE_ALLOC_VERSION_1             1u

enum NVGspRm610Status {
    NV_GSP_RM610_NOT_ATTEMPTED,
    NV_GSP_RM610_OK,
    NV_GSP_RM610_DISABLED,
    NV_GSP_RM610_ERR_ARGUMENT,
    NV_GSP_RM610_ERR_SIZE,
    NV_GSP_RM610_ERR_ALIAS,
    NV_GSP_RM610_ERR_WIRE_FORMAT,
    NV_GSP_RM610_ERR_RPC_TRANSPORT,
    NV_GSP_RM610_ERR_RM_STATUS,
    NV_GSP_RM610_ERR_GPU_UNHEALTHY,
    NV_GSP_RM610_ERR_WPR_MISMATCH
};

static inline const char *nvGspRm610StatusName(NVGspRm610Status s)
{
    switch (s) {
    case NV_GSP_RM610_NOT_ATTEMPTED:     return "not-attempted";
    case NV_GSP_RM610_OK:                return "ok";
    case NV_GSP_RM610_DISABLED:          return "writes-disabled";
    case NV_GSP_RM610_ERR_ARGUMENT:      return "argument";
    case NV_GSP_RM610_ERR_SIZE:          return "size";
    case NV_GSP_RM610_ERR_ALIAS:         return "alias";
    case NV_GSP_RM610_ERR_WIRE_FORMAT:   return "wire-format";
    case NV_GSP_RM610_ERR_RPC_TRANSPORT: return "rpc-transport";
    case NV_GSP_RM610_ERR_RM_STATUS:     return "rm-status";
    case NV_GSP_RM610_ERR_GPU_UNHEALTHY: return "gpu-unhealthy";
    case NV_GSP_RM610_ERR_WPR_MISMATCH:  return "wpr-mismatch";
    default:                             return "unknown";
    }
}

static inline NVU32 nvGspRm610Get16(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8);
}

static inline NVU32 nvGspRm610Get32(const unsigned char *p)
{
    return nvGspBootCompletionGet32(p);
}

static inline NVGspWprU64 nvGspRm610Get64(const unsigned char *p)
{
    return (NVGspWprU64)nvGspRm610Get32(p) | ((NVGspWprU64)nvGspRm610Get32(p + 4u) << 32);
}

static inline void nvGspRm610Put32(unsigned char *p, NVU32 v)
{
    nvGspBootCompletionPut32(p, v);
}

static inline void nvGspRm610Put64(unsigned char *p, NVGspWprU64 v)
{
    nvGspRm610Put32(p, (NVU32)(v & 0xffffffffull));
    nvGspRm610Put32(p + 4u, (NVU32)(v >> 32));
}

static inline bool nvGspRm610IsBoolByte(unsigned char b)
{
    return b <= 1u;
}

static inline NVU32 nvGspRm610CopyEngineType(NVU32 copyIndex)
{
    // cl2080_notification.h:398: COPY0..COPY9 are 0x09..0x12.
    return NV_GSP_RM_ENGINE_TYPE_COPY0 + copyIndex;
}

// ---------------------------------------------------------------------------
// 1. GspStaticConfigInfo (1600 bytes) wire parser
// ---------------------------------------------------------------------------

struct NVGspFbRegionInfo610 {
    NVGspWprU64 base;
    NVGspWprU64 limit;
    NVU32 performance;
    NVU32 regionTag;
    bool supportCompressed;
    bool supportIso;
    bool protectedRegion;
};

struct NVGspStaticInfo610 {
    NVU32 numFbRegions;
    NVGspFbRegionInfo610 fbRegions[NV_GSP_STATIC_INFO_610_MAX_FB_REGIONS];
    bool pdiValid;
    NVGspWprU64 pdi;
    NVU32 engineCaps[NV_GSP_STATIC_INFO_610_ENGINE_CAPS_WORDS];
    bool poisonFuseEnabled;
    NVGspWprU64 fbLength;
    char gpuName[NV_GSP_STATIC_INFO_610_NAME_BYTES];
    char gpuShortName[NV_GSP_STATIC_INFO_610_NAME_BYTES];
    bool isMobile;
    NVU32 rtd3Gc6TotalBoardPower;
    NVU32 rtd3Gc6PerstDelay;
    NVGspWprU64 bar1PdeBase;
    NVGspWprU64 bar2PdeBase;
    bool vbiosValid;
    NVU32 vbiosSubVendor;
    NVU32 vbiosSubDevice;
    NVU32 vbiosRevision;
    NVU32 vbiosOemRevision;
    NVU32 hInternalClient;
    NVU32 hInternalDevice;
    NVU32 hInternalSubdevice;
    bool isGpuUefi;
    bool isEfiInit;
    NVU32 ecidLow;
    NVU32 ecidHigh;
    NVU32 ecidExtended;
    NVGspWprU64 nonWprHeapOffset;
    NVGspWprU64 frtsOffset;
    bool busResetRequired;
};

static inline bool nvGspRm610CopyNulString(const unsigned char *src, char *dst, NVU32 bytes)
{
    bool foundNul = false;
    for (NVU32 i = 0u; i < bytes; ++i) {
        dst[i] = static_cast<char>(src[i]);
        if (src[i] == 0u) foundNul = true;
    }
    return foundNul;
}

static inline NVGspRm610Status nvGspParseStaticInfo610(
    const unsigned char *raw, NVU32 bytes, NVGspStaticInfo610 *out)
{
    if (!raw || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes != NV_GSP_STATIC_INFO_610_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(out, sizeof(*out), raw, bytes)) return NV_GSP_RM610_ERR_ALIAS;

    // Validate NvBool wire fields before publishing parsed output.
    if (!nvGspRm610IsBoolByte(raw[1224]) || !nvGspRm610IsBoolByte(raw[1336]) ||
        !nvGspRm610IsBoolByte(raw[1488]) || !nvGspRm610IsBoolByte(raw[1520]) ||
        !nvGspRm610IsBoolByte(raw[1559]) || !nvGspRm610IsBoolByte(raw[1560]) ||
        !nvGspRm610IsBoolByte(raw[1592]))
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 numRegions = nvGspRm610Get32(raw + 320u);
    const NVGspWprU64 fbLength = nvGspRm610Get64(raw + 1344u);
    if (numRegions > NV_GSP_STATIC_INFO_610_MAX_FB_REGIONS || !fbLength)
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    NVGspStaticInfo610 staged = {};
    staged.numFbRegions = numRegions;
    for (NVU32 i = 0u; i < numRegions; ++i) {
        const unsigned char *r = raw + 328u + i * NV_GSP_STATIC_INFO_610_FB_REGION_BYTES;
        if (!nvGspRm610IsBoolByte(r[28]) || !nvGspRm610IsBoolByte(r[29]) ||
            !nvGspRm610IsBoolByte(r[30]))
            return NV_GSP_RM610_ERR_WIRE_FORMAT;
        const NVGspWprU64 base = nvGspRm610Get64(r + 0u);
        const NVGspWprU64 limit = nvGspRm610Get64(r + 8u);
        if (base > limit || limit >= fbLength)
            return NV_GSP_RM610_ERR_WIRE_FORMAT;
        staged.fbRegions[i] = {
            base, limit, nvGspRm610Get32(r + 24u), nvGspRm610Get32(r + 52u),
            r[28] != 0u, r[29] != 0u, r[30] != 0u
        };
    }

    if (!nvGspRm610CopyNulString(raw + 1352u, staged.gpuName, NV_GSP_STATIC_INFO_610_NAME_BYTES) ||
        !nvGspRm610CopyNulString(raw + 1416u, staged.gpuShortName, NV_GSP_STATIC_INFO_610_NAME_BYTES))
        return NV_GSP_RM610_ERR_WIRE_FORMAT;

    staged.pdiValid = raw[1224] != 0u;
    staged.pdi = nvGspRm610Get64(raw + 1232u);
    for (NVU32 i = 0u; i < NV_GSP_STATIC_INFO_610_ENGINE_CAPS_WORDS; ++i)
        staged.engineCaps[i] = nvGspRm610Get32(raw + 1324u + i * 4u);
    staged.poisonFuseEnabled = raw[1336] != 0u;
    staged.fbLength = fbLength;
    staged.isMobile = raw[1488] != 0u;
    staged.rtd3Gc6TotalBoardPower = nvGspRm610Get16(raw + 1494u);
    staged.rtd3Gc6PerstDelay = nvGspRm610Get16(raw + 1496u);
    staged.bar1PdeBase = nvGspRm610Get64(raw + 1504u);
    staged.bar2PdeBase = nvGspRm610Get64(raw + 1512u);
    staged.vbiosValid = raw[1520] != 0u;
    staged.vbiosSubVendor = nvGspRm610Get32(raw + 1524u);
    staged.vbiosSubDevice = nvGspRm610Get32(raw + 1528u);
    staged.vbiosRevision = nvGspRm610Get32(raw + 1532u);
    staged.vbiosOemRevision = nvGspRm610Get32(raw + 1536u);
    staged.hInternalClient = nvGspRm610Get32(raw + 1544u);
    staged.hInternalDevice = nvGspRm610Get32(raw + 1548u);
    staged.hInternalSubdevice = nvGspRm610Get32(raw + 1552u);
    staged.isGpuUefi = raw[1559] != 0u;
    staged.isEfiInit = raw[1560] != 0u;
    staged.ecidLow = nvGspRm610Get32(raw + 1564u);
    staged.ecidHigh = nvGspRm610Get32(raw + 1568u);
    staged.ecidExtended = nvGspRm610Get32(raw + 1572u);
    staged.nonWprHeapOffset = nvGspRm610Get64(raw + 1576u);
    staged.frtsOffset = nvGspRm610Get64(raw + 1584u);
    staged.busResetRequired = raw[1592] != 0u;

    *out = staged;
    return NV_GSP_RM610_OK;
}

static inline bool nvGspStaticInfo610MatchesWpr(
    const NVGspStaticInfo610 &info, const NVGspWprMetaV1 &wprMeta)
{
    return info.fbLength == wprMeta.fbSize &&
           info.frtsOffset == wprMeta.frtsOffset &&
           info.nonWprHeapOffset == wprMeta.nonWprHeapOffset;
}

// ---------------------------------------------------------------------------
// 2. GSP_RM_ALLOC, GSP_RM_CONTROL, and FREE 610.57.04 wire codecs
// ---------------------------------------------------------------------------

struct NVGspRmAlloc610Request {
    NVU32 hClient;
    NVU32 hParent;
    NVU32 hObject;
    NVU32 hClass;
    NVU32 flags;
    const unsigned char *params;
    NVU32 paramsSize;
};

struct NVGspRmAlloc610ReplyHeader {
    NVU32 hClient;
    NVU32 hParent;
    NVU32 hObject;
    NVU32 hClass;
    NVU32 status;
    NVU32 paramsSize;
    NVU32 flags;
};

static inline NVGspRm610Status nvGspEncodeRmAlloc610(
    const NVGspRmAlloc610Request &req, unsigned char *out, NVU32 capacity, NVU32 *written)
{
    if (!out || !written) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!req.hClient || !req.hObject || !req.hClass) return NV_GSP_RM610_ERR_ARGUMENT;
    if (req.hClass == NV_GSP_RM_CLASS_ROOT_CLIENT) {
        if (req.hClient != req.hObject) return NV_GSP_RM610_ERR_ARGUMENT;
    } else if (!req.hParent) {
        return NV_GSP_RM610_ERR_ARGUMENT;
    }
    if ((req.paramsSize == 0u) != (req.params == nullptr)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (req.flags & ~(NV_GSP_RM_RPC_FLAGS_COPYOUT_ON_ERROR | NV_GSP_RM_RPC_FLAGS_SERIALIZED))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (req.paramsSize > NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES - NV_GSP_RM_ALLOC_610_HEADER_BYTES)
        return NV_GSP_RM610_ERR_SIZE;
    const NVU32 total = NV_GSP_RM_ALLOC_610_HEADER_BYTES + req.paramsSize;
    if (capacity < total) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(out, total, &req, sizeof(req)) ||
        nvFwsecFrtsAliases(out, total, written, sizeof(*written)) ||
        nvFwsecFrtsAliases(written, sizeof(*written), &req, sizeof(req)) ||
        (req.params && (nvFwsecFrtsAliases(out, total, req.params, req.paramsSize) ||
                        nvFwsecFrtsAliases(written, sizeof(*written), req.params, req.paramsSize))))
        return NV_GSP_RM610_ERR_ALIAS;

    nvGspRm610Put32(out + 0u, req.hClient);
    nvGspRm610Put32(out + 4u, req.hParent);
    nvGspRm610Put32(out + 8u, req.hObject);
    nvGspRm610Put32(out + 12u, req.hClass);
    nvGspRm610Put32(out + 16u, 0u); // status
    nvGspRm610Put32(out + 20u, req.paramsSize);
    nvGspRm610Put32(out + 24u, req.flags);
    nvGspRm610Put32(out + 28u, 0u); // reserved[4]
    for (NVU32 i = 0u; i < req.paramsSize; ++i)
        out[NV_GSP_RM_ALLOC_610_HEADER_BYTES + i] = req.params[i];
    *written = total;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspDecodeRmAllocReply610(
    const unsigned char *raw, NVU32 bytes, NVGspRmAlloc610ReplyHeader *header,
    unsigned char *paramsOut, NVU32 paramsCapacity)
{
    if (!raw || !header || (paramsCapacity && !paramsOut)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes < NV_GSP_RM_ALLOC_610_HEADER_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(header, sizeof(*header), raw, bytes) ||
        (paramsOut && (nvFwsecFrtsAliases(paramsOut, paramsCapacity, raw, bytes) ||
                       nvFwsecFrtsAliases(paramsOut, paramsCapacity, header, sizeof(*header)))))
        return NV_GSP_RM610_ERR_ALIAS;

    NVGspRmAlloc610ReplyHeader staged = {};
    staged.hClient = nvGspRm610Get32(raw + 0u);
    staged.hParent = nvGspRm610Get32(raw + 4u);
    staged.hObject = nvGspRm610Get32(raw + 8u);
    staged.hClass = nvGspRm610Get32(raw + 12u);
    staged.status = nvGspRm610Get32(raw + 16u);
    staged.paramsSize = nvGspRm610Get32(raw + 20u);
    staged.flags = nvGspRm610Get32(raw + 24u);
    *header = staged;

    if (staged.status != 0u) return NV_GSP_RM610_ERR_RM_STATUS;
    if (staged.paramsSize) {
        if (bytes - NV_GSP_RM_ALLOC_610_HEADER_BYTES < staged.paramsSize)
            return NV_GSP_RM610_ERR_WIRE_FORMAT;
        if (paramsOut) {
            if (paramsCapacity < staged.paramsSize) return NV_GSP_RM610_ERR_SIZE;
            for (NVU32 i = 0u; i < staged.paramsSize; ++i)
                paramsOut[i] = raw[NV_GSP_RM_ALLOC_610_HEADER_BYTES + i];
        }
    }
    return NV_GSP_RM610_OK;
}

struct NVGspRmControl610Request {
    NVU32 hClient;
    NVU32 hObject;
    NVU32 cmd;
    NVU32 rmapiRpcFlags;
    const unsigned char *params;
    NVU32 paramsSize;
};

struct NVGspRmControl610ReplyHeader {
    NVU32 hClient;
    NVU32 hObject;
    NVU32 cmd;
    NVU32 status;
    NVU32 paramsSize;
    NVU32 rmapiRpcFlags;
    NVU32 rmctrlFlags;
    NVU32 rmctrlAccessRight;
};

static inline NVGspRm610Status nvGspEncodeRmControl610(
    const NVGspRmControl610Request &req, unsigned char *out, NVU32 capacity, NVU32 *written)
{
    if (!out || !written) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!req.hClient || !req.hObject || !req.cmd) return NV_GSP_RM610_ERR_ARGUMENT;
    if ((req.paramsSize == 0u) != (req.params == nullptr)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (req.rmapiRpcFlags & ~(NV_GSP_RM_RPC_FLAGS_COPYOUT_ON_ERROR | NV_GSP_RM_RPC_FLAGS_SERIALIZED))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (req.paramsSize > NV_GSP_RPC610_MAX_TOTAL_PAYLOAD_BYTES - NV_GSP_RM_CONTROL_610_HEADER_BYTES)
        return NV_GSP_RM610_ERR_SIZE;
    const NVU32 total = NV_GSP_RM_CONTROL_610_HEADER_BYTES + req.paramsSize;
    if (capacity < total) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(out, total, &req, sizeof(req)) ||
        nvFwsecFrtsAliases(out, total, written, sizeof(*written)) ||
        nvFwsecFrtsAliases(written, sizeof(*written), &req, sizeof(req)) ||
        (req.params && (nvFwsecFrtsAliases(out, total, req.params, req.paramsSize) ||
                        nvFwsecFrtsAliases(written, sizeof(*written), req.params, req.paramsSize))))
        return NV_GSP_RM610_ERR_ALIAS;

    nvGspRm610Put32(out + 0u, req.hClient);
    nvGspRm610Put32(out + 4u, req.hObject);
    nvGspRm610Put32(out + 8u, req.cmd);
    nvGspRm610Put32(out + 12u, 0u); // status
    nvGspRm610Put32(out + 16u, req.paramsSize);
    nvGspRm610Put32(out + 20u, req.rmapiRpcFlags);
    nvGspRm610Put32(out + 24u, 0u); // rmctrlFlags
    nvGspRm610Put32(out + 28u, 0u); // rmctrlAccessRight
    nvGspRm610Put64(out + 32u, 0ull); // reserved0
    for (NVU32 i = 0u; i < req.paramsSize; ++i)
        out[NV_GSP_RM_CONTROL_610_HEADER_BYTES + i] = req.params[i];
    *written = total;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspDecodeRmControlReply610(
    const unsigned char *raw, NVU32 bytes, NVGspRmControl610ReplyHeader *header,
    unsigned char *paramsOut, NVU32 paramsCapacity)
{
    if (!raw || !header || (paramsCapacity && !paramsOut)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes < NV_GSP_RM_CONTROL_610_HEADER_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(header, sizeof(*header), raw, bytes) ||
        (paramsOut && (nvFwsecFrtsAliases(paramsOut, paramsCapacity, raw, bytes) ||
                       nvFwsecFrtsAliases(paramsOut, paramsCapacity, header, sizeof(*header)))))
        return NV_GSP_RM610_ERR_ALIAS;

    NVGspRmControl610ReplyHeader staged = {};
    staged.hClient = nvGspRm610Get32(raw + 0u);
    staged.hObject = nvGspRm610Get32(raw + 4u);
    staged.cmd = nvGspRm610Get32(raw + 8u);
    staged.status = nvGspRm610Get32(raw + 12u);
    staged.paramsSize = nvGspRm610Get32(raw + 16u);
    staged.rmapiRpcFlags = nvGspRm610Get32(raw + 20u);
    staged.rmctrlFlags = nvGspRm610Get32(raw + 24u);
    staged.rmctrlAccessRight = nvGspRm610Get32(raw + 28u);
    *header = staged;

    // rpc.c:10871: copy out on NV_OK or when COPYOUT_ON_ERROR is set.
    const bool copyOut = (staged.status == 0u) ||
                         ((staged.rmapiRpcFlags & NV_GSP_RM_RPC_FLAGS_COPYOUT_ON_ERROR) != 0u);
    if (copyOut && staged.paramsSize) {
        if (bytes - NV_GSP_RM_CONTROL_610_HEADER_BYTES < staged.paramsSize)
            return NV_GSP_RM610_ERR_WIRE_FORMAT;
        if (paramsOut) {
            if (paramsCapacity < staged.paramsSize) return NV_GSP_RM610_ERR_SIZE;
            for (NVU32 i = 0u; i < staged.paramsSize; ++i)
                paramsOut[i] = raw[NV_GSP_RM_CONTROL_610_HEADER_BYTES + i];
        }
    }
    return staged.status == 0u ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_RM_STATUS;
}

static inline NVGspRm610Status nvGspEncodeRmFree610(
    NVU32 hClient, NVU32 hObject, unsigned char *out, NVU32 capacity)
{
    if (!out || !hClient || !hObject) return NV_GSP_RM610_ERR_ARGUMENT;
    if (capacity < NV_GSP_RM_FREE_610_BYTES) return NV_GSP_RM610_ERR_SIZE;
    nvGspRm610Put32(out + 0u, hClient);
    nvGspRm610Put32(out + 4u, 0u); // hObjectParent = NV01_NULL_OBJECT (rpc.c:11148)
    nvGspRm610Put32(out + 8u, hObject);
    nvGspRm610Put32(out + 12u, 0u); // status
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspDecodeRmFreeReply610(
    const unsigned char *raw, NVU32 bytes, NVU32 *rmStatusOut)
{
    if (!raw || !rmStatusOut) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes < NV_GSP_RM_FREE_610_BYTES) return NV_GSP_RM610_ERR_SIZE;
    if (nvFwsecFrtsAliases(rmStatusOut, sizeof(*rmStatusOut), raw, bytes))
        return NV_GSP_RM610_ERR_ALIAS;
    const NVU32 status = nvGspRm610Get32(raw + 12u);
    *rmStatusOut = status;
    return status == 0u ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_RM_STATUS;
}

// ---------------------------------------------------------------------------
// 3. Verified 610.57.04 RM object parameter encoders
// ---------------------------------------------------------------------------

static inline NVGspRm610Status nvGspBuildAllocRootParams610(
    NVU32 hClient, NVU32 processId, const char *processName,
    unsigned char out[NV_GSP_RM_NV0000_ALLOC_PARAMS_BYTES])
{
    if (!hClient || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < NV_GSP_RM_NV0000_ALLOC_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, hClient);
    nvGspRm610Put32(out + 4u, processId);
    if (processName) {
        for (NVU32 i = 0u; i < 99u && processName[i] != '\0'; ++i)
            out[8u + i] = static_cast<unsigned char>(processName[i]);
    }
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildAllocDeviceParams610(
    NVU32 deviceId, NVU32 hClientShare, NVU32 flags, NVU32 vaMode,
    unsigned char out[NV_GSP_RM_NV0080_ALLOC_PARAMS_BYTES])
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < NV_GSP_RM_NV0080_ALLOC_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, deviceId);
    nvGspRm610Put32(out + 4u, hClientShare);
    nvGspRm610Put32(out + 16u, flags);
    nvGspRm610Put32(out + 48u, vaMode);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildAllocSubdeviceParams610(
    NVU32 subDeviceId, unsigned char out[NV_GSP_RM_NV2080_ALLOC_PARAMS_BYTES])
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    nvGspRm610Put32(out + 0u, subDeviceId);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildAllocVaspaceParams610(
    NVU32 index, NVU32 flags, NVGspWprU64 vaSize, NVGspWprU64 vaStartInternal,
    NVGspWprU64 vaLimitInternal, NVU32 bigPageSize, NVGspWprU64 vaBase,
    unsigned char out[NV_GSP_RM_VASPACE_ALLOC_PARAMS_BYTES])
{
    if (!out || (vaStartInternal && vaLimitInternal && vaStartInternal > vaLimitInternal))
        return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < NV_GSP_RM_VASPACE_ALLOC_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, index);
    nvGspRm610Put32(out + 4u, flags);
    nvGspRm610Put64(out + 8u, vaSize);
    nvGspRm610Put64(out + 16u, vaStartInternal);
    nvGspRm610Put64(out + 24u, vaLimitInternal);
    nvGspRm610Put32(out + 32u, bigPageSize);
    nvGspRm610Put64(out + 40u, vaBase);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildAllocTsgParams610(
    NVU32 hObjectError, NVU32 hObjectEccError, NVU32 hVaspace, NVU32 engineType,
    unsigned char out[NV_GSP_RM_TSG_ALLOC_PARAMS_BYTES])
{
    if (!out || !engineType) return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < NV_GSP_RM_TSG_ALLOC_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, hObjectError);
    nvGspRm610Put32(out + 4u, hObjectEccError);
    nvGspRm610Put32(out + 8u, hVaspace);
    nvGspRm610Put32(out + 12u, engineType);
    out[16] = 0u; // bIsCallingContextVgpuPlugin = NV_FALSE
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildAllocCopyEngineParams610(
    NVU32 ceEngineType, unsigned char out[NV_GSP_RM_CE_ALLOC_PARAMS_BYTES])
{
    if (!out || !ceEngineType) return NV_GSP_RM610_ERR_ARGUMENT;
    nvGspRm610Put32(out + 0u, NV_GSP_RM_CE_ALLOC_VERSION_1);
    nvGspRm610Put32(out + 4u, ceEngineType);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildCeGetCapsV2Params610(
    NVU32 ceEngineType, unsigned char out[NV_GSP_RM_CE_GET_CAPS_V2_PARAMS_BYTES])
{
    if (!out || !ceEngineType) return NV_GSP_RM610_ERR_ARGUMENT;
    for (NVU32 i = 0u; i < NV_GSP_RM_CE_GET_CAPS_V2_PARAMS_BYTES; ++i) out[i] = 0u;
    nvGspRm610Put32(out + 0u, ceEngineType);
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspBuildGpfifoScheduleParams610(
    bool enable, bool skipSubmit, bool skipEnable,
    unsigned char out[NV_GSP_RM_GPFIFO_SCHEDULE_PARAMS_BYTES])
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    out[0] = enable ? 1u : 0u;
    out[1] = skipSubmit ? 1u : 0u;
    out[2] = skipEnable ? 1u : 0u;
    return NV_GSP_RM610_OK;
}

// ---------------------------------------------------------------------------
// 4. Live NVGspRpc610Session drivers for Alloc, Control, Free, and Bootstrap
// ---------------------------------------------------------------------------

struct NVGspRmBootstrap610Workspace {
    unsigned char reqBuf[NV_GSP_QUEUE_ELEMENT_MAX_BYTES];
    unsigned char respBuf[NV_GSP_QUEUE_ELEMENT_MAX_BYTES];
    unsigned char txScratch[NV_GSP_QUEUE_ELEMENT_MAX_BYTES];
    unsigned char rxScratch[NV_GSP_QUEUE_ELEMENT_MAX_BYTES];
};

static inline NVGspRm610Status nvGspRmAlloc610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    unsigned char *reqBuf, NVU32 reqCapacity,
    unsigned char *respBuf, NVU32 respCapacity,
    unsigned char *txScratch, NVU32 txCapacity,
    unsigned char *rxScratch, NVU32 rxCapacity,
    const NVGspRmAlloc610Request *request,
    unsigned char *paramsOut, NVU32 paramsOutCapacity,
    NVGspRmAlloc610ReplyHeader *replyHeaderOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !request || !replyHeaderOut || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_GSP_RM610_DISABLED;

    NVU32 encodedBytes = 0u;
    const auto enc = nvGspEncodeRmAlloc610(*request, reqBuf, reqCapacity, &encodedBytes);
    if (enc != NV_GSP_RM610_OK) return enc;

    const NVGspRpc610Request rpcReq = {
        NV_GSP_RPC610_FN_GSP_RM_ALLOC, reqBuf, encodedBytes, true, false
    };
    const auto rpcStatus = nvGspRpc610Call(
        session, io, timing, budget, shared, sharedCapacity,
        txScratch, txCapacity, rxScratch, rxCapacity,
        &rpcReq, respBuf, respCapacity, rpcOut);
    if (rpcStatus != NV_GSP_RPC610_OK)
        return rpcStatus == NV_GSP_RPC610_DISABLED ? NV_GSP_RM610_DISABLED : NV_GSP_RM610_ERR_RPC_TRANSPORT;

    return nvGspDecodeRmAllocReply610(respBuf, rpcOut->responseCopiedBytes,
                                      replyHeaderOut, paramsOut, paramsOutCapacity);
}

static inline NVGspRm610Status nvGspRmControl610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    unsigned char *reqBuf, NVU32 reqCapacity,
    unsigned char *respBuf, NVU32 respCapacity,
    unsigned char *txScratch, NVU32 txCapacity,
    unsigned char *rxScratch, NVU32 rxCapacity,
    const NVGspRmControl610Request *request,
    unsigned char *paramsOut, NVU32 paramsOutCapacity,
    NVGspRmControl610ReplyHeader *replyHeaderOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !request || !replyHeaderOut || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_GSP_RM610_DISABLED;

    NVU32 encodedBytes = 0u;
    const auto enc = nvGspEncodeRmControl610(*request, reqBuf, reqCapacity, &encodedBytes);
    if (enc != NV_GSP_RM610_OK) return enc;

    const NVGspRpc610Request rpcReq = {
        NV_GSP_RPC610_FN_GSP_RM_CONTROL,
        reqBuf,
        encodedBytes,
        true,
        nvGspRpc610RecordCount(encodedBytes) > 1u
    };
    const auto rpcStatus = nvGspRpc610Call(
        session, io, timing, budget, shared, sharedCapacity,
        txScratch, txCapacity, rxScratch, rxCapacity,
        &rpcReq, respBuf, respCapacity, rpcOut);
    if (rpcStatus != NV_GSP_RPC610_OK)
        return rpcStatus == NV_GSP_RPC610_DISABLED ? NV_GSP_RM610_DISABLED : NV_GSP_RM610_ERR_RPC_TRANSPORT;

    return nvGspDecodeRmControlReply610(respBuf, rpcOut->responseCopiedBytes,
                                        replyHeaderOut, paramsOut, paramsOutCapacity);
}

static inline NVGspRm610Status nvGspRmFree610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    unsigned char *reqBuf, NVU32 reqCapacity,
    unsigned char *respBuf, NVU32 respCapacity,
    unsigned char *txScratch, NVU32 txCapacity,
    unsigned char *rxScratch, NVU32 rxCapacity,
    NVU32 hClient, NVU32 hObject,
    NVU32 *rmStatusOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !rmStatusOut || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_GSP_RM610_DISABLED;

    const auto enc = nvGspEncodeRmFree610(hClient, hObject, reqBuf, reqCapacity);
    if (enc != NV_GSP_RM610_OK) return enc;

    const NVGspRpc610Request rpcReq = {
        NV_GSP_RPC610_FN_FREE, reqBuf, NV_GSP_RM_FREE_610_BYTES, true, false
    };
    const auto rpcStatus = nvGspRpc610Call(
        session, io, timing, budget, shared, sharedCapacity,
        txScratch, txCapacity, rxScratch, rxCapacity,
        &rpcReq, respBuf, respCapacity, rpcOut);
    if (rpcStatus != NV_GSP_RPC610_OK)
        return rpcStatus == NV_GSP_RPC610_DISABLED ? NV_GSP_RM610_DISABLED : NV_GSP_RM610_ERR_RPC_TRANSPORT;

    return nvGspDecodeRmFreeReply610(respBuf, rpcOut->responseCopiedBytes, rmStatusOut);
}

// ---------------------------------------------------------------------------
// 5. Core GA107 RM bootstrap + reverse-order teardown coordinator
// ---------------------------------------------------------------------------

enum NVGspRmBootstrap610Stage {
    NV_GSP_RM_BOOT_STAGE_PREFLIGHT,
    NV_GSP_RM_BOOT_STAGE_STATIC_INFO,
    NV_GSP_RM_BOOT_STAGE_ALLOC_ROOT,
    NV_GSP_RM_BOOT_STAGE_ALLOC_DEVICE,
    NV_GSP_RM_BOOT_STAGE_ALLOC_SUBDEVICE,
    NV_GSP_RM_BOOT_STAGE_ALLOC_VASPACE,
    NV_GSP_RM_BOOT_STAGE_PROBE_CE_CAPS,
    NV_GSP_RM_BOOT_STAGE_ALLOC_CE_TSG,
    NV_GSP_RM_BOOT_STAGE_COMPLETE
};

struct NVGspRmBootstrap610Config {
    NVU32 hClient;
    NVU32 hDevice;
    NVU32 hSubdevice;
    NVU32 hVaspace;
    NVU32 hCopyTsg; // required only if allocateCopyTsg == true
    NVU32 processId;
    const char *processName;
    NVGspWprU64 vaSpaceSize;
    NVU32 ceEngineIndex; // 0..9 -> NV2080_ENGINE_TYPE_COPY0..COPY9
    bool probeCeCaps;
    bool allocateCopyTsg;
    const NVGspWprMetaV1 *expectedWprMeta; // optional cross-check against static info
};

struct NVGspRmCoreHandles610 {
    NVU32 hClient;
    NVU32 hDevice;
    NVU32 hSubdevice;
    NVU32 hVaspace;
    NVU32 hCopyTsg;
    bool rootAllocated;
    bool deviceAllocated;
    bool subdeviceAllocated;
    bool vaspaceAllocated;
    bool copyTsgAllocated;
};

struct NVGspRmBootstrap610Result {
    NVGspRm610Status status;
    NVGspRmBootstrap610Stage stage;
    NVGspRpc610Status lastRpcStatus;
    NVU32 lastRmStatus;
    bool staticInfoValid;
    NVGspStaticInfo610 staticInfo;
    bool ceCapsObserved;
    unsigned char ceCapsTbl[2];
    NVGspRmCoreHandles610 handles;
};

static inline bool nvGspRm610HandlesDistinct(const NVGspRmBootstrap610Config &cfg)
{
    const NVU32 handles[] = {cfg.hClient, cfg.hDevice, cfg.hSubdevice, cfg.hVaspace, cfg.hCopyTsg};
    const NVU32 count = cfg.allocateCopyTsg ? 5u : 4u;
    for (NVU32 i = 0u; i < count; ++i) {
        if (!handles[i]) return false;
        for (NVU32 j = 0u; j < i; ++j)
            if (handles[i] == handles[j]) return false;
    }
    return true;
}

static inline NVGspRm610Status nvGspBootstrapGa107RmCore610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmBootstrap610Config *config,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspRmBootstrap610Result *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspRmBootstrap610Result res = {};
    res.stage = NV_GSP_RM_BOOT_STAGE_PREFLIGHT;
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;

    if (!session || !io || !timing || !budget || !shared || !config || !workspace) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    if (nvFwsecFrtsAliases(workspace, sizeof(*workspace), out, sizeof(*out)) ||
        nvFwsecFrtsAliases(workspace, sizeof(*workspace), session, sizeof(*session)) ||
        nvFwsecFrtsAliases(workspace, sizeof(*workspace), shared, sharedCapacity) ||
        nvFwsecFrtsAliases(workspace, sizeof(*workspace), config, sizeof(*config)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), session, sizeof(*session)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), shared, sharedCapacity) ||
        nvFwsecFrtsAliases(out, sizeof(*out), config, sizeof(*config))) {
        res.status = NV_GSP_RM610_ERR_ALIAS;
        *out = res;
        return res.status;
    }
    if (!nvGspRm610HandlesDistinct(*config) || config->ceEngineIndex >= 10u) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }
    if (!io->allowWrites) {
        res.status = NV_GSP_RM610_DISABLED;
        *out = res;
        return res.status;
    }

    res.handles.hClient = config->hClient;
    res.handles.hDevice = config->hDevice;
    res.handles.hSubdevice = config->hSubdevice;
    res.handles.hVaspace = config->hVaspace;
    res.handles.hCopyTsg = config->allocateCopyTsg ? config->hCopyTsg : 0u;

    NVGspRpc610CallResult rpcRes = {};

    // 1. GET_GSP_STATIC_INFO (fn 65, 1600 B)
    res.stage = NV_GSP_RM_BOOT_STAGE_STATIC_INFO;
    res.lastRpcStatus = nvGspRpc610GetStaticInfo(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        workspace->reqBuf, NV_GSP_STATIC_INFO_610_BYTES,
        workspace->respBuf, sizeof(workspace->respBuf), &rpcRes);
    if (res.lastRpcStatus != NV_GSP_RPC610_OK) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        *out = res;
        return res.status;
    }
    const auto parsed = nvGspParseStaticInfo610(
        workspace->respBuf, rpcRes.responseCopiedBytes, &res.staticInfo);
    if (parsed != NV_GSP_RM610_OK) {
        res.status = parsed;
        *out = res;
        return res.status;
    }
    res.staticInfoValid = true;
    if (res.staticInfo.poisonFuseEnabled || res.staticInfo.busResetRequired) {
        res.status = NV_GSP_RM610_ERR_GPU_UNHEALTHY;
        *out = res;
        return res.status;
    }
    if (config->expectedWprMeta && !nvGspStaticInfo610MatchesWpr(res.staticInfo, *config->expectedWprMeta)) {
        res.status = NV_GSP_RM610_ERR_WPR_MISMATCH;
        *out = res;
        return res.status;
    }

    // 2. Alloc Root Client (NV01_ROOT_CLIENT)
    res.stage = NV_GSP_RM_BOOT_STAGE_ALLOC_ROOT;
    unsigned char rootParams[NV_GSP_RM_NV0000_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildAllocRootParams610(config->hClient, config->processId, config->processName, rootParams);
    const NVGspRmAlloc610Request rootReq = {
        config->hClient, config->hClient, config->hClient, NV_GSP_RM_CLASS_ROOT_CLIENT,
        NV_GSP_RM_RPC_FLAGS_NONE, rootParams, sizeof(rootParams)
    };
    NVGspRmAlloc610ReplyHeader allocHdr = {};
    auto st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &rootReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.handles.rootAllocated = true;

    // 3. Alloc Device (NV01_DEVICE_0)
    res.stage = NV_GSP_RM_BOOT_STAGE_ALLOC_DEVICE;
    unsigned char devParams[NV_GSP_RM_NV0080_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildAllocDeviceParams610(0u, 0u, 0u, 0u, devParams);
    const NVGspRmAlloc610Request devReq = {
        config->hClient, config->hClient, config->hDevice, NV_GSP_RM_CLASS_DEVICE_0,
        NV_GSP_RM_RPC_FLAGS_NONE, devParams, sizeof(devParams)
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &devReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.handles.deviceAllocated = true;

    // 4. Alloc Subdevice (NV20_SUBDEVICE_0)
    res.stage = NV_GSP_RM_BOOT_STAGE_ALLOC_SUBDEVICE;
    unsigned char subParams[NV_GSP_RM_NV2080_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildAllocSubdeviceParams610(0u, subParams);
    const NVGspRmAlloc610Request subReq = {
        config->hClient, config->hDevice, config->hSubdevice, NV_GSP_RM_CLASS_SUBDEVICE_0,
        NV_GSP_RM_RPC_FLAGS_NONE, subParams, sizeof(subParams)
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &subReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.handles.subdeviceAllocated = true;

    // 5. Alloc VASpace (FERMI_VASPACE_A)
    res.stage = NV_GSP_RM_BOOT_STAGE_ALLOC_VASPACE;
    unsigned char vasParams[NV_GSP_RM_VASPACE_ALLOC_PARAMS_BYTES] = {};
    nvGspBuildAllocVaspaceParams610(0u, 0u, config->vaSpaceSize, 0ull, 0ull, 0u, 0ull, vasParams);
    const NVGspRmAlloc610Request vasReq = {
        config->hClient, config->hDevice, config->hVaspace, NV_GSP_RM_CLASS_FERMI_VASPACE_A,
        NV_GSP_RM_RPC_FLAGS_NONE, vasParams, sizeof(vasParams)
    };
    allocHdr = {};
    st = nvGspRmAlloc610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &vasReq, nullptr, 0u, &allocHdr, &rpcRes);
    res.lastRpcStatus = rpcRes.status;
    res.lastRmStatus = allocHdr.status;
    if (st != NV_GSP_RM610_OK) {
        res.status = st;
        *out = res;
        return res.status;
    }
    res.handles.vaspaceAllocated = true;

    // 6. Optional CE capability query (NV2080_CTRL_CMD_CE_GET_CAPS_V2)
    if (config->probeCeCaps) {
        res.stage = NV_GSP_RM_BOOT_STAGE_PROBE_CE_CAPS;
        unsigned char ceCapsIn[NV_GSP_RM_CE_GET_CAPS_V2_PARAMS_BYTES] = {};
        unsigned char ceCapsOut[NV_GSP_RM_CE_GET_CAPS_V2_PARAMS_BYTES] = {};
        nvGspBuildCeGetCapsV2Params610(nvGspRm610CopyEngineType(config->ceEngineIndex), ceCapsIn);
        const NVGspRmControl610Request ctrlReq = {
            config->hClient, config->hSubdevice, NV_GSP_RM_CTRL_CMD_CE_GET_CAPS_V2,
            NV_GSP_RM_RPC_FLAGS_NONE, ceCapsIn, sizeof(ceCapsIn)
        };
        NVGspRmControl610ReplyHeader ctrlHdr = {};
        st = nvGspRmControl610(
            session, io, timing, budget, shared, sharedCapacity,
            workspace->reqBuf, sizeof(workspace->reqBuf),
            workspace->respBuf, sizeof(workspace->respBuf),
            workspace->txScratch, sizeof(workspace->txScratch),
            workspace->rxScratch, sizeof(workspace->rxScratch),
            &ctrlReq, ceCapsOut, sizeof(ceCapsOut), &ctrlHdr, &rpcRes);
        res.lastRpcStatus = rpcRes.status;
        res.lastRmStatus = ctrlHdr.status;
        if (st != NV_GSP_RM610_OK) {
            res.status = st;
            *out = res;
            return res.status;
        }
        res.ceCapsObserved = true;
        res.ceCapsTbl[0] = ceCapsOut[4];
        res.ceCapsTbl[1] = ceCapsOut[5];
    }

    // 7. Optional Copy-Engine TSG allocation (KEPLER_CHANNEL_GROUP_A)
    if (config->allocateCopyTsg) {
        res.stage = NV_GSP_RM_BOOT_STAGE_ALLOC_CE_TSG;
        NVAmpereRmChannelPlan rmPlan = {};
        if (nvAmpereBuildRmChannelPlan(config->ceEngineIndex, true,
                                       NV_RM_GPFIFO_ENTRIES_DEFAULT,
                                       NV_RM_UVM_BUFFER_LOCATION_SYS,
                                       NV_RM_UVM_BUFFER_LOCATION_SYS, &rmPlan) != NV_RM_PLAN_OK) {
            res.status = NV_GSP_RM610_ERR_ARGUMENT;
            *out = res;
            return res.status;
        }
        unsigned char tsgParams[NV_GSP_RM_TSG_ALLOC_PARAMS_BYTES] = {};
        nvGspBuildAllocTsgParams610(0u, 0u, config->hVaspace,
                                    nvGspRm610CopyEngineType(rmPlan.tsg.engineIndex), tsgParams);
        const NVGspRmAlloc610Request tsgReq = {
            config->hClient, config->hDevice, config->hCopyTsg,
            NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A,
            NV_GSP_RM_RPC_FLAGS_NONE, tsgParams, sizeof(tsgParams)
        };
        allocHdr = {};
        st = nvGspRmAlloc610(
            session, io, timing, budget, shared, sharedCapacity,
            workspace->reqBuf, sizeof(workspace->reqBuf),
            workspace->respBuf, sizeof(workspace->respBuf),
            workspace->txScratch, sizeof(workspace->txScratch),
            workspace->rxScratch, sizeof(workspace->rxScratch),
            &tsgReq, nullptr, 0u, &allocHdr, &rpcRes);
        res.lastRpcStatus = rpcRes.status;
        res.lastRmStatus = allocHdr.status;
        if (st != NV_GSP_RM610_OK) {
            res.status = st;
            *out = res;
            return res.status;
        }
        res.handles.copyTsgAllocated = true;
    }

    res.stage = NV_GSP_RM_BOOT_STAGE_COMPLETE;
    res.status = NV_GSP_RM610_OK;
    *out = res;
    return res.status;
}

struct NVGspRmTeardown610Result {
    NVGspRm610Status status;
    NVGspRpc610Status lastRpcStatus;
    NVU32 lastRmStatus;
    NVU32 freedCount;
    NVU32 remainingCount;
};

static inline NVU32 nvGspRm610AllocatedCount(const NVGspRmCoreHandles610 &h)
{
    NVU32 n = 0u;
    if (h.copyTsgAllocated) ++n;
    if (h.vaspaceAllocated) ++n;
    if (h.subdeviceAllocated) ++n;
    if (h.deviceAllocated) ++n;
    if (h.rootAllocated) ++n;
    return n;
}

// Free allocated RM handles in strict reverse dependency order:
// copyTsg -> vaspace -> subdevice -> device -> root.
// Clears each allocated flag ONLY after FREE returns NV_OK.
static inline NVGspRm610Status nvGspTeardownGa107RmCore610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    NVGspRmCoreHandles610 *handles,
    NVGspRmBootstrap610Workspace *workspace,
    NVGspRmTeardown610Result *out)
{
    if (!out) return NV_GSP_RM610_ERR_ARGUMENT;
    NVGspRmTeardown610Result res = {};
    res.status = NV_GSP_RM610_NOT_ATTEMPTED;
    if (!session || !io || !timing || !budget || !shared || !handles || !workspace) {
        res.status = NV_GSP_RM610_ERR_ARGUMENT;
        *out = res;
        return res.status;
    }
    res.remainingCount = nvGspRm610AllocatedCount(*handles);
    if (!res.remainingCount) {
        res.status = NV_GSP_RM610_OK;
        *out = res;
        return res.status;
    }
    if (!io->allowWrites) {
        res.status = NV_GSP_RM610_DISABLED;
        *out = res;
        return res.status;
    }
    if (!session->active || session->faulted) {
        res.status = NV_GSP_RM610_ERR_RPC_TRANSPORT;
        res.lastRpcStatus = session->faulted ? NV_GSP_RPC610_ERR_FAULTED : NV_GSP_RPC610_ERR_SESSION_INACTIVE;
        *out = res;
        return res.status;
    }

    struct Slot { NVU32 handle; bool *flag; };
    Slot order[5] = {
        {handles->hCopyTsg, &handles->copyTsgAllocated},
        {handles->hVaspace, &handles->vaspaceAllocated},
        {handles->hSubdevice, &handles->subdeviceAllocated},
        {handles->hDevice, &handles->deviceAllocated},
        {handles->hClient, &handles->rootAllocated}
    };
    NVGspRm610Status firstErr = NV_GSP_RM610_OK;
    for (NVU32 i = 0u; i < 5u; ++i) {
        if (!*order[i].flag) continue;
        NVU32 rmSt = 0u;
        NVGspRpc610CallResult rpcRes = {};
        const auto st = nvGspRmFree610(
            session, io, timing, budget, shared, sharedCapacity,
            workspace->reqBuf, sizeof(workspace->reqBuf),
            workspace->respBuf, sizeof(workspace->respBuf),
            workspace->txScratch, sizeof(workspace->txScratch),
            workspace->rxScratch, sizeof(workspace->rxScratch),
            handles->hClient, order[i].handle, &rmSt, &rpcRes);
        res.lastRpcStatus = rpcRes.status;
        res.lastRmStatus = rmSt;
        if (st == NV_GSP_RM610_OK) {
            *order[i].flag = false;
            ++res.freedCount;
        } else {
            if (firstErr == NV_GSP_RM610_OK) firstErr = st;
            if (session->faulted) break;
        }
    }
    res.remainingCount = nvGspRm610AllocatedCount(*handles);
    res.status = firstErr;
    *out = res;
    return res.status;
}

#endif // NV_GSP_RM_BOOTSTRAP610_HPP
