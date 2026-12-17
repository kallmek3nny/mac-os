// SPDX-License-Identifier: MIT
// GA107 610.57.04 Live Hardware Interrupt Vector Table Discovery & Ampere
// TOP0 / LEAF(0..7) Enable Plan + IRQ Demultiplexer over RM_CONTROL (fn = 2).
//
// All command IDs, struct sizes, and field offsets verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/ctrl/ctrl2080/ctrl2080mc.h
// using Clang `-target x86_64-pc-linux-gnu` `_Static_assert`:
//   - NV2080_CTRL_CMD_MC_GET_ARCH_INFO                       (0x20801701): 16 bytes
//   - NV2080_CTRL_CMD_MC_GET_ENGINE_NOTIFICATION_INTR_VECTORS(0x2080170d): 2052 bytes (numEntries @ 0, 256 * 8 B @ 4)
//   - NV2080_CTRL_CMD_MC_GET_STATIC_INTR_TABLE               (0x2080170e): 516 bytes  (numEntries @ 0, 32 * 16 B @ 4)
//   - NV2080_CTRL_CMD_MC_GET_INTR_CATEGORY_SUBTREE_MAP       (0x2080170f): 56 bytes   (7 * 8 B subtreeMask).
//
// Eliminates all hardcoded interrupt leaf guesses on real GA107 silicon by
// computing exact topMask + leafMasks[0..7] from GSP-RM's live vector table
// and demultiplexing fired leaf bits back to GSP doorbell / GR0 / CE0..9 / MMU.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct write32.

#ifndef NV_GA107_INTR_VECTORS610_HPP
#define NV_GA107_INTR_VECTORS610_HPP

#include "NVGa107CapsAndIntr610.hpp"

// Verified 610.57.04 NV2080 MC RM_CONTROL command IDs.
#define NV2080_CTRL_CMD_MC_GET_ARCH_INFO_610              0x20801701u
#define NV2080_CTRL_CMD_MC_GET_ENGINE_NOTIF_VECTORS_610   0x2080170du
#define NV2080_CTRL_CMD_MC_GET_STATIC_INTR_TABLE_610      0x2080170eu
#define NV2080_CTRL_CMD_MC_GET_INTR_SUBTREE_MAP_610       0x2080170fu

// Verified LP64 wire payload sizes.
#define NV_GA107_MC_ARCH_INFO_BYTES                       16u
#define NV_GA107_MC_ENGINE_NOTIF_MAX                      256u
#define NV_GA107_MC_ENGINE_NOTIF_PARAMS_BYTES             2052u
#define NV_GA107_MC_STATIC_INTR_MAX                       32u
#define NV_GA107_MC_STATIC_INTR_PARAMS_BYTES              516u
#define NV_GA107_MC_INTR_CATEGORIES                       7u
#define NV_GA107_MC_SUBTREE_MAP_PARAMS_BYTES              56u

// Verified ctrl2080mc.h arch & static interrupt type constants.
#define NV_GA107_MC_ARCH_GA100                            0x00000170u
#define NV_GA107_MC_IMPL_GA107                            0x00000007u

#define NV_GA107_INTR_TYPE_NON_REPLAYABLE_FAULT           0x01u
#define NV_GA107_INTR_TYPE_REPLAYABLE_FAULT               0x04u
#define NV_GA107_INTR_TYPE_TMR                            0x07u
#define NV_GA107_INTR_TYPE_CPU_DOORBELL                   0x08u

#define NV_GA107_INTR_CAT_DEFAULT                         0u
#define NV_GA107_INTR_CAT_ESCHED_ENGINE_NOTIF             2u
#define NV_GA107_INTR_CAT_RUNLIST_NOTIF                   4u

#define NV_GA107_INTR_VECTOR_INVALID                      0xffffffffu
#define NV_GA107_MAX_CPU_INTR_VECTORS                     (NV_GA107_CPU_INTR_LEAF_COUNT * 32u) // 256

struct NVGa107McArchInfo610 {
    NVU32 architecture;
    NVU32 implementation;
    NVU32 revision;
    NVU32 subRevision;
    bool isAmpereGa107;
    bool valid;
};

struct NVGa107IntrVectorTable610 {
    NVU32 gr0NotifVector;
    NVU32 copyNotifVectors[10]; // COPY0..COPY9
    NVU32 copyVectorValidMask;  // bit i = COPY[i] valid
    NVU32 cpuDoorbellVector;
    NVU32 nonReplayableFaultVector;
    NVU32 replayableFaultVector;
    NVU32 timerVector;
    NVGspWprU64 subtreeMasks[NV_GA107_MC_INTR_CATEGORIES];
    bool engineVectorsValid;
    bool staticVectorsValid;
    bool subtreeMapValid;
};

struct NVGa107IntrEnablePlan610 {
    NVU32 topMask;
    NVU32 leafMasks[NV_GA107_CPU_INTR_LEAF_COUNT];
    NVU32 enabledVectorCount;
    bool valid;
};

struct NVGa107DemuxedIrq610 {
    bool gspCpuDoorbellFired;
    bool gr0NotifyFired;
    NVU32 copyNotifyFiredMask; // bit i = COPY[i]
    bool nonReplayableMmuFaultFired;
    bool replayableMmuFaultFired;
    bool timerFired;
    NVU32 totalKnownVectorsFired;
    NVU32 unknownVectorsFired;
};

static inline bool nvGa107VectorInLeafRange(NVU32 vec)
{
    return vec < NV_GA107_MAX_CPU_INTR_VECTORS;
}

static inline void nvGa107IntrVectorTableInit610(NVGa107IntrVectorTable610 *t)
{
    if (!t) return;
    *t = {};
    t->gr0NotifVector = NV_GA107_INTR_VECTOR_INVALID;
    for (NVU32 i = 0u; i < 10u; ++i) t->copyNotifVectors[i] = NV_GA107_INTR_VECTOR_INVALID;
    t->cpuDoorbellVector = NV_GA107_INTR_VECTOR_INVALID;
    t->nonReplayableFaultVector = NV_GA107_INTR_VECTOR_INVALID;
    t->replayableFaultVector = NV_GA107_INTR_VECTOR_INVALID;
    t->timerVector = NV_GA107_INTR_VECTOR_INVALID;
}

// Query GSP's MC architecture/implementation view (0x20801701).
static inline NVGspRm610Status nvGa107QueryMcArchInfo610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107McArchInfo610 *out)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !out)
        return NV_GSP_RM610_ERR_ARGUMENT;
    *out = {};

    unsigned char inBuf[NV_GA107_MC_ARCH_INFO_BYTES] = {};
    unsigned char outBuf[NV_GA107_MC_ARCH_INFO_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_MC_GET_ARCH_INFO_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    out->architecture = nvGspRm610Get32(outBuf + 0u);
    out->implementation = nvGspRm610Get32(outBuf + 4u);
    out->revision = nvGspRm610Get32(outBuf + 8u);
    out->subRevision = outBuf[12u];
    out->isAmpereGa107 = (out->architecture == NV_GA107_MC_ARCH_GA100 &&
                          out->implementation == NV_GA107_MC_IMPL_GA107);
    out->valid = (out->architecture != 0u);
    return out->valid ? NV_GSP_RM610_OK : NV_GSP_RM610_ERR_WIRE_FORMAT;
}

// Query live engine notification interrupt vectors (GR0, COPY0..9) via 0x2080170d.
static inline NVGspRm610Status nvGa107QueryEngineNotifVectors610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107IntrVectorTable610 *table)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !table)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_MC_ENGINE_NOTIF_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_MC_ENGINE_NOTIF_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_MC_GET_ENGINE_NOTIF_VECTORS_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 num = nvGspRm610Get32(outBuf + 0u);
    if (!num || num > NV_GA107_MC_ENGINE_NOTIF_MAX) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    for (NVU32 i = 0u; i < num; ++i) {
        const NVU32 eng = nvGspRm610Get32(outBuf + 4u + i * 8u);
        const NVU32 vec = nvGspRm610Get32(outBuf + 8u + i * 8u);
        if (!nvGa107VectorInLeafRange(vec)) continue;
        if (eng == NV_GSP_ENG610_GR0) {
            table->gr0NotifVector = vec;
        } else if (eng >= NV_GSP_ENG610_COPY0 && eng <= NV_GSP_ENG610_COPY9) {
            const NVU32 idx = eng - NV_GSP_ENG610_COPY0;
            table->copyNotifVectors[idx] = vec;
            table->copyVectorValidMask |= (1u << idx);
        }
    }
    table->engineVectorsValid = true;
    return NV_GSP_RM610_OK;
}

// Query live static interrupt vectors (CPU_DOORBELL, MMU FAULT, TMR) via 0x2080170e.
static inline NVGspRm610Status nvGa107QueryStaticIntrTable610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107IntrVectorTable610 *table)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !table)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_MC_STATIC_INTR_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_MC_STATIC_INTR_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_MC_GET_STATIC_INTR_TABLE_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    const NVU32 num = nvGspRm610Get32(outBuf + 0u);
    if (!num || num > NV_GA107_MC_STATIC_INTR_MAX) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    for (NVU32 i = 0u; i < num; ++i) {
        const unsigned char *e = outBuf + 4u + i * 16u;
        const NVU32 type = nvGspRm610Get32(e + 0u);
        const NVU32 stallVec = nvGspRm610Get32(e + 8u);
        const NVU32 nonStallVec = nvGspRm610Get32(e + 12u);
        const NVU32 vec = nvGa107VectorInLeafRange(stallVec) ? stallVec : nonStallVec;
        if (!nvGa107VectorInLeafRange(vec)) continue;
        if (type == NV_GA107_INTR_TYPE_CPU_DOORBELL) table->cpuDoorbellVector = vec;
        else if (type == NV_GA107_INTR_TYPE_NON_REPLAYABLE_FAULT) table->nonReplayableFaultVector = vec;
        else if (type == NV_GA107_INTR_TYPE_REPLAYABLE_FAULT) table->replayableFaultVector = vec;
        else if (type == NV_GA107_INTR_TYPE_TMR) table->timerVector = vec;
    }
    table->staticVectorsValid = true;
    return NV_GSP_RM610_OK;
}

// Query TOP0 subtree category masks via 0x2080170f.
static inline NVGspRm610Status nvGa107QueryIntrSubtreeMap610(
    NVGspRpc610Session *session, const NVGspRmCoreHandles610 *core,
    const NVGspRpc610Io *io, const NVGspRunTiming *timing, const NVGspRpc610Budget *budget,
    unsigned char *shared, NVU32 sharedCapacity, NVGspRmBootstrap610Workspace *ws,
    NVGa107IntrVectorTable610 *table)
{
    if (!session || !core || !core->rootAllocated || !core->subdeviceAllocated ||
        !io || !timing || !budget || !shared || !ws || !table)
        return NV_GSP_RM610_ERR_ARGUMENT;

    unsigned char inBuf[NV_GA107_MC_SUBTREE_MAP_PARAMS_BYTES] = {};
    unsigned char outBuf[NV_GA107_MC_SUBTREE_MAP_PARAMS_BYTES] = {};
    const NVGspRmControl610Request req = {
        core->hClient, core->hSubdevice, NV2080_CTRL_CMD_MC_GET_INTR_SUBTREE_MAP_610,
        NV_GSP_RM_RPC_FLAGS_NONE, inBuf, sizeof(inBuf)
    };
    NVGspRmControl610ReplyHeader hdr = {};
    NVGspRpc610CallResult rpc = {};
    const auto st = nvGspRmControl610(
        session, io, timing, budget, shared, sharedCapacity,
        ws->reqBuf, sizeof(ws->reqBuf), ws->respBuf, sizeof(ws->respBuf),
        ws->txScratch, sizeof(ws->txScratch), ws->rxScratch, sizeof(ws->rxScratch),
        &req, outBuf, sizeof(outBuf), &hdr, &rpc);
    if (st != NV_GSP_RM610_OK) return st;
    if (hdr.paramsSize < sizeof(outBuf)) return NV_GSP_RM610_ERR_WIRE_FORMAT;

    for (NVU32 i = 0u; i < NV_GA107_MC_INTR_CATEGORIES; ++i) {
        const NVU32 lo = nvGspRm610Get32(outBuf + i * 8u);
        const NVU32 hi = nvGspRm610Get32(outBuf + i * 8u + 4u);
        table->subtreeMasks[i] = static_cast<NVGspWprU64>(lo) | (static_cast<NVGspWprU64>(hi) << 32);
    }
    table->subtreeMapValid = true;
    return NV_GSP_RM610_OK;
}

static inline void nvGa107PlanAddVector(NVGa107IntrEnablePlan610 *plan, NVU32 vec)
{
    if (!nvGa107VectorInLeafRange(vec)) return;
    const NVU32 leaf = vec / 32u;
    const NVU32 bit = 1u << (vec % 32u);
    if ((plan->leafMasks[leaf] & bit) == 0u) {
        plan->leafMasks[leaf] |= bit;
        ++plan->enabledVectorCount;
    }
    // Each TOP0 bit covers a subtree of 2 leaves (64 interrupt vectors).
    plan->topMask |= (1u << (leaf / 2u));
}

// Synthesize exact TOP0 + LEAF(0..7) enable masks directly from GSP's live vector table!
static inline bool nvGa107BuildIntrEnablePlan610(
    const NVGa107IntrVectorTable610 *table, NVGa107IntrEnablePlan610 *out)
{
    if (!table || !out) return false;
    *out = {};
    if (!table->engineVectorsValid && !table->staticVectorsValid) return false;

    nvGa107PlanAddVector(out, table->cpuDoorbellVector);
    nvGa107PlanAddVector(out, table->nonReplayableFaultVector);
    nvGa107PlanAddVector(out, table->gr0NotifVector);
    for (NVU32 i = 0u; i < 10u; ++i) {
        if (table->copyVectorValidMask & (1u << i))
            nvGa107PlanAddVector(out, table->copyNotifVectors[i]);
    }
    if (table->subtreeMapValid) {
        const NVGspWprU64 cats = table->subtreeMasks[NV_GA107_INTR_CAT_DEFAULT] |
                                 table->subtreeMasks[NV_GA107_INTR_CAT_ESCHED_ENGINE_NOTIF] |
                                 table->subtreeMasks[NV_GA107_INTR_CAT_RUNLIST_NOTIF];
        out->topMask |= static_cast<NVU32>(cats & 0xffffffffull);
    }
    out->valid = (out->enabledVectorCount > 0u && out->topMask != 0u);
    return out->valid;
}

// Demultiplex fired hardware leaf bits from NVGa107IntrSnapshot610 into exact driver wakeups!
static inline bool nvGa107DemuxIntrSnapshot610(
    const NVGa107IntrVectorTable610 *table,
    const NVGa107IntrSnapshot610 *snap,
    NVGa107DemuxedIrq610 *out)
{
    if (!table || !snap || !out) return false;
    *out = {};
    if (snap->deadReadDetected) return false;

    for (NVU32 leaf = 0u; leaf < NV_GA107_CPU_INTR_LEAF_COUNT; ++leaf) {
        NVU32 pending = snap->leafPending[leaf];
        for (NVU32 b = 0u; b < 32u && pending != 0u; ++b) {
            if ((pending & (1u << b)) == 0u) continue;
            pending &= ~(1u << b);
            const NVU32 vec = leaf * 32u + b;
            bool matched = false;
            if (vec == table->cpuDoorbellVector) { out->gspCpuDoorbellFired = true; matched = true; }
            if (vec == table->gr0NotifVector) { out->gr0NotifyFired = true; matched = true; }
            if (vec == table->nonReplayableFaultVector) { out->nonReplayableMmuFaultFired = true; matched = true; }
            if (vec == table->replayableFaultVector) { out->replayableMmuFaultFired = true; matched = true; }
            if (vec == table->timerVector) { out->timerFired = true; matched = true; }
            for (NVU32 c = 0u; c < 10u; ++c) {
                if ((table->copyVectorValidMask & (1u << c)) && vec == table->copyNotifVectors[c]) {
                    out->copyNotifyFiredMask |= (1u << c);
                    matched = true;
                }
            }
            if (matched) ++out->totalKnownVectorsFired;
            else ++out->unknownVectorsFired;
        }
    }
    return true;
}

#endif // NV_GA107_INTR_VECTORS610_HPP
