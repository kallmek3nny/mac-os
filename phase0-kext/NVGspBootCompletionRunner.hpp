// SPDX-License-Identifier: MIT
// Executable, callback-only NORMAL / non-CC / silicon GA107 bootstrap tail.
// No IOKit binding, allocation, direct device access, teardown, or retry/reset.
//
// 610.57.04 source anchors (reference/open-gpu-kernel-modules/src/nvidia):
//   src/kernel/gpu/gsp/arch/turing/kernel_gsp_tu102.c:574-614:
//     init RPCs -> FALCON_OS -> ACTIVE || suspended -> status link -> init done.
//   src/kernel/gpu/gsp/kernel_gsp.c:4686-4709: system info, then registry.
//   src/kernel/vgpu/rpc.c:2032-2055,10432-10544: asynchronous payload dispatch.
//   kernel_gsp.c:402-406: BOTH async RPC sequences are ZERO, not consecutive!
//   inc/kernel/gpu/gsp/message_queue_priv.h:52-67,191-208: 16-byte outer
//     {MCTP, NVDM, checksum, transport sequence}; XOR checksum through align8.
//   src/kernel/gpu/gsp/message_queue_cpu.c:487-620,640-844: record transport.
//   src/libraries/msgq/msgq.c:245-261,410-460,534-599,641-763: shared-memory
//     modulo pointers, one reserved slot, SWAP_RX, and receive retirement.
//   kernel_gsp.c:424, tu102.c:372-385: command notification writes HEAD(0)=0.
//   message_queue_cpu.c:339-415: full fence / link / delay / timeout / health.
//   kernel_gsp.c:1415-1438,1792-1882,2876-2880: boot-safe event dispatch.
//   kernel_gsp.c:2913-2928,2956-2986,6264-6294: 1.5 * caller default timeout;
//     expected (GSP_INIT_DONE, sequence ZERO), successful rpc_result, NvBool.
//
// Existing planners describe an older 24-byte outer frame and monotonic MMIO
// queue pointers. This runner reuses their RPC header, geometry and peer-header
// checks, NOT that wire envelope/pointer protocol. The small 610 adapter below
// constructs actual 16-byte wire records and normalizes only a LOCAL prefix for
// nvGspValidateRpcResponseNoCc. No fabricated normalized bytes reach the device.
//
// Owner contract: serialize this one-shot attempt with the successful prefix
// and all queue users, on the same monotonic clock. The prepared command queue
// must be cold, with no earlier sends; its backing must have been zeroed before
// the prefix exposed the LibOS list. Preflight checks the issued list address,
// RMARGS and queue table against the held backing. The owner provides allocation
// identity, a single boot generation, coherent mappings and the firmware release.
// Callbacks return normally and report complete ordered IO; they cannot be
// preempted here. Input/payload bytes remain immutable through return.
//
// The transport leaves payload validation to its owner. NVGspInitPayload610.hpp
// provides the 610 encoders and a byte comparison against separately staged
// canonical data. The owner still validates the platform facts and resources.
// The existing single-record payload limit is retained (8 bytes more restrictive
// than the 610 wire capacity); continuation/large-registry RPCs are refused.
// A cold queue reserves enough slots for both complete sends before ANY callback,
// so TX needs no free-space polling. A failed/partial send is never resubmitted.
//
// Local conservative policy: malformed/stale/out-of-order records, unsupported
// boot events and failed handlers stop without recovery. Unlike OpenRM's corrupt
// record recovery, invalid records are not consumed. A validated error init-done
// IS consumed and reported as error. A valid unrelated boot event is consumed,
// dispatched, then polling continues, even when its RPC sequence is zero.
// Stage timeouts are tested after an unsuccessful observation (source permits
// the final observation to win); the global deadline and iteration caps are
// strict. All already-exposed backing stays retained, including after success.
// A callback-observed init event does not establish a working GPU/driver stack.

#ifndef NV_GSP_BOOT_COMPLETION_RUNNER_HPP
#define NV_GSP_BOOT_COMPLETION_RUNNER_HPP

#include "NVGspBootPrefixRunner.hpp"
#include "NVGspInitRpcPlan.hpp"
#include "NVGspRpcResponse.hpp"
#include "NVGspStatusQueueInit.hpp"

// message_queue_priv.h:52-67; g_rpc-message-header.h:41-52.
#define NV_GSP_COMPLETION_OUTER_BYTES NV_GSP_QUEUE_ELEMENT_HEADER_610_BYTES
#define NV_GSP_COMPLETION_PREFIX_BYTES (NV_GSP_COMPLETION_OUTER_BYTES + NV_GSP_RPC_HEADER_BYTES)

enum NVGspBootCompletionStatus {
    NV_GSP_COMPLETION_NOT_ATTEMPTED, NV_GSP_COMPLETION_ACTIVE,
    NV_GSP_COMPLETION_OBSERVED_INIT_DONE, NV_GSP_COMPLETION_DISABLED,
    NV_GSP_COMPLETION_ERR_INPUT, NV_GSP_COMPLETION_ERR_PREFIX,
    NV_GSP_COMPLETION_ERR_PREPARATION, NV_GSP_COMPLETION_ERR_BOOTLOADER,
    NV_GSP_COMPLETION_ERR_PAYLOAD, NV_GSP_COMPLETION_ERR_CAPACITY,
    NV_GSP_COMPLETION_ERR_LAYOUT, NV_GSP_COMPLETION_ERR_BUDGET,
    NV_GSP_COMPLETION_ERR_CALLBACK, NV_GSP_COMPLETION_ERR_ALIAS,
    NV_GSP_COMPLETION_ERR_REUSED, NV_GSP_COMPLETION_ERR_IO,
    NV_GSP_COMPLETION_ERR_SHORT_IO, NV_GSP_COMPLETION_ERR_CLOCK,
    NV_GSP_COMPLETION_ERR_ADDRESS, NV_GSP_COMPLETION_ERR_READ,
    NV_GSP_COMPLETION_ERR_COLD_QUEUE, NV_GSP_COMPLETION_ERR_NOT_STARTED,
    NV_GSP_COMPLETION_ERR_STATUS_TIMEOUT, NV_GSP_COMPLETION_ERR_INIT_TIMEOUT,
    NV_GSP_COMPLETION_ERR_ITERATIONS, NV_GSP_COMPLETION_ERR_HEALTH,
    NV_GSP_COMPLETION_ERR_RX_POINTER, NV_GSP_COMPLETION_ERR_RECORD,
    NV_GSP_COMPLETION_ERR_CHECKSUM, NV_GSP_COMPLETION_ERR_TRANSPORT_SEQUENCE,
    NV_GSP_COMPLETION_ERR_RPC_SEQUENCE, NV_GSP_COMPLETION_ERR_EVENT,
    NV_GSP_COMPLETION_ERR_DISPATCH, NV_GSP_COMPLETION_ERR_INIT_STATUS,
    NV_GSP_COMPLETION_ERR_INIT_PAYLOAD, NV_GSP_COMPLETION_ERR_BACKING
};
enum NVGspBootCompletionStage {
    NV_GSP_COMPLETION_PREFLIGHT, NV_GSP_COMPLETION_VALIDATE_PAYLOADS,
    NV_GSP_COMPLETION_CHECK_COMMAND_QUEUE, NV_GSP_COMPLETION_SYSTEM_INFO,
    NV_GSP_COMPLETION_REGISTRY, NV_GSP_COMPLETION_FALCON_OS,
    NV_GSP_COMPLETION_CPU_STARTED, NV_GSP_COMPLETION_STATUS_LINK,
    NV_GSP_COMPLETION_WAIT_INIT_DONE, NV_GSP_COMPLETION_END
};
enum NVGspBootCompletionIoKind {
    NV_GSP_COMPLETION_IO_NONE, NV_GSP_COMPLETION_IO_READ32,
    NV_GSP_COMPLETION_IO_WRITE32, NV_GSP_COMPLETION_IO_READ_QUEUE,
    NV_GSP_COMPLETION_IO_WRITE_QUEUE, NV_GSP_COMPLETION_IO_FENCE,
    NV_GSP_COMPLETION_IO_VALIDATE, NV_GSP_COMPLETION_IO_DISPATCH,
    NV_GSP_COMPLETION_IO_SERVICE
};
enum NVGspBootCompletionFence { NV_GSP_COMPLETION_FENCE_FULL, NV_GSP_COMPLETION_FENCE_STORE };
enum NVGspBootCompletionHealth {
    NV_GSP_COMPLETION_HEALTH_UNAVAILABLE, NV_GSP_COMPLETION_HEALTHY,
    NV_GSP_COMPLETION_RESET_REQUIRED
};

struct NVGspBootCompletionPayload {
    const unsigned char *data;
    NVU32 bytes, capacity;
};
struct NVGspBootCompletionAttempt { bool used; }; // zero-initialize, never reset/reuse
struct NVGspBootCompletionInput {
    const NVGspBootPrefixResult *prefix;
    const NVGspBootPreparePlan *preparation;
    const unsigned char *bootloader;
    NVU32 bootloaderBytes, bootloaderCapacity;
    NVGspBootCompletionPayload systemInfo, registry;
    NVGspQueuePlan layout; // nvGspBootCompletionQueueLayout(), 610 non-CC geometry
    unsigned char *shared; NVU32 sharedCapacity;
    unsigned char *txScratch; NVU32 txCapacity;
    unsigned char *rxScratch; NVU32 rxCapacity;
    NVGspBootCompletionAttempt *attempt;
    const NVGspLibos610Backing *backing; // Kept by the owner from prefix through completion.
};
struct NVGspBootCompletionBudget {
    NVU32 pollIntervalUs, maxStatusAttempts, maxReceiveAttempts;
    NVU32 defaultRpcTimeoutUs; // actual owner's default; NOT a guessed 1.5 s
    NVGspWprU64 maxElapsedUs;
};

// Status zero means successful IO. Queue callbacks additionally report actual
// bytes transferred; leaving an output untouched can never establish success.
// validatePayload is read-only. dispatchEvent receives the real, validated RPC
// payload and must perform/validate that event's semantics. service performs
// log servicing followed by a real health check; UNAVAILABLE is not healthy.
struct NVGspBootCompletionIo {
    NVU32 (*read32)(void *, NVU32, NVU32 *);
    NVU32 (*write32)(void *, NVU32, NVU32);
    NVU32 (*readQueue)(void *, const unsigned char *, NVU32, unsigned char *, NVU32, NVU32 *);
    NVU32 (*writeQueue)(void *, unsigned char *, NVU32, const unsigned char *, NVU32, NVU32 *);
    NVU32 (*fence)(void *, NVGspBootCompletionFence);
    NVU32 (*validatePayload)(void *, NVU32, const unsigned char *, NVU32);
    NVU32 (*dispatchEvent)(void *, const NVGspRpcResponsePlan *, const unsigned char *, NVU32);
    NVU32 (*service)(void *, NVGspBootCompletionHealth *);
    void *ctx;
    bool allowWrites;
};

struct NVGspBootCompletionResult {
    NVGspBootCompletionStatus status;
    NVGspBootCompletionStage stage;
    NVGspBootPrefixResult prefix; // diagnostics/ownership are never cleared
    NVGspBootCompletionIoKind lastIo;
    NVU32 nativeStatus, lastOffset, requestedBytes, transferredBytes, lastValue;
    NVGspWprU64 read32Calls, write32Calls, readQueueCalls, writeQueueCalls;
    NVGspWprU64 fenceCalls, validationCalls, dispatchCalls, serviceCalls;
    NVGspWprU64 clockCalls, delayCalls, lastClockSample, elapsedUs, waitElapsedUs;
    NVGspBootPrefixClockIssue clockIssue;
    NVU32 rpcIndex, sentRpcCount, txElementsWritten[NV_GSP_INIT_RPC_COUNT];
    NVU32 txHeadIssuedMask, txHeadPublishedMask, txNotifyIssuedMask, txNotifiedMask;
    NVU32 txWritePtr, nextTxTransportSequence;
    NVU32 falconOs, riscvCpuctl, mailbox0;
    bool falconOsIssued, falconOsWritten, riscvSampled, mailboxSampled, cpuStarted;
    NVU32 statusAttempts, lastLinkVerdict, receiveAttempts, partialRecords;
    NVU32 rxMessageCount, rxHeaderOffset, rxEntryOffset, rxReadPtr, rxHead, rxAvailable;
    NVU32 rxRpcBytes, rxRecordBytes, rxRecordElements, rxElementsRead, nextRxTransportSequence;
    NVU32 lastTransportSequence, responseVerdict, recordsObserved, recordsConsumed, asyncDispatched;
    NVGspRpcResponsePlan response;
    bool statusTailIssued, statusLinked, consumeIssued;
    bool initDoneObserved, initDoneSuccessful, initDoneConsumed, d3Hot;
    bool retainQueueBacking, retainPayloadResources, quarantineQueue, quarantinePayloadResources;
};

static inline NVU32 nvGspBootCompletionGet32(const unsigned char *p)
{
    return (NVU32)p[0] | ((NVU32)p[1] << 8) | ((NVU32)p[2] << 16) | ((NVU32)p[3] << 24);
}
static inline void nvGspBootCompletionPut32(unsigned char *p, NVU32 v)
{
    for (NVU32 i = 0; i < 4; ++i) p[i] = (unsigned char)(v >> (i * 8));
}
static inline NVU32 nvGspBootCompletionChecksum(const unsigned char *p, NVU32 bytes)
{
    NVU32 checksum = 0;
    const NVU32 padded = (bytes + 7u) & ~7u;
    for (NVU32 i = 0; i < padded; i += 4) checksum ^= nvGspBootCompletionGet32(p + i);
    return checksum;
}
static inline NVU32 nvGspBootCompletionQueueLayout(NVU32 statusBytes, NVGspQueuePlan *out)
{
    return nvGspBuildQueuePlan610(statusBytes, out);
}
static inline bool nvGspBootCompletionLayoutValid(const NVGspQueuePlan &p)
{
    return nvGspQueuePlan610Valid(p);
}
static inline bool nvGspBootCompletionPrefixValid(const NVGspBootPrefixResult &p)
{
    return p.status == NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION && p.stage == NV_GSP_PREFIX_END &&
        p.fwsecAttempted && p.gspAttempted && p.sec2Attempted && p.clockSamples &&
        p.clockIssue == NV_GSP_PREFIX_CLOCK_NONE &&
        p.fwsec.status == NV_FWSEC_RUN_OBSERVED_COMPLETE && p.fwsec.state == NV_FWSEC_RUN_COMPLETED &&
        p.fwsec.haltWithinBudget && p.fwsec.firmwareLoadComplete && p.fwsec.completion == NV_FWSEC_COMPLETION_OK &&
        !p.fwsec.quarantineFirmware && !p.fwsec.quarantineGsp && !p.fwsec.frtsStateUnproven &&
        p.gsp.status == NV_GSP_PREP_RUN_ISSUED && p.gsp.nextStep == NV_GSP_BOOT_PREP_STEP_COUNT &&
        p.gsp.scrubObserved && p.gsp.bcrIssued && p.gsp.softwareRiscvMode && p.gsp.libosMailboxIssuedMask == 3 &&
        p.sec2.status == NV_GSP_SEC2_RUN_OBSERVED_COMPLETE && p.sec2.state == NV_GSP_SEC2_RUN_COMPLETED &&
        p.sec2.successAvailable && p.sec2.haltWithinBudget && p.sec2.firmwareLoadComplete &&
        p.sec2.mailbox0Available && p.sec2.mailbox0Value == 0 && p.sec2.wprMailboxIssuedMask == 3 &&
        !p.sec2.quarantineFirmware && !p.sec2.quarantineWprMeta && !p.sec2.quarantineSec2 &&
        p.retainLibosList && p.retainLibosReferencedBacking && p.retainWprReferencedBacking &&
        !p.quarantineFwsecFirmware && !p.quarantineBooterFirmware && !p.quarantineWprMetadata &&
        !p.quarantineLibos && !p.quarantineWprReferencedBacking && !p.quarantineGsp && !p.quarantineSec2;
}

// Only the source boot-without-API-lock shortlist, excluding the awaited event.
// rpc_global_enums.h:259,265,279,281,285,291-292. Sequence zero is normal here.
static inline bool nvGspBootCompletionAsyncAllowed(NVU32 function)
{
    switch (function) {
    case 0x1006u: case 0x100cu: case 0x101au: case 0x101cu:
    case 0x1020u: case 0x1026u: case 0x1027u: return true;
    default: return false;
    }
}

static inline const char *nvGspBootCompletionStatusName(NVGspBootCompletionStatus s)
{
    switch (s) {
    case NV_GSP_COMPLETION_NOT_ATTEMPTED: return "not-attempted";
    case NV_GSP_COMPLETION_ACTIVE: return "active";
    case NV_GSP_COMPLETION_OBSERVED_INIT_DONE: return "callback-init-done-observed";
    case NV_GSP_COMPLETION_DISABLED: return "writes-disabled";
    case NV_GSP_COMPLETION_ERR_INPUT: return "null-input";
    case NV_GSP_COMPLETION_ERR_PREFIX: return "unsuccessful-prefix";
    case NV_GSP_COMPLETION_ERR_PREPARATION: return "preparation-plan";
    case NV_GSP_COMPLETION_ERR_BOOTLOADER: return "bootloader-descriptor";
    case NV_GSP_COMPLETION_ERR_PAYLOAD: return "payload";
    case NV_GSP_COMPLETION_ERR_CAPACITY: return "capacity";
    case NV_GSP_COMPLETION_ERR_LAYOUT: return "queue-layout";
    case NV_GSP_COMPLETION_ERR_BUDGET: return "budget";
    case NV_GSP_COMPLETION_ERR_CALLBACK: return "missing-callback";
    case NV_GSP_COMPLETION_ERR_ALIAS: return "alias";
    case NV_GSP_COMPLETION_ERR_REUSED: return "attempt-already-used";
    case NV_GSP_COMPLETION_ERR_IO: return "io";
    case NV_GSP_COMPLETION_ERR_SHORT_IO: return "partial-io";
    case NV_GSP_COMPLETION_ERR_CLOCK: return "clock-or-global-deadline";
    case NV_GSP_COMPLETION_ERR_ADDRESS: return "address-or-write-value";
    case NV_GSP_COMPLETION_ERR_READ: return "unreadable-mmio";
    case NV_GSP_COMPLETION_ERR_COLD_QUEUE: return "command-queue-not-cold";
    case NV_GSP_COMPLETION_ERR_NOT_STARTED: return "riscv-not-started";
    case NV_GSP_COMPLETION_ERR_STATUS_TIMEOUT: return "status-link-timeout";
    case NV_GSP_COMPLETION_ERR_INIT_TIMEOUT: return "init-done-timeout";
    case NV_GSP_COMPLETION_ERR_ITERATIONS: return "iteration-limit";
    case NV_GSP_COMPLETION_ERR_HEALTH: return "health-not-proven";
    case NV_GSP_COMPLETION_ERR_RX_POINTER: return "rx-pointer";
    case NV_GSP_COMPLETION_ERR_RECORD: return "invalid-record";
    case NV_GSP_COMPLETION_ERR_CHECKSUM: return "checksum";
    case NV_GSP_COMPLETION_ERR_TRANSPORT_SEQUENCE: return "stale-or-out-of-order-transport";
    case NV_GSP_COMPLETION_ERR_RPC_SEQUENCE: return "wrong-init-done-sequence";
    case NV_GSP_COMPLETION_ERR_EVENT: return "unsupported-boot-event";
    case NV_GSP_COMPLETION_ERR_DISPATCH: return "event-handler";
    case NV_GSP_COMPLETION_ERR_INIT_STATUS: return "gsp-init-error";
    case NV_GSP_COMPLETION_ERR_INIT_PAYLOAD: return "init-done-payload";
    case NV_GSP_COMPLETION_ERR_BACKING: return "libos-queue-backing";
    default: return "unknown";
    }
}

// Everything determinable without IO is checked here, including worst-case TX
// reservation. Refusal leaves scratch, attempt, output and callbacks untouched.
static inline NVGspBootCompletionStatus nvGspBootCompletionPreflight(
    const NVGspBootCompletionInput &p, const NVGspBootCompletionBudget &b,
    NVGspInitRpcFramePlan &rpc, NVGspBootTailPlan &tail, NVGspMsgqTxHeaderPlan &tx)
{
    if (!p.prefix || !p.preparation || !p.attempt) return NV_GSP_COMPLETION_ERR_INPUT;
    if (p.attempt->used) return NV_GSP_COMPLETION_ERR_REUSED;
    if (!nvGspBootCompletionPrefixValid(*p.prefix)) return NV_GSP_COMPLETION_ERR_PREFIX;
    if (nvGspValidateBootPrepare(p.preparation) != NV_GSP_PREP_OK ||
        p.preparation->writes.libosListGpuAddress != p.prefix->gsp.libosListAddressIssued)
        return NV_GSP_COMPLETION_ERR_PREPARATION;
    if (!p.bootloader || !p.bootloaderBytes || p.bootloaderBytes > p.bootloaderCapacity ||
        p.bootloader != p.prefix->bootloaderContainer || p.bootloaderBytes != p.prefix->bootloaderContainerBytes ||
        !nvGspIsGa107Bootloader610(p.bootloader, p.bootloaderBytes))
        return NV_GSP_COMPLETION_ERR_BOOTLOADER;
    if (nvGspPlanGa107BootFalconOsTail(&p.preparation->writes, p.bootloader, p.bootloaderBytes, &tail) !=
        NV_GSP_BOOT_WRITELIST_OK) return NV_GSP_COMPLETION_ERR_BOOTLOADER;
    if (!p.systemInfo.data || !p.registry.data || !p.systemInfo.bytes || !p.registry.bytes ||
        p.systemInfo.bytes > p.systemInfo.capacity || p.registry.bytes > p.registry.capacity)
        return NV_GSP_COMPLETION_ERR_PAYLOAD;
    if (nvGspPlanInitRpcsNoCc(0, p.systemInfo.bytes, p.registry.bytes, &rpc) != NV_GSP_INIT_RPC_PLAN_OK)
        return NV_GSP_COMPLETION_ERR_PAYLOAD;
    // Override only the older plan's sequence policy. Both are _issueRpcAsync.
    for (NVU32 i = 0; i < rpc.count; ++i) {
        rpc.steps[i].sequence = 0;
        rpc.steps[i].frame.prefix[12] = 0;
    }
    rpc.nextSequence = 0;
    if (!nvGspBootCompletionLayoutValid(p.layout) ||
        nvGspBuildMsgqTxHeader(p.layout.commandQueueBytes, &tx) != NV_GSP_QUEUE_TX_OK)
        return NV_GSP_COMPLETION_ERR_LAYOUT;
    NVU32 totalElements = 0, maxCopy = 0;
    for (NVU32 i = 0; i < rpc.count; ++i) {
        const NVU32 bytes = NV_GSP_COMPLETION_OUTER_BYTES + rpc.steps[i].frame.rpcBytes;
        const NVU32 elements = (bytes + NV_GSP_MSGQ_ENTRY_BYTES - 1) / NV_GSP_MSGQ_ENTRY_BYTES;
        totalElements += elements;
        if (elements * NV_GSP_MSGQ_ENTRY_BYTES > maxCopy) maxCopy = elements * NV_GSP_MSGQ_ENTRY_BYTES;
    }
    if (totalElements >= tx.messageCount || !p.shared || p.sharedCapacity < p.layout.sharedBytes ||
        !p.txScratch || p.txCapacity < maxCopy || !p.rxScratch || p.rxCapacity < NV_GSP_QUEUE_ELEMENT_MAX_BYTES)
        return NV_GSP_COMPLETION_ERR_CAPACITY;
    if (!p.backing || p.backing->listAddress != p.prefix->gsp.libosListAddressIssued ||
        p.backing->shared != p.shared || p.backing->sharedBytes != p.sharedCapacity ||
        !nvGspLibos610BackingMatches(p.layout, *p.backing))
        return NV_GSP_COMPLETION_ERR_BACKING;
    const NVGspWprU64 rpcTimeout = (NVGspWprU64)b.defaultRpcTimeoutUs + b.defaultRpcTimeoutUs / 2u;
    if (!b.defaultRpcTimeoutUs || rpcTimeout > 0xffffffffull || !b.maxElapsedUs ||
        !b.pollIntervalUs || b.pollIntervalUs > rpcTimeout || b.pollIntervalUs > NV_GSP_STATUS_QUEUE_INIT_TIMEOUT_US ||
        !b.maxStatusAttempts || b.maxStatusAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS ||
        !b.maxReceiveAttempts || b.maxReceiveAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS)
        return NV_GSP_COMPLETION_ERR_BUDGET;
    return NV_GSP_COMPLETION_ACTIVE;
}

struct NVGspBootCompletionContext {
    const NVGspBootCompletionInput &input;
    const NVGspBootCompletionIo &io;
    const NVGspBootCompletionBudget &budget;
    NVGspBootCompletionResult &result;
    NVGspBootPrefixClock clock;
};
static inline bool nvGspBootCompletionFail(NVGspBootCompletionContext &c, NVGspBootCompletionStatus status)
{
    if (c.result.status == NV_GSP_COMPLETION_ACTIVE) c.result.status = status;
    return false;
}
static inline bool nvGspBootCompletionTick(NVGspBootCompletionContext &c)
{
    NVGspWprU64 now = 0;
    if (!nvGspBootPrefixNow(&c.clock, &now)) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_CLOCK);
    return true;
}
static inline bool nvGspBootCompletionBeginIo(NVGspBootCompletionContext &c,
    NVGspBootCompletionIoKind kind, NVU32 offset = 0, NVU32 bytes = 0)
{
    if (c.result.status != NV_GSP_COMPLETION_ACTIVE || !nvGspBootCompletionTick(c)) return false;
    auto &r = c.result;
    r.lastIo = kind; r.lastOffset = offset; r.requestedBytes = bytes;
    r.transferredBytes = 0; r.nativeStatus = 0;
    return true;
}
static inline bool nvGspBootCompletionEndIo(NVGspBootCompletionContext &c, NVU32 status,
                                           NVGspBootCompletionStatus failure = NV_GSP_COMPLETION_ERR_IO)
{
    c.result.nativeStatus = status;
    if (status) return nvGspBootCompletionFail(c, failure);
    return nvGspBootCompletionTick(c);
}
static inline bool nvGspBootCompletionFenceIo(NVGspBootCompletionContext &c, NVGspBootCompletionFence kind)
{
    if (!nvGspBootCompletionBeginIo(c, NV_GSP_COMPLETION_IO_FENCE, (NVU32)kind)) return false;
    ++c.result.fenceCalls;
    return nvGspBootCompletionEndIo(c, c.io.fence(c.io.ctx, kind));
}
static inline bool nvGspBootCompletionQueueIo(NVGspBootCompletionContext &c, bool write,
    NVU32 offset, unsigned char *bytes, NVU32 count)
{
    const auto &p = c.input;
    if (!bytes || !count || offset > p.layout.sharedBytes || count > p.layout.sharedBytes - offset)
        return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_ADDRESS);
    if (write && !c.io.allowWrites) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_DISABLED);
    if (!nvGspBootCompletionBeginIo(c, write ? NV_GSP_COMPLETION_IO_WRITE_QUEUE : NV_GSP_COMPLETION_IO_READ_QUEUE,
                                  offset, count)) return false;
    NVU32 transferred = 0, status;
    if (write) {
        ++c.result.writeQueueCalls;
        status = c.io.writeQueue(c.io.ctx, p.shared, offset, bytes, count, &transferred);
    } else {
        // A callback which returns success without supplying bytes cannot reuse
        // a previous record from the scratch buffer.
        for (NVU32 i = 0; i < count; ++i) bytes[i] = 0xff;
        ++c.result.readQueueCalls;
        status = c.io.readQueue(c.io.ctx, p.shared, offset, bytes, count, &transferred);
    }
    c.result.transferredBytes = transferred; c.result.nativeStatus = status;
    if (status) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_IO);
    if (transferred != count) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_SHORT_IO);
    return nvGspBootCompletionTick(c);
}
static inline bool nvGspBootCompletionSharedWord(NVGspBootCompletionContext &c, bool write,
                                                NVU32 offset, NVU32 &value)
{
    unsigned char bytes[4]; nvGspBootCompletionPut32(bytes, value);
    if (!nvGspBootCompletionQueueIo(c, write, offset, bytes, sizeof(bytes))) return false;
    if (!write) value = nvGspBootCompletionGet32(bytes);
    c.result.lastValue = value;
    return true;
}
// Only these source-backed GSP offsets may cross this boundary. In particular,
// no speculative QUEUE_TAIL / MSGQ_HEAD / MSGQ_TAIL MMIO is emitted.
static inline bool nvGspBootCompletionMmio(NVGspBootCompletionContext &c, bool write,
                                         NVU32 reg, NVU32 &value)
{
    auto &r = c.result;
    bool allowed = nvIsInGspAperture(reg) && !(reg & 3u);
    if (write) {
        allowed = allowed &&
            ((reg == NV_GSP_QUEUE_HEAD_BASE && value == 0 && r.rpcIndex < NV_GSP_INIT_RPC_COUNT &&
              (r.stage == NV_GSP_COMPLETION_SYSTEM_INFO || r.stage == NV_GSP_COMPLETION_REGISTRY) &&
              (r.txHeadPublishedMask & (1u << r.rpcIndex))) ||
             (reg == nvGspFalconReg(NV_PFALCON_FALCON_OS) && r.stage == NV_GSP_COMPLETION_FALCON_OS &&
              r.sentRpcCount == NV_GSP_INIT_RPC_COUNT && value == r.falconOs));
    } else {
        allowed = allowed && r.stage == NV_GSP_COMPLETION_CPU_STARTED &&
            (reg == nvGspRiscvReg(NV_PRISCV_RISCV_CPUCTL) || reg == NV_PGSP_FALCON_MAILBOX0);
    }
    if (!allowed) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_ADDRESS);
    if (write && !c.io.allowWrites) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_DISABLED);
    if (!nvGspBootCompletionBeginIo(c, write ? NV_GSP_COMPLETION_IO_WRITE32 : NV_GSP_COMPLETION_IO_READ32, reg, 4))
        return false;
    NVU32 status;
    if (write) {
        if (reg == NV_GSP_QUEUE_HEAD_BASE) r.txNotifyIssuedMask |= 1u << r.rpcIndex;
        else r.falconOsIssued = true;
        ++r.write32Calls; status = c.io.write32(c.io.ctx, reg, value);
    } else {
        value = ~0u; ++r.read32Calls; status = c.io.read32(c.io.ctx, reg, &value);
    }
    r.lastValue = value;
    if (!nvGspBootCompletionEndIo(c, status)) return false;
    if (!write && value == ~0u) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_READ);
    return true;
}
static inline bool nvGspBootCompletionService(NVGspBootCompletionContext &c)
{
    if (!nvGspBootCompletionBeginIo(c, NV_GSP_COMPLETION_IO_SERVICE)) return false;
    NVGspBootCompletionHealth health = NV_GSP_COMPLETION_HEALTH_UNAVAILABLE;
    ++c.result.serviceCalls;
    if (!nvGspBootCompletionEndIo(c, c.io.service(c.io.ctx, &health))) return false;
    if (health != NV_GSP_COMPLETION_HEALTHY) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_HEALTH);
    return true;
}
static inline bool nvGspBootCompletionDelay(NVGspBootCompletionContext &c, NVU32 us)
{
    if (!nvGspBootCompletionTick(c)) return false;
    ++c.result.delayCalls; nvGspBootPrefixDelay(&c.clock, us);
    return nvGspBootCompletionTick(c);
}

static inline bool nvGspBootCompletionSend(NVGspBootCompletionContext &c,
    const NVGspInitRpcStep &step, const NVGspBootCompletionPayload &payload,
    const NVGspMsgqTxHeaderPlan &tx)
{
    auto &r = c.result;
    const NVU32 recordBytes = NV_GSP_COMPLETION_OUTER_BYTES + step.frame.rpcBytes;
    const NVU32 elements = (recordBytes + NV_GSP_MSGQ_ENTRY_BYTES - 1) / NV_GSP_MSGQ_ENTRY_BYTES;
    unsigned char *raw = c.input.txScratch;
    for (NVU32 i = 0; i < elements * NV_GSP_MSGQ_ENTRY_BYTES; ++i) raw[i] = 0;
    nvGspBootCompletionPut32(raw, step.frame.prefix[2]);
    nvGspBootCompletionPut32(raw + 4, step.frame.prefix[3]);
    nvGspBootCompletionPut32(raw + 12, r.nextTxTransportSequence);
    for (NVU32 i = 0; i < NV_GSP_RPC_HEADER_DWORDS; ++i)
        nvGspBootCompletionPut32(raw + NV_GSP_COMPLETION_OUTER_BYTES + i * 4,
                                step.frame.prefix[NV_GSP_RPC_OUTER_NO_CC_DWORDS + i]);
    for (NVU32 i = 0; i < payload.bytes; ++i) raw[NV_GSP_COMPLETION_PREFIX_BYTES + i] = payload.data[i];
    nvGspBootCompletionPut32(raw + 8, nvGspBootCompletionChecksum(raw, recordBytes));
    // Full elements are copied before the shared pointer and the MMIO notification.
    // Retain conservatively from the FIRST attempted copy, including short/error IO.
    for (NVU32 i = 0; i < elements; ++i) {
        const NVU32 slot = (r.txWritePtr + i) % tx.messageCount;
        const NVGspWprU64 writes = r.writeQueueCalls;
        const bool copied = nvGspBootCompletionQueueIo(c, true, c.input.layout.commandQueueOffset + tx.entryOffset +
            slot * NV_GSP_MSGQ_ENTRY_BYTES, raw + i * NV_GSP_MSGQ_ENTRY_BYTES, NV_GSP_MSGQ_ENTRY_BYTES);
        r.retainPayloadResources |= r.writeQueueCalls != writes;
        if (!copied) return false;
        ++r.txElementsWritten[r.rpcIndex];
    }
    if (!nvGspBootCompletionFenceIo(c, NV_GSP_COMPLETION_FENCE_STORE)) return false;
    NVU32 next = (r.txWritePtr + elements) % tx.messageCount;
    const NVGspWprU64 writes = r.writeQueueCalls;
    const bool published = nvGspBootCompletionSharedWord(c, true, c.input.layout.commandQueueOffset + 16, next);
    if (r.writeQueueCalls != writes) r.txHeadIssuedMask |= 1u << r.rpcIndex;
    if (!published) return false;
    r.txWritePtr = next; r.txHeadPublishedMask |= 1u << r.rpcIndex;
    ++r.nextTxTransportSequence;
    NVU32 notify = 0;
    if (!nvGspBootCompletionMmio(c, true, NV_GSP_QUEUE_HEAD_BASE, notify)) return false;
    r.txNotifiedMask |= 1u << r.rpcIndex; ++r.sentRpcCount;
    return true;
}

static inline bool nvGspBootCompletionLink(NVGspBootCompletionContext &c)
{
    auto &r = c.result; r.stage = NV_GSP_COMPLETION_STATUS_LINK;
    if (!nvGspBootCompletionTick(c)) return false;
    const NVGspWprU64 start = c.clock.last;
    for (NVU32 i = 0; i < c.budget.maxStatusAttempts; ++i) {
        ++r.statusAttempts;
        if (!nvGspBootCompletionFenceIo(c, NV_GSP_COMPLETION_FENCE_FULL)) return false;
        unsigned char bytes[NV_GSP_MSGQ_TX_HEADER_BYTES];
        if (!nvGspBootCompletionQueueIo(c, false, c.input.layout.statusQueueOffset, bytes, sizeof(bytes))) return false;
        NVU32 header[NV_GSP_MSGQ_TX_HEADER_DWORDS];
        for (NVU32 j = 0; j < NV_GSP_MSGQ_TX_HEADER_DWORDS; ++j) header[j] = nvGspBootCompletionGet32(bytes + j * 4);
        NVGspQueueRxLinkPlan link = {};
        r.lastLinkVerdict = nvGspPlanQueueRxLink(&c.input.layout, NV_GSP_RM_QUEUE_INDEX, header, &link);
        // Honor the actual peer offsets, with enough space for its receive word.
        // This bounded adapter supports the source's SWAP_RX path only.
        if (r.lastLinkVerdict == NV_GSP_QUEUE_INIT_OK &&
            (header[3] < 2 || header[4] >= header[3] || header[5] != NV_GSP_MSGQ_FLAGS_SWAP_RX ||
             (header[6] & 3u) || (header[7] & 3u) || header[6] > header[7] || header[7] - header[6] < 4))
            r.lastLinkVerdict = NV_GSP_QUEUE_INIT_BAD_RX_HEADER;
        r.waitElapsedUs = c.clock.last - start;
        if (r.lastLinkVerdict == NV_GSP_QUEUE_INIT_OK) {
            r.rxMessageCount = header[3]; r.rxHeaderOffset = header[6]; r.rxEntryOffset = header[7];
            if (!nvGspBootCompletionFenceIo(c, NV_GSP_COMPLETION_FENCE_STORE)) return false;
            NVU32 zero = 0;
            const NVGspWprU64 writes = r.writeQueueCalls;
            const bool linked = nvGspBootCompletionSharedWord(c, true,
                c.input.layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, zero);
            r.statusTailIssued = r.writeQueueCalls != writes;
            if (!linked) return false;
            r.statusLinked = true;
            return true;
        }
        // Source checks timeout after osSpinLoop, then dumps logs/checks health.
        const NVU32 remaining = r.waitElapsedUs >= NV_GSP_STATUS_QUEUE_INIT_TIMEOUT_US ? 0 :
            NV_GSP_STATUS_QUEUE_INIT_TIMEOUT_US - (NVU32)r.waitElapsedUs;
        if (remaining && !nvGspBootCompletionDelay(c,
            remaining < c.budget.pollIntervalUs ? remaining : c.budget.pollIntervalUs)) return false;
        r.waitElapsedUs = c.clock.last - start;
        if (r.waitElapsedUs >= NV_GSP_STATUS_QUEUE_INIT_TIMEOUT_US)
            return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_STATUS_TIMEOUT);
        if (!nvGspBootCompletionService(c)) return false;
    }
    return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_ITERATIONS);
}

// Validate the actual transport first. The normalized envelope is local metadata
// for the existing response helper; it is never substituted for received bytes.
static inline bool nvGspBootCompletionClassify(NVGspBootCompletionContext &c)
{
    auto &r = c.result; const unsigned char *raw = c.input.rxScratch;
    r.lastTransportSequence = nvGspBootCompletionGet32(raw + 12);
    if (nvGspBootCompletionChecksum(raw, r.rxRecordBytes))
        return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_CHECKSUM);
    if (r.lastTransportSequence != r.nextRxTransportSequence)
        return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_TRANSPORT_SEQUENCE);
    NVU32 prefix[NV_GSP_RPC_PREFIX_DWORDS] = {};
    prefix[0] = NV_GSP_RPC_MCTP_MAGIC;
    prefix[1] = r.rxRecordBytes - NV_GSP_COMPLETION_OUTER_BYTES + NV_GSP_RPC_OUTER_NO_CC_BYTES;
    prefix[2] = nvGspBootCompletionGet32(raw); prefix[3] = nvGspBootCompletionGet32(raw + 4);
    prefix[4] = r.rxRecordBytes - NV_GSP_COMPLETION_OUTER_BYTES;
    for (NVU32 i = 0; i < NV_GSP_RPC_HEADER_DWORDS; ++i)
        prefix[NV_GSP_RPC_OUTER_NO_CC_DWORDS + i] = nvGspBootCompletionGet32(raw + NV_GSP_COMPLETION_OUTER_BYTES + i * 4);
    r.response = {};
    r.responseVerdict = nvGspValidateRpcResponseNoCc(NV_GSP_MSG_EVENT_GSP_INIT_DONE, 0, prefix, prefix[1], &r.response);
    if (r.responseVerdict != NV_GSP_RPC_RESPONSE_MATCHED_SUCCESS &&
        r.responseVerdict != NV_GSP_RPC_RESPONSE_MATCHED_ERROR && r.responseVerdict != NV_GSP_RPC_RESPONSE_ASYNC_EVENT)
        return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_RECORD);
    // Consumers receive actual 610 geometry, not the legacy adapter's length.
    r.response.recordBytes = r.rxRecordBytes;
    if (r.response.function == NV_GSP_MSG_EVENT_GSP_INIT_DONE && r.response.sequence != 0)
        return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_RPC_SEQUENCE);
    if (r.response.asyncEvent && !nvGspBootCompletionAsyncAllowed(r.response.function))
        return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_EVENT);
    if (r.response.rpcSucceeded) {
        // g_rpc-structures.h:1589-1592, nvtypes.h:272: one-byte NvBool.
        // Future trailing bytes are opaque; the required first byte must exist.
        if (r.rxRecordBytes <= NV_GSP_COMPLETION_PREFIX_BYTES || raw[NV_GSP_COMPLETION_PREFIX_BYTES] > 1)
            return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_INIT_PAYLOAD);
        r.d3Hot = raw[NV_GSP_COMPLETION_PREFIX_BYTES] != 0;
    }
    ++r.recordsObserved;
    if (r.response.matchesExpected) {
        r.initDoneObserved = true; r.initDoneSuccessful = r.response.rpcSucceeded;
    }
    return true;
}

static inline bool nvGspBootCompletionReceive(NVGspBootCompletionContext &c)
{
    auto &r = c.result; const auto &p = c.input;
    r.stage = NV_GSP_COMPLETION_WAIT_INIT_DONE;
    if (!nvGspBootCompletionTick(c)) return false;
    const NVGspWprU64 start = c.clock.last;
    const NVU32 timeout = c.budget.defaultRpcTimeoutUs + c.budget.defaultRpcTimeoutUs / 2;
    for (NVU32 i = 0; i < c.budget.maxReceiveAttempts; ++i) {
        ++r.receiveAttempts; r.rxElementsRead = 0; r.rxRecordElements = 0; r.rxRecordBytes = 0; r.rxRpcBytes = 0;
        r.waitElapsedUs = c.clock.last - start;
        r.responseVerdict = NV_GSP_RPC_RESPONSE_NOT_ATTEMPTED; r.response = {};
        r.consumeIssued = false;
        if (!nvGspBootCompletionFenceIo(c, NV_GSP_COMPLETION_FENCE_FULL)) return false;
        NVU32 head = ~0u;
        if (!nvGspBootCompletionSharedWord(c, false, p.layout.statusQueueOffset + 16, head)) return false;
        r.rxHead = head;
        if (head >= r.rxMessageCount) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_RX_POINTER);
        r.rxAvailable = (head + r.rxMessageCount - r.rxReadPtr) % r.rxMessageCount;
        if (r.rxAvailable) {
            if (!nvGspBootCompletionQueueIo(c, false, p.layout.statusQueueOffset + r.rxEntryOffset +
                r.rxReadPtr * NV_GSP_MSGQ_ENTRY_BYTES, p.rxScratch, NV_GSP_MSGQ_ENTRY_BYTES)) return false;
            ++r.rxElementsRead;
            const NVU32 rpcBytes = nvGspBootCompletionGet32(p.rxScratch + NV_GSP_COMPLETION_OUTER_BYTES + 8);
            r.rxRpcBytes = rpcBytes;
            // Bound the checksum walk AND the existing normalizer before reading
            // more elements. The legacy helper's last eight bytes stay excluded.
            if (rpcBytes < NV_GSP_RPC_HEADER_BYTES || rpcBytes > NV_GSP_QUEUE_ELEMENT_MAX_BYTES - NV_GSP_RPC_OUTER_NO_CC_BYTES) {
                r.responseVerdict = rpcBytes < NV_GSP_RPC_HEADER_BYTES ?
                    NV_GSP_RPC_RESPONSE_BAD_LENGTH : NV_GSP_RPC_RESPONSE_BAD_RECORD_SIZE;
                return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_RECORD);
            }
            r.rxRecordBytes = NV_GSP_COMPLETION_OUTER_BYTES + rpcBytes;
            r.rxRecordElements = (r.rxRecordBytes + NV_GSP_MSGQ_ENTRY_BYTES - 1) / NV_GSP_MSGQ_ENTRY_BYTES;
            if (r.rxRecordElements > r.rxAvailable) ++r.partialRecords;
            else {
                for (NVU32 e = 1; e < r.rxRecordElements; ++e) {
                    const NVU32 slot = (r.rxReadPtr + e) % r.rxMessageCount;
                    if (!nvGspBootCompletionQueueIo(c, false, p.layout.statusQueueOffset + r.rxEntryOffset +
                        slot * NV_GSP_MSGQ_ENTRY_BYTES, p.rxScratch + e * NV_GSP_MSGQ_ENTRY_BYTES, NV_GSP_MSGQ_ENTRY_BYTES)) return false;
                    ++r.rxElementsRead;
                }
                r.waitElapsedUs = c.clock.last - start;
                if (!nvGspBootCompletionClassify(c)) return false;
                if (!nvGspBootCompletionFenceIo(c, NV_GSP_COMPLETION_FENCE_STORE)) return false;
                NVU32 next = (r.rxReadPtr + r.rxRecordElements) % r.rxMessageCount;
                const NVGspWprU64 writes = r.writeQueueCalls;
                const bool consumed = nvGspBootCompletionSharedWord(c, true,
                    p.layout.commandQueueOffset + NV_GSP_MSGQ_RX_HEADER_OFFSET, next);
                r.consumeIssued = r.writeQueueCalls != writes;
                if (!consumed) return false;
                r.rxReadPtr = next; ++r.nextRxTransportSequence; ++r.recordsConsumed;
                if (r.response.matchesExpected) r.initDoneConsumed = true;
                else {
                    if (!nvGspBootCompletionBeginIo(c, NV_GSP_COMPLETION_IO_DISPATCH, r.response.function,
                                                  r.rxRecordBytes - NV_GSP_COMPLETION_PREFIX_BYTES)) return false;
                    ++r.dispatchCalls;
                    if (!nvGspBootCompletionEndIo(c, c.io.dispatchEvent(c.io.ctx, &r.response,
                        p.rxScratch + NV_GSP_COMPLETION_PREFIX_BYTES, r.rxRecordBytes - NV_GSP_COMPLETION_PREFIX_BYTES),
                        NV_GSP_COMPLETION_ERR_DISPATCH)) return false;
                    ++r.asyncDispatched;
                }
                if (!nvGspBootCompletionService(c)) return false;
                r.waitElapsedUs = c.clock.last - start;
                if (r.response.matchesExpected) {
                    if (!r.initDoneSuccessful) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_INIT_STATUS);
                    r.status = NV_GSP_COMPLETION_OBSERVED_INIT_DONE; r.stage = NV_GSP_COMPLETION_END;
                    return true;
                }
                // Drain an available unrelated event without sleeping first.
                r.waitElapsedUs = c.clock.last - start;
                if (r.waitElapsedUs >= timeout) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_INIT_TIMEOUT);
                continue;
            }
        }
        if (!nvGspBootCompletionService(c)) return false;
        r.waitElapsedUs = c.clock.last - start;
        if (r.waitElapsedUs >= timeout) return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_INIT_TIMEOUT);
        if (i + 1 == c.budget.maxReceiveAttempts) break;
        const NVU32 remaining = timeout - (NVU32)r.waitElapsedUs;
        if (!nvGspBootCompletionDelay(c, remaining < c.budget.pollIntervalUs ? remaining : c.budget.pollIntervalUs)) return false;
    }
    return nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_ITERATIONS);
}

// Preflight failures are atomic (return code, *out untouched). Once admitted,
// *out always describes THIS attempt; caller-seeded success is never consulted.
static inline NVGspBootCompletionStatus nvGspRunBootCompletion(
    const NVGspBootCompletionInput *input, const NVGspBootCompletionIo *inputIo,
    const NVGspRunTiming *inputTiming, const NVGspBootCompletionBudget *inputBudget,
    NVGspBootCompletionResult *out)
{
    if (!input || !inputIo || !inputTiming || !inputBudget || !out) return NV_GSP_COMPLETION_ERR_INPUT;
    const NVGspBootCompletionInput p = *input;
    const NVGspBootCompletionIo io = *inputIo;
    const NVGspRunTiming timing = *inputTiming;
    const NVGspBootCompletionBudget budget = *inputBudget;
    if (!io.read32 || !io.write32 || !io.readQueue || !io.writeQueue || !io.fence ||
        !io.validatePayload || !io.dispatchEvent || !io.service || !timing.nowUs || !timing.delayUs)
        return NV_GSP_COMPLETION_ERR_CALLBACK;
    struct Span { const void *address; NVGspWprU64 bytes; };
    if (!p.backing) return NV_GSP_COMPLETION_ERR_BACKING;
    const auto &backing = *p.backing;
    const Span immutable[] = {{input, sizeof(*input)}, {inputIo, sizeof(*inputIo)},
        {inputTiming, sizeof(*inputTiming)}, {inputBudget, sizeof(*inputBudget)},
        {p.prefix, p.prefix ? sizeof(*p.prefix) : 0}, {p.preparation, p.preparation ? sizeof(*p.preparation) : 0},
        {p.backing, sizeof(backing)}, {backing.list, backing.listBytes},
        {backing.rmArgs, backing.rmArgsBytes}, {backing.queuePages, (NVGspWprU64)backing.queuePageCount * sizeof(*backing.queuePages)},
        {p.bootloader, p.bootloaderCapacity}, {p.systemInfo.data, p.systemInfo.capacity}, {p.registry.data, p.registry.capacity}};
    const Span writable[] = {{out, sizeof(*out)}, {p.attempt, p.attempt ? sizeof(*p.attempt) : 0},
        {p.shared, p.sharedCapacity}, {p.txScratch, p.txCapacity}, {p.rxScratch, p.rxCapacity}};
    for (NVU32 i = 0; i < sizeof(writable) / sizeof(writable[0]); ++i) {
        for (const auto &log : backing.logs)
            if (nvFwsecFrtsAliases(writable[i].address, writable[i].bytes, log.cpu, log.bytes))
                return NV_GSP_COMPLETION_ERR_ALIAS;
        for (NVU32 j = 0; j < sizeof(immutable) / sizeof(immutable[0]); ++j)
            if (nvFwsecFrtsAliases(writable[i].address, writable[i].bytes, immutable[j].address, immutable[j].bytes))
                return NV_GSP_COMPLETION_ERR_ALIAS;
        for (NVU32 j = 0; j < i; ++j)
            if (nvFwsecFrtsAliases(writable[i].address, writable[i].bytes, writable[j].address, writable[j].bytes))
                return NV_GSP_COMPLETION_ERR_ALIAS;
    }
    NVGspInitRpcFramePlan rpc = {}; NVGspBootTailPlan tail = {}; NVGspMsgqTxHeaderPlan tx = {};
    const auto admitted = nvGspBootCompletionPreflight(p, budget, rpc, tail, tx);
    if (admitted != NV_GSP_COMPLETION_ACTIVE) return admitted;
    NVGspBootCompletionResult r = {}; r.status = NV_GSP_COMPLETION_ACTIVE;
    r.prefix = *p.prefix; r.falconOs = tail.falconOs; r.retainQueueBacking = true;
    NVGspBootCompletionContext c = {p, io, budget, r, {}};
    c.clock.source = timing; c.clock.maxElapsedUs = budget.maxElapsedUs;
    c.clock.monotonic.sampled = true; c.clock.monotonic.previous = r.prefix.lastClockSample;
    if (!io.allowWrites) r.status = NV_GSP_COMPLETION_DISABLED;
    else {
        p.attempt->used = true;
        do {
            r.stage = NV_GSP_COMPLETION_VALIDATE_PAYLOADS;
            const NVGspBootCompletionPayload payloads[] = {p.systemInfo, p.registry};
            bool validated = true;
            for (NVU32 i = 0; i < NV_GSP_INIT_RPC_COUNT; ++i) {
                if (!nvGspBootCompletionBeginIo(c, NV_GSP_COMPLETION_IO_VALIDATE, rpc.steps[i].function, payloads[i].bytes)) {
                    validated = false; break;
                }
                ++r.validationCalls;
                if (!nvGspBootCompletionEndIo(c, io.validatePayload(io.ctx, rpc.steps[i].function,
                    payloads[i].data, payloads[i].bytes), NV_GSP_COMPLETION_ERR_PAYLOAD)) { validated = false; break; }
            }
            if (!validated) break;
            r.stage = NV_GSP_COMPLETION_CHECK_COMMAND_QUEUE;
            if (!nvGspBootCompletionFenceIo(c, NV_GSP_COMPLETION_FENCE_FULL)) break;
            unsigned char command[NV_GSP_MSGQ_TX_HEADER_BYTES];
            if (!nvGspBootCompletionQueueIo(c, false, p.layout.commandQueueOffset, command, sizeof(command))) break;
            bool cold = true;
            for (NVU32 i = 0; i < NV_GSP_MSGQ_TX_HEADER_DWORDS; ++i)
                if (nvGspBootCompletionGet32(command + i * 4) != tx.dwords[i]) cold = false;
            if (!cold) { nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_COLD_QUEUE); break; }
            r.stage = NV_GSP_COMPLETION_SYSTEM_INFO; r.rpcIndex = NV_GSP_INIT_RPC_STEP_SET_SYSTEM_INFO;
            if (!nvGspBootCompletionSend(c, rpc.steps[r.rpcIndex], p.systemInfo, tx)) break;
            r.stage = NV_GSP_COMPLETION_REGISTRY; r.rpcIndex = NV_GSP_INIT_RPC_STEP_SET_REGISTRY;
            if (!nvGspBootCompletionSend(c, rpc.steps[r.rpcIndex], p.registry, tx)) break;
            r.stage = NV_GSP_COMPLETION_FALCON_OS;
            NVU32 value = tail.falconOs;
            if (!nvGspBootCompletionMmio(c, true, tail.entries[1].reg, value)) break;
            r.falconOsWritten = true; r.stage = NV_GSP_COMPLETION_CPU_STARTED;
            if (!nvGspBootCompletionMmio(c, false, nvGspRiscvReg(NV_PRISCV_RISCV_CPUCTL), value)) break;
            r.riscvCpuctl = value; r.riscvSampled = true;
            r.cpuStarted = nvRiscvIsActive(value);
            if (!r.cpuStarted) {
                if (!nvGspBootCompletionMmio(c, false, NV_PGSP_FALCON_MAILBOX0, value)) break;
                r.mailbox0 = value; r.mailboxSampled = true; r.cpuStarted = nvGspProcessorSuspended(value);
            }
            if (!r.cpuStarted) { nvGspBootCompletionFail(c, NV_GSP_COMPLETION_ERR_NOT_STARTED); break; }
            if (!nvGspBootCompletionLink(c)) break;
            nvGspBootCompletionReceive(c);
        } while (false);
    }
    r.clockCalls = c.clock.samples; r.clockIssue = c.clock.issue; r.lastClockSample = c.clock.last;
    if (c.clock.started && c.clock.last >= c.clock.first) r.elapsedUs = c.clock.last - c.clock.first;
    const bool failed = r.status != NV_GSP_COMPLETION_OBSERVED_INIT_DONE &&
                        r.status != NV_GSP_COMPLETION_DISABLED;
    r.quarantineQueue = failed && r.retainQueueBacking;
    r.quarantinePayloadResources = failed && r.retainPayloadResources;
    *out = r;
    return r.status;
}

#endif // NV_GSP_BOOT_COMPLETION_RUNNER_HPP
