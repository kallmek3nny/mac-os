// SPDX-License-Identifier: MIT
// Post-GSP_INIT_DONE executable, callback-only 610.57.04 non-CC GA107 GSP-RM
// RPC transport session. No IOKit binding, allocation, or direct device access.
//
// 610.57.04 source anchors (reference/open-gpu-kernel-modules/src/nvidia):
//   inc/kernel/vgpu/rpc_global_enums.h:11,20,75,81,86,113:
//     SET_GUEST_SYSTEM_INFO (1), FREE (10), GET_GSP_STATIC_INFO (65),
//     CONTINUATION_RECORD (71), GSP_RM_CONTROL (76), GSP_RM_ALLOC (103).
//   src/kernel/rmapi/rpc_common.c:154-160:
//     header_version=0x03000000, signature='VRPC', rpc_result=0xffffffff,
//     rpc_result_private=0xffffffff on outgoing requests.
//   src/kernel/gpu/gsp/kernel_gsp.c:387-429:
//     sync RPC assigns sequence = pRpc->sequence++; async single-record uses 0;
//     command notification writes HEAD(0) = 0 (NV_GSP_QUEUE_HEAD_BASE).
//   src/kernel/gpu/gsp/kernel_gsp.c:1803-1883,2848-2995:
//     full fence -> receive -> match (expectedFunc, expectedSequence) ->
//     else process async event -> dump logs / health check -> 1.5x timeout.
//   src/kernel/vgpu/rpc.c:1836-2258,9669-9707:
//     _issueRpcAndWait, _issueRpcLarge (CONTINUATION_RECORD sequential TX/RX
//     reassembly, draining continuation replies before checking rpc_result),
//     and rpcGetGspStaticInfo_v14_00.
//   src/kernel/gpu/gsp/message_queue_cpu.c:500-620,680-800:
//     16-byte outer {MCTP, NVDM, XOR checksum(align8), txSeqNum++}, 1s per-
//     element TX free-space polling, modulo wrap copy, store fence, writePtr
//     publish, and strict rxSeqNum checking.
//   src/libraries/msgq/msgq.c:407-420,470-565:
//     SWAP_RX places peer's RX readPtr for our TX queue at statusQueueOffset +
//     peer rxHdrOff; txFree = (txReadPtr + txMessageCount - txWritePtr - 1) %
//     txMessageCount; our RX readPtr lives at commandQueueOffset + 4096.
//
// Conservative policy: unlike OpenRM's corrupt-record recovery, any framing,
// checksum, transport-sequence, pointer-bounds, unexpected non-event reply,
// short-IO, clock, or health failure stops immediately, marks the session
// faulted, and refuses further calls on that link. A matched non-zero
// rpc_result (after draining any continuation records) reports an RM error
// without poisoning the healthy queue transport.

#ifndef NV_GSP_RPC610_SESSION_HPP
#define NV_GSP_RPC610_SESSION_HPP

#include "NVGspBootCompletionRunner.hpp"

// rpc_global_enums.h:11,20,75,81,86,113.
#define NV_GSP_RPC610_FN_SET_GUEST_SYSTEM_INFO    1u
#define NV_GSP_RPC610_FN_FREE                     10u
#define NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO      65u
#define NV_GSP_RPC610_FN_CONTINUATION_RECORD      71u
#define NV_GSP_RPC610_FN_GSP_RM_CONTROL           76u
#define NV_GSP_RPC610_FN_GSP_RM_ALLOC             103u
#define NV_GSP_RPC610_EVENT_FIRST                 0x1000u

// 610 non-CC record capacity: 65536 - 16 = 65520 RPC bytes; 65520 - 32 = 65488 payload bytes.
#define NV_GSP_RPC610_MAX_RPC_BYTES               (NV_GSP_QUEUE_ELEMENT_MAX_BYTES - NV_GSP_COMPLETION_OUTER_BYTES)
#define NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES    (NV_GSP_RPC610_MAX_RPC_BYTES - NV_GSP_RPC_HEADER_BYTES)
#define NV_GSP_RPC610_TX_SPACE_TIMEOUT_US         1000000u
#define NV_GSP_RPC610_MAX_TOTAL_PAYLOAD_BYTES     (1024u * 1024u)

enum NVGspRpc610Status {
    NV_GSP_RPC610_NOT_ATTEMPTED,
    NV_GSP_RPC610_OK,
    NV_GSP_RPC610_DISABLED,
    NV_GSP_RPC610_ERR_INPUT,
    NV_GSP_RPC610_ERR_COMPLETION,
    NV_GSP_RPC610_ERR_LAYOUT,
    NV_GSP_RPC610_ERR_SESSION_INACTIVE,
    NV_GSP_RPC610_ERR_FAULTED,
    NV_GSP_RPC610_ERR_CALLBACK,
    NV_GSP_RPC610_ERR_BUDGET,
    NV_GSP_RPC610_ERR_CAPACITY,
    NV_GSP_RPC610_ERR_ALIAS,
    NV_GSP_RPC610_ERR_REQUEST,
    NV_GSP_RPC610_ERR_IO,
    NV_GSP_RPC610_ERR_SHORT_IO,
    NV_GSP_RPC610_ERR_CLOCK,
    NV_GSP_RPC610_ERR_ADDRESS,
    NV_GSP_RPC610_ERR_TX_POINTER,
    NV_GSP_RPC610_ERR_TX_FULL_TIMEOUT,
    NV_GSP_RPC610_ERR_RX_POINTER,
    NV_GSP_RPC610_ERR_RX_TIMEOUT,
    NV_GSP_RPC610_ERR_ITERATIONS,
    NV_GSP_RPC610_ERR_HEALTH,
    NV_GSP_RPC610_ERR_RECORD,
    NV_GSP_RPC610_ERR_CHECKSUM,
    NV_GSP_RPC610_ERR_TRANSPORT_SEQUENCE,
    NV_GSP_RPC610_ERR_UNEXPECTED_REPLY,
    NV_GSP_RPC610_ERR_DISPATCH,
    NV_GSP_RPC610_ERR_RPC_RESULT,
    NV_GSP_RPC610_ERR_RESPONSE_CAPACITY
};

enum NVGspRpc610Stage {
    NV_GSP_RPC610_STAGE_PREFLIGHT,
    NV_GSP_RPC610_STAGE_TX_WAIT_SPACE,
    NV_GSP_RPC610_STAGE_TX_SEND,
    NV_GSP_RPC610_STAGE_RX_WAIT,
    NV_GSP_RPC610_STAGE_RX_CONTINUATION,
    NV_GSP_RPC610_STAGE_END
};

enum NVGspRpc610IoKind {
    NV_GSP_RPC610_IO_NONE,
    NV_GSP_RPC610_IO_WRITE32,
    NV_GSP_RPC610_IO_READ_QUEUE,
    NV_GSP_RPC610_IO_WRITE_QUEUE,
    NV_GSP_RPC610_IO_FENCE,
    NV_GSP_RPC610_IO_DISPATCH,
    NV_GSP_RPC610_IO_SERVICE
};

struct NVGspRpc610Session {
    NVGspQueuePlan layout;
    NVU32 txMessageCount;
    NVU32 txEntryOffset;
    NVU32 txWritePtr;
    NVU32 txReadPtrCached;
    NVU32 nextTxTransportSequence;
    NVU32 rxMessageCount;
    NVU32 rxHeaderOffset;
    NVU32 rxEntryOffset;
    NVU32 rxReadPtr;
    NVU32 nextRxTransportSequence;
    NVU32 nextRpcSequence;
    NVGspWprU64 lastClockSample;
    bool d3Hot;
    bool active;
    bool faulted;
    bool quarantineQueue;
};

struct NVGspRpc610Io {
    NVU32 (*write32)(void *, NVU32, NVU32);
    NVU32 (*readQueue)(void *, const unsigned char *, NVU32, unsigned char *, NVU32, NVU32 *);
    NVU32 (*writeQueue)(void *, unsigned char *, NVU32, const unsigned char *, NVU32, NVU32 *);
    NVU32 (*fence)(void *, NVGspBootCompletionFence);
    NVU32 (*dispatchEvent)(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32);
    NVU32 (*service)(void *, NVGspBootCompletionHealth *);
    void *ctx;
    bool allowWrites;
};

struct NVGspRpc610Budget {
    NVU32 pollIntervalUs;
    NVU32 maxTxWaitAttempts;
    NVU32 maxReceiveAttempts;
    NVU32 defaultRpcTimeoutUs;
    NVGspWprU64 maxElapsedUs;
};

struct NVGspRpc610Request {
    NVU32 function;
    const unsigned char *payload;
    NVU32 payloadBytes;
    bool waitForResponse;
    bool bidirectionalContinuation;
};

struct NVGspRpc610CallResult {
    NVGspRpc610Status status;
    NVGspRpc610Stage stage;
    NVGspRpc610IoKind lastIo;
    NVU32 nativeStatus;
    NVU32 lastOffset;
    NVU32 requestedBytes;
    NVU32 transferredBytes;
    NVU32 lastValue;
    NVGspWprU64 write32Calls;
    NVGspWprU64 readQueueCalls;
    NVGspWprU64 writeQueueCalls;
    NVGspWprU64 fenceCalls;
    NVGspWprU64 dispatchCalls;
    NVGspWprU64 serviceCalls;
    NVGspWprU64 clockCalls;
    NVGspWprU64 delayCalls;
    NVGspWprU64 lastClockSample;
    NVGspWprU64 elapsedUs;
    NVGspWprU64 waitElapsedUs;
    NVGspBootPrefixClockIssue clockIssue;
    NVU32 firstRpcSequence;
    NVU32 txRecordsPlanned;
    NVU32 txRecordsSent;
    NVU32 txElementsWritten;
    NVU32 txWaitAttempts;
    NVU32 rxReceiveAttempts;
    NVU32 rxRecordsObserved;
    NVU32 rxRecordsConsumed;
    NVU32 rxAsyncDispatched;
    NVU32 rxContinuationRecords;
    NVU32 rxPartialRecords;
    NVU32 rpcResult;
    NVU32 rpcResultPrivate;
    NVU32 responseBytes;
    NVU32 responseCopiedBytes;
    NVGspRpcResponsePlan lastResponse;
    bool responseObserved;
    bool sessionPoisoned;
};

static inline const char *nvGspRpc610StatusName(NVGspRpc610Status status)
{
    switch (status) {
    case NV_GSP_RPC610_NOT_ATTEMPTED:          return "not-attempted";
    case NV_GSP_RPC610_OK:                     return "ok";
    case NV_GSP_RPC610_DISABLED:               return "writes-disabled";
    case NV_GSP_RPC610_ERR_INPUT:              return "null-input";
    case NV_GSP_RPC610_ERR_COMPLETION:         return "completion-incomplete";
    case NV_GSP_RPC610_ERR_LAYOUT:             return "queue-layout";
    case NV_GSP_RPC610_ERR_SESSION_INACTIVE:   return "session-inactive";
    case NV_GSP_RPC610_ERR_FAULTED:            return "session-faulted";
    case NV_GSP_RPC610_ERR_CALLBACK:           return "missing-callback";
    case NV_GSP_RPC610_ERR_BUDGET:             return "budget";
    case NV_GSP_RPC610_ERR_CAPACITY:           return "capacity";
    case NV_GSP_RPC610_ERR_ALIAS:              return "alias";
    case NV_GSP_RPC610_ERR_REQUEST:            return "request";
    case NV_GSP_RPC610_ERR_IO:                 return "io";
    case NV_GSP_RPC610_ERR_SHORT_IO:           return "partial-io";
    case NV_GSP_RPC610_ERR_CLOCK:              return "clock-or-deadline";
    case NV_GSP_RPC610_ERR_ADDRESS:            return "address";
    case NV_GSP_RPC610_ERR_TX_POINTER:         return "tx-pointer";
    case NV_GSP_RPC610_ERR_TX_FULL_TIMEOUT:    return "tx-full-timeout";
    case NV_GSP_RPC610_ERR_RX_POINTER:         return "rx-pointer";
    case NV_GSP_RPC610_ERR_RX_TIMEOUT:         return "rx-timeout";
    case NV_GSP_RPC610_ERR_ITERATIONS:         return "iteration-limit";
    case NV_GSP_RPC610_ERR_HEALTH:             return "health-not-proven";
    case NV_GSP_RPC610_ERR_RECORD:             return "invalid-record";
    case NV_GSP_RPC610_ERR_CHECKSUM:           return "checksum";
    case NV_GSP_RPC610_ERR_TRANSPORT_SEQUENCE: return "transport-sequence";
    case NV_GSP_RPC610_ERR_UNEXPECTED_REPLY:   return "unexpected-reply";
    case NV_GSP_RPC610_ERR_DISPATCH:           return "event-dispatch";
    case NV_GSP_RPC610_ERR_RPC_RESULT:         return "rpc-error-result";
    case NV_GSP_RPC610_ERR_RESPONSE_CAPACITY:  return "response-capacity";
    default:                                   return "unknown";
    }
}

static inline bool nvGspRpc610SessionGeometryValid(const NVGspRpc610Session &s)
{
    if (!nvGspQueuePlan610Valid(s.layout)) return false;
    NVGspMsgqTxHeaderPlan tx = {};
    if (nvGspBuildMsgqTxHeader(s.layout.commandQueueBytes, &tx) != NV_GSP_QUEUE_TX_OK)
        return false;
    if (s.txMessageCount != tx.messageCount || s.txEntryOffset != tx.entryOffset ||
        s.txMessageCount < 2u || s.txWritePtr >= s.txMessageCount ||
        s.txReadPtrCached >= s.txMessageCount)
        return false;
    if (s.rxMessageCount < 2u || s.rxReadPtr >= s.rxMessageCount ||
        s.rxHeaderOffset < NV_GSP_MSGQ_TX_HEADER_BYTES || (s.rxHeaderOffset & 3u) ||
        (s.rxEntryOffset & 3u) || s.rxEntryOffset < s.rxHeaderOffset + 4u ||
        s.rxEntryOffset > s.layout.statusQueueBytes ||
        (s.layout.statusQueueBytes - s.rxEntryOffset) / NV_GSP_MSGQ_ENTRY_BYTES != s.rxMessageCount)
        return false;
    return true;
}

// Initialize a live 610 RPC session ONLY from a completed bootstrap tail that
// actually observed, validated, and consumed GSP_INIT_DONE. On refusal *out is
// left untouched.
static inline NVGspRpc610Status nvGspRpc610InitFromCompletion(
    const NVGspQueuePlan *layout,
    const NVGspBootCompletionResult *completion,
    NVGspRpc610Session *out)
{
    if (!layout || !completion || !out) return NV_GSP_RPC610_ERR_INPUT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), layout, sizeof(*layout)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), completion, sizeof(*completion)))
        return NV_GSP_RPC610_ERR_ALIAS;
    if (!nvGspQueuePlan610Valid(*layout)) return NV_GSP_RPC610_ERR_LAYOUT;
    if (completion->status != NV_GSP_COMPLETION_OBSERVED_INIT_DONE ||
        completion->stage != NV_GSP_COMPLETION_END ||
        !completion->statusLinked || !completion->initDoneObserved ||
        !completion->initDoneSuccessful || !completion->initDoneConsumed ||
        completion->quarantineQueue || completion->quarantinePayloadResources ||
        completion->clockIssue != NV_GSP_PREFIX_CLOCK_NONE ||
        !completion->clockCalls || !completion->sentRpcCount)
        return NV_GSP_RPC610_ERR_COMPLETION;

    NVGspMsgqTxHeaderPlan tx = {};
    if (nvGspBuildMsgqTxHeader(layout->commandQueueBytes, &tx) != NV_GSP_QUEUE_TX_OK)
        return NV_GSP_RPC610_ERR_LAYOUT;

    NVGspRpc610Session staged = {};
    staged.layout = *layout;
    staged.txMessageCount = tx.messageCount;
    staged.txEntryOffset = tx.entryOffset;
    staged.txWritePtr = completion->txWritePtr;
    staged.txReadPtrCached = 0u;
    staged.nextTxTransportSequence = completion->nextTxTransportSequence;
    staged.rxMessageCount = completion->rxMessageCount;
    staged.rxHeaderOffset = completion->rxHeaderOffset;
    staged.rxEntryOffset = completion->rxEntryOffset;
    staged.rxReadPtr = completion->rxReadPtr;
    staged.nextRxTransportSequence = completion->nextRxTransportSequence;
    // Boot init RPCs were async (sequence 0) and did not advance pRpc->sequence.
    staged.nextRpcSequence = 0u;
    staged.lastClockSample = completion->lastClockSample;
    staged.d3Hot = completion->d3Hot;
    staged.active = true;
    staged.faulted = false;
    staged.quarantineQueue = false;
    if (!nvGspRpc610SessionGeometryValid(staged))
        return NV_GSP_RPC610_ERR_LAYOUT;
    *out = staged;
    return NV_GSP_RPC610_OK;
}

static inline NVU32 nvGspRpc610RecordCount(NVU32 payloadBytes)
{
    if (payloadBytes <= NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES) return 1u;
    return 1u + (payloadBytes - 1u) / NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES;
}

static inline NVU32 nvGspRpc610TxFreeSlots(NVU32 txReadPtr, NVU32 txWritePtr, NVU32 txMessageCount)
{
    NVU32 freeSlots = txReadPtr + txMessageCount - txWritePtr - 1u;
    if (freeSlots >= txMessageCount) freeSlots -= txMessageCount;
    return freeSlots;
}

struct NVGspRpc610Context {
    NVGspRpc610Session &session;
    const NVGspRpc610Io &io;
    const NVGspRpc610Budget &budget;
    unsigned char *shared;
    NVU32 sharedCapacity;
    unsigned char *txScratch;
    NVU32 txCapacity;
    unsigned char *rxScratch;
    NVU32 rxCapacity;
    NVGspRpc610CallResult &result;
    NVGspBootPrefixClock clock;
};

static inline bool nvGspRpc610Fail(NVGspRpc610Context &c, NVGspRpc610Status status, bool poison)
{
    if (c.result.status == NV_GSP_RPC610_NOT_ATTEMPTED) c.result.status = status;
    if (poison) {
        c.session.faulted = true;
        c.session.quarantineQueue = true;
        c.result.sessionPoisoned = true;
    }
    return false;
}

static inline bool nvGspRpc610Tick(NVGspRpc610Context &c)
{
    NVGspWprU64 now = 0;
    if (!nvGspBootPrefixNow(&c.clock, &now))
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_CLOCK, true);
    return true;
}

static inline bool nvGspRpc610BeginIo(NVGspRpc610Context &c, NVGspRpc610IoKind kind,
                                      NVU32 offset = 0u, NVU32 bytes = 0u)
{
    if (c.result.status != NV_GSP_RPC610_NOT_ATTEMPTED || !nvGspRpc610Tick(c)) return false;
    c.result.lastIo = kind;
    c.result.lastOffset = offset;
    c.result.requestedBytes = bytes;
    c.result.transferredBytes = 0u;
    c.result.nativeStatus = 0u;
    return true;
}

static inline bool nvGspRpc610EndIo(NVGspRpc610Context &c, NVU32 nativeStatus,
                                    NVGspRpc610Status failure = NV_GSP_RPC610_ERR_IO)
{
    c.result.nativeStatus = nativeStatus;
    if (nativeStatus) return nvGspRpc610Fail(c, failure, true);
    return nvGspRpc610Tick(c);
}

static inline bool nvGspRpc610FenceIo(NVGspRpc610Context &c, NVGspBootCompletionFence kind)
{
    if (!nvGspRpc610BeginIo(c, NV_GSP_RPC610_IO_FENCE, (NVU32)kind)) return false;
    ++c.result.fenceCalls;
    return nvGspRpc610EndIo(c, c.io.fence(c.io.ctx, kind));
}

// Single audited shared-queue IO boundary.
static inline bool nvGspRpc610QueueIo(NVGspRpc610Context &c, bool write,
                                      NVU32 offset, unsigned char *bytes, NVU32 count)
{
    if (!bytes || !count || offset > c.session.layout.sharedBytes ||
        count > c.session.layout.sharedBytes - offset)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_ADDRESS, true);
    if (write && !c.io.allowWrites)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);
    if (!nvGspRpc610BeginIo(c, write ? NV_GSP_RPC610_IO_WRITE_QUEUE : NV_GSP_RPC610_IO_READ_QUEUE,
                            offset, count))
        return false;
    NVU32 transferred = 0u;
    NVU32 status = 0u;
    if (write) {
        ++c.result.writeQueueCalls;
        status = c.io.writeQueue(c.io.ctx, c.shared, offset, bytes, count, &transferred);
    } else {
        for (NVU32 i = 0u; i < count; ++i) bytes[i] = 0xffu;
        ++c.result.readQueueCalls;
        status = c.io.readQueue(c.io.ctx, c.shared, offset, bytes, count, &transferred);
    }
    c.result.transferredBytes = transferred;
    c.result.nativeStatus = status;
    if (status) return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_IO, true);
    if (transferred != count) return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_SHORT_IO, true);
    return nvGspRpc610Tick(c);
}

static inline bool nvGspRpc610SharedWord(NVGspRpc610Context &c, bool write,
                                         NVU32 offset, NVU32 &value)
{
    unsigned char raw[4];
    nvGspBootCompletionPut32(raw, value);
    if (!nvGspRpc610QueueIo(c, write, offset, raw, sizeof(raw))) return false;
    if (!write) value = nvGspBootCompletionGet32(raw);
    c.result.lastValue = value;
    return true;
}

// Single audited MMIO doorbell boundary: ONLY NV_GSP_QUEUE_HEAD_BASE = 0.
static inline bool nvGspRpc610Doorbell(NVGspRpc610Context &c)
{
    const NVU32 reg = NV_GSP_QUEUE_HEAD_BASE;
    const NVU32 value = 0u;
    if (!nvIsInGspAperture(reg) || (reg & 3u) != 0u)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_ADDRESS, true);
    if (!c.io.allowWrites)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_DISABLED, false);
    if (!nvGspRpc610BeginIo(c, NV_GSP_RPC610_IO_WRITE32, reg, 4u)) return false;
    ++c.result.write32Calls;
    c.result.lastValue = value;
    return nvGspRpc610EndIo(c, c.io.write32(c.io.ctx, reg, value));
}

static inline bool nvGspRpc610Service(NVGspRpc610Context &c)
{
    if (!nvGspRpc610BeginIo(c, NV_GSP_RPC610_IO_SERVICE)) return false;
    NVGspBootCompletionHealth health = NV_GSP_COMPLETION_HEALTH_UNAVAILABLE;
    ++c.result.serviceCalls;
    if (!nvGspRpc610EndIo(c, c.io.service(c.io.ctx, &health))) return false;
    if (health != NV_GSP_COMPLETION_HEALTHY)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_HEALTH, true);
    return true;
}

static inline bool nvGspRpc610Delay(NVGspRpc610Context &c, NVU32 us)
{
    if (!nvGspRpc610Tick(c)) return false;
    ++c.result.delayCalls;
    nvGspBootPrefixDelay(&c.clock, us);
    return nvGspRpc610Tick(c);
}

// Wait until at least `neededElements` slots are free in our TX command queue.
// Under SWAP_RX, GSP publishes its readPtr for our TX queue at
// statusQueueOffset + session.rxHeaderOffset (msgq.c:407,419,470-499).
static inline bool nvGspRpc610WaitTxSpace(NVGspRpc610Context &c, NVU32 neededElements)
{
    auto &s = c.session;
    if (neededElements >= s.txMessageCount)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_CAPACITY, false);
    if (nvGspRpc610TxFreeSlots(s.txReadPtrCached, s.txWritePtr, s.txMessageCount) >= neededElements)
        return true;

    c.result.stage = NV_GSP_RPC610_STAGE_TX_WAIT_SPACE;
    if (!nvGspRpc610Tick(c)) return false;
    const NVGspWprU64 start = c.clock.last;
    for (NVU32 attempt = 0u; attempt < c.budget.maxTxWaitAttempts; ++attempt) {
        ++c.result.txWaitAttempts;
        if (!nvGspRpc610FenceIo(c, NV_GSP_COMPLETION_FENCE_FULL)) return false;
        NVU32 readPtr = ~0u;
        if (!nvGspRpc610SharedWord(c, false, s.layout.statusQueueOffset + s.rxHeaderOffset, readPtr))
            return false;
        if (readPtr >= s.txMessageCount)
            return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_TX_POINTER, true);
        s.txReadPtrCached = readPtr;
        c.result.waitElapsedUs = c.clock.last - start;
        if (nvGspRpc610TxFreeSlots(readPtr, s.txWritePtr, s.txMessageCount) >= neededElements)
            return true;
        if (!nvGspRpc610Service(c)) return false;
        c.result.waitElapsedUs = c.clock.last - start;
        if (c.result.waitElapsedUs >= NV_GSP_RPC610_TX_SPACE_TIMEOUT_US)
            return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_TX_FULL_TIMEOUT, true);
        if (attempt + 1u == c.budget.maxTxWaitAttempts) break;
        const NVU32 remaining = NV_GSP_RPC610_TX_SPACE_TIMEOUT_US - (NVU32)c.result.waitElapsedUs;
        if (!nvGspRpc610Delay(c, remaining < c.budget.pollIntervalUs ? remaining : c.budget.pollIntervalUs))
            return false;
    }
    return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_ITERATIONS, true);
}

static inline bool nvGspRpc610SendRecord(NVGspRpc610Context &c, NVU32 function,
                                         NVU32 rpcSequence, const unsigned char *payload,
                                         NVU32 payloadBytes)
{
    auto &s = c.session;
    if (payloadBytes > NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_REQUEST, false);
    const NVU32 rpcBytes = NV_GSP_RPC_HEADER_BYTES + payloadBytes;
    const NVU32 recordBytes = NV_GSP_COMPLETION_OUTER_BYTES + rpcBytes;
    const NVU32 elements = (recordBytes + NV_GSP_MSGQ_ENTRY_BYTES - 1u) / NV_GSP_MSGQ_ENTRY_BYTES;
    const NVU32 copyBytes = elements * NV_GSP_MSGQ_ENTRY_BYTES;
    if (copyBytes > c.txCapacity || elements >= s.txMessageCount)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_CAPACITY, false);

    if (!nvGspRpc610WaitTxSpace(c, elements)) return false;

    c.result.stage = NV_GSP_RPC610_STAGE_TX_SEND;
    unsigned char *raw = c.txScratch;
    for (NVU32 i = 0u; i < copyBytes; ++i) raw[i] = 0u;
    nvGspBootCompletionPut32(raw + 0u, NV_GSP_RPC_MCTP_SINGLE_HEADER);
    nvGspBootCompletionPut32(raw + 4u, NV_GSP_RPC_NVDM_VENDOR_HEADER_RM_RPC);
    nvGspBootCompletionPut32(raw + 8u, 0u);
    nvGspBootCompletionPut32(raw + 12u, s.nextTxTransportSequence);
    nvGspBootCompletionPut32(raw + 16u, NV_GSP_RPC_HEADER_VERSION);
    nvGspBootCompletionPut32(raw + 20u, NV_GSP_RPC_SIGNATURE_VALID);
    nvGspBootCompletionPut32(raw + 24u, rpcBytes);
    nvGspBootCompletionPut32(raw + 28u, function);
    nvGspBootCompletionPut32(raw + 32u, NV_GSP_RPC_RESULT_PENDING);
    nvGspBootCompletionPut32(raw + 36u, NV_GSP_RPC_RESULT_PENDING);
    nvGspBootCompletionPut32(raw + 40u, rpcSequence);
    nvGspBootCompletionPut32(raw + 44u, 0u);
    for (NVU32 i = 0u; i < payloadBytes; ++i)
        raw[NV_GSP_COMPLETION_PREFIX_BYTES + i] = payload[i];
    nvGspBootCompletionPut32(raw + 8u, nvGspBootCompletionChecksum(raw, recordBytes));

    for (NVU32 i = 0u; i < elements; ++i) {
        const NVU32 slot = (s.txWritePtr + i) % s.txMessageCount;
        const NVU32 offset = s.layout.commandQueueOffset + s.txEntryOffset + slot * NV_GSP_MSGQ_ENTRY_BYTES;
        if (!nvGspRpc610QueueIo(c, true, offset, raw + i * NV_GSP_MSGQ_ENTRY_BYTES, NV_GSP_MSGQ_ENTRY_BYTES))
            return false;
        ++c.result.txElementsWritten;
    }
    if (!nvGspRpc610FenceIo(c, NV_GSP_COMPLETION_FENCE_STORE)) return false;
    NVU32 nextWritePtr = (s.txWritePtr + elements) % s.txMessageCount;
    if (!nvGspRpc610SharedWord(c, true, s.layout.commandQueueOffset + 16u, nextWritePtr))
        return false;
    s.txWritePtr = nextWritePtr;
    ++s.nextTxTransportSequence;
    if (!nvGspRpc610Doorbell(c)) return false;
    ++c.result.txRecordsSent;
    return true;
}

static inline bool nvGspRpc610ValidateReceivedRecord(NVGspRpc610Context &c, NVU32 recordBytes,
                                                     NVU32 expectedFunction, NVU32 expectedSequence,
                                                     NVGspRpcResponsePlan &plan)
{
    const unsigned char *raw = c.rxScratch;
    if (recordBytes < NV_GSP_COMPLETION_PREFIX_BYTES || recordBytes > NV_GSP_QUEUE_ELEMENT_MAX_BYTES)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RECORD, true);
    if (nvGspBootCompletionChecksum(raw, recordBytes) != 0u)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_CHECKSUM, true);
    const NVU32 mctp = nvGspBootCompletionGet32(raw + 0u);
    const NVU32 nvdm = nvGspBootCompletionGet32(raw + 4u);
    const NVU32 transportSeq = nvGspBootCompletionGet32(raw + 12u);
    if (mctp != NV_GSP_RPC_MCTP_SINGLE_HEADER || nvdm != NV_GSP_RPC_NVDM_VENDOR_HEADER_RM_RPC)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RECORD, true);
    if (transportSeq != c.session.nextRxTransportSequence)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_TRANSPORT_SEQUENCE, true);

    const NVU32 version = nvGspBootCompletionGet32(raw + 16u);
    const NVU32 signature = nvGspBootCompletionGet32(raw + 20u);
    const NVU32 rpcBytes = nvGspBootCompletionGet32(raw + 24u);
    const NVU32 function = nvGspBootCompletionGet32(raw + 28u);
    const NVU32 rpcResult = nvGspBootCompletionGet32(raw + 32u);
    const NVU32 rpcResultPrivate = nvGspBootCompletionGet32(raw + 36u);
    const NVU32 rpcSequence = nvGspBootCompletionGet32(raw + 40u);
    if (version != NV_GSP_RPC_HEADER_VERSION || signature != NV_GSP_RPC_SIGNATURE_VALID ||
        rpcBytes != recordBytes - NV_GSP_COMPLETION_OUTER_BYTES ||
        rpcResult == NV_GSP_RPC_RESULT_PENDING)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RECORD, true);

    NVGspRpcResponsePlan staged = {};
    staged.recordBytes = recordBytes;
    staged.rpcBytes = rpcBytes;
    staged.function = function;
    staged.rpcResult = rpcResult;
    staged.rpcResultPrivate = rpcResultPrivate;
    staged.sequence = rpcSequence;
    staged.fullFenceBeforeReceive = true;
    staged.structurallyValid = true;
    staged.matchesExpected = (function == expectedFunction && rpcSequence == expectedSequence);
    staged.asyncEvent = !staged.matchesExpected && (function >= NV_GSP_RPC610_EVENT_FIRST);
    staged.rpcSucceeded = staged.matchesExpected && (rpcResult == 0u);
    plan = staged;
    c.result.lastResponse = staged;
    ++c.result.rxRecordsObserved;

    if (!staged.matchesExpected && !staged.asyncEvent)
        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_UNEXPECTED_REPLY, true);
    return true;
}

// Wait for one expected reply record `(expectedFunction, expectedSequence)`,
// transparently consuming and dispatching interleaved async events (>= 0x1000).
static inline bool nvGspRpc610ReceiveExpected(NVGspRpc610Context &c, NVU32 expectedFunction,
                                              NVU32 expectedSequence, NVGspRpcResponsePlan &matched,
                                              NVU32 &payloadBytesOut)
{
    auto &s = c.session;
    if (!nvGspRpc610Tick(c)) return false;
    const NVGspWprU64 start = c.clock.last;
    const NVU32 timeoutUs = c.budget.defaultRpcTimeoutUs + c.budget.defaultRpcTimeoutUs / 2u;

    for (NVU32 attempt = 0u; attempt < c.budget.maxReceiveAttempts; ++attempt) {
        ++c.result.rxReceiveAttempts;
        c.result.waitElapsedUs = c.clock.last - start;
        if (!nvGspRpc610FenceIo(c, NV_GSP_COMPLETION_FENCE_FULL)) return false;
        NVU32 head = ~0u;
        if (!nvGspRpc610SharedWord(c, false, s.layout.statusQueueOffset + 16u, head))
            return false;
        if (head >= s.rxMessageCount)
            return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RX_POINTER, true);
        const NVU32 available = (head + s.rxMessageCount - s.rxReadPtr) % s.rxMessageCount;
        if (available) {
            const NVU32 firstOffset = s.layout.statusQueueOffset + s.rxEntryOffset +
                                      s.rxReadPtr * NV_GSP_MSGQ_ENTRY_BYTES;
            if (!nvGspRpc610QueueIo(c, false, firstOffset, c.rxScratch, NV_GSP_MSGQ_ENTRY_BYTES))
                return false;
            const NVU32 rpcBytes = nvGspBootCompletionGet32(c.rxScratch + NV_GSP_COMPLETION_OUTER_BYTES + 8u);
            if (rpcBytes < NV_GSP_RPC_HEADER_BYTES || rpcBytes > NV_GSP_RPC610_MAX_RPC_BYTES)
                return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RECORD, true);
            const NVU32 recordBytes = NV_GSP_COMPLETION_OUTER_BYTES + rpcBytes;
            const NVU32 recordElements = (recordBytes + NV_GSP_MSGQ_ENTRY_BYTES - 1u) / NV_GSP_MSGQ_ENTRY_BYTES;
            if (recordElements >= s.rxMessageCount)
                return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RECORD, true);
            if (recordElements > available) {
                ++c.result.rxPartialRecords;
            } else {
                for (NVU32 e = 1u; e < recordElements; ++e) {
                    const NVU32 slot = (s.rxReadPtr + e) % s.rxMessageCount;
                    const NVU32 elemOffset = s.layout.statusQueueOffset + s.rxEntryOffset +
                                             slot * NV_GSP_MSGQ_ENTRY_BYTES;
                    if (!nvGspRpc610QueueIo(c, false, elemOffset,
                                            c.rxScratch + e * NV_GSP_MSGQ_ENTRY_BYTES,
                                            NV_GSP_MSGQ_ENTRY_BYTES))
                        return false;
                }
                NVGspRpcResponsePlan plan = {};
                if (!nvGspRpc610ValidateReceivedRecord(c, recordBytes, expectedFunction,
                                                       expectedSequence, plan))
                    return false;
                if (!nvGspRpc610FenceIo(c, NV_GSP_COMPLETION_FENCE_STORE)) return false;
                NVU32 nextReadPtr = (s.rxReadPtr + recordElements) % s.rxMessageCount;
                if (!nvGspRpc610SharedWord(c, true,
                                           s.layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET,
                                           nextReadPtr))
                    return false;
                s.rxReadPtr = nextReadPtr;
                ++s.nextRxTransportSequence;
                ++c.result.rxRecordsConsumed;

                const NVU32 payloadBytes = recordBytes - NV_GSP_COMPLETION_PREFIX_BYTES;
                if (plan.asyncEvent) {
                    if (!nvGspRpc610BeginIo(c, NV_GSP_RPC610_IO_DISPATCH, plan.function, payloadBytes))
                        return false;
                    ++c.result.dispatchCalls;
                    if (!nvGspRpc610EndIo(c,
                            c.io.dispatchEvent(c.io.ctx, &plan,
                                               c.rxScratch + NV_GSP_COMPLETION_PREFIX_BYTES,
                                               payloadBytes),
                            NV_GSP_RPC610_ERR_DISPATCH))
                        return false;
                    ++c.result.rxAsyncDispatched;
                    if (!nvGspRpc610Service(c)) return false;
                    c.result.waitElapsedUs = c.clock.last - start;
                    if (c.result.waitElapsedUs >= timeoutUs)
                        return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RX_TIMEOUT, true);
                    continue;
                }
                if (!nvGspRpc610Service(c)) return false;
                matched = plan;
                payloadBytesOut = payloadBytes;
                return true;
            }
        }
        if (!nvGspRpc610Service(c)) return false;
        c.result.waitElapsedUs = c.clock.last - start;
        if (c.result.waitElapsedUs >= timeoutUs)
            return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RX_TIMEOUT, true);
        if (attempt + 1u == c.budget.maxReceiveAttempts) break;
        const NVU32 remaining = timeoutUs - (NVU32)c.result.waitElapsedUs;
        if (!nvGspRpc610Delay(c, remaining < c.budget.pollIntervalUs ? remaining : c.budget.pollIntervalUs))
            return false;
    }
    return nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_ITERATIONS, true);
}

// Execute one 610.57.04 RPC (async, single-record sync, or multi-record
// CONTINUATION_RECORD sync/async) over a live post-GSP_INIT_DONE session.
// Preflight refusals leave session, responseBuf, scratch, and *out untouched.
static inline NVGspRpc610Status nvGspRpc610Call(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *inputIo,
    const NVGspRunTiming *inputTiming,
    const NVGspRpc610Budget *inputBudget,
    unsigned char *shared,
    NVU32 sharedCapacity,
    unsigned char *txScratch,
    NVU32 txCapacity,
    unsigned char *rxScratch,
    NVU32 rxCapacity,
    const NVGspRpc610Request *request,
    unsigned char *responseBuf,
    NVU32 responseCapacity,
    NVGspRpc610CallResult *out)
{
    if (!session || !inputIo || !inputTiming || !inputBudget || !request || !out)
        return NV_GSP_RPC610_ERR_INPUT;
    if (!session->active) return NV_GSP_RPC610_ERR_SESSION_INACTIVE;
    if (session->faulted) return NV_GSP_RPC610_ERR_FAULTED;
    if (!nvGspRpc610SessionGeometryValid(*session)) return NV_GSP_RPC610_ERR_LAYOUT;

    const NVGspRpc610Io io = *inputIo;
    const NVGspRunTiming timing = *inputTiming;
    const NVGspRpc610Budget budget = *inputBudget;
    const NVGspRpc610Request req = *request;

    if (!io.write32 || !io.readQueue || !io.writeQueue || !io.fence ||
        !io.dispatchEvent || !io.service || !timing.nowUs || !timing.delayUs)
        return NV_GSP_RPC610_ERR_CALLBACK;
    if (req.function == 0u || req.function >= NV_GSP_RPC610_EVENT_FIRST ||
        req.function == NV_GSP_RPC610_FN_CONTINUATION_RECORD ||
        req.payloadBytes > NV_GSP_RPC610_MAX_TOTAL_PAYLOAD_BYTES ||
        (req.payloadBytes && !req.payload) ||
        (!req.waitForResponse && req.bidirectionalContinuation) ||
        (responseCapacity && !responseBuf))
        return NV_GSP_RPC610_ERR_REQUEST;

    const NVU32 totalRecords = nvGspRpc610RecordCount(req.payloadBytes);
    const NVU32 firstChunkBytes = req.payloadBytes <= NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES
        ? req.payloadBytes : NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES;
    const NVU32 maxTxRecordBytes = NV_GSP_COMPLETION_PREFIX_BYTES + firstChunkBytes;
    const NVU32 maxTxElements = (maxTxRecordBytes + NV_GSP_MSGQ_ENTRY_BYTES - 1u) / NV_GSP_MSGQ_ENTRY_BYTES;
    const NVU32 minTxScratch = maxTxElements * NV_GSP_MSGQ_ENTRY_BYTES;
    if (!shared || sharedCapacity < session->layout.sharedBytes ||
        !txScratch || txCapacity < minTxScratch ||
        maxTxElements >= session->txMessageCount ||
        (req.waitForResponse && (!rxScratch || rxCapacity < NV_GSP_QUEUE_ELEMENT_MAX_BYTES)) ||
        (req.waitForResponse && req.bidirectionalContinuation && totalRecords > 1u &&
         (!responseBuf || responseCapacity < req.payloadBytes)))
        return NV_GSP_RPC610_ERR_CAPACITY;

    const NVGspWprU64 rpcTimeout = (NVGspWprU64)budget.defaultRpcTimeoutUs + budget.defaultRpcTimeoutUs / 2u;
    if (!budget.defaultRpcTimeoutUs || rpcTimeout > 0xffffffffull || !budget.maxElapsedUs ||
        !budget.pollIntervalUs || budget.pollIntervalUs > rpcTimeout ||
        budget.pollIntervalUs > NV_GSP_RPC610_TX_SPACE_TIMEOUT_US ||
        !budget.maxTxWaitAttempts || budget.maxTxWaitAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS ||
        !budget.maxReceiveAttempts || budget.maxReceiveAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS)
        return NV_GSP_RPC610_ERR_BUDGET;

    struct Span { const void *ptr; NVGspWprU64 bytes; };
    const Span readable[] = {
        {inputIo, sizeof(*inputIo)}, {inputTiming, sizeof(*inputTiming)},
        {inputBudget, sizeof(*inputBudget)}, {request, sizeof(*request)},
        {req.payload, req.payloadBytes}
    };
    const Span writable[] = {
        {session, sizeof(*session)}, {out, sizeof(*out)},
        {shared, sharedCapacity}, {txScratch, txCapacity},
        {rxScratch, rxScratch ? rxCapacity : 0u},
        {responseBuf, responseBuf ? responseCapacity : 0u}
    };
    for (NVU32 i = 0u; i < sizeof(writable) / sizeof(writable[0]); ++i) {
        if (!writable[i].ptr || !writable[i].bytes) continue;
        for (NVU32 j = 0u; j < sizeof(readable) / sizeof(readable[0]); ++j)
            if (readable[j].ptr && readable[j].bytes &&
                nvFwsecFrtsAliases(writable[i].ptr, writable[i].bytes, readable[j].ptr, readable[j].bytes))
                return NV_GSP_RPC610_ERR_ALIAS;
        for (NVU32 j = 0u; j < i; ++j)
            if (writable[j].ptr && writable[j].bytes &&
                nvFwsecFrtsAliases(writable[i].ptr, writable[i].bytes, writable[j].ptr, writable[j].bytes))
                return NV_GSP_RPC610_ERR_ALIAS;
    }

    if (!io.allowWrites) {
        NVGspRpc610CallResult dry = {};
        dry.status = NV_GSP_RPC610_DISABLED;
        dry.stage = NV_GSP_RPC610_STAGE_PREFLIGHT;
        dry.txRecordsPlanned = totalRecords;
        dry.lastClockSample = session->lastClockSample;
        *out = dry;
        return dry.status;
    }

    NVGspRpc610CallResult r = {};
    r.status = NV_GSP_RPC610_NOT_ATTEMPTED;
    r.stage = NV_GSP_RPC610_STAGE_PREFLIGHT;
    r.txRecordsPlanned = totalRecords;

    NVGspRpc610Context c = {*session, io, budget, shared, sharedCapacity,
                            txScratch, txCapacity, rxScratch, rxCapacity, r, {}};
    c.clock.source = timing;
    c.clock.maxElapsedUs = budget.maxElapsedUs;
    c.clock.monotonic.sampled = true;
    c.clock.monotonic.previous = session->lastClockSample;

    // Sequence assignment matches kernel_gsp.c:403-406 & rpc.c:2072-2147:
    // sync RPCs and multi-record async RPCs consume consecutive pRpc->sequence
    // values; single-record async RPCs use sequence 0 without incrementing it.
    const bool usesSequence = req.waitForResponse || totalRecords > 1u;
    const NVU32 firstSequence = usesSequence ? session->nextRpcSequence : 0u;
    r.firstRpcSequence = firstSequence;

    do {
        NVU32 offset = 0u;
        bool sentAll = true;
        for (NVU32 rec = 0u; rec < totalRecords; ++rec) {
            const NVU32 fn = (rec == 0u) ? req.function : NV_GSP_RPC610_FN_CONTINUATION_RECORD;
            const NVU32 remaining = req.payloadBytes - offset;
            const NVU32 chunk = remaining <= NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES
                ? remaining : NV_GSP_RPC610_MAX_RECORD_PAYLOAD_BYTES;
            const NVU32 seq = usesSequence ? session->nextRpcSequence : 0u;
            if (usesSequence) ++session->nextRpcSequence;
            if (!nvGspRpc610SendRecord(c, fn, seq, req.payload ? req.payload + offset : nullptr, chunk)) {
                sentAll = false;
                break;
            }
            offset += chunk;
        }
        if (!sentAll) break;

        if (!req.waitForResponse) {
            r.status = NV_GSP_RPC610_OK;
            r.stage = NV_GSP_RPC610_STAGE_END;
            break;
        }

        r.stage = NV_GSP_RPC610_STAGE_RX_WAIT;
        NVGspRpcResponsePlan firstReply = {};
        NVU32 firstReplyBytes = 0u;
        if (!nvGspRpc610ReceiveExpected(c, req.function, firstSequence, firstReply, firstReplyBytes))
            break;
        r.responseObserved = true;
        r.rpcResult = firstReply.rpcResult;
        r.rpcResultPrivate = firstReply.rpcResultPrivate;
        r.responseBytes = firstReplyBytes;

        bool capacityOverflow = false;
        if (firstReplyBytes > responseCapacity) {
            capacityOverflow = true;
        } else if (firstReplyBytes && responseBuf) {
            for (NVU32 i = 0u; i < firstReplyBytes; ++i)
                responseBuf[i] = rxScratch[NV_GSP_COMPLETION_PREFIX_BYTES + i];
            r.responseCopiedBytes = firstReplyBytes;
        }

        // rpc.c:2188-2241: drain all bidirectional continuation replies before
        // judging firstReply.rpcResult so no trailing records remain in RX.
        if (req.bidirectionalContinuation && totalRecords > 1u) {
            r.stage = NV_GSP_RPC610_STAGE_RX_CONTINUATION;
            bool contOk = true;
            for (NVU32 k = 1u; k < totalRecords; ++k) {
                NVGspRpcResponsePlan contPlan = {};
                NVU32 contBytes = 0u;
                if (!nvGspRpc610ReceiveExpected(c, NV_GSP_RPC610_FN_CONTINUATION_RECORD,
                                                firstSequence + k, contPlan, contBytes)) {
                    contOk = false;
                    break;
                }
                ++r.rxContinuationRecords;
                if (contBytes > NV_GSP_RPC610_MAX_TOTAL_PAYLOAD_BYTES - r.responseBytes) {
                    nvGspRpc610Fail(c, NV_GSP_RPC610_ERR_RECORD, true);
                    contOk = false;
                    break;
                }
                const NVU32 writeAt = r.responseBytes;
                r.responseBytes += contBytes;
                if (capacityOverflow || r.responseBytes > responseCapacity) {
                    capacityOverflow = true;
                } else if (contBytes && responseBuf) {
                    for (NVU32 i = 0u; i < contBytes; ++i)
                        responseBuf[writeAt + i] = rxScratch[NV_GSP_COMPLETION_PREFIX_BYTES + i];
                    r.responseCopiedBytes += contBytes;
                }
            }
            if (!contOk) break;
        }

        if (r.rpcResult != 0u) {
            r.status = NV_GSP_RPC610_ERR_RPC_RESULT;
            r.stage = NV_GSP_RPC610_STAGE_END;
            break;
        }
        if (capacityOverflow) {
            r.status = NV_GSP_RPC610_ERR_RESPONSE_CAPACITY;
            r.stage = NV_GSP_RPC610_STAGE_END;
            break;
        }
        r.status = NV_GSP_RPC610_OK;
        r.stage = NV_GSP_RPC610_STAGE_END;
    } while (false);

    r.clockCalls = c.clock.samples;
    r.clockIssue = c.clock.issue;
    if (c.clock.started) {
        r.lastClockSample = c.clock.last;
        session->lastClockSample = c.clock.last;
        if (c.clock.last >= c.clock.first) r.elapsedUs = c.clock.last - c.clock.first;
    } else {
        r.lastClockSample = session->lastClockSample;
    }
    *out = r;
    return r.status;
}

// Typed post-GSP_INIT_DONE GET_GSP_STATIC_INFO (fn 65) helper matching
// rpc.c:9669-9707 (rpcGetGspStaticInfo_v14_00). Zeroes requestScratch and issues
// a synchronous bidirectional RPC of `staticInfoBytes` (using continuation
// records automatically if staticInfoBytes exceeds one 610 record).
static inline NVGspRpc610Status nvGspRpc610GetStaticInfo(
    NVGspRpc610Session *session,
    const NVGspRpc610Io *io,
    const NVGspRunTiming *timing,
    const NVGspRpc610Budget *budget,
    unsigned char *shared,
    NVU32 sharedCapacity,
    unsigned char *txScratch,
    NVU32 txCapacity,
    unsigned char *rxScratch,
    NVU32 rxCapacity,
    unsigned char *requestScratch,
    NVU32 staticInfoBytes,
    unsigned char *responseBuf,
    NVU32 responseCapacity,
    NVGspRpc610CallResult *out)
{
    if (!requestScratch || !staticInfoBytes || staticInfoBytes > NV_GSP_RPC610_MAX_TOTAL_PAYLOAD_BYTES)
        return NV_GSP_RPC610_ERR_REQUEST;
    if (!responseBuf || responseCapacity < staticInfoBytes)
        return NV_GSP_RPC610_ERR_CAPACITY;
    if (nvFwsecFrtsAliases(requestScratch, staticInfoBytes, responseBuf, responseCapacity) ||
        nvFwsecFrtsAliases(requestScratch, staticInfoBytes, shared, sharedCapacity) ||
        nvFwsecFrtsAliases(requestScratch, staticInfoBytes, txScratch, txCapacity) ||
        nvFwsecFrtsAliases(requestScratch, staticInfoBytes, rxScratch, rxCapacity) ||
        (session && nvFwsecFrtsAliases(requestScratch, staticInfoBytes, session, sizeof(*session))) ||
        (out && nvFwsecFrtsAliases(requestScratch, staticInfoBytes, out, sizeof(*out))))
        return NV_GSP_RPC610_ERR_ALIAS;
    // Do not touch requestScratch before verifying the session can run or dry-check.
    if (!session || !io || !timing || !budget || !out)
        return NV_GSP_RPC610_ERR_INPUT;
    if (!session->active) return NV_GSP_RPC610_ERR_SESSION_INACTIVE;
    if (session->faulted) return NV_GSP_RPC610_ERR_FAULTED;

    if (io->allowWrites) {
        for (NVU32 i = 0u; i < staticInfoBytes; ++i) requestScratch[i] = 0u;
    }
    const NVGspRpc610Request req = {
        NV_GSP_RPC610_FN_GET_GSP_STATIC_INFO,
        requestScratch,
        staticInfoBytes,
        true,
        nvGspRpc610RecordCount(staticInfoBytes) > 1u
    };
    return nvGspRpc610Call(session, io, timing, budget, shared, sharedCapacity,
                           txScratch, txCapacity, rxScratch, rxCapacity,
                           &req, responseBuf, responseCapacity, out);
}

#endif // NV_GSP_RPC610_SESSION_HPP
