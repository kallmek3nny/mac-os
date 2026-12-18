// SPDX-License-Identifier: MIT
// GA107 610.57.04 Live Supported Hardware Class List Verification, Brand &
// Subdevice Discovery, FIFO Caps / Engine Context Properties / Latency Buffers,
// and Per-Engine Runlist Stop/Start over RM_CONTROL (fn = 2, targeting hDevice).
//
// All command IDs, LP64 struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl0080/
//   {ctrl0080gpu.h, ctrl0080fifo.h}
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV0080_CTRL_CMD_GPU_GET_NUM_SUBDEVICES           (0x00800280): 4 B
//   - NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2             (0x00800292): 804 B (numClasses@0, classList[200]@4)
//   - NV0080_CTRL_CMD_GPU_GET_BRAND_CAPS               (0x00800294): 4 B   (brands@0)
//   - NV0080_CTRL_CMD_FIFO_GET_ENGINE_CONTEXT_PROPERTIES(0x00801707): 12 B (engineId, alignment, size)
//   - NV0080_CTRL_CMD_FIFO_GET_LATENCY_BUFFER_SIZE     (0x0080170e): 12 B  (engineID, gpEntries, pbEntries)
//   - NV0080_CTRL_CMD_FIFO_STOP_RUNLIST                (0x00801711): 4 B   (engineID)
//   - NV0080_CTRL_CMD_FIFO_START_RUNLIST               (0x00801712): 4 B   (engineID)
//   - NV0080_CTRL_CMD_FIFO_GET_CAPS_V2                 (0x00801713): 2 B   (capsTbl[2]).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_CLASS_LIST_FIFO610_HPP
#define NV_GA107_CLASS_LIST_FIFO610_HPP

#include "NVGspRmBootstrap610.hpp"

// Verified 610.57.04 NV0080 GPU & FIFO RM_CONTROL command IDs.
#define NV0080_CTRL_CMD_GPU_GET_NUM_SUBDEVICES_610         0x00800280u
#define NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2_610           0x00800292u
#define NV0080_CTRL_CMD_GPU_GET_BRAND_CAPS_610             0x00800294u
#define NV0080_CTRL_CMD_FIFO_GET_ENGINE_CTX_PROPS_610      0x00801707u
#define NV0080_CTRL_CMD_FIFO_GET_LATENCY_BUF_SIZE_610      0x0080170eu
#define NV0080_CTRL_CMD_FIFO_STOP_RUNLIST_610              0x00801711u
#define NV0080_CTRL_CMD_FIFO_START_RUNLIST_610             0x00801712u
#define NV0080_CTRL_CMD_FIFO_GET_CAPS_V2_610               0x00801713u

// Verified LP64 wire payload sizes & limits.
#define NV_GA107_CLASSLIST_MAX_CLASSES                     200u
#define NV_GA107_CLASSLIST_V2_PARAMS_BYTES                 804u
#define NV_GA107_GPU_NUM_SUBDEV_PARAMS_BYTES               4u
#define NV_GA107_GPU_BRAND_CAPS_PARAMS_BYTES               4u
#define NV_GA107_FIFO_ENGINE_CTX_PROPS_BYTES               12u
#define NV_GA107_FIFO_LATENCY_BUF_BYTES                    12u
#define NV_GA107_FIFO_RUNLIST_CTRL_BYTES                   4u
#define NV_GA107_FIFO_CAPS_V2_BYTES                        2u

// Required GA107 hardware class IDs.
#define NV_CLASS_ID_FERMI_TWOD_A                           0x0000902du
#define NV_CLASS_ID_FERMI_VASPACE_A                        0x000090f1u
#define NV_CLASS_ID_KEPLER_CHANNEL_GROUP_A                 0x0000a06cu
#define NV_CLASS_ID_VOLTA_USERMODE_A                       0x0000c361u
#define NV_CLASS_ID_TURING_USERMODE_A                      0x0000c461u
#define NV_CLASS_ID_AMPERE_USERMODE_A                      0x0000c561u
#define NV_CLASS_ID_AMPERE_CHANNEL_GPFIFO_A                0x0000c56fu
#define NV_CLASS_ID_AMPERE_B_3D                            0x0000c797u
#define NV_CLASS_ID_AMPERE_DMA_COPY_B                      0x0000c7b5u
#define NV_CLASS_ID_AMPERE_COMPUTE_B                       0x0000c7c0u

// Verified ctrl0080fifo.h capability bits.
#define NV_GA107_FIFO_CAP0_PCI_PB                          0x02u
#define NV_GA107_FIFO_CAP0_VID_PB                          0x04u
#define NV_GA107_FIFO_CAP0_USERD_IN_SYSMEM                 0x40u
#define NV_GA107_FIFO_CAP1_MULTI_VAS_PER_TSG               0x20u

// Verified ctrl0080fifo.h engine context IDs.
#define NV_GA107_FIFO_CTX_ENGINE_GRAPHICS                  0u
#define NV_GA107_FIFO_CTX_ENGINE_GRAPHICS_ZCULL            8u

struct NVGa107ClassListAudit610 {
    NVU32 numClasses;
    bool hasAmpere3d_C797;
    bool hasAmpereCompute_C7C0;
    bool hasAmpereCopy_C7B5;
    bool hasFermi2d_902D;
    bool hasAmpereGpfifo_C56F;
    bool hasChannelGroup_A06C;
    bool hasVaspace_90F1;
    bool hasUsermodeDoorbell;
    bool allRequiredGa107Present;
    bool valid;
};

struct NVGa107DeviceBrandInfo610 {
    NVU32 numSubDevices;
    NVU32 brandMask;
    bool isQuadro;
    bool isNvs;
    bool isTitan;
    bool isConsumerGeForce;
    bool valid;
};

struct NVGa107FifoCapsAndProps610 {
    unsigned char capsTbl[2];
    bool supportPciPushbuf;
    bool supportVidPushbuf;
    bool userdInSysmem;
    bool multiVasPerTsg;
    NVU32 grCtxAlignment;
    NVU32 grCtxSizeBytes;
    NVU32 latencyGpEntries;
    NVU32 latencyPbEntries;
    bool valid;
};

// Query live supported hardware class list (0x00800292, 804 B) & audit all 8 required GA107 classes!
static inline NVGspRm610Status nvGa107QuerySupportedClassList610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107ClassListAudit610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_CLASSLIST_V2_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_CLASSLIST_V2_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_GPU_GET_CLASSLIST_V2_610,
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

    const NVU32 n = nvGspRm610Get32(outBuf + 0u);
    if (!n || n > NV_GA107_CLASSLIST_MAX_CLASSES) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->numClasses = n;

    for (NVU32 i = 0u; i < n; ++i) {
        const NVU32 cid = nvGspRm610Get32(outBuf + 4u + i * 4u);
        if (cid == NV_CLASS_ID_AMPERE_B_3D)             out->hasAmpere3d_C797 = true;
        else if (cid == NV_CLASS_ID_AMPERE_COMPUTE_B)   out->hasAmpereCompute_C7C0 = true;
        else if (cid == NV_CLASS_ID_AMPERE_DMA_COPY_B)  out->hasAmpereCopy_C7B5 = true;
        else if (cid == NV_CLASS_ID_FERMI_TWOD_A)       out->hasFermi2d_902D = true;
        else if (cid == NV_CLASS_ID_AMPERE_CHANNEL_GPFIFO_A) out->hasAmpereGpfifo_C56F = true;
        else if (cid == NV_CLASS_ID_KEPLER_CHANNEL_GROUP_A)  out->hasChannelGroup_A06C = true;
        else if (cid == NV_CLASS_ID_FERMI_VASPACE_A)    out->hasVaspace_90F1 = true;
        else if (cid == NV_CLASS_ID_VOLTA_USERMODE_A || cid == NV_CLASS_ID_TURING_USERMODE_A ||
                 cid == NV_CLASS_ID_AMPERE_USERMODE_A)
            out->hasUsermodeDoorbell = true;
    }
    out->allRequiredGa107Present =
        out->hasAmpere3d_C797 && out->hasAmpereCompute_C7C0 &&
        out->hasAmpereCopy_C7B5 && out->hasFermi2d_902D &&
        out->hasAmpereGpfifo_C56F && out->hasChannelGroup_A06C &&
        out->hasVaspace_90F1 && out->hasUsermodeDoorbell;
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query subdevice count (0x00800280) & device brand caps (0x00800294).
static inline NVGspRm610Status nvGa107QueryNumSubdevicesAndBrand610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107DeviceBrandInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};

    unsigned char sIn[NV_GA107_GPU_NUM_SUBDEV_PARAMS_BYTES] = {};
    unsigned char sOut[NV_GA107_GPU_NUM_SUBDEV_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r1 = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_GPU_GET_NUM_SUBDEVICES_610,
        NV_GSP_RM_RPC_FLAGS_NONE, sIn, sizeof(sIn)
    };
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r1, sOut, sizeof(sOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(sOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->numSubDevices = nvGspRm610Get32(sOut + 0u);
    if (!out->numSubDevices) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    unsigned char bIn[NV_GA107_GPU_BRAND_CAPS_PARAMS_BYTES] = {};
    unsigned char bOut[NV_GA107_GPU_BRAND_CAPS_PARAMS_BYTES] = {};
    const NVGspRmControl610Request r2 = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_GPU_GET_BRAND_CAPS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, bIn, sizeof(bIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r2, bOut, sizeof(bOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(bOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->brandMask = nvGspRm610Get32(bOut + 0u);
    out->isQuadro = (out->brandMask & 1u) != 0u;
    out->isNvs    = (out->brandMask & 2u) != 0u;
    out->isTitan  = (out->brandMask & 4u) != 0u;
    out->isConsumerGeForce = (!out->isQuadro && !out->isNvs && !out->isTitan);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Query FIFO capabilities (0x00801713), GR context save buffer props (0x00801707), & latency buffer (0x0080170e).
static inline NVGspRm610Status nvGa107FifoQueryCapsAndCtxProps610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core, NVU32 grEngineId2080,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107FifoCapsAndProps610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};

    // 1. FIFO_GET_CAPS_V2 (2 B)
    unsigned char cIn[NV_GA107_FIFO_CAPS_V2_BYTES] = {};
    unsigned char cOut[NV_GA107_FIFO_CAPS_V2_BYTES] = {};
    const NVGspRmControl610Request r1 = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_FIFO_GET_CAPS_V2_610,
        NV_GSP_RM_RPC_FLAGS_NONE, cIn, sizeof(cIn)
    };
    auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r1, cOut, sizeof(cOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(cOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->capsTbl[0] = cOut[0u]; out->capsTbl[1] = cOut[1u];
    out->supportPciPushbuf = (cOut[0u] & NV_GA107_FIFO_CAP0_PCI_PB) != 0u;
    out->supportVidPushbuf = (cOut[0u] & NV_GA107_FIFO_CAP0_VID_PB) != 0u;
    out->userdInSysmem     = (cOut[0u] & NV_GA107_FIFO_CAP0_USERD_IN_SYSMEM) != 0u;
    out->multiVasPerTsg    = (cOut[1u] & NV_GA107_FIFO_CAP1_MULTI_VAS_PER_TSG) != 0u;

    // 2. FIFO_GET_ENGINE_CONTEXT_PROPERTIES (12 B) for GRAPHICS (engineId = 0)
    unsigned char eIn[NV_GA107_FIFO_ENGINE_CTX_PROPS_BYTES] = {};
    unsigned char eOut[NV_GA107_FIFO_ENGINE_CTX_PROPS_BYTES] = {};
    nvGspRm610Put32(eIn + 0u, NV_GA107_FIFO_CTX_ENGINE_GRAPHICS);
    const NVGspRmControl610Request r2 = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_FIFO_GET_ENGINE_CTX_PROPS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, eIn, sizeof(eIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r2, eOut, sizeof(eOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(eOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->grCtxAlignment = nvGspRm610Get32(eOut + 4u);
    out->grCtxSizeBytes = nvGspRm610Get32(eOut + 8u);
    if (!out->grCtxAlignment || !out->grCtxSizeBytes) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    // 3. FIFO_GET_LATENCY_BUFFER_SIZE (12 B)
    unsigned char lIn[NV_GA107_FIFO_LATENCY_BUF_BYTES] = {};
    unsigned char lOut[NV_GA107_FIFO_LATENCY_BUF_BYTES] = {};
    nvGspRm610Put32(lIn + 0u, grEngineId2080);
    const NVGspRmControl610Request r3 = {
        core->hClient, core->hDevice, NV0080_CTRL_CMD_FIFO_GET_LATENCY_BUF_SIZE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, lIn, sizeof(lIn)
    };
    st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &r3, lOut, sizeof(lOut), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(lOut)) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    out->latencyGpEntries = nvGspRm610Get32(lOut + 4u);
    out->latencyPbEntries = nvGspRm610Get32(lOut + 8u);
    out->valid = true;
    return NV_GSP_RM610_OK;
}

// Stop or restart a per-engine hardware runlist (0x00801711 / 0x00801712, 4 B on hDevice).
static inline NVGspRm610Status nvGa107FifoSetRunlistState610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    NVU32 engineId2080, bool stopRunlist,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws)
{
    if (!session || !core || !core->rootAllocated || !core->deviceAllocated || !engineId2080 ||
        !io || !timing || !budget || !shared || !ws)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_FIFO_RUNLIST_CTRL_BYTES] = {};
    unsigned char outBuf[NV_GA107_FIFO_RUNLIST_CTRL_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, engineId2080);
    const NVGspRmControl610Request req = {
        core->hClient, core->hDevice,
        stopRunlist ? NV0080_CTRL_CMD_FIFO_STOP_RUNLIST_610 : NV0080_CTRL_CMD_FIFO_START_RUNLIST_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {}; NVGspRpc610CallResult rpc = {};
    return nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
}

#endif // NV_GA107_CLASS_LIST_FIFO610_HPP
