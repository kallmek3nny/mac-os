// SPDX-License-Identifier: MIT
// Unified GA107 normal-boot session joining:
//   1) Cold-boot admission (VBIOS, boot facts, FWSEC fuse, Booter Load, WPR, LibOS)
//   2) Canonical 610.57.04 GspSystemInfo + SET_REGISTRY payload staging & validation
//   3) Prefix execution (FWSEC-FRTS -> GSP prep/LibOS -> SEC2 Booter Load)
//   4) Completion tail execution (init RPCs -> FALCON_OS -> status link -> GSP_INIT_DONE)
//   5) Post-GSP_INIT_DONE 610 RPC session handoff
//   6) Cumulative sticky DMA retention/quarantine obligations across retries/teardown
//
// All large plans, canonical/outgoing init payloads, TX/RX scratch buffers, and
// runner reports live inside an owner-allocated NVGa107NormalBootWorkspace rather
// than on the kernel stack. No IOKit binding, allocation, or direct MMIO here.

#ifndef NV_GA107_NORMAL_BOOT_SESSION_HPP
#define NV_GA107_NORMAL_BOOT_SESSION_HPP

#include "NVGa107NormalBootOwner.hpp"
#include "NVGspInitPayload610.hpp"
#include "NVGspRpc610Session.hpp"

enum NVGa107BootDmaResource {
    NV_GA107_DMA_FWSEC_IMAGE,
    NV_GA107_DMA_BOOTER_IMAGE,
    NV_GA107_DMA_WPR_METADATA,
    NV_GA107_DMA_WPR_BACKING,      // Radix3 tree, 4 KiB signature, and RISC-V bootloader
    NV_GA107_DMA_LIBOS_LIST,
    NV_GA107_DMA_LIBOS_BACKING,    // 8 LibOS logs, RMARGS page, and queue PTE targets
    NV_GA107_DMA_QUEUE_SHARED,
    NV_GA107_DMA_PAYLOAD_RESOURCES
};

// Monotonic sticky obligation ledger owned across attempts and teardown.
// A later refused, dry, or failed call can only OR new obligations into this
// ledger; it can never clear a previously acquired retain or quarantine bit.
struct NVGa107BootObligations {
    bool retainFwsecFirmware;
    bool quarantineFwsecFirmware;
    bool retainBooterFirmware;
    bool quarantineBooterFirmware;
    bool retainWprMetadata;
    bool quarantineWprMetadata;
    bool retainWprReferencedBacking;
    bool quarantineWprReferencedBacking;
    bool retainLibosList;
    bool retainLibosReferencedBacking;
    bool quarantineLibos;
    bool retainQueueBacking;
    bool quarantineQueue;
    bool retainPayloadResources;
    bool quarantinePayloadResources;
    bool quarantineGsp;
    bool quarantineSec2;
    bool promRestorePending;
};

static inline void nvGa107AccumulatePrefixObligations(
    NVGa107BootObligations &obligations,
    const NVGspBootPrefixOwnerResult &ownerResult)
{
    if (ownerResult.kind != NV_GSP_PREFIX_OWNER_EXECUTION) return;
    const auto &r = ownerResult.report;
    obligations.retainFwsecFirmware          |= r.retainFwsecFirmware;
    obligations.quarantineFwsecFirmware      |= r.quarantineFwsecFirmware;
    obligations.retainBooterFirmware         |= r.retainBooterFirmware;
    obligations.quarantineBooterFirmware     |= r.quarantineBooterFirmware;
    obligations.retainWprMetadata            |= r.retainWprMetadata;
    obligations.quarantineWprMetadata        |= r.quarantineWprMetadata;
    obligations.retainWprReferencedBacking   |= r.retainWprReferencedBacking;
    obligations.quarantineWprReferencedBacking |= r.quarantineWprReferencedBacking;
    obligations.retainLibosList              |= r.retainLibosList;
    obligations.retainLibosReferencedBacking |= r.retainLibosReferencedBacking;
    obligations.quarantineLibos              |= r.quarantineLibos;
    obligations.quarantineGsp                |= r.quarantineGsp;
    obligations.quarantineSec2               |= r.quarantineSec2;
}

static inline void nvGa107AccumulateCompletionObligations(
    NVGa107BootObligations &obligations,
    const NVGspBootCompletionResult &completion)
{
    obligations.retainQueueBacking         |= completion.retainQueueBacking;
    obligations.quarantineQueue            |= completion.quarantineQueue;
    obligations.retainPayloadResources     |= completion.retainPayloadResources;
    obligations.quarantinePayloadResources |= completion.quarantinePayloadResources;
}

static inline bool nvGa107BootResourceReleasable(
    const NVGa107BootObligations &o,
    NVGa107BootDmaResource resource)
{
    switch (resource) {
    case NV_GA107_DMA_FWSEC_IMAGE:
        return !o.retainFwsecFirmware && !o.quarantineFwsecFirmware;
    case NV_GA107_DMA_BOOTER_IMAGE:
        return !o.retainBooterFirmware && !o.quarantineBooterFirmware;
    case NV_GA107_DMA_WPR_METADATA:
        return !o.retainWprMetadata && !o.quarantineWprMetadata;
    case NV_GA107_DMA_WPR_BACKING:
        return !o.retainWprReferencedBacking && !o.quarantineWprReferencedBacking;
    case NV_GA107_DMA_LIBOS_LIST:
        return !o.retainLibosList && !o.quarantineLibos;
    case NV_GA107_DMA_LIBOS_BACKING:
        return !o.retainLibosReferencedBacking && !o.quarantineLibos;
    case NV_GA107_DMA_QUEUE_SHARED:
        return !o.retainQueueBacking && !o.retainLibosReferencedBacking &&
               !o.quarantineQueue && !o.quarantineLibos;
    case NV_GA107_DMA_PAYLOAD_RESOURCES:
        return !o.retainPayloadResources && !o.quarantinePayloadResources;
    default:
        return false;
    }
}

static inline bool nvGa107BootProviderMustStayPinned(const NVGa107BootObligations &o)
{
    return !nvGa107BootResourceReleasable(o, NV_GA107_DMA_FWSEC_IMAGE) ||
           !nvGa107BootResourceReleasable(o, NV_GA107_DMA_BOOTER_IMAGE) ||
           !nvGa107BootResourceReleasable(o, NV_GA107_DMA_WPR_METADATA) ||
           !nvGa107BootResourceReleasable(o, NV_GA107_DMA_WPR_BACKING) ||
           !nvGa107BootResourceReleasable(o, NV_GA107_DMA_LIBOS_LIST) ||
           !nvGa107BootResourceReleasable(o, NV_GA107_DMA_LIBOS_BACKING) ||
           !nvGa107BootResourceReleasable(o, NV_GA107_DMA_QUEUE_SHARED) ||
           !nvGa107BootResourceReleasable(o, NV_GA107_DMA_PAYLOAD_RESOURCES) ||
           o.quarantineGsp || o.quarantineSec2 || o.promRestorePending;
}

enum NVGa107NormalBootSessionStage {
    NV_GA107_BOOT_SESSION_STAGE_INPUT,
    NV_GA107_BOOT_SESSION_STAGE_ADMISSION,
    NV_GA107_BOOT_SESSION_STAGE_IDENTITY_BINDING,
    NV_GA107_BOOT_SESSION_STAGE_LIBOS,
    NV_GA107_BOOT_SESSION_STAGE_PAYLOADS,
    NV_GA107_BOOT_SESSION_STAGE_PREFIX_COMPOSITION,
    NV_GA107_BOOT_SESSION_STAGE_COMPLETION_PREFLIGHT,
    NV_GA107_BOOT_SESSION_STAGE_PREFIX_EXECUTION,
    NV_GA107_BOOT_SESSION_STAGE_COMPLETION_EXECUTION,
    NV_GA107_BOOT_SESSION_STAGE_RPC_HANDOFF,
    NV_GA107_BOOT_SESSION_STAGE_COMPLETE
};

enum NVGa107NormalBootSessionStatus {
    NV_GA107_BOOT_SESSION_NOT_ATTEMPTED,
    NV_GA107_BOOT_SESSION_DRY_REHEARSED,
    NV_GA107_BOOT_SESSION_OBSERVED_INIT_DONE,
    NV_GA107_BOOT_SESSION_ERR_INPUT,
    NV_GA107_BOOT_SESSION_ERR_ALIAS,
    NV_GA107_BOOT_SESSION_ERR_REUSED,
    NV_GA107_BOOT_SESSION_ERR_QUARANTINED,
    NV_GA107_BOOT_SESSION_ERR_ADMISSION,
    NV_GA107_BOOT_SESSION_ERR_IDENTITY_MISMATCH,
    NV_GA107_BOOT_SESSION_ERR_LIBOS,
    NV_GA107_BOOT_SESSION_ERR_SYSTEM_INFO,
    NV_GA107_BOOT_SESSION_ERR_REGISTRY,
    NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION,
    NV_GA107_BOOT_SESSION_ERR_COMPLETION_PREFLIGHT,
    NV_GA107_BOOT_SESSION_ERR_PREFIX_EXECUTION,
    NV_GA107_BOOT_SESSION_ERR_COMPLETION_EXECUTION,
    NV_GA107_BOOT_SESSION_ERR_RPC_HANDOFF
};

static inline const char *nvGa107NormalBootSessionStatusName(NVGa107NormalBootSessionStatus s)
{
    switch (s) {
    case NV_GA107_BOOT_SESSION_NOT_ATTEMPTED:            return "not-attempted";
    case NV_GA107_BOOT_SESSION_DRY_REHEARSED:            return "dry-rehearsed";
    case NV_GA107_BOOT_SESSION_OBSERVED_INIT_DONE:       return "observed-init-done";
    case NV_GA107_BOOT_SESSION_ERR_INPUT:                return "null-input";
    case NV_GA107_BOOT_SESSION_ERR_ALIAS:                return "alias";
    case NV_GA107_BOOT_SESSION_ERR_REUSED:               return "session-already-attempted";
    case NV_GA107_BOOT_SESSION_ERR_QUARANTINED:          return "prior-quarantine";
    case NV_GA107_BOOT_SESSION_ERR_ADMISSION:            return "admission";
    case NV_GA107_BOOT_SESSION_ERR_IDENTITY_MISMATCH:    return "boot-facts-mismatch";
    case NV_GA107_BOOT_SESSION_ERR_LIBOS:                return "libos-backing";
    case NV_GA107_BOOT_SESSION_ERR_SYSTEM_INFO:          return "system-info-610";
    case NV_GA107_BOOT_SESSION_ERR_REGISTRY:             return "registry-610";
    case NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION:   return "prefix-composition";
    case NV_GA107_BOOT_SESSION_ERR_COMPLETION_PREFLIGHT: return "completion-preflight";
    case NV_GA107_BOOT_SESSION_ERR_PREFIX_EXECUTION:     return "prefix-execution";
    case NV_GA107_BOOT_SESSION_ERR_COMPLETION_EXECUTION: return "completion-execution";
    case NV_GA107_BOOT_SESSION_ERR_RPC_HANDOFF:          return "rpc-handoff";
    default:                                             return "unknown";
    }
}

// Owner-allocated workspace keeping large plans, canonical/outgoing init
// payloads, TX/RX scratch buffers, and detailed runner reports off the stack.
struct NVGa107NormalBootWorkspace {
    NVGa107NormalBootInputs admitted;
    NVGa107NormalBootPlans plans;
    NVGspBootPrefixInput prefixInput;
    NVGspBootPrefixOwnerResult prefixResult;
    NVGspBootCompletionAttempt completionAttempt;
    NVGspBootCompletionResult completionResult;
    unsigned char canonicalSystemInfo[NV_GSP_SYSTEM_INFO_610_BYTES];
    unsigned char outgoingSystemInfo[NV_GSP_SYSTEM_INFO_610_BYTES];
    unsigned char canonicalRegistry[NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC];
    unsigned char outgoingRegistry[NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC];
    NVU32 registryBytes;
    unsigned char txScratch[NV_GSP_QUEUE_ELEMENT_MAX_BYTES];
    unsigned char rxScratch[NV_GSP_QUEUE_ELEMENT_MAX_BYTES];
};

// Persistent per-owner state across calls. Zero-initialize once for a boot
// generation and never reset while any obligation remains active.
struct NVGa107NormalBootSessionState {
    bool enabledAttemptUsed;
    NVGa107BootObligations obligations;
};

struct NVGa107NormalBootSessionInput {
    NVGa107NormalBootAttemptInput prefix;
    const NVGa107SystemInfo610Source *systemInfoSource;
    const NVGspRegistry610Entry *registryEntries;
    NVU32 registryEntryCount;
    // Carried independently of which VBIOS image was selected if acquisition
    // may have written the PROM gate register.
    bool captureIssuedPromGateStore;
};

// Single authoritative allowWrites gate shared across prefix and completion.
// Callers must set prefix.allowWrites == completion.allowWrites == allowWrites;
// any mismatch refuses atomically before hardware IO. completion.validatePayload
// is an optional secondary observer invoked only after canonical 610 validation.
struct NVGa107NormalBootSessionIo {
    NVGspBootIo prefix;
    NVGspBootCompletionIo completion;
    bool allowWrites;
};

struct NVGa107NormalBootSessionBudget {
    NVGspBootPrefixBudget prefix;
    NVGspBootCompletionBudget completion;
};

struct NVGa107NormalBootSessionResult {
    NVGa107NormalBootSessionStatus status;
    NVGa107NormalBootSessionStage stage;
    NVGa107BootInputsVerdict admission;
    NVGspInitPayloadVerdict systemInfoVerdict;
    NVGspInitPayloadVerdict registryVerdict;
    NVGa107NormalBootPrefixVerdict composition;
    NVGspBootPrefixStatus prefixStatus;
    NVGspBootCompletionStatus completionStatus;
    NVGspRpc610Status rpcHandoffStatus;
    NVU32 systemInfoBytes;
    NVU32 registryBytes;
    NVU32 firstPlannedFwsecWriteIndex;
    NVFwsecFrtsExecStep firstPlannedFwsecWrite;
    NVGa107BootObligations obligations;
    bool rpcSessionReady;
    NVGspRpc610Session rpcSession;
};

static inline bool nvGa107BootFactsEqual(const NVGa107BootFacts &a, const NVGa107BootFacts &b)
{
    return a.pciVendorId == b.pciVendorId &&
           a.pciDeviceId == b.pciDeviceId &&
           a.chipId0 == b.chipId0 &&
           a.boot42 == b.boot42 &&
           a.debugFuseRaw == b.debugFuseRaw &&
           a.bar0WidthRaw == b.bar0WidthRaw &&
           a.gspHwcfg2 == b.gspHwcfg2 &&
           a.gsp.raw == b.gsp.raw &&
           a.gsp.imemBytes == b.gsp.imemBytes &&
           a.gsp.dmemBytes == b.gsp.dmemBytes &&
           a.sec2.raw == b.sec2.raw &&
           a.sec2.imemBytes == b.sec2.imemBytes &&
           a.sec2.dmemBytes == b.sec2.dmemBytes &&
           a.targetConfirmed == b.targetConfirmed &&
           a.debugFuseReadable == b.debugFuseReadable &&
           a.useDebugFwsec == b.useDebugFwsec;
}

struct NVGa107SessionPayloadValidatorCtx {
    NVGspInitPayload610Expected expected;
    NVU32 (*extraValidate)(void *, NVU32, const unsigned char *, NVU32);
    void *extraCtx;
};

static inline NVU32 nvGa107SessionValidatePayloadTrampoline(
    void *opaque, NVU32 function, const unsigned char *data, NVU32 bytes)
{
    if (!opaque) return 1u;
    const auto &v = *static_cast<const NVGa107SessionPayloadValidatorCtx *>(opaque);
    if (nvGspValidateInitPayload610(v.expected, function, data, bytes) != NV_GSP_INIT_PAYLOAD_OK)
        return 1u;
    if (v.extraValidate) return v.extraValidate(v.extraCtx, function, data, bytes);
    return 0u;
}

// Forward completion callbacks to the caller while forcing validatePayload
// through our canonical 610 validator bound to workspace->canonical*.
struct NVGa107SessionCompletionAdapter {
    const NVGspBootCompletionIo *io;
    NVGa107SessionPayloadValidatorCtx validator;

    static NVU32 read32(void *p, NVU32 reg, NVU32 *val)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return a.io->read32(a.io->ctx, reg, val);
    }
    static NVU32 write32(void *p, NVU32 reg, NVU32 val)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return a.io->write32(a.io->ctx, reg, val);
    }
    static NVU32 readQueue(void *p, const unsigned char *shared, NVU32 off,
                           unsigned char *dst, NVU32 n, NVU32 *done)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return a.io->readQueue(a.io->ctx, shared, off, dst, n, done);
    }
    static NVU32 writeQueue(void *p, unsigned char *shared, NVU32 off,
                            const unsigned char *src, NVU32 n, NVU32 *done)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return a.io->writeQueue(a.io->ctx, shared, off, src, n, done);
    }
    static NVU32 fence(void *p, NVGspBootCompletionFence kind)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return a.io->fence(a.io->ctx, kind);
    }
    static NVU32 validatePayload(void *p, NVU32 fn, const unsigned char *data, NVU32 bytes)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return nvGa107SessionValidatePayloadTrampoline(const_cast<NVGa107SessionPayloadValidatorCtx *>(&a.validator),
                                                       fn, data, bytes);
    }
    static NVU32 dispatchEvent(void *p, const NVGspRpcResponsePlan *plan,
                               const unsigned char *data, NVU32 bytes)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return a.io->dispatchEvent(a.io->ctx, plan, data, bytes);
    }
    static NVU32 service(void *p, NVGspBootCompletionHealth *health)
    {
        const auto &a = *static_cast<const NVGa107SessionCompletionAdapter *>(p);
        return a.io->service(a.io->ctx, health);
    }
};

// Static completion preflight run BEFORE any prefix MMIO write so an invalid
// completion budget, missing callback, bad bootloader, or insufficient queue
// capacity refuses atomically with zero hardware writes and zero quarantine.
static inline bool nvGa107SessionCompletionPreflightStatic(
    const NVGa107NormalBootSessionIo &io,
    const NVGspRunTiming &timing,
    const NVGspBootCompletionBudget &budget,
    const NVGspBootPreparePlan &gspPlan,
    const NVGspWprBootloaderBacking &bootloader,
    const NVGspQueuePlan &layout,
    const NVGspLibos610Backing &libos,
    NVU32 systemInfoBytes,
    NVU32 registryBytes)
{
    const auto &c = io.completion;
    if (!c.read32 || !c.write32 || !c.readQueue || !c.writeQueue ||
        !c.fence || !c.dispatchEvent || !c.service || !timing.nowUs || !timing.delayUs)
        return false;
    if (nvGspValidateBootPrepare(&gspPlan) != NV_GSP_PREP_OK) return false;
    if (!bootloader.container || !bootloader.containerBytes ||
        !nvGspIsGa107Bootloader610(bootloader.container, bootloader.containerBytes))
        return false;
    NVGspBootTailPlan tail = {};
    if (nvGspPlanGa107BootFalconOsTail(&gspPlan.writes, bootloader.container,
                                      bootloader.containerBytes, &tail) != NV_GSP_BOOT_WRITELIST_OK)
        return false;
    NVGspInitRpcFramePlan rpc = {};
    if (nvGspPlanInitRpcsNoCc(0u, systemInfoBytes, registryBytes, &rpc) != NV_GSP_INIT_RPC_PLAN_OK)
        return false;
    NVGspMsgqTxHeaderPlan tx = {};
    if (!nvGspBootCompletionLayoutValid(layout) ||
        nvGspBuildMsgqTxHeader(layout.commandQueueBytes, &tx) != NV_GSP_QUEUE_TX_OK)
        return false;
    NVU32 totalElements = 0u;
    for (NVU32 i = 0u; i < rpc.count; ++i) {
        const NVU32 bytes = NV_GSP_COMPLETION_OUTER_BYTES + rpc.steps[i].frame.rpcBytes;
        const NVU32 elements = (bytes + NV_GSP_MSGQ_ENTRY_BYTES - 1u) / NV_GSP_MSGQ_ENTRY_BYTES;
        if (elements * NV_GSP_MSGQ_ENTRY_BYTES > NV_GSP_QUEUE_ELEMENT_MAX_BYTES) return false;
        totalElements += elements;
    }
    if (totalElements >= tx.messageCount) return false;
    if (!nvGspLibos610BackingMatches(layout, libos) ||
        libos.listAddress != gspPlan.writes.libosListGpuAddress)
        return false;
    const NVGspWprU64 rpcTimeout = (NVGspWprU64)budget.defaultRpcTimeoutUs + budget.defaultRpcTimeoutUs / 2u;
    if (!budget.defaultRpcTimeoutUs || rpcTimeout > 0xffffffffull || !budget.maxElapsedUs ||
        !budget.pollIntervalUs || budget.pollIntervalUs > rpcTimeout ||
        budget.pollIntervalUs > NV_GSP_STATUS_QUEUE_INIT_TIMEOUT_US ||
        !budget.maxStatusAttempts || budget.maxStatusAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS ||
        !budget.maxReceiveAttempts || budget.maxReceiveAttempts > NV_GSP_RUN_MAX_WAIT_ITERATIONS)
        return false;
    return true;
}

static inline bool nvGa107SessionAliasesAny(
    const void *target, NVGspWprU64 targetBytes,
    const NVGa107NormalBootSessionInput &input,
    const NVGa107NormalBootSessionIo *io,
    const NVGspRunTiming *timing,
    const NVGa107NormalBootSessionBudget *budget)
{
    if (nvFwsecFrtsAliases(target, targetBytes, &input, sizeof(input)) ||
        nvFwsecFrtsAliases(target, targetBytes, io, sizeof(*io)) ||
        nvFwsecFrtsAliases(target, targetBytes, timing, sizeof(*timing)) ||
        nvFwsecFrtsAliases(target, targetBytes, budget, sizeof(*budget)) ||
        (input.prefix.facts && nvFwsecFrtsAliases(target, targetBytes, input.prefix.facts, sizeof(*input.prefix.facts))) ||
        (input.prefix.fuse && nvFwsecFrtsAliases(target, targetBytes, input.prefix.fuse, sizeof(*input.prefix.fuse))) ||
        (input.prefix.capture && nvFwsecFrtsAliases(target, targetBytes, input.prefix.capture, sizeof(*input.prefix.capture))) ||
        (input.prefix.capture && input.prefix.capture->image && input.prefix.capture->imageBytes &&
         nvFwsecFrtsAliases(target, targetBytes, input.prefix.capture->image, input.prefix.capture->imageBytes)) ||
        (input.prefix.mapping && nvFwsecFrtsAliases(target, targetBytes, input.prefix.mapping, sizeof(*input.prefix.mapping))) ||
        (input.prefix.sources && nvFwsecFrtsAliases(target, targetBytes, input.prefix.sources, sizeof(*input.prefix.sources))) ||
        (input.prefix.queue && nvFwsecFrtsAliases(target, targetBytes, input.prefix.queue, sizeof(*input.prefix.queue))) ||
        (input.systemInfoSource && nvFwsecFrtsAliases(target, targetBytes, input.systemInfoSource, sizeof(*input.systemInfoSource))))
        return true;

    if (input.prefix.sources) {
        const auto &s = *input.prefix.sources;
        if (nvFwsecFrtsAliases(target, targetBytes, s.planSources.fwsecPrivateImage, s.planSources.fwsecPrivateImageBytes) ||
            nvFwsecFrtsAliases(target, targetBytes, s.planSources.booterContainer, s.planSources.booterContainerBytes) ||
            nvFwsecFrtsAliases(target, targetBytes, s.planSources.booterPrivateImage, s.planSources.booterPrivateImageBytes) ||
            nvFwsecFrtsAliases(target, targetBytes, s.bootloader.container, s.bootloader.containerBytes) ||
            nvFwsecFrtsAliases(target, targetBytes, s.bootloader.mapped, s.bootloader.mappedBytes))
            return true;
    }
    if (input.prefix.libos) {
        const auto &l = *input.prefix.libos;
        if (nvFwsecFrtsAliases(target, targetBytes, &l, sizeof(l)) ||
            nvFwsecFrtsAliases(target, targetBytes, l.list, l.listBytes) ||
            nvFwsecFrtsAliases(target, targetBytes, l.rmArgs, l.rmArgsBytes) ||
            nvFwsecFrtsAliases(target, targetBytes, l.shared, l.sharedBytes) ||
            nvFwsecFrtsAliases(target, targetBytes, l.queuePages,
                               (NVGspWprU64)l.queuePageCount * sizeof(*l.queuePages)))
            return true;
        for (const auto &log : l.logs)
            if (nvFwsecFrtsAliases(target, targetBytes, log.cpu, log.bytes)) return true;
    }
    if (input.registryEntries && input.registryEntryCount) {
        if (input.registryEntryCount > NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC / NV_GSP_REGISTRY_610_ENTRY_BYTES)
            return false; // let registry builder report NV_GSP_INIT_PAYLOAD_SIZE
        if (nvFwsecFrtsAliases(target, targetBytes, input.registryEntries,
                               (NVGspWprU64)input.registryEntryCount * sizeof(*input.registryEntries)))
            return true;
        for (NVU32 i = 0u; i < input.registryEntryCount; ++i) {
            const auto &e = input.registryEntries[i];
            if (e.name && e.nameBytes && e.nameBytes <= NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC &&
                nvFwsecFrtsAliases(target, targetBytes, e.name, e.nameBytes))
                return true;
            if (e.data && e.dataBytes && e.dataBytes <= NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC &&
                nvFwsecFrtsAliases(target, targetBytes, e.data, e.dataBytes))
                return true;
        }
    }
    return false;
}

// Run one complete GA107 normal-boot session from admission through either:
//   - DRY_REHEARSED (allowWrites == false, zero callbacks, zero quarantine), or
//   - OBSERVED_INIT_DONE (allowWrites == true, prefix + completion + live 610 RPC session).
//
// Persistent obligations in *state are strictly monotonic and never cleared.
static inline NVGa107NormalBootSessionStatus nvGa107RunNormalBootSession(
    const NVGa107NormalBootSessionInput *input,
    const NVGa107NormalBootSessionIo *io,
    const NVGspRunTiming *timing,
    const NVGa107NormalBootSessionBudget *budget,
    NVGa107NormalBootWorkspace *workspace,
    NVGa107NormalBootSessionState *state,
    NVGa107NormalBootSessionResult *out)
{
    if (!out) return NV_GA107_BOOT_SESSION_ERR_INPUT;
    NVGa107NormalBootSessionResult res = {};
    res.status = NV_GA107_BOOT_SESSION_NOT_ATTEMPTED;
    res.stage = NV_GA107_BOOT_SESSION_STAGE_INPUT;
    res.firstPlannedFwsecWriteIndex = NV_GSP_PREFIX_NO_PLANNED_WRITE;

    if (!input || !io || !timing || !budget || !workspace || !state) {
        res.status = NV_GA107_BOOT_SESSION_ERR_INPUT;
        *out = res;
        return res.status;
    }

    // Record independent PROM restore obligation immediately so even an early
    // refusal preserves it for owner teardown.
    if (input->captureIssuedPromGateStore)
        state->obligations.promRestorePending = true;
    res.obligations = state->obligations;

    if (nvFwsecFrtsAliases(workspace, sizeof(*workspace), state, sizeof(*state)) ||
        nvFwsecFrtsAliases(workspace, sizeof(*workspace), out, sizeof(*out)) ||
        nvFwsecFrtsAliases(state, sizeof(*state), out, sizeof(*out)) ||
        nvGa107SessionAliasesAny(workspace, sizeof(*workspace), *input, io, timing, budget) ||
        nvGa107SessionAliasesAny(state, sizeof(*state), *input, io, timing, budget) ||
        nvGa107SessionAliasesAny(out, sizeof(*out), *input, io, timing, budget)) {
        res.status = NV_GA107_BOOT_SESSION_ERR_ALIAS;
        *out = res;
        return res.status;
    }

    if (io->prefix.allowWrites != io->allowWrites ||
        io->completion.allowWrites != io->allowWrites) {
        res.status = NV_GA107_BOOT_SESSION_ERR_INPUT;
        *out = res;
        return res.status;
    }

    if (io->allowWrites) {
        if (state->enabledAttemptUsed) {
            res.status = NV_GA107_BOOT_SESSION_ERR_REUSED;
            *out = res;
            return res.status;
        }
        const auto &o = state->obligations;
        if (o.quarantineGsp || o.quarantineSec2 || o.quarantineLibos || o.quarantineQueue ||
            o.quarantineWprMetadata || o.quarantineWprReferencedBacking ||
            o.quarantineFwsecFirmware || o.quarantineBooterFirmware) {
            res.status = NV_GA107_BOOT_SESSION_ERR_QUARANTINED;
            *out = res;
            return res.status;
        }
    }

    // 1. Cold-boot admission into owner-held workspace.
    res.stage = NV_GA107_BOOT_SESSION_STAGE_ADMISSION;
    workspace->admitted = {};
    res.admission = nvGa107BuildNormalBootInputs(
        input->prefix.facts, input->prefix.fuse, input->prefix.capture,
        input->prefix.sources ? &input->prefix.sources->wprMetadata : nullptr,
        input->prefix.mapping, &workspace->admitted);
    if (res.admission != NV_GA107_BOOT_INPUTS_OK) {
        res.status = NV_GA107_BOOT_SESSION_ERR_ADMISSION;
        *out = res;
        return res.status;
    }

    // 2. Bind SystemInfo610 source to the EXACT same observed boot facts.
    res.stage = NV_GA107_BOOT_SESSION_STAGE_IDENTITY_BINDING;
    if (!input->systemInfoSource ||
        !nvGa107BootFactsEqual(*input->prefix.facts, input->systemInfoSource->boot)) {
        res.status = NV_GA107_BOOT_SESSION_ERR_IDENTITY_MISMATCH;
        *out = res;
        return res.status;
    }

    // 3. Verify prepared 610 LibOS backing and DMA disjointness.
    res.stage = NV_GA107_BOOT_SESSION_STAGE_LIBOS;
    if (!input->prefix.libos || !input->prefix.queue ||
        !nvGspQueuePlan610Valid(*input->prefix.queue) ||
        input->prefix.libos->listAddress != input->prefix.sources->libosListDmaAddress ||
        input->prefix.libos->listBytes != input->prefix.sources->libosListMappingBytes ||
        !nvGspLibos610BackingMatches(*input->prefix.queue, *input->prefix.libos) ||
        !nvGa107LibosDmaDisjoint(*input->prefix.libos, *input->prefix.mapping, *input->prefix.sources)) {
        res.status = NV_GA107_BOOT_SESSION_ERR_LIBOS;
        *out = res;
        return res.status;
    }

    // 4. Stage canonical 610 init payloads and disjoint outgoing copies BEFORE any MMIO.
    res.stage = NV_GA107_BOOT_SESSION_STAGE_PAYLOADS;
    res.systemInfoVerdict = nvGa107BuildSystemInfo610(
        *input->systemInfoSource, workspace->canonicalSystemInfo, sizeof(workspace->canonicalSystemInfo));
    if (res.systemInfoVerdict != NV_GSP_INIT_PAYLOAD_OK) {
        res.status = NV_GA107_BOOT_SESSION_ERR_SYSTEM_INFO;
        *out = res;
        return res.status;
    }
    res.systemInfoBytes = NV_GSP_SYSTEM_INFO_610_BYTES;

    NVU32 writtenRegistry = 0u;
    res.registryVerdict = nvGspBuildRegistry610(
        input->registryEntries, input->registryEntryCount,
        workspace->canonicalRegistry, sizeof(workspace->canonicalRegistry), &writtenRegistry);
    if (res.registryVerdict != NV_GSP_INIT_PAYLOAD_OK) {
        res.status = NV_GA107_BOOT_SESSION_ERR_REGISTRY;
        *out = res;
        return res.status;
    }
    workspace->registryBytes = writtenRegistry;
    res.registryBytes = writtenRegistry;

    for (NVU32 i = 0u; i < NV_GSP_SYSTEM_INFO_610_BYTES; ++i)
        workspace->outgoingSystemInfo[i] = workspace->canonicalSystemInfo[i];
    for (NVU32 i = 0u; i < writtenRegistry; ++i)
        workspace->outgoingRegistry[i] = workspace->canonicalRegistry[i];

    const NVGspInitPayload610Expected expectedPayloads = {
        workspace->canonicalSystemInfo, workspace->canonicalRegistry, writtenRegistry
    };
    if (nvGspValidateInitPayload610(expectedPayloads, NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO,
                                    workspace->outgoingSystemInfo, NV_GSP_SYSTEM_INFO_610_BYTES) !=
            NV_GSP_INIT_PAYLOAD_OK ||
        nvGspValidateInitPayload610(expectedPayloads, NV_GSP_INIT_RPC_FN_SET_REGISTRY,
                                    workspace->outgoingRegistry, writtenRegistry) !=
            NV_GSP_INIT_PAYLOAD_OK) {
        res.status = NV_GA107_BOOT_SESSION_ERR_REGISTRY;
        *out = res;
        return res.status;
    }

    // 5. Compose the full prefix plan directly inside owner-held workspace
    //    (avoiding stack-allocated NVGa107NormalBootPlans / NVGspBootPrefixInput).
    res.stage = NV_GA107_BOOT_SESSION_STAGE_PREFIX_COMPOSITION;
    workspace->plans = {};
    workspace->prefixInput = {};
    const auto &src = *input->prefix.sources;
    if (src.planSources.wprMetaDmaAddress != src.wprMetadataDmaAddress ||
        src.planSources.wprMetaDmaAddress != workspace->admitted.wprMetaDmaAddress) {
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING;
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
        *out = res;
        return res.status;
    }
    if (src.wprMetadataMappingBytes < NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES ||
        src.libosListMappingBytes < NV_GSP_LIBOS_INIT_LIST_BYTES ||
        (src.wprMetadataDmaAddress & (NV_GSP_WPR_SYSMEM_PAGE_BYTES - 1u)) ||
        (src.libosListDmaAddress & (NV_GSP_LIBOS_INIT_LIST_BYTES - 1u)) ||
        !nvGspBootPrefixSpanValid({src.wprMetadataDmaAddress, src.wprMetadataMappingBytes}) ||
        !nvGspBootPrefixSpanValid({src.libosListDmaAddress, src.libosListMappingBytes})) {
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING;
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
        *out = res;
        return res.status;
    }
    if (nvGa107PlanNormalBoot(&workspace->admitted, &src.planSources, &workspace->plans) !=
            NV_GA107_NORMAL_BOOT_PLANS_OK ||
        !workspace->plans.valid) {
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_PLANS;
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
        *out = res;
        return res.status;
    }
    workspace->prefixInput.fwsec = workspace->plans.fwsec;
    workspace->prefixInput.sec2 = workspace->plans.sec2;
    if (nvGspPlanGa107BootPrepare(
            workspace->admitted.fwsecRuntime.chipId0,
            src.libosListDmaAddress,
            workspace->admitted.fwsecRuntime.waitTimeoutUs,
            &workspace->prefixInput.gsp) != NV_GSP_PREP_OK) {
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_GSP_PLAN;
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
        *out = res;
        return res.status;
    }
    {
        const unsigned char *haveMeta = reinterpret_cast<const unsigned char *>(&src.wprMetadata);
        const unsigned char *fwMeta = reinterpret_cast<const unsigned char *>(workspace->admitted.fwsec.wprMeta);
        for (NVU32 i = 0u; i < sizeof(src.wprMetadata); ++i) {
            if (fwMeta[i] != haveMeta[i]) {
                res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA;
                res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
                *out = res;
                return res.status;
            }
        }
    }
    workspace->prefixInput.bindings = {
        src.wprImageInput,
        src.wprMetadata,
        src.wprMetadataDmaAddress,
        src.wprMetadataMappingBytes,
        src.libosListDmaAddress,
        src.libosListMappingBytes,
        src.bootloader
    };
    switch (nvGspBootPrefixValidateBindings(workspace->prefixInput)) {
    case NV_GSP_PREFIX_ACTIVE:
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_OK;
        break;
    case NV_GSP_PREFIX_ERR_METADATA:
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_METADATA;
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
        *out = res;
        return res.status;
    case NV_GSP_PREFIX_ERR_MAPPING:
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_MAPPING;
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
        *out = res;
        return res.status;
    default:
        res.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_BINDING;
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_COMPOSITION;
        *out = res;
        return res.status;
    }

    // 6. Static completion preflight BEFORE any prefix write can touch hardware.
    res.stage = NV_GA107_BOOT_SESSION_STAGE_COMPLETION_PREFLIGHT;
    if (!nvGa107SessionCompletionPreflightStatic(
            *io, *timing, budget->completion, workspace->prefixInput.gsp,
            input->prefix.sources->bootloader, *input->prefix.queue, *input->prefix.libos,
            NV_GSP_SYSTEM_INFO_610_BYTES, writtenRegistry)) {
        res.status = NV_GA107_BOOT_SESSION_ERR_COMPLETION_PREFLIGHT;
        *out = res;
        return res.status;
    }

    // 7. Execute prefix (dry rehearsal when !allowWrites, live execution when allowWrites).
    res.stage = NV_GA107_BOOT_SESSION_STAGE_PREFIX_EXECUTION;
    if (!io->prefix.read32 || !io->prefix.write32) {
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_EXECUTION;
        res.prefixStatus = NV_GSP_PREFIX_ERR_IO;
        *out = res;
        return res.status;
    }
    const NVGspBootIo prefixIo = {
        io->prefix.read32, io->prefix.write32, io->prefix.ctx, io->allowWrites
    };

    workspace->prefixResult = nvGa107RunNormalBootOwner(
        &workspace->prefixInput, &prefixIo, timing, &budget->prefix);
    res.prefixStatus = workspace->prefixResult.returnedStatus;
    if (io->allowWrites && workspace->prefixResult.kind == NV_GSP_PREFIX_OWNER_EXECUTION)
        state->enabledAttemptUsed = true;
    nvGa107AccumulatePrefixObligations(state->obligations, workspace->prefixResult);
    res.obligations = state->obligations;

    if (!io->allowWrites) {
        if (workspace->prefixResult.returnedStatus == NV_GSP_PREFIX_DISABLED &&
            workspace->prefixResult.kind == NV_GSP_PREFIX_OWNER_READ_ONLY) {
            res.firstPlannedFwsecWriteIndex = workspace->prefixResult.report.firstPlannedFwsecWriteIndex;
            res.firstPlannedFwsecWrite = workspace->prefixResult.report.firstPlannedFwsecWrite;
            res.status = NV_GA107_BOOT_SESSION_DRY_REHEARSED;
        } else {
            res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_EXECUTION;
        }
        *out = res;
        return res.status;
    }

    if (workspace->prefixResult.returnedStatus != NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION ||
        workspace->prefixResult.kind != NV_GSP_PREFIX_OWNER_EXECUTION) {
        res.status = NV_GA107_BOOT_SESSION_ERR_PREFIX_EXECUTION;
        *out = res;
        return res.status;
    }

    // 8. Execute completion tail using the exact same bootloader, LibOS backing,
    //    queue plan, canonical payloads, and monotonic clock.
    res.stage = NV_GA107_BOOT_SESSION_STAGE_COMPLETION_EXECUTION;
    workspace->completionAttempt = {};
    workspace->completionResult = {};

    NVGa107SessionCompletionAdapter adapter = {
        &io->completion, {expectedPayloads, io->completion.validatePayload, io->completion.ctx}
    };
    const NVGspBootCompletionIo completionIo = {
        &NVGa107SessionCompletionAdapter::read32,
        &NVGa107SessionCompletionAdapter::write32,
        &NVGa107SessionCompletionAdapter::readQueue,
        &NVGa107SessionCompletionAdapter::writeQueue,
        &NVGa107SessionCompletionAdapter::fence,
        &NVGa107SessionCompletionAdapter::validatePayload,
        &NVGa107SessionCompletionAdapter::dispatchEvent,
        &NVGa107SessionCompletionAdapter::service,
        &adapter,
        true
    };
    const NVGspBootCompletionInput completionInput = {
        &workspace->prefixResult.report,
        &workspace->prefixInput.gsp,
        input->prefix.sources->bootloader.container,
        input->prefix.sources->bootloader.containerBytes,
        input->prefix.sources->bootloader.containerBytes,
        {workspace->outgoingSystemInfo, NV_GSP_SYSTEM_INFO_610_BYTES, sizeof(workspace->outgoingSystemInfo)},
        {workspace->outgoingRegistry, writtenRegistry, sizeof(workspace->outgoingRegistry)},
        *input->prefix.queue,
        input->prefix.libos->shared,
        input->prefix.libos->sharedBytes,
        workspace->txScratch,
        sizeof(workspace->txScratch),
        workspace->rxScratch,
        sizeof(workspace->rxScratch),
        &workspace->completionAttempt,
        input->prefix.libos
    };
    res.completionStatus = nvGspRunBootCompletion(
        &completionInput, &completionIo, timing, &budget->completion, &workspace->completionResult);
    nvGa107AccumulateCompletionObligations(state->obligations, workspace->completionResult);
    res.obligations = state->obligations;

    if (res.completionStatus != NV_GSP_COMPLETION_OBSERVED_INIT_DONE) {
        res.status = NV_GA107_BOOT_SESSION_ERR_COMPLETION_EXECUTION;
        *out = res;
        return res.status;
    }

    // 9. Hand off the live, linked 610 queue cursor for post-INIT_DONE RPCs.
    res.stage = NV_GA107_BOOT_SESSION_STAGE_RPC_HANDOFF;
    res.rpcHandoffStatus = nvGspRpc610InitFromCompletion(
        input->prefix.queue, &workspace->completionResult, &res.rpcSession);
    if (res.rpcHandoffStatus != NV_GSP_RPC610_OK) {
        res.status = NV_GA107_BOOT_SESSION_ERR_RPC_HANDOFF;
        *out = res;
        return res.status;
    }
    res.rpcSessionReady = true;
    res.stage = NV_GA107_BOOT_SESSION_STAGE_COMPLETE;
    res.status = NV_GA107_BOOT_SESSION_OBSERVED_INIT_DONE;
    *out = res;
    return res.status;
}

#endif // NV_GA107_NORMAL_BOOT_SESSION_HPP
