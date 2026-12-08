// SPDX-License-Identifier: MIT
// Pure GA107 SEC2 Booter executor-sequencing planner.
//
// This helper performs no GPU I/O and intentionally cannot authorize it. It
// composes the already-validated GA107 Booter run plan with the source-backed
// GA102+ Falcon execution semantics used by Linux Nova and NVIDIA OpenRM.
//
// Source-backed sequencing facts pinned here:
//   - Linux Nova drivers/gpu/nova-core/firmware/booter.rs:
//       SEC2 reset -> load -> mailbox low/high -> boot -> mailbox0 status.
//   - Linux Nova drivers/gpu/nova-core/falcon.rs:
//       GA102 uses DMA loading; FBIF target is coherent system memory with
//       physical addresses; Falcon DMA transfers are 256 bytes and each waits
//       for DMA idle with a bounded two-second timeout; mailbox0 is written
//       before mailbox1; start is followed by a bounded halt wait and mailbox
//       reads in 0,1 order.
//   - Linux Nova drivers/gpu/nova-core/falcon/hal/ga102.rs:
//       reset-ready is best-effort for 150 us, engine reset is followed by
//       memory-scrub completion, Falcon-core selection waits for VALID, and a
//       second scrub wait occurs before reset returns.
//   - NVIDIA OpenRM kernel_falcon_ga102.c:
//       GA102/GA107 pre-reset RESET_READY timeout is explicitly non-fatal.
//
// The SEC2 step extension below (t-03be1b) emits an indexable, bounded trace
// with register offsets, masked RMW operations and explicit late-read inputs.
// Recovery after an uncertain DMA/boot timeout is not proven, so the plan
// requires retention/quarantine and keeps runtime writes disabled.
//
// nvGspPlanGa107BootstrapWriteOrder() below extends this plan with the GSP
// bootstrap order around Booter Load (gap doc rows 10-12): reset into RISC-V,
// LIBOS MAILBOX0/1, then this SEC2 sequence. It emits a fixed list of named
// steps, not register offsets, and it also authorizes nothing.
#ifndef NV_GSP_BOOTER_EXEC_SEQUENCE_PLAN_HPP
#define NV_GSP_BOOTER_EXEC_SEQUENCE_PLAN_HPP

#include "NVGspBooterRunPlan.hpp"
#include "NVGspLibosInit.hpp"
#include "NVFalcon.hpp"

#define NV_GSP_BOOTER_EXEC_OK                         0u
#define NV_GSP_BOOTER_EXEC_ERR_NULL_OUTPUT            1u
#define NV_GSP_BOOTER_EXEC_ERR_RUN_PLAN               2u
#define NV_GSP_BOOTER_EXEC_ERR_CONTAINER              3u
#define NV_GSP_BOOTER_EXEC_ERR_TARGET                 4u
#define NV_GSP_BOOTER_EXEC_ERR_BROM                   5u
#define NV_GSP_BOOTER_EXEC_ERR_DMA_SHAPE              6u
#define NV_GSP_BOOTER_EXEC_ERR_INTERNAL               7u
#define NV_GSP_BOOTER_EXEC_VERDICT_LIMIT              7u

#define NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES            256u
#define NV_GSP_BOOTER_EXEC_RESET_READY_BEST_EFFORT_US 150u
#define NV_GSP_BOOTER_EXEC_RESET_ASSERT_HOLD_US       10u
#define NV_GSP_BOOTER_EXEC_CORE_SELECT_TIMEOUT_US     10000u
#define NV_GSP_BOOTER_EXEC_MEM_SCRUB_TIMEOUT_US       20000u
#define NV_GSP_BOOTER_EXEC_DMA_IDLE_TIMEOUT_US        2000000u
#define NV_GSP_BOOTER_EXEC_BOOT_HALT_TIMEOUT_US       2000000u

// Only RESET_READY's 150 us is an OpenRM silicon timeout (kernel_falcon_ga102.c
// :39-40,201-224). The other budgets, 10 us extra hold, second scrub, and
// per-block IDLE waits above are retained local/Nova POLICY. OpenRM uses its
// GPU_TIMEOUT_DEFAULT, ten propagation reads per reset edge, one reset scrub,
// and an IDLE wait at the END of each IMEM/DMEM region. See the trace below.

struct NVGspBooterExecSequencePlan {
    NVGspBooterHsU32 engineIdMask;
    NVGspBooterHsU32 ucodeId;
    NVGspBooterHsU32 pkcDataOffset;
    NVGspBooterHsU32 bootVector;

    NVGspBooterHsU32 secureImemBytes;
    NVGspBooterHsU32 secureImemTransferCount;
    NVGspBooterHsU32 dmemBytes;
    NVGspBooterHsU32 dmemTransferCount;
    NVGspBooterHsU32 dmaBlockBytes;

    // Validated source coordinates retained for the SEC2 trace extension.
    NVGspBooterHsU32 firmwareBytes;
    NVGspBooterHsU32 secureImemSourceOffset;
    NVGspBooterHsU32 dmemSourceOffset;
    NVGspBooterHsU32 signatureBytes;

    NVGspBooterHsU32 mailbox0Input;
    NVGspBooterHsU32 mailbox1Input;
    NVGspBooterHsU32 mailbox0SuccessValue;

    NVGspBooterHsU32 resetReadyBestEffortTimeoutUs;
    NVGspBooterHsU32 resetAssertHoldUs;
    NVGspBooterHsU32 coreSelectTimeoutUs;
    NVGspBooterHsU32 memoryScrubTimeoutUs;
    NVGspBooterHsU32 dmaIdleTimeoutUs;
    NVGspBooterHsU32 bootHaltTimeoutUs;

    bool resetReadyTimeoutIsNonFatal;
    bool engineResetRequired;
    bool memoryScrubAfterResetRequired;
    bool falconCoreSelectRequired;
    bool coreSelectValidPollRequired;
    bool secondMemoryScrubWaitRequired;
    bool falconRmSeedRequired;

    bool dmaPhysicalNoContextRequired;
    bool dmaControllerResetRequired;
    bool dmaTargetCoherentSystemMemory;
    bool dmaAddressTypePhysical;
    bool secureImemBeforeDmem;
    bool perTransferIdlePollRequired;

    bool bromProgramRequired;
    bool bromOrderPkcEngineUcodeRsa3k;
    bool bromRsa3kRequired;
    bool bootVectorProgramRequired;

    bool mailbox0BeforeMailbox1;
    bool startAfterMailboxes;
    bool boundedHaltPollRequired;
    bool mailbox0BeforeMailbox1Readback;
    bool nonzeroMailbox0IsFailure;

    bool firmwareDmaBackingRetainUntilTransferIdle;
    bool quarantineFirmwareDmaBackingOnTransferTimeout;
    bool wprMetaBackingRetainUntilHalt;
    bool quarantineWprMetaBackingOnBootTimeout;
    bool quarantineWprMetaBackingOnBootFailure;
    bool timeoutRecoveryProven;
    bool runtimeWriteAuthorized;
    bool valid;
};

static inline bool nvGspBooterExecSequenceSucceeded(NVGspBooterHsU32 verdict)
{
    return verdict == NV_GSP_BOOTER_EXEC_OK;
}

static inline const char *nvGspBooterExecSequenceVerdictName(NVGspBooterHsU32 verdict)
{
    switch (verdict) {
    case NV_GSP_BOOTER_EXEC_OK:              return "ok";
    case NV_GSP_BOOTER_EXEC_ERR_NULL_OUTPUT: return "null-output";
    case NV_GSP_BOOTER_EXEC_ERR_RUN_PLAN:    return "run-plan";
    case NV_GSP_BOOTER_EXEC_ERR_CONTAINER:   return "container";
    case NV_GSP_BOOTER_EXEC_ERR_TARGET:      return "target";
    case NV_GSP_BOOTER_EXEC_ERR_BROM:        return "brom";
    case NV_GSP_BOOTER_EXEC_ERR_DMA_SHAPE:   return "dma-shape";
    case NV_GSP_BOOTER_EXEC_ERR_INTERNAL:    return "internal";
    default:                                 return "unknown";
    }
}

static inline bool nvGspBooterExecBlockAligned(NVGspBooterHsU32 value)
{
    return (value & (NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES - 1u)) == 0u;
}

// Atomic refusal: *out is assigned only after the immutable source, observed
// fuse, private image, WPR metadata DMA, BROM derivation, exact target and DMA
// transfer shape have all been revalidated through the existing pure planners.
static inline NVGspBooterHsU32 nvGspPlanGa107BooterExecSequence(
    const unsigned char *container,
    NVGspBooterHsU64 containerBytes,
    const NVGspBooterFuseObservation *observation,
    const unsigned char *privateImage,
    NVGspBooterHsU64 privateImageBytes,
    NVGspBooterHsU64 wprMetaDmaAddress,
    NVGspBooterExecSequencePlan *out)
{
    if (!out)
        return NV_GSP_BOOTER_EXEC_ERR_NULL_OUTPUT;

    NVGspBooterRunPlan run = {};
    const NVGspBooterHsU32 runVerdict = nvGspPlanGa107BooterRun(
        container,
        containerBytes,
        observation,
        privateImage,
        privateImageBytes,
        wprMetaDmaAddress,
        &run);
    if (!nvGspBooterRunPlanSucceeded(runVerdict) || !run.valid)
        return NV_GSP_BOOTER_EXEC_ERR_RUN_PLAN;

    NVGspBooterHsPlan hs = {};
    if (!nvGspBooterHsSucceeded(nvGspPlanBooterHs(container, containerBytes, &hs)) || !hs.valid)
        return NV_GSP_BOOTER_EXEC_ERR_CONTAINER;

    if (run.engineId != NV_GSP_GA107_BOOTER_HS_ENGINE_ID ||
        run.ucodeId != NV_GSP_GA107_BOOTER_HS_UCODE_ID ||
        hs.engineId != run.engineId || hs.ucodeId != run.ucodeId ||
        run.nonSecureImemLoadRequired)
        return NV_GSP_BOOTER_EXEC_ERR_TARGET;

    // Nova derives Booter's BROM PKC offset from the signature patch location
    // relative to os_data, and on GA102+ starts at the secure app0_code source
    // offset because there is no separate non-secure IMEM load.
    if (hs.patchLocation < hs.osDataOffset)
        return NV_GSP_BOOTER_EXEC_ERR_BROM;
    const NVGspBooterHsU32 pkcDataOffset = hs.patchLocation - hs.osDataOffset;
    if (pkcDataOffset == 0u || run.secureImemSourceOffset != hs.appCodeOffset ||
        run.dmemSourceOffset != hs.osDataOffset)
        return NV_GSP_BOOTER_EXEC_ERR_BROM;

    // This milestone deliberately narrows GA107 execution to the exact checked
    // artifacts' 256-byte FBDMA shape. Nova can round a final transfer up, but
    // accepting that broader case here would make retention/bounds proof more
    // complicated for no benefit to the current fixtures.
    if (!nvGspBooterExecBlockAligned(run.secureImemSourceOffset) ||
        !nvGspBooterExecBlockAligned(run.secureImemDestinationOffset) ||
        !nvGspBooterExecBlockAligned(run.secureImemBytes) ||
        !nvGspBooterExecBlockAligned(run.dmemSourceOffset) ||
        !nvGspBooterExecBlockAligned(run.dmemDestinationOffset) ||
        !nvGspBooterExecBlockAligned(run.dmemBytes) ||
        run.secureImemBytes == 0u || run.dmemBytes == 0u)
        return NV_GSP_BOOTER_EXEC_ERR_DMA_SHAPE;

    const NVGspBooterHsU32 imemTransfers =
        run.secureImemBytes / NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES;
    const NVGspBooterHsU32 dmemTransfers =
        run.dmemBytes / NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES;
    if (imemTransfers == 0u || dmemTransfers == 0u ||
        !run.resetRequired || !run.secureImemLoadRequired ||
        !run.dmemLoadRequired || !run.mailboxPairRequired ||
        !run.boundedCompletionPollRequired || !run.nonzeroMailbox0IsFailure)
        return NV_GSP_BOOTER_EXEC_ERR_INTERNAL;

    NVGspBooterExecSequencePlan staged = {};
    staged.engineIdMask = run.engineId;
    staged.ucodeId = run.ucodeId;
    staged.pkcDataOffset = pkcDataOffset;
    staged.bootVector = run.secureImemSourceOffset;
    staged.secureImemBytes = run.secureImemBytes;
    staged.secureImemTransferCount = imemTransfers;
    staged.dmemBytes = run.dmemBytes;
    staged.dmemTransferCount = dmemTransfers;
    staged.dmaBlockBytes = NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES;
    staged.firmwareBytes = hs.firmwareBytes;
    staged.secureImemSourceOffset = run.secureImemSourceOffset;
    staged.dmemSourceOffset = run.dmemSourceOffset;
    staged.signatureBytes = run.signatureBytes;
    staged.mailbox0Input = run.mailbox0Input;
    staged.mailbox1Input = run.mailbox1Input;
    staged.mailbox0SuccessValue = run.mailbox0SuccessValue;

    staged.resetReadyBestEffortTimeoutUs = NV_GSP_BOOTER_EXEC_RESET_READY_BEST_EFFORT_US;
    staged.resetAssertHoldUs = NV_GSP_BOOTER_EXEC_RESET_ASSERT_HOLD_US;
    staged.coreSelectTimeoutUs = NV_GSP_BOOTER_EXEC_CORE_SELECT_TIMEOUT_US;
    staged.memoryScrubTimeoutUs = NV_GSP_BOOTER_EXEC_MEM_SCRUB_TIMEOUT_US;
    staged.dmaIdleTimeoutUs = NV_GSP_BOOTER_EXEC_DMA_IDLE_TIMEOUT_US;
    staged.bootHaltTimeoutUs = NV_GSP_BOOTER_EXEC_BOOT_HALT_TIMEOUT_US;

    staged.resetReadyTimeoutIsNonFatal = true;
    staged.engineResetRequired = true;
    staged.memoryScrubAfterResetRequired = true;
    staged.falconCoreSelectRequired = true;
    staged.coreSelectValidPollRequired = true;
    staged.secondMemoryScrubWaitRequired = true;
    staged.falconRmSeedRequired = true;

    staged.dmaPhysicalNoContextRequired = true;
    staged.dmaControllerResetRequired = true;
    staged.dmaTargetCoherentSystemMemory = true;
    staged.dmaAddressTypePhysical = true;
    staged.secureImemBeforeDmem = true;
    staged.perTransferIdlePollRequired = true;

    staged.bromProgramRequired = true;
    staged.bromOrderPkcEngineUcodeRsa3k = true;
    staged.bromRsa3kRequired = true;
    staged.bootVectorProgramRequired = true;

    staged.mailbox0BeforeMailbox1 = true;
    staged.startAfterMailboxes = true;
    staged.boundedHaltPollRequired = true;
    staged.mailbox0BeforeMailbox1Readback = true;
    staged.nonzeroMailbox0IsFailure = true;

    // Lifetime policy is intentionally stricter than the reference code. If a
    // FBDMA transfer times out, the DMA engine may still own the source; if the
    // Booter halt wait times out or reports failure, SEC2/WPR ownership is not
    // considered recoverable yet. A future executor must retain/quarantine the
    // affected backing instead of freeing or reusing it.
    staged.firmwareDmaBackingRetainUntilTransferIdle = true;
    staged.quarantineFirmwareDmaBackingOnTransferTimeout = true;
    staged.wprMetaBackingRetainUntilHalt = true;
    staged.quarantineWprMetaBackingOnBootTimeout = true;
    staged.quarantineWprMetaBackingOnBootFailure = true;
    staged.timeoutRecoveryProven = false;
    staged.runtimeWriteAuthorized = false;
    staged.valid = true;

    *out = staged;
    return NV_GSP_BOOTER_EXEC_OK;
}

// ===========================================================================
// Indexable SEC2 Booter Load trace, normal bare-metal GA107 silicon (t-03be1b).
//
// Source keys below are relative to NVIDIA/open-gpu-kernel-modules/src/nvidia/:
//   B = src/kernel/gpu/gsp/arch/turing/kernel_gsp_booter_tu102.c
//   G = src/kernel/gpu/gsp/arch/ampere/kernel_gsp_falcon_ga102.c
//   F = src/kernel/gpu/falcon/arch/ampere/kernel_falcon_ga102.c
//   T = src/kernel/gpu/falcon/arch/turing/kernel_falcon_tu102.c
//   S = src/kernel/gpu/sec2/arch/turing/kernel_sec2_tu102.c
//   A = src/kernel/gpu/gsp/kernel_gsp_booter.c
// GA107 bindings: generated/g_kernel_sec2_nvoc.c:566-592 (GA102 configuration,
// TU102 reset), g_kernel_falcon_nvoc.c:465-488,513-599 (GA102 switch/prewait/
// scrub; TU102 reset/start/halt/context), g_kernel_gsp_nvoc.c:1502-1504,1540-1542
// (TU102 Booter Load, GA102 HS execution).
//
// B:96-114 resets SEC2 before the HS call. T:184-192 orders prewait, hardware
// reset, scrub, Falcon selection and chipId0 -> FALCON_RM. S:70-84 uses masked
// RMW on RESET with TEN reads after EACH edge, not a ten-microsecond delay
// (inc/kernel/gpu/falcon/falcon_common.h:64; RMW macro generated/g_gpu_access_nvoc.h:322).
// F:136-154 selects Falcon only if HWCFG2.RISCV is enabled and BCR selects
// RISC-V: write BCR=0, then poll VALID. The write is NOT 0x111 or even 1.
// B:50-51 diagnostic mailbox reads precede G:213-219's FBIF setup.
// G:119-148 polls FULL before base changes and each 256-byte request, then
// IDLE at each region end. A:319-327 makes codeOffset==imemVa, imemPa==0,
// dmemVa invalid and dmemPa==0: IMEM BASE is the image address, FBOFFS starts
// at appCodeOffset; DMEM BASE is image+osDataOffset, FBOFFS starts at zero.
// G:274-296 orders PKC/engine/ucode/RSA3K, BOOTVEC, mailboxes, start, halt,
// mailbox0/1 readback (even on halt timeout). B:66-75 gives halt failure
// priority over mailbox0 status; mailbox0!=0 is a boot failure.
//
// POLICY retained from the existing Nova-based summary: extra 10 us reset
// hold, second scrub, per-block IDLE, bounded local budgets, and fatal core
// switch timeout (F:167-169 only asserts). policyOnly marks extra operations.
// Missing/unreadable late facts refuse rather than guess a branch. The caller
// must obtain those reads AT THE NAMED TRACE POINT, not before reset or from
// a different attempt. RMW is one semantic step: read current value, preserve
// all bits outside mask, write (old & ~mask) | value. No I/O is performed here.
//
// Engine bases are verified by src/common/inc/swref/published/ampere/ga102/
// dev_sec_pri.h:27-31 (0x840000), dev_sec_addendum.h:26 (FBIF 0x840600),
// dev_falcon_second_pri.h:28 (0x841000), and
// src/kernel/gpu/sec2/arch/ampere/kernel_sec2_ga102.c:46-51. NVFalcon.hpp's
// nvSecFalconReg/nvSecRiscvReg own these translations; never use the GSP writer.
// ===========================================================================

#define NV_GSP_BOOTER_SEC2_OK                  0u
#define NV_GSP_BOOTER_SEC2_ERR_INPUT           1u
#define NV_GSP_BOOTER_SEC2_ERR_OUTPUT          2u
#define NV_GSP_BOOTER_SEC2_ERR_SEQUENCE        3u
#define NV_GSP_BOOTER_SEC2_ERR_MAPPING         4u
#define NV_GSP_BOOTER_SEC2_ERR_CAPACITY        5u
#define NV_GSP_BOOTER_SEC2_ERR_WPR             6u
#define NV_GSP_BOOTER_SEC2_ERR_CHIP            7u
#define NV_GSP_BOOTER_SEC2_ERR_INDEX           8u
#define NV_GSP_BOOTER_SEC2_ERR_FACTS           9u
#define NV_GSP_BOOTER_SEC2_ERR_ALIAS           10u
#define NV_GSP_BOOTER_SEC2_VERDICT_LIMIT       10u

static inline const char *nvGspBooterSec2VerdictName(NVGspBooterHsU32 verdict)
{
    switch (verdict) {
    case NV_GSP_BOOTER_SEC2_OK:           return "ok";
    case NV_GSP_BOOTER_SEC2_ERR_INPUT:    return "null-input";
    case NV_GSP_BOOTER_SEC2_ERR_OUTPUT:   return "null-output";
    case NV_GSP_BOOTER_SEC2_ERR_SEQUENCE: return "sequence";
    case NV_GSP_BOOTER_SEC2_ERR_MAPPING:  return "firmware-dma-mapping";
    case NV_GSP_BOOTER_SEC2_ERR_CAPACITY: return "tcm-capacity";
    case NV_GSP_BOOTER_SEC2_ERR_WPR:      return "wpr-meta-mapping";
    case NV_GSP_BOOTER_SEC2_ERR_CHIP:     return "unsupported-target";
    case NV_GSP_BOOTER_SEC2_ERR_INDEX:    return "step-index";
    case NV_GSP_BOOTER_SEC2_ERR_FACTS:    return "missing-or-unreadable-late-fact";
    case NV_GSP_BOOTER_SEC2_ERR_ALIAS:    return "output-alias";
    default:                             return "unknown";
    }
}

#define NV_GSP_BOOTER_SEC2_PROPAGATION_READS   10u // falcon_common.h:64
#define NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES      0x1000ull // kernel_gsp_tu102.c:125-128
#define NV_GSP_BOOTER_SEC2_RSA3K_BYTES         384u // kernel_gsp_fwsec.c:189,930
#define NV_GSP_BOOTER_SEC2_PREFIX_STEPS        36u
#define NV_GSP_BOOTER_SEC2_DMA_SETUP_STEPS     3u
#define NV_GSP_BOOTER_SEC2_STEPS_PER_BLOCK     5u
#define NV_GSP_BOOTER_SEC2_SUFFIX_STEPS        13u

struct NVGspBooterSec2Inputs {
    // GPU-visible addresses, never CPU virtual addresses. Must describe the
    // SAME private image/WPR backing validated by the caller for this attempt.
    NVGspBooterHsU64 firmwareDmaAddress;
    NVGspBooterHsU64 firmwareDmaBytes;
    NVGspBooterHsU64 wprMetaDmaBytes;
    NVGspBooterHsU32 chipId0; // actual PMC_BOOT_0; gpu.c:696-705 -> T:191-192
    // Verified runtime capacity facts in bytes, NOT the 24-bit field's reach.
    // No capacity reader is implemented here, especially no guessed DMEM field.
    NVGspBooterHsU32 imemCapacityBytes;
    NVGspBooterHsU32 dmemCapacityBytes;
    bool bareMetalSilicon;
    bool firmwareCoherentSysmem;
    bool firmwareGpuContiguous;
    bool wprMetaGpuContiguous;
};

struct NVGspBooterSec2Plan {
    NVGspBooterExecSequencePlan sequence;
    NVGspBooterSec2Inputs inputs;
    NVGspBooterHsU32 stepCount;
    bool valid;
};

enum NVGspBooterSec2Kind {
    NV_GSP_SEC2_READ32, NV_GSP_SEC2_WRITE32, NV_GSP_SEC2_RMW32,
    NV_GSP_SEC2_POLL32, NV_GSP_SEC2_DELAY_US, NV_GSP_SEC2_CHECK_STATUS,
    NV_GSP_SEC2_SKIP
};
enum NVGspBooterSec2Capture {
    NV_GSP_SEC2_CAPTURE_NONE, NV_GSP_SEC2_AFTER_RESET_HWCFG2,
    NV_GSP_SEC2_AFTER_RESET_BCR, NV_GSP_SEC2_BEFORE_START_CPUCTL,
    NV_GSP_SEC2_RESULT_MAILBOX0, NV_GSP_SEC2_RESULT_MAILBOX1
};
enum NVGspBooterSec2Timeout {
    NV_GSP_SEC2_ABORT, NV_GSP_SEC2_IGNORE_TIMEOUT, NV_GSP_SEC2_READBACK_THEN_ABORT
};

struct NVGspBooterSec2Step {
    NVGspBooterSec2Kind kind;
    NVGspBooterHsU32 reg;   // absolute BAR0 byte offset, zero for delay/skip
    NVGspBooterHsU32 mask;  // RMW replacement bits or poll comparison mask
    NVGspBooterHsU32 value;
    NVGspBooterHsU32 timeoutUs; // delay duration for DELAY_US
    NVGspBooterSec2Timeout onTimeout;
    NVGspBooterSec2Capture capture;
    NVGspBooterHsU32 region; // 0=not DMA, 1=IMEM, 2=DMEM
    NVGspBooterHsU32 block;  // ~0u for region setup, zero-based otherwise
    bool policyOnly;
};

struct NVGspBooterSec2Facts {
    bool afterResetHwcfg2Read;
    NVGspBooterHsU32 afterResetHwcfg2;
    bool afterResetBcrRead;
    NVGspBooterHsU32 afterResetBcr;
    bool beforeStartCpuctlRead;
    NVGspBooterHsU32 beforeStartCpuctl;
};

// No source used here establishes that all-ones or 0xbadfxxxx is a successful
// read. Reject both as local policy (F:68-77 describes the BCR priv-error case).
static inline bool nvGspBooterSec2Readable(NVGspBooterHsU32 value)
{
    return value != 0xffffffffu && (value & 0xffff0000u) != 0xbadf0000u;
}

static inline NVGspBooterHsU64 nvGspBooterSec2DmaLimit()
{
    // G:122-123; dev_falcon_v4.h:54,79: 32+9 address bits after >>8 = 49.
    return (((NVGspBooterHsU64)NV_PFALCON_FALCON_DMATRFBASE1_BASE_MASK << 32) |
            0xffffffffull) * NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES + 255ull;
}

static inline bool nvGspBooterSec2AddressRange(NVGspBooterHsU64 address,
    NVGspBooterHsU64 bytes, NVGspBooterHsU64 limit)
{
    return address && bytes && address <= limit && bytes - 1 <= limit - address;
}

static inline NVGspBooterHsU64 nvGspBooterSec2Count(const NVGspBooterExecSequencePlan &s)
{
    return NV_GSP_BOOTER_SEC2_PREFIX_STEPS + 2ull * NV_GSP_BOOTER_SEC2_DMA_SETUP_STEPS +
        NV_GSP_BOOTER_SEC2_SUFFIX_STEPS + (NVGspBooterHsU64)NV_GSP_BOOTER_SEC2_STEPS_PER_BLOCK *
        ((NVGspBooterHsU64)s.secureImemTransferCount + s.dmemTransferCount);
}

// Also used by the iterator: a changed count/extent must not wrap an index or
// silently truncate a source/destination address into a hardware field.
static inline NVGspBooterHsU32 nvGspBooterSec2Validate(const NVGspBooterSec2Plan *p)
{
    if (!p) return NV_GSP_BOOTER_SEC2_ERR_INPUT;
    const NVGspBooterExecSequencePlan &s = p->sequence;
    const NVGspBooterSec2Inputs &in = p->inputs;
    if (!p->valid || !s.valid || s.runtimeWriteAuthorized || s.timeoutRecoveryProven ||
        s.engineIdMask != NV_GSP_GA107_BOOTER_HS_ENGINE_ID ||
        s.ucodeId != NV_GSP_GA107_BOOTER_HS_UCODE_ID ||
        s.dmaBlockBytes != NV_GSP_BOOTER_EXEC_DMA_BLOCK_BYTES ||
        !s.secureImemBytes || !s.dmemBytes ||
        !nvGspBooterExecBlockAligned(s.secureImemBytes) ||
        !nvGspBooterExecBlockAligned(s.dmemBytes) ||
        !nvGspBooterExecBlockAligned(s.secureImemSourceOffset) ||
        !nvGspBooterExecBlockAligned(s.dmemSourceOffset) ||
        s.secureImemTransferCount != s.secureImemBytes / s.dmaBlockBytes ||
        s.dmemTransferCount != s.dmemBytes / s.dmaBlockBytes ||
        s.bootVector != s.secureImemSourceOffset || !s.pkcDataOffset ||
        s.signatureBytes != NV_GSP_BOOTER_SEC2_RSA3K_BYTES ||
        !nvGspBooterHsFits(s.dmemBytes, s.pkcDataOffset, s.signatureBytes) ||
        !nvGspBooterHsFits(s.firmwareBytes, s.secureImemSourceOffset, s.secureImemBytes) ||
        !nvGspBooterHsFits(s.firmwareBytes, s.dmemSourceOffset, s.dmemBytes) ||
        !s.resetReadyTimeoutIsNonFatal || !s.engineResetRequired ||
        !s.memoryScrubAfterResetRequired || !s.falconCoreSelectRequired ||
        !s.coreSelectValidPollRequired || !s.secondMemoryScrubWaitRequired ||
        !s.falconRmSeedRequired || !s.dmaPhysicalNoContextRequired ||
        !s.dmaControllerResetRequired || !s.dmaTargetCoherentSystemMemory ||
        !s.dmaAddressTypePhysical || !s.bromProgramRequired ||
        !s.bromOrderPkcEngineUcodeRsa3k || !s.bromRsa3kRequired || !s.bootVectorProgramRequired ||
        !s.mailbox0BeforeMailbox1 || !s.startAfterMailboxes || !s.boundedHaltPollRequired ||
        !s.mailbox0BeforeMailbox1Readback || !s.nonzeroMailbox0IsFailure || s.mailbox0SuccessValue != 0 ||
        !s.secureImemBeforeDmem || !s.perTransferIdlePollRequired ||
        !s.firmwareDmaBackingRetainUntilTransferIdle || !s.quarantineFirmwareDmaBackingOnTransferTimeout ||
        !s.wprMetaBackingRetainUntilHalt || !s.quarantineWprMetaBackingOnBootTimeout ||
        !s.quarantineWprMetaBackingOnBootFailure ||
        s.resetReadyBestEffortTimeoutUs != NV_GSP_BOOTER_EXEC_RESET_READY_BEST_EFFORT_US ||
        s.resetAssertHoldUs != NV_GSP_BOOTER_EXEC_RESET_ASSERT_HOLD_US ||
        s.coreSelectTimeoutUs != NV_GSP_BOOTER_EXEC_CORE_SELECT_TIMEOUT_US ||
        s.memoryScrubTimeoutUs != NV_GSP_BOOTER_EXEC_MEM_SCRUB_TIMEOUT_US ||
        s.dmaIdleTimeoutUs != NV_GSP_BOOTER_EXEC_DMA_IDLE_TIMEOUT_US ||
        s.bootHaltTimeoutUs != NV_GSP_BOOTER_EXEC_BOOT_HALT_TIMEOUT_US ||
        nvGspBooterSec2Count(s) > 0xffffffffull || p->stepCount != nvGspBooterSec2Count(s))
        return NV_GSP_BOOTER_SEC2_ERR_SEQUENCE;
    if (!in.bareMetalSilicon || !nvGspBooterSec2Readable(in.chipId0) ||
        nvPartVerdict(in.chipId0) != NV_PART_TARGET)
        return NV_GSP_BOOTER_SEC2_ERR_CHIP;
    if (!in.firmwareCoherentSysmem || !in.firmwareGpuContiguous ||
        (in.firmwareDmaAddress & (s.dmaBlockBytes - 1u)) ||
        in.firmwareDmaBytes < s.firmwareBytes ||
        !nvGspBooterSec2AddressRange(in.firmwareDmaAddress, in.firmwareDmaBytes,
                                     nvGspBooterSec2DmaLimit()))
        return NV_GSP_BOOTER_SEC2_ERR_MAPPING;
    // Destination field is only 24 bits (dev_falcon_v4.h:56). The capacities
    // are stricter runtime facts; a field width is not physical memory capacity.
    const NVGspBooterHsU64 tcmLimit = (NVGspBooterHsU64)NV_PFALCON_FALCON_DMATRFMOFFS_OFFS_MASK + 1;
    if (!in.imemCapacityBytes || !in.dmemCapacityBytes ||
        !nvGspBooterExecBlockAligned(in.imemCapacityBytes) ||
        !nvGspBooterExecBlockAligned(in.dmemCapacityBytes) ||
        in.imemCapacityBytes > tcmLimit || in.dmemCapacityBytes > tcmLimit ||
        s.secureImemBytes > in.imemCapacityBytes || s.dmemBytes > in.dmemCapacityBytes)
        return NV_GSP_BOOTER_SEC2_ERR_CAPACITY;
    const NVGspBooterHsU64 wpr = ((NVGspBooterHsU64)s.mailbox1Input << 32) | s.mailbox0Input;
    // A halted-core start can require both arguments to be read back. The
    // callback ABI cannot distinguish an echo of a refused-read word from a
    // dead register read. Require a different mapping before any stores.
    if (!in.wprMetaGpuContiguous || in.wprMetaDmaBytes < NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES ||
        (in.wprMetaDmaBytes & (NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES - 1u)) ||
        (wpr & (NV_GSP_BOOTER_SEC2_WPR_PAGE_BYTES - 1)) ||
        !nvGspBooterSec2Readable(s.mailbox0Input) || !nvGspBooterSec2Readable(s.mailbox1Input) ||
        !nvGspBooterSec2AddressRange(wpr, in.wprMetaDmaBytes, ~0ull))
        return NV_GSP_BOOTER_SEC2_ERR_WPR;
    // Disjoint GPU address spans: local policy, neither input may alias the
    // other backing. Subtraction avoids an overflowing one-past-end address.
    if (wpr >= in.firmwareDmaAddress ? wpr - in.firmwareDmaAddress < in.firmwareDmaBytes
                                   : in.firmwareDmaAddress - wpr < in.wprMetaDmaBytes)
        return NV_GSP_BOOTER_SEC2_ERR_MAPPING;
    return NV_GSP_BOOTER_SEC2_OK;
}

// Reuses the original image/fuse/run validation. The container has no load vs
// unload tag; as for the GSP bootstrap list, the caller must supply Booter LOAD.
// Whole blocks, RSA3K, known capacities, contiguous coherent sysmem and the
// normal-boot 4 KiB WPR allocation are explicit restrictions, not inferred facts.
static inline NVGspBooterHsU32 nvGspPlanGa107BooterSec2(
    const unsigned char *container, NVGspBooterHsU64 containerBytes,
    const NVGspBooterFuseObservation *observation,
    const unsigned char *privateImage, NVGspBooterHsU64 privateImageBytes,
    NVGspBooterHsU64 wprMetaDmaAddress, const NVGspBooterSec2Inputs *inputs,
    NVGspBooterSec2Plan *out)
{
    if (!out) return NV_GSP_BOOTER_SEC2_ERR_OUTPUT;
    if (!inputs) return NV_GSP_BOOTER_SEC2_ERR_INPUT;
    NVGspBooterSec2Plan p = {};
    if (nvGspPlanGa107BooterExecSequence(container, containerBytes, observation,
            privateImage, privateImageBytes, wprMetaDmaAddress, &p.sequence) != NV_GSP_BOOTER_EXEC_OK)
        return NV_GSP_BOOTER_SEC2_ERR_SEQUENCE;
    p.inputs = *inputs;
    if (nvGspBooterSec2Count(p.sequence) > 0xffffffffull) return NV_GSP_BOOTER_SEC2_ERR_SEQUENCE;
    p.stepCount = (NVGspBooterHsU32)nvGspBooterSec2Count(p.sequence);
    p.valid = true;
    const NVGspBooterHsU32 verdict = nvGspBooterSec2Validate(&p);
    if (verdict != NV_GSP_BOOTER_SEC2_OK) return verdict;
    if (nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out), container, containerBytes) ||
        nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out), privateImage, privateImageBytes) ||
        nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                      (const unsigned char *)inputs, sizeof(*inputs)) ||
        nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                      (const unsigned char *)observation, sizeof(*observation)))
        return NV_GSP_BOOTER_SEC2_ERR_ALIAS;
    *out = p;
    return NV_GSP_BOOTER_SEC2_OK;
}

// O(1) indexed expansion, independent of how many DMA blocks the image has.
// Requests may be made out of order for inspection; that grants no execution
// or retirement authority. Facts are needed only at the branch that uses them.
static inline NVGspBooterHsU32 nvGspBooterSec2StepAt(const NVGspBooterSec2Plan *p,
    NVGspBooterHsU32 index, const NVGspBooterSec2Facts *facts, NVGspBooterSec2Step *out)
{
    if (!out) return NV_GSP_BOOTER_SEC2_ERR_OUTPUT;
    const NVGspBooterHsU32 verdict = nvGspBooterSec2Validate(p);
    if (verdict != NV_GSP_BOOTER_SEC2_OK) return verdict;
    if (index >= p->stepCount) return NV_GSP_BOOTER_SEC2_ERR_INDEX;
    if (nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                      (const unsigned char *)p, sizeof(*p)) ||
        (facts && nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                      (const unsigned char *)facts, sizeof(*facts))))
        return NV_GSP_BOOTER_SEC2_ERR_ALIAS;
    const NVGspBooterExecSequencePlan &s = p->sequence;
    NVGspBooterSec2Step step = {};
    step.kind = NV_GSP_SEC2_WRITE32;
    if (index < NV_GSP_BOOTER_SEC2_PREFIX_STEPS) {
        if ((index >= 2 && index < 2 + NV_GSP_BOOTER_SEC2_PROPAGATION_READS) ||
            (index >= 14 && index < 14 + NV_GSP_BOOTER_SEC2_PROPAGATION_READS)) {
            step.kind = NV_GSP_SEC2_READ32;
            step.reg = nvSecFalconReg(NV_PFALCON_FALCON_ENGINE);
        } else switch (index) {
        case 0:
            step.kind = NV_GSP_SEC2_POLL32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_HWCFG2);
            step.mask = (NVGspBooterHsU32)NV_PFALCON_FALCON_HWCFG2_RESET_READY_MASK << NV_PFALCON_FALCON_HWCFG2_RESET_READY_SHIFT;
            step.value = step.mask; step.timeoutUs = s.resetReadyBestEffortTimeoutUs;
            step.onTimeout = NV_GSP_SEC2_IGNORE_TIMEOUT; break;
        case 1: case 13:
            step.kind = NV_GSP_SEC2_RMW32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_ENGINE);
            // dev_sec_pri.h:29-31 agrees with the existing GSP RESET field.
            step.mask = NV_PGSP_FALCON_ENGINE_RESET_MASK << NV_PGSP_FALCON_ENGINE_RESET_SHIFT;
            step.value = index == 1 ? step.mask : 0; break;
        case 12:
            step.kind = NV_GSP_SEC2_DELAY_US; step.timeoutUs = s.resetAssertHoldUs;
            step.policyOnly = true; break;
        case 24: case 29:
            step.kind = NV_GSP_SEC2_POLL32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_HWCFG2);
            step.mask = NV_PFALCON_FALCON_HWCFG2_MEM_SCRUBBING_MASK << NV_PFALCON_FALCON_HWCFG2_MEM_SCRUBBING_SHIFT;
            step.timeoutUs = s.memoryScrubTimeoutUs; step.policyOnly = index == 29; break;
        case 25:
            step.kind = NV_GSP_SEC2_READ32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_HWCFG2);
            step.capture = NV_GSP_SEC2_AFTER_RESET_HWCFG2; break;
        case 26: case 27: case 28:
            if (!facts || !facts->afterResetHwcfg2Read || !nvGspBooterSec2Readable(facts->afterResetHwcfg2))
                return NV_GSP_BOOTER_SEC2_ERR_FACTS;
            if (!nvFalconIsRiscvCapable(facts->afterResetHwcfg2)) {
                step.kind = NV_GSP_SEC2_SKIP; break;
            }
            if (index == 26) {
                step.kind = NV_GSP_SEC2_READ32; step.reg = nvSecRiscvReg(NV_PRISCV_RISCV_BCR_CTRL);
                step.capture = NV_GSP_SEC2_AFTER_RESET_BCR; break;
            }
            if (!facts->afterResetBcrRead || !nvGspBooterSec2Readable(facts->afterResetBcr))
                return NV_GSP_BOOTER_SEC2_ERR_FACTS;
            if (nvBcrCoreSelect(facts->afterResetBcr) == NV_PRISCV_RISCV_BCR_CTRL_CORE_SELECT_FALCON) {
                step.kind = NV_GSP_SEC2_SKIP; break;
            }
            step.reg = nvSecRiscvReg(NV_PRISCV_RISCV_BCR_CTRL);
            if (index == 28) {
                step.kind = NV_GSP_SEC2_POLL32;
                step.mask = NV_PRISCV_RISCV_BCR_CTRL_VALID_MASK << NV_PRISCV_RISCV_BCR_CTRL_VALID_SHIFT;
                step.value = step.mask; step.timeoutUs = s.coreSelectTimeoutUs;
            } // index 27 writes zero, F:145-146.
            break;
        case 30: step.reg = nvSecFalconReg(NV_PFALCON_FALCON_RM); step.value = p->inputs.chipId0; break;
        case 31: case 32:
            step.kind = NV_GSP_SEC2_READ32;
            step.reg = nvSecFalconReg(index == 31 ? NV_PFALCON_FALCON_MAILBOX0 : NV_PFALCON_FALCON_MAILBOX1); break;
        case 33:
            step.kind = NV_GSP_SEC2_RMW32; step.reg = nvSecFalconReg(NV_PFALCON_FBIF_CTL);
            step.mask = NV_PFALCON_FBIF_CTL_ALLOW_PHYS_NO_CTX_MASK << NV_PFALCON_FBIF_CTL_ALLOW_PHYS_NO_CTX_SHIFT;
            step.value = step.mask; break;
        case 34: step.reg = nvSecFalconReg(NV_PFALCON_FALCON_DMACTL); break;
        case 35:
            step.kind = NV_GSP_SEC2_RMW32; step.reg = nvSecFalconReg(NV_PFALCON_FBIF_TRANSCFG(0));
            step.mask = (NV_PFALCON_FBIF_TRANSCFG_TARGET_MASK << NV_PFALCON_FBIF_TRANSCFG_TARGET_SHIFT) |
                        (NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_MASK << NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_SHIFT);
            step.value = (NV_PFALCON_FBIF_TRANSCFG_TARGET_COHERENT_SYSMEM << NV_PFALCON_FBIF_TRANSCFG_TARGET_SHIFT) |
                         (NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_PHYSICAL << NV_PFALCON_FBIF_TRANSCFG_MEM_TYPE_SHIFT); break;
        default: return NV_GSP_BOOTER_SEC2_ERR_INDEX;
        }
    } else {
        index -= NV_GSP_BOOTER_SEC2_PREFIX_STEPS;
        const NVGspBooterHsU32 imemSteps = NV_GSP_BOOTER_SEC2_DMA_SETUP_STEPS + NV_GSP_BOOTER_SEC2_STEPS_PER_BLOCK * s.secureImemTransferCount;
        const NVGspBooterHsU32 dmemSteps = NV_GSP_BOOTER_SEC2_DMA_SETUP_STEPS + NV_GSP_BOOTER_SEC2_STEPS_PER_BLOCK * s.dmemTransferCount;
        if (index < imemSteps + dmemSteps) {
            const bool imem = index < imemSteps;
            if (!imem) index -= imemSteps;
            step.region = imem ? 1u : 2u;
            step.block = ~0u;
            const NVGspBooterHsU64 base = p->inputs.firmwareDmaAddress + (imem ? 0u : s.dmemSourceOffset);
            if (index == 1 || index == 2) {
                step.reg = nvSecFalconReg(index == 1 ? NV_PFALCON_FALCON_DMATRFBASE : NV_PFALCON_FALCON_DMATRFBASE1);
                step.value = index == 1 ? (NVGspBooterHsU32)(base >> 8) :
                    (NVGspBooterHsU32)(base >> 40) & NV_PFALCON_FALCON_DMATRFBASE1_BASE_MASK;
            } else if (index == 0) {
                step.kind = NV_GSP_SEC2_POLL32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_DMATRFCMD);
                step.mask = NV_PFALCON_FALCON_DMATRFCMD_FULL_MASK << NV_PFALCON_FALCON_DMATRFCMD_FULL_SHIFT;
                step.timeoutUs = s.dmaIdleTimeoutUs;
            } else {
                index -= NV_GSP_BOOTER_SEC2_DMA_SETUP_STEPS;
                step.block = index / NV_GSP_BOOTER_SEC2_STEPS_PER_BLOCK;
                const NVGspBooterHsU32 slot = index % NV_GSP_BOOTER_SEC2_STEPS_PER_BLOCK;
                const NVGspBooterHsU32 offset = step.block * s.dmaBlockBytes;
                if (slot == 0 || slot == 4) {
                    step.kind = NV_GSP_SEC2_POLL32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_DMATRFCMD);
                    step.mask = slot == 0 ? NV_PFALCON_FALCON_DMATRFCMD_FULL_MASK << NV_PFALCON_FALCON_DMATRFCMD_FULL_SHIFT :
                        NV_PFALCON_FALCON_DMATRFCMD_IDLE_MASK << NV_PFALCON_FALCON_DMATRFCMD_IDLE_SHIFT;
                    step.value = slot == 0 ? 0u : step.mask; step.timeoutUs = s.dmaIdleTimeoutUs;
                    step.policyOnly = slot == 4 && step.block + 1 < (imem ? s.secureImemTransferCount : s.dmemTransferCount);
                } else if (slot == 1 || slot == 2) {
                    step.reg = nvSecFalconReg(slot == 1 ? NV_PFALCON_FALCON_DMATRFMOFFS : NV_PFALCON_FALCON_DMATRFFBOFFS);
                    step.value = offset + (slot == 2 && imem ? s.secureImemSourceOffset : 0u);
                } else {
                    step.reg = nvSecFalconReg(NV_PFALCON_FALCON_DMATRFCMD);
                    step.value = NV_PFALCON_FALCON_DMATRFCMD_SIZE_256B << NV_PFALCON_FALCON_DMATRFCMD_SIZE_SHIFT;
                    if (imem) step.value |= (1u << NV_PFALCON_FALCON_DMATRFCMD_SEC_SHIFT) |
                                           (1u << NV_PFALCON_FALCON_DMATRFCMD_IMEM_SHIFT);
                }
            }
        } else {
            index -= imemSteps + dmemSteps;
            switch (index) {
            case 0: step.reg = nvSecRiscvReg(NV_PFALCON2_FALCON_BROM_PARAADDR(0)); step.value = s.pkcDataOffset; break;
            case 1: step.reg = nvSecRiscvReg(NV_PFALCON2_FALCON_BROM_ENGIDMASK); step.value = s.engineIdMask; break;
            case 2: step.reg = nvSecRiscvReg(NV_PFALCON2_FALCON_BROM_CURR_UCODE_ID); step.value = s.ucodeId; break;
            case 3: step.reg = nvSecRiscvReg(NV_PFALCON2_FALCON_MOD_SEL); step.value = NV_PFALCON2_FALCON_MOD_SEL_ALGO_RSA3K << NV_PFALCON2_FALCON_MOD_SEL_ALGO_SHIFT; break;
            case 4: step.reg = nvSecFalconReg(NV_PFALCON_FALCON_BOOTVEC); step.value = s.bootVector; break;
            case 5: step.reg = nvSecFalconReg(NV_PFALCON_FALCON_MAILBOX0); step.value = s.mailbox0Input; break;
            case 6: step.reg = nvSecFalconReg(NV_PFALCON_FALCON_MAILBOX1); step.value = s.mailbox1Input; break;
            case 7:
                step.kind = NV_GSP_SEC2_READ32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_CPUCTL);
                step.capture = NV_GSP_SEC2_BEFORE_START_CPUCTL; break;
            case 8:
                if (!facts || !facts->beforeStartCpuctlRead || !nvGspBooterSec2Readable(facts->beforeStartCpuctl))
                    return NV_GSP_BOOTER_SEC2_ERR_FACTS;
                step.reg = nvSecFalconReg(nvFalconAliasEnabled(facts->beforeStartCpuctl) ?
                    NV_PFALCON_FALCON_CPUCTL_ALIAS : NV_PFALCON_FALCON_CPUCTL);
                step.value = 1u << NV_PFALCON_FALCON_CPUCTL_STARTCPU_SHIFT; break;
            case 9:
                step.kind = NV_GSP_SEC2_POLL32; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_CPUCTL);
                step.mask = NV_PFALCON_FALCON_CPUCTL_HALTED_MASK << NV_PFALCON_FALCON_CPUCTL_HALTED_SHIFT;
                step.value = step.mask; step.timeoutUs = s.bootHaltTimeoutUs;
                step.onTimeout = NV_GSP_SEC2_READBACK_THEN_ABORT; break;
            case 10: case 11:
                step.kind = NV_GSP_SEC2_READ32;
                step.reg = nvSecFalconReg(index == 10 ? NV_PFALCON_FALCON_MAILBOX0 : NV_PFALCON_FALCON_MAILBOX1);
                step.capture = index == 10 ? NV_GSP_SEC2_RESULT_MAILBOX0 : NV_GSP_SEC2_RESULT_MAILBOX1; break;
            case 12:
                step.kind = NV_GSP_SEC2_CHECK_STATUS; step.reg = nvSecFalconReg(NV_PFALCON_FALCON_MAILBOX0);
                step.mask = ~0u; break;
            default: return NV_GSP_BOOTER_SEC2_ERR_INDEX;
            }
        }
    }
    if (step.kind != NV_GSP_SEC2_SKIP && step.kind != NV_GSP_SEC2_DELAY_US &&
        (!nvIsInSecAperture(step.reg) || (step.reg & 3u)))
        return NV_GSP_BOOTER_SEC2_ERR_SEQUENCE;
    *out = step;
    return NV_GSP_BOOTER_SEC2_OK;
}

enum NVGspBooterSec2PollResult {
    NV_GSP_SEC2_POLL_SATISFIED, NV_GSP_SEC2_POLL_PENDING,
    NV_GSP_SEC2_POLL_NONFATAL_TIMEOUT, NV_GSP_SEC2_POLL_FATAL_TIMEOUT,
    NV_GSP_SEC2_POLL_HALT_TIMEOUT, NV_GSP_SEC2_POLL_UNREADABLE, NV_GSP_SEC2_POLL_INVALID
};

// Pure observed-value judgment, not a polling loop. Test the predicate before
// the deadline as T:345-349 does; an unreadable value can never satisfy it.
static inline NVGspBooterSec2PollResult nvGspBooterSec2JudgePoll(
    const NVGspBooterSec2Step &step, NVGspBooterHsU32 observed, NVGspBooterHsU64 elapsedUs)
{
    if (step.kind != NV_GSP_SEC2_POLL32 || !step.mask || !step.timeoutUs ||
        (step.value & ~step.mask) || step.onTimeout > NV_GSP_SEC2_READBACK_THEN_ABORT)
        return NV_GSP_SEC2_POLL_INVALID;
    if (!nvGspBooterSec2Readable(observed)) return NV_GSP_SEC2_POLL_UNREADABLE;
    if ((observed & step.mask) == step.value) return NV_GSP_SEC2_POLL_SATISFIED;
    if (elapsedUs < step.timeoutUs) return NV_GSP_SEC2_POLL_PENDING;
    if (step.onTimeout == NV_GSP_SEC2_IGNORE_TIMEOUT) return NV_GSP_SEC2_POLL_NONFATAL_TIMEOUT;
    if (step.onTimeout == NV_GSP_SEC2_READBACK_THEN_ABORT) return NV_GSP_SEC2_POLL_HALT_TIMEOUT;
    return NV_GSP_SEC2_POLL_FATAL_TIMEOUT;
}

enum NVGspBooterSec2Completion {
    NV_GSP_SEC2_COMPLETION_OK, NV_GSP_SEC2_COMPLETION_UNPROVEN_HALT,
    NV_GSP_SEC2_COMPLETION_UNREADABLE, NV_GSP_SEC2_COMPLETION_MAILBOX_FAILURE
};

// B:66-75: mailbox0=0 after an unsuccessful halt wait is NOT success. This
// supplies status only; NVGspBooterRecoveryPlan/TransactionLifetime still own
// backing release, quarantine and retries, and no step grants that authority.
static inline NVGspBooterSec2Completion nvGspBooterSec2JudgeCompletion(
    NVGspBooterSec2PollResult halt, bool mailbox0Read, NVGspBooterHsU32 mailbox0,
    bool mailbox1Read, NVGspBooterHsU32 mailbox1)
{
    if (halt != NV_GSP_SEC2_POLL_SATISFIED) return NV_GSP_SEC2_COMPLETION_UNPROVEN_HALT;
    if (!mailbox0Read || !mailbox1Read || !nvGspBooterSec2Readable(mailbox0) ||
        !nvGspBooterSec2Readable(mailbox1)) return NV_GSP_SEC2_COMPLETION_UNREADABLE;
    return mailbox0 == 0 ? NV_GSP_SEC2_COMPLETION_OK : NV_GSP_SEC2_COMPLETION_MAILBOX_FAILURE;
}

// ===========================================================================
// GSP bootstrap write order, normal boot (gap doc rows 10-12).
//
// Source order in kernel_gsp_tu102.c kgspBootstrap_TU102:
//   :543      the next two steps run only for KGSP_BOOT_MODE_NORMAL
//   :546-557  FWSEC-FRTS execution (row 9). This list starts after it;
//             NVGspFwsecFrts.hpp separately prepares its command bytes.
//   :559      kflcnResetIntoRiscv_HAL on the GSP falcon (row 10)
//   :562      kgspProgramLibosBootArgsAddr_HAL: GSP MAILBOX0 (low 32) then
//             MAILBOX1 (high 32), as nvGspPlanLibosMailboxWrites() stages
//             them (NVGspLibosInit.hpp:182-200) (row 11)
//   :565-572  kgspExecuteBooterLoad_HAL: the SEC2 HS run whose internal
//             order is NVGspBooterExecSequencePlan above (row 12)
//
// kernel_falcon_ga102.c:84-96 kflcnResetIntoRiscv_GA102 is PreResetWait ->
// ResetHw -> WaitForResetToFinish -> RiscvProgramBcr(BRFETCH = TRUE) ->
// SetRiscvMode, and :106-120 composes BCR_CTRL as CORE_SELECT_RISCV |
// VALID_TRUE | BRFETCH: the 0x111 that NVGspBoot's CORE_START state writes
// (NVGspBoot.hpp:58-62, :942-949). kernel_gsp_falcon_ga102.c:184-299
// kgspExecuteHsFalcon_GA102, the HS path Booter Load runs, never writes
// BCR_CTRL. Its order is TRANSCFG, IMEM DMA (SEC=1), DMEM DMA, BROM PKC
// params, BOOTVEC, MAILBOX0/1, start, halt wait, mailbox readback. So the BCR
// write belongs to row 10 only.
//
// Each step names its engine and kind. No register offset is emitted, and
// only the two LIBOS mailbox steps carry a value. kflcnResetHw's GA102 body
// is not read here, so the engine-reset step names that call, not its writes.
// The container alone cannot tell Booter Load from Booter Unload, so the
// caller must pass booter_load (tu102.c:565-567). The intended consumer is
// nvGspBootWrite() (NVGspBoot.hpp:485-504); nothing hands this list to it yet.
// ===========================================================================

#define NV_GSP_BOOTSTRAP_ORDER_OK                    0u
#define NV_GSP_BOOTSTRAP_ORDER_ERR_NULL_OUTPUT       1u
#define NV_GSP_BOOTSTRAP_ORDER_ERR_LIBOS_MAILBOX     2u
#define NV_GSP_BOOTSTRAP_ORDER_ERR_BOOTER_PLAN       3u
#define NV_GSP_BOOTSTRAP_ORDER_VERDICT_LIMIT         3u

#define NV_GSP_BOOTSTRAP_STEP_NONE                   0u
#define NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET       1u
#define NV_GSP_BOOTSTRAP_STEP_GSP_BCR_SELECT_RISCV   2u
#define NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX0     3u
#define NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX1     4u
#define NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD       5u
#define NV_GSP_BOOTSTRAP_STEP_LIMIT                  5u
#define NV_GSP_BOOTSTRAP_STEP_COUNT                  5u

#define NV_GSP_BOOTSTRAP_ENGINE_NONE                 0u
#define NV_GSP_BOOTSTRAP_ENGINE_GSP                  1u
#define NV_GSP_BOOTSTRAP_ENGINE_SEC2                 2u

struct NVGspBootstrapWriteStep {
    NVGspBooterHsU32 step;
    NVGspBooterHsU32 engine;
    NVGspBooterHsU32 value;
};

struct NVGspBootstrapWriteOrderPlan {
    NVGspBootstrapWriteStep steps[NV_GSP_BOOTSTRAP_STEP_COUNT];
    NVGspBooterHsU32 stepCount;
    NVGspLibosU64 libosListGpuAddress;
    NVGspBooterExecSequencePlan booterLoad;

    bool normalBootOnly;
    bool fwsecFrtsPlanned;
    bool engineResetBeforeBcr;
    bool bcrCoreSelectRiscv;
    bool bcrValid;
    bool bcrBrFetch;
    bool hsFalconPathWritesBcr;
    bool resetIntoRiscvBeforeLibosMailboxes;
    bool libosMailbox0BeforeMailbox1;
    bool libosMailboxesBeforeBooterLoad;
    bool runtimeWriteAuthorized;
    bool valid;
};

static inline bool nvGspBootstrapWriteOrderSucceeded(NVGspBooterHsU32 verdict)
{
    return verdict == NV_GSP_BOOTSTRAP_ORDER_OK;
}

static inline const char *nvGspBootstrapWriteOrderVerdictName(NVGspBooterHsU32 verdict)
{
    switch (verdict) {
    case NV_GSP_BOOTSTRAP_ORDER_OK:                return "ok";
    case NV_GSP_BOOTSTRAP_ORDER_ERR_NULL_OUTPUT:   return "null-output";
    case NV_GSP_BOOTSTRAP_ORDER_ERR_LIBOS_MAILBOX: return "libos-mailbox";
    case NV_GSP_BOOTSTRAP_ORDER_ERR_BOOTER_PLAN:   return "booter-plan";
    default:                                       return "unknown";
    }
}

static inline const char *nvGspBootstrapWriteStepName(NVGspBooterHsU32 step)
{
    switch (step) {
    case NV_GSP_BOOTSTRAP_STEP_NONE:                 return "none";
    case NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET:     return "gsp-engine-reset";
    case NV_GSP_BOOTSTRAP_STEP_GSP_BCR_SELECT_RISCV: return "gsp-bcr-select-riscv";
    case NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX0:   return "gsp-libos-mailbox0";
    case NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX1:   return "gsp-libos-mailbox1";
    case NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD:     return "sec2-booter-load";
    default:                                         return "unknown";
    }
}

static inline NVGspBootstrapWriteStep nvGspBootstrapStep(
    NVGspBooterHsU32 step,
    NVGspBooterHsU32 engine,
    NVGspBooterHsU32 value)
{
    NVGspBootstrapWriteStep s = {};
    s.step = step;
    s.engine = engine;
    s.value = value;
    return s;
}

// Atomic refusal, as above: *out is assigned only after the LIBOS mailbox
// split and the whole Booter Load sequence have been revalidated through the
// existing pure planners.
static inline NVGspBooterHsU32 nvGspPlanGa107BootstrapWriteOrder(
    const unsigned char *container,
    NVGspBooterHsU64 containerBytes,
    const NVGspBooterFuseObservation *observation,
    const unsigned char *privateImage,
    NVGspBooterHsU64 privateImageBytes,
    NVGspBooterHsU64 wprMetaDmaAddress,
    NVGspLibosU64 libosListGpuAddress,
    NVGspBootstrapWriteOrderPlan *out)
{
    if (!out)
        return NV_GSP_BOOTSTRAP_ORDER_ERR_NULL_OUTPUT;

    NVGspLibosMailboxPlan mailbox = {};
    if (!nvGspLibosMailboxSucceeded(
            nvGspPlanLibosMailboxWrites(libosListGpuAddress, &mailbox)) ||
        mailbox.listGpuAddress != libosListGpuAddress ||
        mailbox.writes[0].reg != NV_GSP_LIBOS_MAILBOX0_REG_TU102 ||
        mailbox.writes[1].reg != NV_GSP_LIBOS_MAILBOX1_REG_TU102)
        return NV_GSP_BOOTSTRAP_ORDER_ERR_LIBOS_MAILBOX;

    NVGspBooterExecSequencePlan booter = {};
    if (!nvGspBooterExecSequenceSucceeded(nvGspPlanGa107BooterExecSequence(
            container,
            containerBytes,
            observation,
            privateImage,
            privateImageBytes,
            wprMetaDmaAddress,
            &booter)) ||
        !booter.valid || booter.runtimeWriteAuthorized)
        return NV_GSP_BOOTSTRAP_ORDER_ERR_BOOTER_PLAN;

    NVGspBootstrapWriteOrderPlan staged = {};
    NVGspBooterHsU32 n = 0u;
    // tu102.c:559 -> kernel_falcon_ga102.c:91 (ResetHw) then :93 (BCR).
    staged.steps[n++] = nvGspBootstrapStep(
        NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET, NV_GSP_BOOTSTRAP_ENGINE_GSP, 0u);
    staged.steps[n++] = nvGspBootstrapStep(
        NV_GSP_BOOTSTRAP_STEP_GSP_BCR_SELECT_RISCV, NV_GSP_BOOTSTRAP_ENGINE_GSP, 0u);
    // tu102.c:562, NVGspLibosInit.hpp:195-198.
    staged.steps[n++] = nvGspBootstrapStep(
        NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX0, NV_GSP_BOOTSTRAP_ENGINE_GSP,
        mailbox.writes[0].value);
    staged.steps[n++] = nvGspBootstrapStep(
        NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX1, NV_GSP_BOOTSTRAP_ENGINE_GSP,
        mailbox.writes[1].value);
    // tu102.c:565-572.
    staged.steps[n++] = nvGspBootstrapStep(
        NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD, NV_GSP_BOOTSTRAP_ENGINE_SEC2, 0u);
    staged.stepCount = n;

    staged.libosListGpuAddress = mailbox.listGpuAddress;
    staged.booterLoad = booter;

    staged.normalBootOnly = true;
    staged.fwsecFrtsPlanned = false;
    staged.engineResetBeforeBcr = true;
    staged.bcrCoreSelectRiscv = true;
    staged.bcrValid = true;
    staged.bcrBrFetch = true;
    staged.hsFalconPathWritesBcr = false;
    staged.resetIntoRiscvBeforeLibosMailboxes = true;
    staged.libosMailbox0BeforeMailbox1 = true;
    staged.libosMailboxesBeforeBooterLoad = true;
    staged.runtimeWriteAuthorized = false;
    staged.valid = true;

    *out = staged;
    return NV_GSP_BOOTSTRAP_ORDER_OK;
}

#endif // NV_GSP_BOOTER_EXEC_SEQUENCE_PLAN_HPP
