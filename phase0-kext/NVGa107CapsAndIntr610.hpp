// SPDX-License-Identifier: MIT
// GA107 (RTX 3050 Mobile) 610.57.04 Live Capability Discovery RPCs
// (GPU_GET_ENGINES_V2, GR_GET_INFO_V2, FB_GET_INFO_V2) and Ampere CPU
// Interrupt Tree Controller (NV_VIRTUAL_FUNCTION_PRIV_CPU_INTR_* at 0x00B81000).
//
// All sizes, offsets, and register addresses verified directly against
// reference/open-gpu-kernel-modules (610.57.04) via Clang x86_64 LP64 layout dump:
//   ctrl2080gpu.h:778,785 -> NV2080_CTRL_CMD_GPU_GET_ENGINES_V2 = 0x20800170,
//     sizeof=340, engineCount=+0, engineList[84]=+4.
//   ctrl2080gr.h:1427 & ctrl0080gr.h:109-116 -> NV2080_CTRL_CMD_GR_GET_INFO_V2 = 0x20801228,
//     sizeof=528, grInfoListSize=+0, grInfoList[63]=+4 ({index,data}), grRouteInfo=+512.
//   ctrl2080fb.h:325-349,489 -> NV2080_CTRL_CMD_FB_GET_INFO_V2 = 0x20801303,
//     sizeof=1028, fbInfoListSize=+0, fbInfoList[128]=+4 ({index,data}).
//   cl2080_notification.h:284-315 -> GR0=0x01, COPY0..9=0x09..0x12,
//     NVDEC0..7=0x13..0x1a, NVENC0..2=0x1b..0x1d.
//   turing/tu102/dev_vm.h:28 + ampere/ga102/dev_vm.h:26-62 + intr_cpu_ga102.c:
//     NV_VIRTUAL_FUNCTION_FULL_PHYS_OFFSET base = 0x00B80000:
//     LEAF(0..7)          = 0x00B81000 + i*4 (RW1C)
//     LEAF_EN_SET(0..7)   = 0x00B81200 + i*4
//     LEAF_EN_CLEAR(0..7) = 0x00B81400 + i*4
//     TOP(0)              = 0x00B81600
//     TOP_EN_SET(0)       = 0x00B81608
//     TOP_EN_CLEAR(0)     = 0x00B81610
//     LEAF_TRIGGER        = 0x00B81640.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_CAPS_AND_INTR610_HPP
#define NV_GA107_CAPS_AND_INTR610_HPP

#include "NVGspRmBootstrap610.hpp"

// 610.57.04 Subdevice (NV2080) control commands & Clang LP64 struct sizes.
#define NV_GSP_RM_CTRL_CMD_GPU_GET_ENGINES_V2      0x20800170u
#define NV_GSP_RM_CTRL_CMD_GR_GET_INFO_V2          0x20801228u
#define NV_GSP_RM_CTRL_CMD_FB_GET_INFO_V2          0x20801303u

#define NV_GSP_RM_GPU_GET_ENGINES_V2_BYTES         340u
#define NV_GSP_RM_GPU_GET_ENGINES_V2_MAX           84u
#define NV_GSP_RM_GR_GET_INFO_V2_BYTES             528u
#define NV_GSP_RM_GR_GET_INFO_V2_MAX               63u
#define NV_GSP_RM_FB_GET_INFO_V2_BYTES             1028u
#define NV_GSP_RM_FB_GET_INFO_V2_MAX               128u

// cl2080_notification.h:284-315 engine types.
#define NV_GSP_ENG610_GR0                          0x01u
#define NV_GSP_ENG610_COPY0                        0x09u
#define NV_GSP_ENG610_COPY9                        0x12u
#define NV_GSP_ENG610_NVDEC0                       0x13u
#define NV_GSP_ENG610_NVDEC7                       0x1au
#define NV_GSP_ENG610_NVENC0                       0x1bu
#define NV_GSP_ENG610_NVENC2                       0x1du

// ctrl0080gr.h:109-116 GR_INFO indices.
#define NV_GSP_GR_INFO_SHADER_PIPE_COUNT           0x07u
#define NV_GSP_GR_INFO_SHADER_PIPE_SUB_COUNT       0x09u
#define NV_GSP_GR_INFO_SM_VERSION                  0x0cu
#define NV_GSP_GR_INFO_MAX_WARPS_PER_SM            0x0du
#define NV_GSP_GR_INFO_MAX_THREADS_PER_WARP        0x0eu

// ctrl2080fb.h:325-349 FB_INFO indices.
#define NV_GSP_FB_INFO_RAM_SIZE                    0x07u
#define NV_GSP_FB_INFO_TOTAL_RAM_SIZE              0x08u
#define NV_GSP_FB_INFO_HEAP_SIZE                   0x09u
#define NV_GSP_FB_INFO_BUS_WIDTH                   0x0bu
#define NV_GSP_FB_INFO_RAM_TYPE                    0x0du
#define NV_GSP_FB_INFO_L2CACHE_SIZE                0x1bu

// Ampere GA107 CPU Interrupt Tree BAR0 registers (NV_VIRTUAL_FUNCTION_FULL_PHYS_OFFSET = 0x00B80000).
#define NV_GA107_VREG_BAR0_BASE                    0x00B80000u
#define NV_GA107_CPU_INTR_LEAF_COUNT               8u
#define NV_GA107_CPU_INTR_LEAF_BASE                (NV_GA107_VREG_BAR0_BASE + 0x1000u)
#define NV_GA107_CPU_INTR_LEAF_EN_SET_BASE         (NV_GA107_VREG_BAR0_BASE + 0x1200u)
#define NV_GA107_CPU_INTR_LEAF_EN_CLEAR_BASE       (NV_GA107_VREG_BAR0_BASE + 0x1400u)
#define NV_GA107_CPU_INTR_TOP0                     (NV_GA107_VREG_BAR0_BASE + 0x1600u)
#define NV_GA107_CPU_INTR_TOP0_EN_SET              (NV_GA107_VREG_BAR0_BASE + 0x1608u)
#define NV_GA107_CPU_INTR_TOP0_EN_CLEAR            (NV_GA107_VREG_BAR0_BASE + 0x1610u)
#define NV_GA107_CPU_INTR_LEAF_TRIGGER             (NV_GA107_VREG_BAR0_BASE + 0x1640u)

static inline NVU32 nvGa107IntrLeafReg(NVU32 i)        { return NV_GA107_CPU_INTR_LEAF_BASE + i * 4u; }
static inline NVU32 nvGa107IntrLeafEnSetReg(NVU32 i)   { return NV_GA107_CPU_INTR_LEAF_EN_SET_BASE + i * 4u; }
static inline NVU32 nvGa107IntrLeafEnClearReg(NVU32 i) { return NV_GA107_CPU_INTR_LEAF_EN_CLEAR_BASE + i * 4u; }

// ---------------------------------------------------------------------------
// 1. Live 610.57.04 Engine / GR / FB Capability Discovery RPCs
// ---------------------------------------------------------------------------

struct NVGa107EngineRoster610 {
    NVU32 totalEngines;
    bool hasGr0;
    NVU32 copyEngineMask;       // bit k = COPYk present (k in 0..9)
    NVU32 copyEngineCount;
    NVU32 firstCopyEngineIndex; // valid if copyEngineCount > 0
    NVU32 nvdecCount;
    NVU32 nvencCount;
};

static inline NVGspRm610Status nvGspParseEnginesV2Reply610(
    const unsigned char *raw, NVU32 bytes, NVGa107EngineRoster610 *out)
{
    if (!raw || !out) return NV_GSP_RM610_ERR_ARGUMENT;
    if (bytes < NV_GSP_RM_GPU_GET_ENGINES_V2_BYTES) return NV_GSP_RM610_ERR_SIZE;
    const NVU32 count = nvGspRm610Get32(raw + 0u);
    if (count > NV_GSP_RM_GPU_GET_ENGINES_V2_MAX) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    NVGa107EngineRoster610 r = {};
    r.totalEngines = count;
    bool firstCeSet = false;
    for (NVU32 i = 0u; i < count; ++i) {
        const NVU32 eng = nvGspRm610Get32(raw + 4u + i * 4u);
        if (eng == NV_GSP_ENG610_GR0) {
            r.hasGr0 = true;
        } else if (eng >= NV_GSP_ENG610_COPY0 && eng <= NV_GSP_ENG610_COPY9) {
            const NVU32 idx = eng - NV_GSP_ENG610_COPY0;
            if ((r.copyEngineMask & (1u << idx)) == 0u) {
                r.copyEngineMask |= (1u << idx);
                ++r.copyEngineCount;
                if (!firstCeSet || idx < r.firstCopyEngineIndex) {
                    r.firstCopyEngineIndex = idx;
                    firstCeSet = true;
                }
            }
        } else if (eng >= NV_GSP_ENG610_NVDEC0 && eng <= NV_GSP_ENG610_NVDEC7) {
            ++r.nvdecCount;
        } else if (eng >= NV_GSP_ENG610_NVENC0 && eng <= NV_GSP_ENG610_NVENC2) {
            ++r.nvencCount;
        }
    }
    *out = r;
    return NV_GSP_RM610_OK;
}

static inline NVGspRm610Status nvGspQueryGa107Engines610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmCoreHandles610 *core,
    NVGspRmBootstrap610Workspace *workspace,
    NVGa107EngineRoster610 *out,
    NVU32 *rmStatusOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !shared || !core || !workspace || !out || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!core->rootAllocated || !core->subdeviceAllocated) return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GSP_RM_GPU_GET_ENGINES_V2_BYTES] = {};
    unsigned char outBuf[NV_GSP_RM_GPU_GET_ENGINES_V2_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV_GSP_RM_CTRL_CMD_GPU_GET_ENGINES_V2,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, rpcOut);
    if (rmStatusOut) *rmStatusOut = hdr.status;
    if (st != NV_GSP_RM610_OK) return st;
    return nvGspParseEnginesV2Reply610(outBuf, sizeof(outBuf), out);
}

struct NVGa107GrCaps610 {
    NVU32 shaderPipeCount;
    NVU32 shaderPipeSubCount; // TPC/SM count reported by RM
    NVU32 smVersion;
    NVU32 maxWarpsPerSm;
    NVU32 maxThreadsPerWarp;
};

static inline NVGspRm610Status nvGspQueryGa107GrInfo610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmCoreHandles610 *core,
    NVGspRmBootstrap610Workspace *workspace,
    NVGa107GrCaps610 *out,
    NVU32 *rmStatusOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !shared || !core || !workspace || !out || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!core->rootAllocated || !core->subdeviceAllocated) return NV_GSP_RM610_ERR_ARGUMENT;

    static const NVU32 kIndices[5] = {
        NV_GSP_GR_INFO_SHADER_PIPE_COUNT,
        NV_GSP_GR_INFO_SHADER_PIPE_SUB_COUNT,
        NV_GSP_GR_INFO_SM_VERSION,
        NV_GSP_GR_INFO_MAX_WARPS_PER_SM,
        NV_GSP_GR_INFO_MAX_THREADS_PER_WARP
    };
    unsigned char inBuf[NV_GSP_RM_GR_GET_INFO_V2_BYTES] = {};
    unsigned char outBuf[NV_GSP_RM_GR_GET_INFO_V2_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, 5u);
    for (NVU32 i = 0u; i < 5u; ++i)
        nvGspRm610Put32(inBuf + 4u + i * 8u, kIndices[i]);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV_GSP_RM_CTRL_CMD_GR_GET_INFO_V2,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, rpcOut);
    if (rmStatusOut) *rmStatusOut = hdr.status;
    if (st != NV_GSP_RM610_OK) return st;

    const NVU32 cnt = nvGspRm610Get32(outBuf + 0u);
    if (cnt < 5u || cnt > NV_GSP_RM_GR_GET_INFO_V2_MAX) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    NVGa107GrCaps610 g = {};
    for (NVU32 i = 0u; i < cnt; ++i) {
        const NVU32 idx = nvGspRm610Get32(outBuf + 4u + i * 8u);
        const NVU32 val = nvGspRm610Get32(outBuf + 8u + i * 8u);
        if (idx == NV_GSP_GR_INFO_SHADER_PIPE_COUNT) g.shaderPipeCount = val;
        else if (idx == NV_GSP_GR_INFO_SHADER_PIPE_SUB_COUNT) g.shaderPipeSubCount = val;
        else if (idx == NV_GSP_GR_INFO_SM_VERSION) g.smVersion = val;
        else if (idx == NV_GSP_GR_INFO_MAX_WARPS_PER_SM) g.maxWarpsPerSm = val;
        else if (idx == NV_GSP_GR_INFO_MAX_THREADS_PER_WARP) g.maxThreadsPerWarp = val;
    }
    *out = g;
    return NV_GSP_RM610_OK;
}

struct NVGa107FbCaps610 {
    NVU32 ramSizeKiB;
    NVU32 totalRamSizeKiB;
    NVU32 heapSizeKiB;
    NVU32 busWidthBits;
    NVU32 ramType;
    NVU32 l2CacheBytes;
};

static inline NVGspRm610Status nvGspQueryGa107FbInfo610(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity,
    const NVGspRmCoreHandles610 *core,
    NVGspRmBootstrap610Workspace *workspace,
    NVGa107FbCaps610 *out,
    NVU32 *rmStatusOut,
    NVGspRpc610CallResult *rpcOut)
{
    if (!session || !io || !timing || !budget || !shared || !core || !workspace || !out || !rpcOut)
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!core->rootAllocated || !core->subdeviceAllocated) return NV_GSP_RM610_ERR_ARGUMENT;

    static const NVU32 kIndices[6] = {
        NV_GSP_FB_INFO_RAM_SIZE,
        NV_GSP_FB_INFO_TOTAL_RAM_SIZE,
        NV_GSP_FB_INFO_HEAP_SIZE,
        NV_GSP_FB_INFO_BUS_WIDTH,
        NV_GSP_FB_INFO_RAM_TYPE,
        NV_GSP_FB_INFO_L2CACHE_SIZE
    };
    unsigned char inBuf[NV_GSP_RM_FB_GET_INFO_V2_BYTES] = {};
    unsigned char outBuf[NV_GSP_RM_FB_GET_INFO_V2_BYTES] = {};
    nvGspRm610Put32(inBuf + 0u, 6u);
    for (NVU32 i = 0u; i < 6u; ++i)
        nvGspRm610Put32(inBuf + 4u + i * 8u, kIndices[i]);

    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV_GSP_RM_CTRL_CMD_FB_GET_INFO_V2,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        workspace->reqBuf, sizeof(workspace->reqBuf),
        workspace->respBuf, sizeof(workspace->respBuf),
        workspace->txScratch, sizeof(workspace->txScratch),
        workspace->rxScratch, sizeof(workspace->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, rpcOut);
    if (rmStatusOut) *rmStatusOut = hdr.status;
    if (st != NV_GSP_RM610_OK) return st;

    const NVU32 cnt = nvGspRm610Get32(outBuf + 0u);
    if (cnt < 6u || cnt > NV_GSP_RM_FB_GET_INFO_V2_MAX) return NV_GSP_RM610_ERR_WIRE_FORMAT;
    NVGa107FbCaps610 fb = {};
    for (NVU32 i = 0u; i < cnt; ++i) {
        const NVU32 idx = nvGspRm610Get32(outBuf + 4u + i * 8u);
        const NVU32 val = nvGspRm610Get32(outBuf + 8u + i * 8u);
        if (idx == NV_GSP_FB_INFO_RAM_SIZE) fb.ramSizeKiB = val;
        else if (idx == NV_GSP_FB_INFO_TOTAL_RAM_SIZE) fb.totalRamSizeKiB = val;
        else if (idx == NV_GSP_FB_INFO_HEAP_SIZE) fb.heapSizeKiB = val;
        else if (idx == NV_GSP_FB_INFO_BUS_WIDTH) fb.busWidthBits = val;
        else if (idx == NV_GSP_FB_INFO_RAM_TYPE) fb.ramType = val;
        else if (idx == NV_GSP_FB_INFO_L2CACHE_SIZE) fb.l2CacheBytes = val;
    }
    *out = fb;
    return NV_GSP_RM610_OK;
}

// ---------------------------------------------------------------------------
// 2. Ampere GA107 CPU Interrupt Tree Controller (0x00B81000..0x00B81640)
// ---------------------------------------------------------------------------

enum NVGa107IntrStatus610 {
    NV_INTR610_OK = 0,
    NV_INTR610_DISABLED,
    NV_INTR610_ERR_ARGUMENT,
    NV_INTR610_ERR_APERTURE,
    NV_INTR610_ERR_IO,
    NV_INTR610_ERR_DEAD_READ
};

struct NVGa107IntrIo610 {
    NVU32 (*read32)(void *ctx, NVU32 bar0Reg, NVU32 *valOut);
    NVU32 (*write32)(void *ctx, NVU32 bar0Reg, NVU32 value);
    void *ctx;
    bool allowWrites;
};

static inline bool nvGa107IntrRegAllowed610(NVU32 bar0Reg)
{
    if ((bar0Reg & 3u) != 0u) return false;
    if (bar0Reg >= NV_GA107_CPU_INTR_LEAF_BASE &&
        bar0Reg < NV_GA107_CPU_INTR_LEAF_BASE + NV_GA107_CPU_INTR_LEAF_COUNT * 4u)
        return true;
    if (bar0Reg >= NV_GA107_CPU_INTR_LEAF_EN_SET_BASE &&
        bar0Reg < NV_GA107_CPU_INTR_LEAF_EN_SET_BASE + NV_GA107_CPU_INTR_LEAF_COUNT * 4u)
        return true;
    if (bar0Reg >= NV_GA107_CPU_INTR_LEAF_EN_CLEAR_BASE &&
        bar0Reg < NV_GA107_CPU_INTR_LEAF_EN_CLEAR_BASE + NV_GA107_CPU_INTR_LEAF_COUNT * 4u)
        return true;
    return bar0Reg == NV_GA107_CPU_INTR_TOP0 ||
           bar0Reg == NV_GA107_CPU_INTR_TOP0_EN_SET ||
           bar0Reg == NV_GA107_CPU_INTR_TOP0_EN_CLEAR ||
           bar0Reg == NV_GA107_CPU_INTR_LEAF_TRIGGER;
}

// Single audited BAR0 write funnel for the Ampere CPU interrupt tree.
static inline NVGa107IntrStatus610 nvGa107IntrWriteReg610(
    const NVGa107IntrIo610 *io, NVU32 bar0Reg, NVU32 value)
{
    if (!io || !io->write32) return NV_INTR610_ERR_ARGUMENT;
    if (!nvGa107IntrRegAllowed610(bar0Reg)) return NV_INTR610_ERR_APERTURE;
    if (!io->allowWrites) return NV_INTR610_DISABLED;
    return io->write32(io->ctx, bar0Reg, value) == 0u ? NV_INTR610_OK : NV_INTR610_ERR_IO;
}

// Mask top-level tree FIRST, then clear all 8 leaf enable registers.
static inline NVGa107IntrStatus610 nvGa107IntrDisableAll610(const NVGa107IntrIo610 *io)
{
    if (!io || !io->write32) return NV_INTR610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_INTR610_DISABLED;
    auto st = nvGa107IntrWriteReg610(io, NV_GA107_CPU_INTR_TOP0_EN_CLEAR, 0xffffffffu);
    if (st != NV_INTR610_OK) return st;
    for (NVU32 i = 0u; i < NV_GA107_CPU_INTR_LEAF_COUNT; ++i) {
        st = nvGa107IntrWriteReg610(io, nvGa107IntrLeafEnClearReg(i), 0xffffffffu);
        if (st != NV_INTR610_OK) return st;
    }
    return NV_INTR610_OK;
}

// Unmask requested leaf enable bits FIRST, then enable top-level subtrees.
static inline NVGa107IntrStatus610 nvGa107IntrEnableMask610(
    const NVGa107IntrIo610 *io, NVU32 topMask, const NVU32 leafMasks[NV_GA107_CPU_INTR_LEAF_COUNT])
{
    if (!io || !io->write32 || !leafMasks) return NV_INTR610_ERR_ARGUMENT;
    if (!io->allowWrites) return NV_INTR610_DISABLED;
    for (NVU32 i = 0u; i < NV_GA107_CPU_INTR_LEAF_COUNT; ++i) {
        if (!leafMasks[i]) continue;
        const auto st = nvGa107IntrWriteReg610(io, nvGa107IntrLeafEnSetReg(i), leafMasks[i]);
        if (st != NV_INTR610_OK) return st;
    }
    if (topMask) {
        const auto st = nvGa107IntrWriteReg610(io, NV_GA107_CPU_INTR_TOP0_EN_SET, topMask);
        if (st != NV_INTR610_OK) return st;
    }
    return NV_INTR610_OK;
}

struct NVGa107IntrSnapshot610 {
    NVU32 topPending;
    NVU32 leafPending[NV_GA107_CPU_INTR_LEAF_COUNT];
    NVU32 leafAcked[NV_GA107_CPU_INTR_LEAF_COUNT];
    NVU32 totalPendingBits;
    bool deadReadDetected;
};

// Snapshot TOP(0) + LEAF(0..7), refusing all-ones dead reads before any W1C ack.
// When `ackLeaves == true` and `io->allowWrites == true`, writes W1C back to
// each non-zero leaf register.
static inline NVGa107IntrStatus610 nvGa107IntrPollAndAck610(
    const NVGa107IntrIo610 *io, bool ackLeaves, NVGa107IntrSnapshot610 *out)
{
    if (!out) return NV_INTR610_ERR_ARGUMENT;
    NVGa107IntrSnapshot610 snap = {};
    if (!io || !io->read32 || (ackLeaves && !io->write32)) {
        *out = snap;
        return NV_INTR610_ERR_ARGUMENT;
    }

    NVU32 top = 0u;
    if (io->read32(io->ctx, NV_GA107_CPU_INTR_TOP0, &top) != 0u) {
        *out = snap;
        return NV_INTR610_ERR_IO;
    }
    if (top == 0xffffffffu) {
        snap.topPending = top;
        snap.deadReadDetected = true;
        *out = snap;
        return NV_INTR610_ERR_DEAD_READ;
    }
    snap.topPending = top;

    for (NVU32 i = 0u; i < NV_GA107_CPU_INTR_LEAF_COUNT; ++i) {
        NVU32 leaf = 0u;
        if (io->read32(io->ctx, nvGa107IntrLeafReg(i), &leaf) != 0u) {
            *out = snap;
            return NV_INTR610_ERR_IO;
        }
        if (leaf == 0xffffffffu) {
            snap.leafPending[i] = leaf;
            snap.deadReadDetected = true;
            *out = snap;
            return NV_INTR610_ERR_DEAD_READ;
        }
        snap.leafPending[i] = leaf;
        NVU32 tmp = leaf;
        while (tmp) {
            snap.totalPendingBits += (tmp & 1u);
            tmp >>= 1;
        }
        if (leaf && ackLeaves) {
            const auto wst = nvGa107IntrWriteReg610(io, nvGa107IntrLeafReg(i), leaf);
            if (wst != NV_INTR610_OK) {
                *out = snap;
                return wst;
            }
            snap.leafAcked[i] = leaf;
        }
    }

    *out = snap;
    return NV_INTR610_OK;
}

#endif // NV_GA107_CAPS_AND_INTR610_HPP
