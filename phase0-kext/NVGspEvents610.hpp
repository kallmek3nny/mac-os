// SPDX-License-Identifier: MIT
// GA107 610.57.04 GSP Async Event Decoder & Health/Fault Tracker.
//
// Plugs directly into NVGspRpc610Io::dispatchEvent so unsolicited GSP events
// (POST_EVENT, RC_TRIGGERED, MMU_FAULT_QUEUED, OS_ERROR_LOG / Xid,
// GSP_LOCKDOWN_NOTICE, RECOVERY_ACTION, FORCED_DRIVER_SHUTDOWN, PMU_HALTED,
// TRIGGER_BUGCHECK, FECS_ERROR, UCODE_LIBOS_PRINT, GSP_POST_NOCAT_RECORD)
// arriving during RPC polling are decoded with Clang-verified 610.57.04 LP64
// offsets and tracked without heap allocation or direct MMIO.
//
// 610.57.04 source anchors (reference/open-gpu-kernel-modules):
//   inc/kernel/vgpu/rpc_global_enums.h:253-295:
//     GSP_INIT_DONE=0x1001, POST_EVENT=0x1003, RC_TRIGGERED=0x1004,
//     MMU_FAULT_QUEUED=0x1005, OS_ERROR_LOG=0x1006, UCODE_LIBOS_PRINT=0x100c,
//     GSP_LOCKDOWN_NOTICE=0x101c, GSP_POST_NOCAT_RECORD=0x1020,
//     FECS_ERROR=0x1021, RECOVERY_ACTION=0x1022, TRIGGER_BUGCHECK=0x1023,
//     FORCED_DRIVER_SHUTDOWN=0x1025, PMU_HALTED=0x1029.
//   Clang -target x86_64-pc-linux-gnu -Xclang -fdump-record-layouts on
//   src/nvidia/generated/g_rpc-structures.h:
//     rpc_post_event_v17_00:          sizeof=32, align=4;
//       hClient=+0, hEvent=+4, notifyIndex=+8, data=+12, info16=+16,
//       status=+20, eventDataSize=+24, bNotifyList=+28, eventData[]=+29.
//     rpc_rc_triggered_v17_02:        sizeof=48, align=4;
//       nv2080EngineType=+0, chid=+4, gfid=+8, exceptLevel=+12,
//       exceptType=+16, scope=+20, partitionAttributionId=+24,
//       mmuFaultAddrLo=+28, mmuFaultAddrHi=+32, mmuFaultType=+36,
//       bCallbackNeeded=+40, rcJournalBufferSize=+44, rcJournalBuffer[]=+48.
//     rpc_os_error_log_v17_00:        sizeof=272, align=4;
//       exceptType=+0, preemptiveRemovalPreviousXid=+4, runlistId=+8,
//       chid=+12, errString[256]=+16.
//     rpc_gsp_lockdown_notice_v17_00: sizeof=1, align=1; bLockdownEngaging=+0.
//     rpc_recovery_action_v28_01:     sizeof=8, align=4; type=+0, value=+4.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GSP_EVENTS610_HPP
#define NV_GSP_EVENTS610_HPP

#include "NVGspRpc610Session.hpp"

// rpc_global_enums.h:253-295.
#define NV_GSP_EVENT610_GSP_INIT_DONE               0x1001u
#define NV_GSP_EVENT610_POST_EVENT                  0x1003u
#define NV_GSP_EVENT610_RC_TRIGGERED                0x1004u
#define NV_GSP_EVENT610_MMU_FAULT_QUEUED            0x1005u
#define NV_GSP_EVENT610_OS_ERROR_LOG                0x1006u
#define NV_GSP_EVENT610_UCODE_LIBOS_PRINT           0x100cu
#define NV_GSP_EVENT610_GSP_LOCKDOWN_NOTICE         0x101cu
#define NV_GSP_EVENT610_GSP_POST_NOCAT_RECORD       0x1020u
#define NV_GSP_EVENT610_FECS_ERROR                  0x1021u
#define NV_GSP_EVENT610_RECOVERY_ACTION             0x1022u
#define NV_GSP_EVENT610_TRIGGER_BUGCHECK            0x1023u
#define NV_GSP_EVENT610_FORCED_DRIVER_SHUTDOWN      0x1025u
#define NV_GSP_EVENT610_PMU_HALTED                  0x1029u

// Clang LP64-verified minimum wire sizes.
#define NV_GSP_EVENT610_POST_EVENT_MIN_BYTES        29u
#define NV_GSP_EVENT610_RC_TRIGGERED_MIN_BYTES      48u
#define NV_GSP_EVENT610_OS_ERROR_LOG_BYTES          272u
#define NV_GSP_EVENT610_LOCKDOWN_NOTICE_BYTES       1u
#define NV_GSP_EVENT610_RECOVERY_ACTION_BYTES       8u

#define NV_GSP_EVENT610_POST_RING_CAPACITY          16u
#define NV_GSP_EVENT610_XID_TEXT_CAPACITY           256u

struct NVGspPostEvent610 {
    NVU32 hClient;
    NVU32 hEvent;
    NVU32 notifyIndex;
    NVU32 data;
    NVU32 info16;
    NVU32 status;
    NVU32 eventDataSize;
    bool bNotifyList;
};

struct NVGspRcTriggered610 {
    NVU32 nv2080EngineType;
    NVU32 chid;
    NVU32 gfid;
    NVU32 exceptLevel;
    NVU32 exceptType;
    NVU32 scope;
    NVU32 partitionAttributionId;
    NVGspWprU64 mmuFaultAddr;
    NVU32 mmuFaultType;
    bool bCallbackNeeded;
    NVU32 rcJournalBufferSize;
};

struct NVGspOsErrorLog610 {
    NVU32 exceptType;
    NVU32 preemptiveRemovalPreviousXid;
    NVU32 runlistId;
    NVU32 chid;
    char errString[NV_GSP_EVENT610_XID_TEXT_CAPACITY];
};

struct NVGspRecoveryAction610 {
    NVU32 type;
    bool value;
};

static inline NVU32 nvGspEvt610Get16(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8);
}

static inline NVU32 nvGspEvt610Get32(const unsigned char *p)
{
    return nvGspBootCompletionGet32(p);
}

static inline bool nvGspDecodePostEvent610(
    const unsigned char *payload, NVU32 payloadBytes, NVGspPostEvent610 *out)
{
    if (!payload || !out || payloadBytes < NV_GSP_EVENT610_POST_EVENT_MIN_BYTES) return false;
    const NVU32 extra = nvGspEvt610Get32(payload + 24u);
    if (extra > payloadBytes - NV_GSP_EVENT610_POST_EVENT_MIN_BYTES) return false;
    NVGspPostEvent610 ev = {};
    ev.hClient = nvGspEvt610Get32(payload + 0u);
    ev.hEvent = nvGspEvt610Get32(payload + 4u);
    ev.notifyIndex = nvGspEvt610Get32(payload + 8u);
    ev.data = nvGspEvt610Get32(payload + 12u);
    ev.info16 = nvGspEvt610Get16(payload + 16u);
    ev.status = nvGspEvt610Get32(payload + 20u);
    ev.eventDataSize = extra;
    ev.bNotifyList = payload[28u] != 0u;
    *out = ev;
    return true;
}

static inline bool nvGspDecodeRcTriggered610(
    const unsigned char *payload, NVU32 payloadBytes, NVGspRcTriggered610 *out)
{
    if (!payload || !out || payloadBytes < NV_GSP_EVENT610_RC_TRIGGERED_MIN_BYTES) return false;
    const NVU32 journalSize = nvGspEvt610Get32(payload + 44u);
    if (journalSize > payloadBytes - NV_GSP_EVENT610_RC_TRIGGERED_MIN_BYTES) return false;
    NVGspRcTriggered610 rc = {};
    rc.nv2080EngineType = nvGspEvt610Get32(payload + 0u);
    rc.chid = nvGspEvt610Get32(payload + 4u);
    rc.gfid = nvGspEvt610Get32(payload + 8u);
    rc.exceptLevel = nvGspEvt610Get32(payload + 12u);
    rc.exceptType = nvGspEvt610Get32(payload + 16u);
    rc.scope = nvGspEvt610Get32(payload + 20u);
    rc.partitionAttributionId = nvGspEvt610Get16(payload + 24u);
    const NVGspWprU64 lo = nvGspEvt610Get32(payload + 28u);
    const NVGspWprU64 hi = nvGspEvt610Get32(payload + 32u);
    rc.mmuFaultAddr = lo | (hi << 32);
    rc.mmuFaultType = nvGspEvt610Get32(payload + 36u);
    rc.bCallbackNeeded = payload[40u] != 0u;
    rc.rcJournalBufferSize = journalSize;
    *out = rc;
    return true;
}

static inline bool nvGspDecodeOsErrorLog610(
    const unsigned char *payload, NVU32 payloadBytes, NVGspOsErrorLog610 *out)
{
    if (!payload || !out || payloadBytes < NV_GSP_EVENT610_OS_ERROR_LOG_BYTES) return false;
    NVGspOsErrorLog610 log = {};
    log.exceptType = nvGspEvt610Get32(payload + 0u);
    log.preemptiveRemovalPreviousXid = nvGspEvt610Get32(payload + 4u);
    log.runlistId = nvGspEvt610Get32(payload + 8u);
    log.chid = nvGspEvt610Get32(payload + 12u);
    for (NVU32 i = 0u; i < NV_GSP_EVENT610_XID_TEXT_CAPACITY - 1u; ++i)
        log.errString[i] = static_cast<char>(payload[16u + i]);
    log.errString[NV_GSP_EVENT610_XID_TEXT_CAPACITY - 1u] = 0;
    *out = log;
    return true;
}

static inline bool nvGspDecodeLockdownNotice610(
    const unsigned char *payload, NVU32 payloadBytes, bool *engagingOut)
{
    if (!payload || !engagingOut || payloadBytes < NV_GSP_EVENT610_LOCKDOWN_NOTICE_BYTES) return false;
    *engagingOut = payload[0u] != 0u;
    return true;
}

static inline bool nvGspDecodeRecoveryAction610(
    const unsigned char *payload, NVU32 payloadBytes, NVGspRecoveryAction610 *out)
{
    if (!payload || !out || payloadBytes < NV_GSP_EVENT610_RECOVERY_ACTION_BYTES) return false;
    out->type = nvGspEvt610Get32(payload + 0u);
    out->value = payload[4u] != 0u;
    return true;
}

struct NVGspEventTracker610 {
    NVU32 totalEvents;
    NVU32 postEventCount;
    NVU32 postEventDropped;
    NVU32 rcTriggeredCount;
    NVU32 mmuFaultQueuedCount;
    NVU32 osErrorLogCount;
    NVU32 lockdownTransitionCount;
    NVU32 recoveryActionCount;
    NVU32 fecsErrorCount;
    NVU32 libosPrintCount;
    NVU32 nocatRecordCount;
    NVU32 unknownEventCount;
    NVU32 malformedEventCount;
    NVU32 lastEventFunction;

    bool lockdownEngaged;
    bool rcFaulted;
    bool mmuFaultObserved;
    bool recoveryActionRequired;
    bool fatalGspEventObserved;
    NVU32 fatalEventFunction;

    NVGspRcTriggered610 lastRc;
    NVGspOsErrorLog610 lastOsError;
    NVGspRecoveryAction610 lastRecoveryAction;

    // Bounded FIFO ring of decoded POST_EVENT notifications.
    NVGspPostEvent610 postRing[NV_GSP_EVENT610_POST_RING_CAPACITY];
    NVU32 postRingHead;
    NVU32 postRingCount;
};

static inline void nvGspEventTracker610Init(NVGspEventTracker610 *tracker)
{
    if (!tracker) return;
    *tracker = {};
}

static inline bool nvGspEventTracker610PopPostEvent(
    NVGspEventTracker610 *tracker, NVGspPostEvent610 *out)
{
    if (!tracker || !out || !tracker->postRingCount) return false;
    *out = tracker->postRing[tracker->postRingHead];
    tracker->postRingHead = (tracker->postRingHead + 1u) % NV_GSP_EVENT610_POST_RING_CAPACITY;
    --tracker->postRingCount;
    return true;
}

static inline bool nvGspEventTracker610SubmissionAllowed(const NVGspEventTracker610 *tracker)
{
    if (!tracker) return false;
    return !tracker->fatalGspEventObserved &&
           !tracker->rcFaulted &&
           !tracker->recoveryActionRequired &&
           !tracker->lockdownEngaged;
}

// Callback-compatible GSP async event handler: always returns 0 (matching
// OpenRM kernel_gsp.c:1603 — malformed/unknown events are recorded without
// breaking RPC transport unless a fatal GPU event sets fatalGspEventObserved).
static inline NVU32 nvGspEventTracker610Handle(
    NVGspEventTracker610 *tracker,
    const NVGspRpcResponsePlan *plan,
    const unsigned char *payload,
    NVU32 payloadBytes)
{
    if (!tracker || !plan) return 1u;
    ++tracker->totalEvents;
    tracker->lastEventFunction = plan->function;

    switch (plan->function) {
    case NV_GSP_EVENT610_POST_EVENT: {
        NVGspPostEvent610 ev = {};
        if (!nvGspDecodePostEvent610(payload, payloadBytes, &ev)) {
            ++tracker->malformedEventCount;
            break;
        }
        ++tracker->postEventCount;
        if (tracker->postRingCount < NV_GSP_EVENT610_POST_RING_CAPACITY) {
            const NVU32 tail = (tracker->postRingHead + tracker->postRingCount) %
                               NV_GSP_EVENT610_POST_RING_CAPACITY;
            tracker->postRing[tail] = ev;
            ++tracker->postRingCount;
        } else {
            ++tracker->postEventDropped;
        }
        break;
    }
    case NV_GSP_EVENT610_RC_TRIGGERED: {
        NVGspRcTriggered610 rc = {};
        if (!nvGspDecodeRcTriggered610(payload, payloadBytes, &rc)) {
            ++tracker->malformedEventCount;
            // Even a truncated RC_TRIGGERED signals an engine fault: fail closed!
            tracker->rcFaulted = true;
            break;
        }
        ++tracker->rcTriggeredCount;
        tracker->rcFaulted = true;
        tracker->lastRc = rc;
        break;
    }
    case NV_GSP_EVENT610_MMU_FAULT_QUEUED:
        ++tracker->mmuFaultQueuedCount;
        tracker->mmuFaultObserved = true;
        break;
    case NV_GSP_EVENT610_OS_ERROR_LOG: {
        NVGspOsErrorLog610 log = {};
        if (!nvGspDecodeOsErrorLog610(payload, payloadBytes, &log)) {
            ++tracker->malformedEventCount;
            break;
        }
        ++tracker->osErrorLogCount;
        tracker->lastOsError = log;
        break;
    }
    case NV_GSP_EVENT610_GSP_LOCKDOWN_NOTICE: {
        bool engaging = false;
        if (!nvGspDecodeLockdownNotice610(payload, payloadBytes, &engaging)) {
            ++tracker->malformedEventCount;
            break;
        }
        tracker->lockdownEngaged = engaging;
        ++tracker->lockdownTransitionCount;
        break;
    }
    case NV_GSP_EVENT610_RECOVERY_ACTION: {
        NVGspRecoveryAction610 act = {};
        if (!nvGspDecodeRecoveryAction610(payload, payloadBytes, &act)) {
            ++tracker->malformedEventCount;
            tracker->recoveryActionRequired = true;
            break;
        }
        ++tracker->recoveryActionCount;
        tracker->lastRecoveryAction = act;
        if (act.value) tracker->recoveryActionRequired = true;
        break;
    }
    case NV_GSP_EVENT610_FECS_ERROR:
        ++tracker->fecsErrorCount;
        tracker->rcFaulted = true;
        break;
    case NV_GSP_EVENT610_FORCED_DRIVER_SHUTDOWN:
    case NV_GSP_EVENT610_PMU_HALTED:
    case NV_GSP_EVENT610_TRIGGER_BUGCHECK:
        tracker->fatalGspEventObserved = true;
        tracker->fatalEventFunction = plan->function;
        break;
    case NV_GSP_EVENT610_UCODE_LIBOS_PRINT:
        ++tracker->libosPrintCount;
        break;
    case NV_GSP_EVENT610_GSP_POST_NOCAT_RECORD:
        ++tracker->nocatRecordCount;
        break;
    default:
        ++tracker->unknownEventCount;
        break;
    }
    return 0u;
}

#endif // NV_GSP_EVENTS610_HPP
