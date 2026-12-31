// SPDX-License-Identifier: MIT
// Included by the isolated RCS candidate inside IntelGtBringup.cpp.
static inline bool igGtUseLlcCoherent(IOService *svc, bool allowLatchFalse = true) {
    static int cached = -1;
    if (cached < 0) {
        UInt32 arg = 1u;
        PE_parse_boot_argn("iggt-llc-coherent", &arg, sizeof(arg));
        if (arg == 0u) {
            cached = 0;
            if (svc) svc->setProperty("GTRcsLlcCoherentActive", false);
        } else if (svc && svc->getProperty("GTRcsWbMocsReady") == kOSBooleanTrue) {
            cached = 1;
            svc->setProperty("GTRcsLlcCoherentActive", true);
        } else {
            if (allowLatchFalse) {
                cached = 0;
                if (svc) svc->setProperty("GTRcsLlcCoherentActive", false);
            }
            return false;
        }
    }
    return cached != 0;
}

static inline bool igGtUseFastRcs() {
    static int cached = -1;
    if (cached < 0) {
        UInt32 arg = 1u;
        PE_parse_boot_argn("iggt-fast-rcs", &arg, sizeof(arg));
        cached = (arg != 0u) ? 1 : 0;
    }
    return cached != 0;
}

// Keep the first four arenas allocated and ready for remapping across
// submissions; slots >= 4 free on release; all 0..15 free in releaseFullArena().
// Slot zero is the legacy mapping. A render and a display transfer can use
// slots one and two concurrently. Keep both warm after their first use.
static const UInt32 IG_GTFM_CACHED_ARENA_SLOTS = 3u;

// Verified Tiger Lake (Gen12, 8086:9a68) RPS registers from vendored reference/i915/:
//   GEN6_RPNSWREQ         0x00A008  reference/i915/intel_gt_regs.h:770,774,777-778 (shadowed: intel_uncore.c:1032; FORCEWAKE_GT: :1369)
//   GEN6_RP_CONTROL       0x00A024  reference/i915/intel_gt_regs.h:797,799,811-813 (FORCEWAKE_GT: intel_uncore.c:1369)
//   GEN9_RP_STATE_LIMITS  0x138148  reference/i915/i915_reg.h:980 (always-on: intel_uncore.c:1415)
//   BXT_RP_STATE_CAP      0x138170  reference/i915/i915_reg.h:979 (always-on: intel_uncore.c:1415)
//   GT0_PERF_LIMIT_REASONS 0x1381A8 reference/i915/i915_reg.h:991 (always-on: intel_uncore.c:1415)
//   GEN12_RPSTAT1         0x1381B4  reference/i915/intel_gt_regs.h:1558-1560 (always-on: intel_uncore.c:1415)
static const UInt32 IG_GT_REG_GEN6_RPNSWREQ_I915_0xA008        = 0x0000A008u;
static const UInt32 IG_GT_REG_GEN6_RP_CONTROL_I915_0xA024      = 0x0000A024u;
static const UInt32 IG_GT_REG_GEN9_RP_STATE_LIMITS_I915_0x138148 = 0x00138148u;
static const UInt32 IG_GT_REG_BXT_RP_STATE_CAP_I915_0x138170   = 0x00138170u;
static const UInt32 IG_GT_REG_GT0_PERF_LIMIT_I915_0x1381A8     = 0x001381A8u;
static const UInt32 IG_GT_REG_GEN12_RPSTAT1_I915_0x1381B4      = 0x001381B4u;
static const UInt32 IG_GT_GEN9_RPSWCTL_MASK_I915_0x600         = 3u << 9u;  // intel_gt_regs.h:799,811
static const UInt32 IG_GT_GEN9_RPSWCTL_ENABLE_I915_0x400       = 2u << 9u;  // intel_gt_regs.h:812
static const UInt32 IG_GT_GEN9_FREQ_SHIFT_I915_23              = 23u;       // intel_gt_regs.h:774,777
static const UInt32 IG_GT_GEN12_CAGF_SHIFT_I915_11             = 11u;       // intel_gt_regs.h:1560
static const UInt32 IG_GT_GEN12_CAGF_MASK_I915_0x1FF           = 0x1FFu;    // intel_gt_regs.h:1560 (bits 19:11)

struct IgGtFullFastState {
    const IntelGtBringup *installedArenaOwner;
    SInt32 installedArenaSlot;
    UInt32 builtInCodeFlushedMask;

    const IntelGtBringup *scanoutOwner;
    UInt32 scanoutValidatedCount;
    UInt32 scanoutFirstGgttIndex;
    UInt32 scanoutPageCount;
    UInt32 scanoutGpuBase;
    UInt32 scanoutPlaneCtl;
    UInt32 scanoutPlaneSurf;
    UInt32 scanoutPlaneLive;

    const IntelGtBringup *l3Owner;
    UInt32 cachedL3;
    UInt32 cachedGtMode;
    UInt32 cachedFfMode2;

    const IntelGtBringup *fastRcsOwner;
    bool fastRcsStopped;
    bool fastCsbSynced;
    const IntelGtBringup *lrcTemplateOwner;
    UInt32 lrcTemplateGgtt;
    UInt64 lrcTemplatePml4;
    UInt32 lrcTemplate[1024];

    const IntelGtBringup *rpsOwner;
    bool rpsInitialized;
    bool rpsModified;
    bool rpsActiveSampled;
    UInt32 rpsOldCtl;
    UInt32 rpsOldReq;
    UInt32 rpsTargetMhz;
};

static IgGtFullFastState gIgGtFullFast = {};

static inline UInt32 igGtMmioRead32(volatile UInt8 *mmio, UInt64 barBytes, UInt32 offset) {
    if (!mmio || (offset & 3u) != 0u || static_cast<UInt64>(offset) + 4ull > barBytes)
        return 0xFFFFFFFFu;
    const UInt32 v = *reinterpret_cast<volatile UInt32 *>(mmio + offset);
    __asm__ volatile("mfence" ::: "memory");
    return v;
}

static inline bool igGtMmioWrite32(volatile UInt8 *mmio, UInt64 barBytes, bool opened,
                                   UInt32 offset, UInt32 value) {
    if (!opened || !mmio || (offset & 3u) != 0u || static_cast<UInt64>(offset) + 4ull > barBytes)
        return false;
    *reinterpret_cast<volatile UInt32 *>(mmio + offset) = value;
    __asm__ volatile("mfence" ::: "memory");
    return true;
}

static inline bool igGtMmioWaitMaskFast(volatile UInt8 *mmio, UInt64 barBytes, UInt32 offset,
                                        UInt32 mask, UInt32 wanted,
                                        UInt32 fastSpins5us, UInt32 slowSleeps1ms) {
    for (UInt32 s = 0u; s < fastSpins5us; ++s) {
        const UInt32 v = igGtMmioRead32(mmio, barBytes, offset);
        if (v == 0xFFFFFFFFu) return false;
        if ((v & mask) == wanted) return true;
        IODelay(5u);
    }
    for (UInt32 p = 0u; p < slowSleeps1ms; ++p) {
        const UInt32 v = igGtMmioRead32(mmio, barBytes, offset);
        if (v == 0xFFFFFFFFu) return false;
        if ((v & mask) == wanted) return true;
        IOSleep(1u);
    }
    return false;
}

static inline UInt32 igGtGen12CagfToMhz(UInt32 rpStat1) {
    if (rpStat1 == 0xFFFFFFFFu) return 0u;
    const UInt32 cagf = (rpStat1 >> IG_GT_GEN12_CAGF_SHIFT_I915_11) & IG_GT_GEN12_CAGF_MASK_I915_0x1FF;
    return (cagf * 50u + 1u) / 3u;
}

static inline void igGtRpsBoostOnce(IOService *svc, const IntelGtBringup *owner,
                                    volatile UInt8 *mmio, UInt64 barBytes,
                                    bool opened, bool gtWake) {
    if (!svc || !owner || !mmio || !opened || !gtWake || barBytes < 0x140000ull) return;
    if (gIgGtFullFast.rpsOwner == owner && gIgGtFullFast.rpsInitialized) return;

    const UInt32 cap = igGtMmioRead32(mmio, barBytes, IG_GT_REG_BXT_RP_STATE_CAP_I915_0x138170);
    const UInt32 limits = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN9_RP_STATE_LIMITS_I915_0x138148);
    const UInt32 perfLim = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GT0_PERF_LIMIT_I915_0x1381A8);
    const UInt32 statBefore = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN12_RPSTAT1_I915_0x1381B4);
    const UInt32 oldCtl = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN6_RP_CONTROL_I915_0xA024);
    const UInt32 oldReq = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN6_RPNSWREQ_I915_0xA008);
    const UInt32 freqBefore = igGtGen12CagfToMhz(statBefore);

    gIgGtFullFast.rpsOwner = owner;
    gIgGtFullFast.rpsInitialized = true;
    gIgGtFullFast.rpsModified = false;
    gIgGtFullFast.rpsActiveSampled = false;
    gIgGtFullFast.rpsOldCtl = oldCtl;
    gIgGtFullFast.rpsOldReq = oldReq;
    gIgGtFullFast.rpsTargetMhz = 0u;

    svc->setProperty("GTRcsRpStateCap", cap, 32);
    svc->setProperty("GTRcsRpStateLimits", limits, 32);
    svc->setProperty("GTRcsPerfLimitReasons", perfLim, 32);
    svc->setProperty("GTRcsRpStat1Before", statBefore, 32);
    svc->setProperty("GTRcsRpStat1", statBefore, 32);
    svc->setProperty("GTRcsGpuFreqBeforeMhz", freqBefore, 32);
    svc->setProperty("GTRcsGpuFreqMhz", freqBefore, 32);
    svc->setProperty("GTRcsRpControlBefore", oldCtl, 32);
    svc->setProperty("GTRcsRpNswReqBefore", oldReq, 32);

    const UInt32 rp0Units = cap & 0xFFu;
    const UInt32 rp1Units = (cap >> 8u) & 0xFFu;
    const UInt32 rpnUnits = (cap >> 16u) & 0xFFu;
    const bool capValid = (cap != 0xFFFFFFFFu && rp0Units >= rp1Units &&
                           rp1Units >= rpnUnits && rpnUnits >= 4u && rp0Units <= 40u);
    // Observed Tiger Lake 8086:9a68 fallback from igpu-results/tgl-final-capture-2026-08-18-201412.txt:635-637.
    const UInt32 rp0Mhz = capValid ? (rp0Units * 50u) : 1450u;
    const UInt32 rp1Mhz = capValid ? (rp1Units * 50u) : 600u;
    const UInt32 rpnMhz = capValid ? (rpnUnits * 50u) : 350u;
    svc->setProperty("GTRcsRpStateCapValid", capValid);
    svc->setProperty("GTRcsRp0Mhz", rp0Mhz, 32);
    svc->setProperty("GTRcsRp1Mhz", rp1Mhz, 32);
    svc->setProperty("GTRcsRpnMhz", rpnMhz, 32);

    UInt32 boostArg = 1u;
    PE_parse_boot_argn("iggt-rps-boost", &boostArg, sizeof(boostArg));
    if (boostArg == 0u || oldCtl == 0xFFFFFFFFu || oldReq == 0xFFFFFFFFu) {
        svc->setProperty("GTRcsRpBoostApplied", false);
        svc->setProperty("GTRcsGpuFreqAfterMhz", freqBefore, 32);
        return;
    }

    UInt32 reqMhzArg = 0u;
    PE_parse_boot_argn("iggt-rps-mhz", &reqMhzArg, sizeof(reqMhzArg));
    UInt32 targetMhz = (reqMhzArg != 0u) ? reqMhzArg : rp0Mhz;
    if (targetMhz < rpnMhz) targetMhz = rpnMhz;
    if (targetMhz > rp0Mhz) targetMhz = rp0Mhz;
    UInt32 ratio = (targetMhz * 3u + 25u) / 50u;
    if (ratio < 1u) ratio = 1u;
    if (ratio > 0x1FFu) ratio = 0x1FFu;

    const UInt32 newCtl = (oldCtl & ~IG_GT_GEN9_RPSWCTL_MASK_I915_0x600) |
                          IG_GT_GEN9_RPSWCTL_ENABLE_I915_0x400;
    const UInt32 newReq = (ratio & 0x1FFu) << IG_GT_GEN9_FREQ_SHIFT_I915_23;

    gIgGtFullFast.rpsModified = true;
    gIgGtFullFast.rpsTargetMhz = targetMhz;
    if (newCtl != oldCtl)
        (void)igGtMmioWrite32(mmio, barBytes, opened, IG_GT_REG_GEN6_RP_CONTROL_I915_0xA024, newCtl);
    (void)igGtMmioWrite32(mmio, barBytes, opened, IG_GT_REG_GEN6_RPNSWREQ_I915_0xA008, newReq);
    IODelay(200u);

    const UInt32 ctlAfter = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN6_RP_CONTROL_I915_0xA024);
    const UInt32 reqAfter = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN6_RPNSWREQ_I915_0xA008);
    const UInt32 statAfter = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN12_RPSTAT1_I915_0x1381B4);
    const UInt32 perfAfter = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GT0_PERF_LIMIT_I915_0x1381A8);
    const UInt32 freqAfter = igGtGen12CagfToMhz(statAfter);

    svc->setProperty("GTRcsRpBoostApplied", true);
    svc->setProperty("GTRcsGpuTargetFreqMhz", targetMhz, 32);
    svc->setProperty("GTRcsRpControlAfter", ctlAfter, 32);
    svc->setProperty("GTRcsRpNswReqAfter", reqAfter, 32);
    svc->setProperty("GTRcsRpStat1", statAfter, 32);
    svc->setProperty("GTRcsGpuFreqAfterMhz", freqAfter, 32);
    svc->setProperty("GTRcsGpuFreqMhz", freqAfter, 32);
    svc->setProperty("GTRcsPerfLimitReasons", perfAfter, 32);
}

static inline void igGtRpsRefreshTelemetry(IOService *svc, volatile UInt8 *mmio,
                                           UInt64 barBytes, bool updateAfter) {
    if (!svc || !mmio || barBytes < 0x140000ull) return;
    const UInt32 stat = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GEN12_RPSTAT1_I915_0x1381B4);
    if (stat == 0xFFFFFFFFu) return;
    const UInt32 freq = igGtGen12CagfToMhz(stat);
    const UInt32 perf = igGtMmioRead32(mmio, barBytes, IG_GT_REG_GT0_PERF_LIMIT_I915_0x1381A8);
    svc->setProperty("GTRcsRpStat1", stat, 32);
    svc->setProperty("GTRcsGpuFreqMhz", freq, 32);
    if (updateAfter) svc->setProperty("GTRcsGpuFreqAfterMhz", freq, 32);
    if (perf != 0xFFFFFFFFu) svc->setProperty("GTRcsPerfLimitReasons", perf, 32);
}

static inline void igGtRpsRestore(const IntelGtBringup *owner, volatile UInt8 *mmio,
                                  UInt64 barBytes, bool opened, bool gtWake) {
    if (gIgGtFullFast.rpsOwner != owner) return;
    if (gIgGtFullFast.rpsModified && mmio && opened && gtWake && barBytes >= 0x140000ull) {
        (void)igGtMmioWrite32(mmio, barBytes, opened,
                              IG_GT_REG_GEN6_RPNSWREQ_I915_0xA008, gIgGtFullFast.rpsOldReq);
        (void)igGtMmioWrite32(mmio, barBytes, opened,
                              IG_GT_REG_GEN6_RP_CONTROL_I915_0xA024, gIgGtFullFast.rpsOldCtl);
    }
    gIgGtFullFast.rpsModified = false;
    gIgGtFullFast.rpsInitialized = false;
    gIgGtFullFast.rpsActiveSampled = false;
    gIgGtFullFast.rpsOwner = nullptr;
}

static inline bool igGtFastStopRcsEngine(IOService *svc, volatile UInt8 *mmio, UInt64 barBytes,
                                         bool opened, bool claimed, bool configured,
                                         bool submitted, bool retired,
                                         bool &quarantined, bool &recoveryUncertain,
                                         bool quiet, UInt32 passIndex) {
    if (!claimed || !configured) return false;
    if (submitted && !retired) {
        quarantined = true;
        recoveryUncertain = true;
        if (svc) svc->setProperty("GTRcsComputeReleaseVerdictName",
                                  "pending submission cannot be stopped for reuse");
        return false;
    }
    IGGtTeardownIdleSample sample = {};
    const bool stopRequested = igGtMmioWrite32(
        mmio, barBytes, opened,
        RCS + IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C, igGtTeardownStopRingWord());
    // Tight 5 us spin for the first 2 ms (400 polls), then 1 ms sleep for remaining 98 ms
    // (preserving the exact 100 ms IG_GTTD_IDLE_POLLS_POLICY_100 stop budget).
    sample.idleWaitOk = stopRequested && igGtMmioWaitMaskFast(
        mmio, barBytes, RCS + IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C,
        IG_GTTD_MODE_IDLE_BIT_I915_0x200, IG_GTTD_MODE_IDLE_BIT_I915_0x200,
        400u, 98u);
    sample.miMode   = igGtMmioRead32(mmio, barBytes, RCS + IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C);
    sample.ringHead = igGtMmioRead32(mmio, barBytes, RCS + IG_GTTD_RING_HEAD_OFFSET_I915_0x34);
    sample.ringTail = igGtMmioRead32(mmio, barBytes, RCS + IG_GTTD_RING_TAIL_OFFSET_I915_0x30);
    const UInt32 idle = igGtTeardownIdleVerdict(&sample);
    if (svc && (!quiet || (passIndex & 63u) == 0u || idle != IG_GTTD_IDLE_PROVEN)) {
        svc->setProperty("GTRcsTeardownMiMode", sample.miMode, 32);
        svc->setProperty("GTRcsTeardownRingHead", sample.ringHead, 32);
        svc->setProperty("GTRcsTeardownRingTail", sample.ringTail, 32);
        svc->setProperty("GTRcsTeardownIdleVerdict", idle, 32);
        svc->setProperty("GTRcsTeardownIdleVerdictName", igGtTeardownIdleVerdictName(idle));
    }
    if (idle != IG_GTTD_IDLE_PROVEN) {
        quarantined = true;
        recoveryUncertain = true;
        return false;
    }
    gIgGtFullFast.fastRcsStopped = true;
    return true;
}

struct IgGtFastCsbCtx {
    volatile UInt8 *mmio;
    UInt64 barBytes;
    bool opened;
    UInt32 sleeps;
};

static inline IGU32 igGtFastCsbRead32(void *context, IGU32 offset) {
    const IgGtFastCsbCtx *ctx = static_cast<const IgGtFastCsbCtx *>(context);
    return igGtMmioRead32(ctx->mmio, ctx->barBytes, offset);
}

static inline bool igGtFastCsbAck32(void *context, IGU32 offset, IGU32 value) {
    const IgGtFastCsbCtx *ctx = static_cast<const IgGtFastCsbCtx *>(context);
    if (!igGtMmioWrite32(ctx->mmio, ctx->barBytes, ctx->opened, offset, value))
        return false;
    const UInt32 rb = igGtMmioRead32(ctx->mmio, ctx->barBytes, offset);
    return rb != 0xFFFFFFFFu && (rb & 0x0F00u) == (value & 0x0F00u);
}

static inline void igGtFastCsbSleep(void *context) {
    IgGtFastCsbCtx *ctx = static_cast<IgGtFastCsbCtx *>(context);
    const UInt32 n = ctx->sleeps++;
    // 10 us for the first 2 ms (200 polls): <=10 us retirement latency and 100 us
    // across 10 stale-CSB retries (10x TGL HSDES#22011327657 10 us window).
    if (n < 200u) IODelay(10u);
    else if (n < 260u) IODelay(50u);
    else IOSleep(1u);
}

static inline bool igGtFastEnsureLrcTemplate(const IntelGtBringup *owner, UInt8 *cpu,
                                             UInt32 ggttBase, UInt64 pml4Root) {
    if (gIgGtFullFast.lrcTemplateOwner == owner &&
        gIgGtFullFast.lrcTemplateGgtt == ggttBase &&
        gIgGtFullFast.lrcTemplatePml4 == pml4Root) {
        return true;
    }
    UInt32 sibling = 0u, stateWords = 0u;
    const UInt32 ctxVerdict = igGtRcsWriteImage(
        gIgGtFullFast.lrcTemplate, 1024u, 4096u, static_cast<UInt64>(ggttBase) + Ring,
        0u, 0u, true, IG_GTX_CTXDESC_LEGACY64_I915_3, &pml4Root, 1u, &sibling, &stateWords);
    if (ctxVerdict != IG_GTRCS_WRITE_OK) return false;
    IGGtWaBbSlots waSlots = {};
    UInt32 waWords = 0u;
    UInt32 *waPages = reinterpret_cast<UInt32 *>(cpu + 14u * 4096u);
    const UInt32 waVerdict = igGtWaBbWritePages(
        waPages, 2u * 4096u / sizeof(UInt32), IG_GT_ENGINE_RENDER, ggttBase, 14u,
        &waSlots, &waWords);
    if (waVerdict != IG_GTWA_WRITE_OK) return false;
    const UInt32 slotVerdict = igGtWaBbInstallSlots(
        gIgGtFullFast.lrcTemplate, 1024u, IG_GT_ENGINE_RENDER, &waSlots);
    if (slotVerdict != IG_GTWA_WRITE_OK) return false;
    gIgGtFullFast.lrcTemplateOwner = owner;
    gIgGtFullFast.lrcTemplateGgtt = ggttBase;
    gIgGtFullFast.lrcTemplatePml4 = pml4Root;
    return true;
}

static inline bool igGtFastSubmitAfterStage(IOService *svc, volatile UInt8 *mmio, UInt64 barBytes,
                                            bool opened, UInt8 *cpu, UInt32 ggttBase,
                                            UInt32 contextId, UInt32 sequence,
                                            UInt32 &csbHead, UInt32 &runtimeSubmissions,
                                            bool &submitted, bool &retired,
                                            bool &quarantined, bool &recoveryUncertain,
                                            bool &outCompleted) {
    outCompleted = false;
    UInt32 *state = reinterpret_cast<UInt32 *>(cpu + 4096u);
    UInt32 *ring = reinterpret_cast<UInt32 *>(cpu + Ring);
    // Ring carries only 8 dwords (32B: 4B checkpoint + 3B BB_START + 1B NOOP).
    for (UInt32 i = 0u; i < 16u; ++i) ring[i] = 0u;
    UInt32 nextTail = 0u;
    igGtRcsWriteCheckpoint(ring, ggttBase + Fence + IG_GTRC_RING_MARKER_OFFSET, sequence, true);
    const UInt32 ringVerdict = igGtdWritePpgttBatchStartToEmptyRing(
        ring, 4096u / sizeof(UInt32), IG_GT_ENGINE_RENDER, 16u, IG_GTFM_BATCH_VA, 0, &nextTail);
    if (!igGtrRingSucceeded(ringVerdict) || !igGtdPacketContiguous(4096u, 0u, nextTail))
        return false;
    state[IG_GTLRC_RING_HEAD_VALUE_SLOT_I915_0x05] = 0u;
    state[IG_GTLRC_RING_TAIL_VALUE_SLOT_I915_0x07] = nextTail;
    volatile UInt32 *fence = reinterpret_cast<volatile UInt32 *>(cpu + Fence);
    *fence = 0u;
    __asm__ volatile("mfence" ::: "memory");

    // Clear STOP_RING (0x01000000) before submitting; RING_HWS_PGA (0x2080) and
    // RING_MODE_GEN7 (0x229C) remain configured from pass 0, and csbHead rolls mod 12.
    if (!igGtMmioWrite32(mmio, barBytes, opened, RCS + 0x9Cu, 0x01000000u) ||
        !igGtMmioWaitMaskFast(mmio, barBytes, RCS + 0x9Cu, 0x100u, 0u, 400u, 48u)) {
        if (svc) svc->setProperty("GTRcsComputeEngineSetupSucceeded", false);
        return false;
    }
    const UInt64 descriptor = igGtxRenderContextDescriptor(
        ggttBase, contextId, IG_GTX_CTXDESC_LEGACY64_I915_3, true);
    if (!igGtxContextDescriptorValid(descriptor)) return false;

    if (!igGtMmioWrite32(mmio, barBytes, opened, RCS + 0x518u, 0u) ||
        !igGtMmioWrite32(mmio, barBytes, opened, RCS + 0x51Cu, 0u) ||
        !igGtMmioWrite32(mmio, barBytes, opened, RCS + 0x510u, igGtxDescriptorLow(descriptor)) ||
        !igGtMmioWrite32(mmio, barBytes, opened, RCS + 0x514u, igGtxDescriptorHigh(descriptor)))
        return false;
    __asm__ volatile("mfence" ::: "memory");
    submitted = true;
    if (!igGtMmioWrite32(mmio, barBytes, opened, RCS + 0x550u, 1u)) {
        quarantined = true;
        recoveryUncertain = true;
        if (svc) svc->setProperty("GTRcsComputeDoorbellSucceeded", false);
        return false;
    }
    ++runtimeSubmissions;
    if (svc) svc->setProperty("GTExperimentalRuntimeSubmissions", runtimeSubmissions, 32);

    // Three-tier low-latency fence wait (exact 1,000 ms total timeout budget):
    //   0..2 ms:   5 us spin (400 polls) -> 80-300 us GPU passes complete within <=5 us!
    //   2..5 ms:  50 us spin (60 polls)
    //   5..1000ms: 1 ms sleep (995 polls) -> yields cleanly for heavy shaders/compute.
    bool completed = false;
    for (UInt32 spin = 0u; spin < 400u; ++spin) {
        __asm__ volatile("" ::: "memory");
        if (*fence == sequence) { completed = true; break; }
        IODelay(5u);
    }
    for (UInt32 spin = 0u; !completed && spin < 60u; ++spin) {
        __asm__ volatile("" ::: "memory");
        if (*fence == sequence) { completed = true; break; }
        IODelay(50u);
    }
    for (UInt32 poll = 0u; !completed && poll < 995u; ++poll) {
        __asm__ volatile("mfence" ::: "memory");
        if (*fence == sequence) { completed = true; break; }
        IOSleep(1u);
    }
    if (!completed && svc) {
        svc->setProperty("GTRcsTimeoutRingHead", igGtMmioRead32(mmio, barBytes, RCS + 0x34u), 32);
        svc->setProperty("GTRcsTimeoutRingTail", igGtMmioRead32(mmio, barBytes, RCS + 0x30u), 32);
        svc->setProperty("GTRcsTimeoutActiveHeadLo", igGtMmioRead32(mmio, barBytes, RCS + 0x74u), 32);
        svc->setProperty("GTRcsTimeoutActiveHeadHi", igGtMmioRead32(mmio, barBytes, RCS + 0x5Cu), 32);
        svc->setProperty("GTRcsTimeoutParserHeader", igGtMmioRead32(mmio, barBytes, RCS + 0x68u), 32);
        svc->setProperty("GTRcsTimeoutInstructionDone", igGtMmioRead32(mmio, barBytes, RCS + 0x6Cu), 32);
        svc->setProperty("GTRcsTimeoutErrorStatus", igGtMmioRead32(mmio, barBytes, RCS + 0xB8u), 32);
        svc->setProperty("GTRcsTimeoutExeclistLo", igGtMmioRead32(mmio, barBytes, RCS + 0x234u), 32);
        svc->setProperty("GTRcsTimeoutExeclistHi", igGtMmioRead32(mmio, barBytes, RCS + 0x238u), 32);
        svc->setProperty("GTRcsTimeoutRingFault", igGtMmioRead32(mmio, barBytes, 0xCEC4u), 32);
        svc->setProperty("GTRcsTimeoutFaultDataLo", igGtMmioRead32(mmio, barBytes, 0xCEB8u), 32);
        svc->setProperty("GTRcsTimeoutFaultDataHi", igGtMmioRead32(mmio, barBytes, 0xCEBCu), 32);
    }

    IgGtFastCsbCtx csbCtx = {mmio, barBytes, opened, completed ? 0u : 260u};
    const IGGtCsbWaitIo csbIo = {&csbCtx, igGtFastCsbRead32, igGtFastCsbAck32, igGtFastCsbSleep};
    IGGtCsbWaitResult csbRes = {};
    const UInt32 csbVerdict = igGtCsbWaitEngine(
        &csbIo, IG_GT_ENGINE_RENDER, contextId, csbHead, &csbRes);
    csbHead = csbRes.head;
    const bool csbOk = (csbVerdict == IG_GTCSB_WAIT_RETIRED && csbRes.retired);
    __asm__ volatile("mfence" ::: "memory");
    const UInt32 fenceValue = *fence;
    completed = (fenceValue == sequence);
    outCompleted = completed;

    if (!csbOk) {
        if (svc) {
            svc->setProperty("GTRcsCsbWaitVerdict", csbVerdict, 32);
            svc->setProperty("GTRcsCsbWaitVerdictName", igGtCsbWaitVerdictName(csbVerdict));
            svc->setProperty("GTRcsCsbHead", csbRes.head, 32);
            svc->setProperty("GTRcsCsbPolls", csbRes.polls, 32);
            svc->setProperty("GTRcsCsbConsumed", csbRes.consumed, 32);
            svc->setProperty("GTRcsCsbPointer", csbRes.pointerWord, 32);
            svc->setProperty("GTRcsCsbParseVerdict", csbRes.parseVerdict, 32);
            svc->setProperty("GTRcsCsbAckWord", csbRes.ackWord, 32);
            svc->setProperty("GTRcsCsbAckAccepted", csbRes.ackAccepted);
            svc->setProperty("GTRcsRingCheckpoint", fence[IG_GTRC_RING_MARKER_OFFSET / sizeof(UInt32)], 32);
            svc->setProperty("GTRcsBatchCheckpoint", fence[IG_GTRC_BATCH_MARKER_OFFSET / sizeof(UInt32)], 32);
            svc->setProperty("GTRcsComputeFenceValue", fenceValue, 32);
            svc->setProperty("GTRcsComputeFenceCompleted", completed);
            svc->setProperty("GTRcsComputeTimeoutQuarantined", true);
        }
        quarantined = true;
        recoveryUncertain = true;
        return false;
    }
    retired = true;
    if (!completed && svc) {
        svc->setProperty("GTRcsRingCheckpoint", fence[IG_GTRC_RING_MARKER_OFFSET / sizeof(UInt32)], 32);
        svc->setProperty("GTRcsBatchCheckpoint", fence[IG_GTRC_BATCH_MARKER_OFFSET / sizeof(UInt32)], 32);
        svc->setProperty("GTRcsComputeFenceValue", fenceValue, 32);
        svc->setProperty("GTRcsComputeFenceCompleted", false);
    }
    return true;
}

static inline void igGtHighResFlushCpuRange(const UInt8 *start, UInt32 bytes) {
    if (!start || !bytes) return;
    __asm__ volatile("mfence" ::: "memory");
    const uintptr_t first=reinterpret_cast<uintptr_t>(start) & ~static_cast<uintptr_t>(63u);
    const uintptr_t end=reinterpret_cast<uintptr_t>(start)+bytes;
    for (uintptr_t line=first; line<end; line+=64u)
        __asm__ volatile(".byte 0x66; clflush %0" : : "m"(*reinterpret_cast<const volatile char *>(line)));
    __asm__ volatile("mfence" ::: "memory");
}

static inline UInt32 igGtFullColorFmtBpp(UInt32 fmt) {
    if (fmt==0u || (fmt>=0x0C0u && fmt<=0x0FFu)) return 4u;
    if (fmt>=0x080u && fmt<=0x0BFu) return 8u;
    if (fmt>=0x100u && fmt<=0x13Fu) return 2u;
    if (fmt>=0x140u && fmt<=0x17Fu) return 1u;
    return 16u;
}

static inline void igGtHighResFlushRect(const UInt8 *start, UInt32 pitch, UInt32 rowBytes, UInt32 rows) {
    if (!start || !pitch || !rowBytes || !rows) return;
    if (rowBytes>pitch) rowBytes=pitch;
    if (rowBytes>=(pitch>>1)) {
        igGtHighResFlushCpuRange(start,rows*pitch);
        return;
    }
    __asm__ volatile("mfence" ::: "memory");
    for (UInt32 y=0u; y<rows; ++y) {
        const uintptr_t rowStart=reinterpret_cast<uintptr_t>(start)+static_cast<uintptr_t>(y)*pitch;
        const uintptr_t first=rowStart & ~static_cast<uintptr_t>(63u);
        const uintptr_t end=rowStart+rowBytes;
        for (uintptr_t line=first; line<end; line+=64u)
            __asm__ volatile(".byte 0x66; clflush %0" : : "m"(*reinterpret_cast<const volatile char *>(line)));
    }
    __asm__ volatile("mfence" ::: "memory");
}

bool IntelGtBringup::allocateHighResPool() {
    if (!fCPU || fHighResPool) return false;
    fHighResPool=IOBufferMemoryDescriptor::inTaskWithOptions(
        kernel_task,kIODirectionInOut,(vm_size_t)IG_GTHR_EXTRA_BYTES,(vm_offset_t)4096u);
    if (!fHighResPool || fHighResPool->getCapacity()<(vm_size_t)IG_GTHR_EXTRA_BYTES) {
        setProperty("GTRcsHighResFailStage","pool-alloc");
        OSSafeReleaseNULL(fHighResPool);
        return false;
    }
    fHighResCPU=reinterpret_cast<UInt8 *>(fHighResPool->getBytesNoCopy());
    if (!fHighResCPU) {
        setProperty("GTRcsHighResFailStage","pool-va");
        OSSafeReleaseNULL(fHighResPool);
        return false;
    }
    bzero(fHighResCPU,IG_GTHR_EXTRA_BYTES);
    igGtHighResFlushCpuRange(fHighResCPU,IG_GTHR_EXTRA_BYTES);

    fHighResDMA=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IGGtTigerLakeClientAddressBits,(UInt64)4096u,
        IODMACommand::kMapped,(UInt64)IG_GTHR_EXTRA_BYTES,4096u);
    if (!fHighResDMA) {
        setProperty("GTRcsHighResFailStage","dma-alloc");
        releaseHighResPool();
        return false;
    }
    const IOReturn bindRet=fHighResDMA->setMemoryDescriptor(fHighResPool,true);
    if (bindRet!=kIOReturnSuccess) {
        setProperty("GTRcsHighResFailStage","dma-bind");
        setProperty("GTRcsHighResFailCode",(UInt64)(UInt32)bindRet,32);
        releaseHighResPool();
        return false;
    }
    fHighResDMABound=true;

    UInt64 *pt=reinterpret_cast<UInt64 *>(fCPU+Pt);
    UInt64 offset=0u;
    UInt32 mappedPages=0u;
    while (offset<IG_GTHR_EXTRA_BYTES && mappedPages<IG_GTHR_EXTRA_PAGES) {
        IODMACommand::Segment64 seg={};
        UInt32 count=1u;
        const IOReturn segRet=fHighResDMA->gen64IOVMSegments(&offset,&seg,&count);
        if (segRet!=kIOReturnSuccess ||
            count!=1u || seg.fLength==0u || (seg.fLength & 4095u)!=0u ||
            (seg.fIOVMAddr & 4095u)!=0u ||
            !igGtTigerLakeClientDmaRangeOk(seg.fIOVMAddr,seg.fLength)) {
            setProperty("GTRcsHighResFailStage","dma-segments");
            setProperty("GTRcsHighResFailCode",(UInt64)(UInt32)segRet,32);
            setProperty("GTRcsHighResFailPage",mappedPages,32);
            releaseHighResPool();
            return false;
        }
        for (UInt64 sub=0u; sub<seg.fLength && mappedPages<IG_GTHR_EXTRA_PAGES; sub+=4096u) {
            const UInt64 leaf=igGtPpgttLeafEntry(seg.fIOVMAddr+sub,fPatIndex);
            if (!leaf) {
                setProperty("GTRcsHighResFailStage","leaf");
                setProperty("GTRcsHighResFailPage",mappedPages,32);
                releaseHighResPool();
                return false;
            }
            pt[PoolPages+mappedPages]=leaf;
            ++mappedPages;
        }
    }
    if (mappedPages!=IG_GTHR_EXTRA_PAGES || offset<IG_GTHR_EXTRA_BYTES) {
        setProperty("GTRcsHighResFailStage","page-count");
        setProperty("GTRcsHighResFailPage",mappedPages,32);
        releaseHighResPool();
        return false;
    }
    barrier();
    fHighResReady=true;
    setProperty("GTRcsHighResPoolReady",true);
    setProperty("GTRcsHighResPoolPages",mappedPages,32);
    setProperty(IGGT_HIGHRES_RENDER_CAPABILITY,true);
    return true;
}

void IntelGtBringup::releaseHighResPool() {
    fHighResReady=false;
    fHighResTexUploaded=false;
    if (fCPU) {
        UInt64 *pt=reinterpret_cast<UInt64 *>(fCPU+Pt);
        for (UInt32 i=0u; i<IG_GTHR_EXTRA_PAGES; ++i) pt[PoolPages+i]=0ull;
        barrier();
    }
    if (fHighResDMABound) {
        fHighResDMABound=false;
        fHighResDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(fHighResDMA);
    fHighResCPU=nullptr;
    OSSafeReleaseNULL(fHighResPool);
}

bool IntelGtBringup::allocateClientArenaSlot(UInt32 idx) {
    if (!fCPU || idx>=IGGT_FULL_MAX_CLIENTS) return false;
    IntelGtClientArena &a=fClientArenas[idx];
    static_assert(sizeof(a.pdEntries)/sizeof(a.pdEntries[0])==IGGT_FULL_ARENA_PT_COUNT,"regenerate IntelGtClientArena");
    static_assert((IGGT_FULL_LARGE_TEX_VA>>21)>=IG_GTPR_FIRST_PD_INDEX_POLICY_33+IG_GTPR_MAX_PTS_POLICY_32,
                  "texture pages must not alias scanout or presentation");
    if (a.ready) return true;
    const UInt32 ptBytes=IGGT_FULL_ARENA_PT_COUNT*4096u;
    a.ptPool=IOBufferMemoryDescriptor::inTaskWithPhysicalMask(kernel_task,
        kIODirectionOutIn|kIOMemoryPhysicallyContiguous,ptBytes,IGGtTigerLakeClientPageMask);
    if (!a.ptPool || a.ptPool->prepare(kIODirectionOutIn)!=kIOReturnSuccess) {
        setProperty("GTRcsFullArenaFailStage","pt-alloc");
        OSSafeReleaseNULL(a.ptPool);
        return false;
    }
    a.ptPrepared=true;
    a.ptMap=a.ptPool->map(kIOMapAnywhere|kIOMapInhibitCache);
    if (!a.ptMap || a.ptMap->getLength()<ptBytes) {
        setProperty("GTRcsFullArenaFailStage","pt-map");
        freeClientArenaSlot(idx);
        return false;
    }
    a.ptCPU=reinterpret_cast<UInt8 *>(a.ptMap->getVirtualAddress());
    if (!a.ptCPU) {
        setProperty("GTRcsFullArenaFailStage","pt-va");
        freeClientArenaSlot(idx);
        return false;
    }
    bzero(a.ptCPU,ptBytes);
    a.ptDMA=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IGGtTigerLakeClientAddressBits,ptBytes,IODMACommand::kMapped,ptBytes,4096u);
    if (!a.ptDMA || a.ptDMA->setMemoryDescriptor(a.ptPool,true)!=kIOReturnSuccess) {
        setProperty("GTRcsFullArenaFailStage","pt-dma-bind");
        freeClientArenaSlot(idx);
        return false;
    }
    a.ptDmaBound=true;
    UInt64 ptOff=0ull; UInt32 ptSegs=1u; IODMACommand::Segment64 ptSeg={};
    if (a.ptDMA->gen64IOVMSegments(&ptOff,&ptSeg,&ptSegs)!=kIOReturnSuccess ||
        ptSegs!=1u || ptSeg.fLength<ptBytes || ptOff<ptBytes ||
        (ptSeg.fIOVMAddr & 4095u)!=0u ||
        !igGtTigerLakeClientDmaRangeOk(ptSeg.fIOVMAddr,ptBytes)) {
        setProperty("GTRcsFullArenaFailStage","pt-dma-seg");
        freeClientArenaSlot(idx);
        return false;
    }
    a.ptBus=ptSeg.fIOVMAddr;

    // The command and texture windows share one non-contiguous allocation.
    a.pool=IOBufferMemoryDescriptor::inTaskWithOptions(
        kernel_task,kIODirectionInOut|kIOMemoryKernelUserShared,
        (vm_size_t)IGGT_FULL_ARENA_BYTES,(vm_offset_t)4096u);
    if (!a.pool || a.pool->getCapacity()<(vm_size_t)IGGT_FULL_ARENA_BYTES) {
        setProperty("GTRcsFullArenaFailStage","arena-alloc");
        freeClientArenaSlot(idx);
        return false;
    }
    a.cpu=reinterpret_cast<UInt8 *>(a.pool->getBytesNoCopy());
    if (!a.cpu) {
        setProperty("GTRcsFullArenaFailStage","arena-va");
        freeClientArenaSlot(idx);
        return false;
    }
    bzero(a.cpu,IGGT_FULL_ARENA_BYTES);
    igGtHighResFlushCpuRange(a.cpu,IGGT_FULL_ARENA_BYTES);

    a.dma=IODMACommand::withSpecification(&IODMACommand::OutputHost64,
        IGGtTigerLakeClientAddressBits,(UInt64)4096u,
        IODMACommand::kMapped,(UInt64)IGGT_FULL_ARENA_BYTES,4096u);
    if (!a.dma) {
        setProperty("GTRcsFullArenaFailStage","arena-dma-alloc");
        freeClientArenaSlot(idx);
        return false;
    }
    const IOReturn bindRet=a.dma->setMemoryDescriptor(a.pool,true);
    if (bindRet!=kIOReturnSuccess) {
        setProperty("GTRcsFullArenaFailStage","arena-dma-bind");
        setProperty("GTRcsFullArenaFailCode",(UInt64)(UInt32)bindRet,32);
        freeClientArenaSlot(idx);
        return false;
    }
    a.dmaBound=true;

    UInt64 *leaves=reinterpret_cast<UInt64 *>(a.ptCPU);
    UInt64 offset=0ull;
    UInt32 mappedPages=0u;
    while (offset<IGGT_FULL_ARENA_BYTES && mappedPages<IGGT_FULL_ARENA_PAGES) {
        IODMACommand::Segment64 seg={};
        UInt32 count=1u;
        const IOReturn segRet=a.dma->gen64IOVMSegments(&offset,&seg,&count);
        if (segRet!=kIOReturnSuccess ||
            count!=1u || seg.fLength==0u || (seg.fLength & 4095u)!=0u ||
            (seg.fIOVMAddr & 4095u)!=0u ||
            !igGtTigerLakeClientDmaRangeOk(seg.fIOVMAddr,seg.fLength)) {
            setProperty("GTRcsFullArenaFailStage","arena-dma-seg");
            setProperty("GTRcsFullArenaFailCode",(UInt64)(UInt32)segRet,32);
            setProperty("GTRcsFullArenaFailPage",mappedPages,32);
            freeClientArenaSlot(idx);
            return false;
        }
        for (UInt64 sub=0ull; sub<seg.fLength && mappedPages<IGGT_FULL_ARENA_PAGES; sub+=4096ull) {
            const UInt64 leaf=igGtPpgttLeafEntry(seg.fIOVMAddr+sub,fPatIndex);
            if (!leaf) {
                setProperty("GTRcsFullArenaFailStage","arena-leaf");
                freeClientArenaSlot(idx);
                return false;
            }
            leaves[mappedPages++]=leaf;
        }
    }
    if (mappedPages!=IGGT_FULL_ARENA_PAGES || offset<IGGT_FULL_ARENA_BYTES) {
        setProperty("GTRcsFullArenaFailStage","arena-page-count");
        freeClientArenaSlot(idx);
        return false;
    }
    barrier();
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k) {
        const UInt64 pde=igGtPpgttTableEntry(a.ptBus+4096ull*k);
        if (!pde) {
            setProperty("GTRcsFullArenaFailStage","arena-pde");
            freeClientArenaSlot(idx);
            return false;
        }
        a.pdEntries[k]=pde;
    }
    a.ready=true;
    return true;
}

void IntelGtBringup::freeClientArenaSlot(UInt32 idx) {
    if (idx>=IGGT_FULL_MAX_CLIENTS) return;
    if (gIgGtFullFast.installedArenaOwner==this && gIgGtFullFast.installedArenaSlot==(SInt32)idx)
        gIgGtFullFast.installedArenaSlot=-1;
    if (idx<32u) gIgGtFullFast.builtInCodeFlushedMask &= ~(1u<<idx);
    IntelGtClientArena &a=fClientArenas[idx];
    a.ready=false;
    a.inUse=false;
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k) a.pdEntries[k]=0ull;
    if (a.dmaBound) {
        a.dmaBound=false;
        a.dma->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(a.dma);
    if (a.ptDmaBound) {
        a.ptDmaBound=false;
        a.ptDMA->clearMemoryDescriptor();
    }
    OSSafeReleaseNULL(a.ptDMA);
    if (a.ptMap) { a.ptMap->release(); a.ptMap=nullptr; }
    a.ptCPU=nullptr;
    a.ptBus=0ull;
    if (a.ptPrepared) {
        a.ptPrepared=false;
        a.ptPool->complete(kIODirectionOutIn);
    }
    OSSafeReleaseNULL(a.ptPool);
    a.cpu=nullptr;
    OSSafeReleaseNULL(a.pool);
}

bool IntelGtBringup::allocateFullArena() {
    if (!fCPU || fFullArenaReady) return false;
    static_assert(Pml4==IG_GTFM_TABLE_FIRST*4096u && Pdp==Pml4+4096u &&
                  Pd==Pdp+4096u && Pt==Pd+4096u && Pt+4096u==IG_GTRT_BATCH_VA &&
                  PoolPages==IG_GTHR_BASE_BYTES/4096u,"bootstrap page layout");
    // The walker still reaches the root and its children through their
    // physical addresses. Only the unnecessary data aliases are removed.
    auto *leaves=reinterpret_cast<volatile IGU64 *>(fCPU+Pt);
    if (!igGtFullRemoveTableAliases(leaves,PoolPages,fBusAddress)) {
        setProperty("GTRcsFullArenaFailStage","bootstrap-leaves");
        return false;
    }
    barrier();
    for (UInt32 i=IG_GTFM_TABLE_FIRST;i<IG_GTFM_TABLE_END;++i) {
        if (leaves[i]) {
            setProperty("GTRcsFullArenaFailStage","bootstrap-alias");
            return false;
        }
    }
    setProperty("GTRcsBootstrapTablesIsolated",true);
    volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k) {
        if (pd[igGtFullArenaPdIndex(k)]!=0ull) {
            setProperty("GTRcsFullArenaFailStage","pd-occupied");
            return false;
        }
    }
    if (!allocateClientArenaSlot(0u)) return false;
    for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
        pd[igGtFullArenaPdIndex(k)]=fClientArenas[0].pdEntries[k];
    barrier();
    fFullArenaInstalled=true;
    fFullArenaReady=true;
    gIgGtFullFast.installedArenaOwner=this;
    gIgGtFullFast.installedArenaSlot=0;
    setProperty("GTRcsFullArenaReady",true);
    setProperty("GTRcsFullArenaPages",(UInt64)IGGT_FULL_ARENA_PAGES,32);
    setProperty("GTRcsFullArenaMB",(UInt64)(IGGT_FULL_ARENA_BYTES/(1024u*1024u)),32);
    setProperty("GTRcsFullArenaCachedSlots",(UInt64)IG_GTFM_CACHED_ARENA_SLOTS,32);
    setProperty(IGGT_FULL_METAL_CAPABILITY,true);
    setProperty(IGGT_FULL_COMPUTE_CAPABILITY,true);
    igGtRpsBoostOnce(this,this,fMMIO,fBarBytes,fOpened,fGTWake);
    return true;
}

void IntelGtBringup::releaseFullArena() {
    igGtRpsRestore(this,fMMIO,fBarBytes,fOpened,fGTWake);
    if (gIgGtFullFast.installedArenaOwner==this) {
        gIgGtFullFast.installedArenaOwner=nullptr;
        gIgGtFullFast.installedArenaSlot=-1;
        gIgGtFullFast.builtInCodeFlushedMask=0u;
    }
    if (gIgGtFullFast.scanoutOwner==this) {
        gIgGtFullFast.scanoutOwner=nullptr;
        gIgGtFullFast.scanoutValidatedCount=0u;
    }
    if (gIgGtFullFast.l3Owner==this) gIgGtFullFast.l3Owner=nullptr;
    if (gIgGtFullFast.fastRcsOwner==this) {
        gIgGtFullFast.fastRcsOwner=nullptr;
        gIgGtFullFast.fastRcsStopped=false;
        gIgGtFullFast.fastCsbSynced=false;
    }
    if (gIgGtFullFast.lrcTemplateOwner==this) gIgGtFullFast.lrcTemplateOwner=nullptr;
    fFullArenaReady=false;
    fActiveFullArenaCPU=nullptr;
    if (fFullArenaInstalled && fCPU) {
        volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
        for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
            pd[igGtFullArenaPdIndex(k)]=0ull;
        barrier();
        fFullArenaInstalled=false;
    }
    for (UInt32 i=0u; i<IGGT_FULL_MAX_CLIENTS; ++i) freeClientArenaSlot(i);
}

IOMemoryDescriptor *IntelGtBringup::acquireClientArena(SInt32 *outSlot) {
    if (!fQueueLock || !outSlot) return nullptr;
    *outSlot=-1;
    IOLockLock(fQueueLock);
    IOMemoryDescriptor *result=nullptr;
    if (fRcsTriangleRequested && fFullArenaReady && fRuntimeWindowOpen && !fFaulted) {
        if (!fFullMetalMultiClient) {
            if (fClientArenas[0].ready && fClientArenas[0].pool) {
                fClientArenas[0].pool->retain();
                result=fClientArenas[0].pool;
                *outSlot=0;
            }
        } else {
            for (UInt32 s=0u; s<IGGT_FULL_MAX_CLIENTS; ++s) {
                if (!fClientArenas[s].inUse) {
                    if (allocateClientArenaSlot(s) && fClientArenas[s].pool) {
                        fClientArenas[s].inUse=true;
                        fClientArenas[s].pool->retain();
                        result=fClientArenas[s].pool;
                        *outSlot=(SInt32)s;
                    }
                    break;
                }
            }
        }
    }
    IOLockUnlock(fQueueLock);
    return result;
}

void IntelGtBringup::releaseClientArena(SInt32 slot) {
    if (!fQueueLock || slot<0 || slot>=(SInt32)IGGT_FULL_MAX_CLIENTS) return;
    IOLockLock(fQueueLock);
    if (fFullMetalMultiClient) {
        fClientArenas[slot].inUse=false;
        // Free overflow slots on release. Quarantine all storage after faults.
        if (static_cast<UInt32>(slot)>=IG_GTFM_CACHED_ARENA_SLOTS && !fFaulted)
            freeClientArenaSlot((UInt32)slot);
    }
    IOLockUnlock(fQueueLock);
}

IOReturn IntelGtBringup::runTriangleProof(UInt32 draw) {
    if (draw > 1u) return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || fRcsRenderPasses != 0u || !fRuntimeWindowOpen ||
        now>=fRuntimeDeadline || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }

    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;
    setProperty("GTRcsTriangleDrawRequested",draw!=0u);
    setProperty("GTRcsTriangleSetupPassed",false);
    setProperty("GTRcsTriangleDrawPassed",false);
    if (gIgGtFullFast.fastRcsOwner==this) { gIgGtFullFast.fastRcsStopped=false; gIgGtFullFast.fastCsbSynced=false; }
    const bool setup=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(0u);
    setProperty("GTRcsTriangleSetupPassed",setup);
    if (setup && draw) clock_get_uptime(&now);
    const bool drawn=setup && draw && now<fRuntimeDeadline && runRcsComputeProof(1u);
    setProperty("GTRcsTriangleDrawPassed",drawn);

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS triangle proof") && fWakeReleaseVerified;
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "triangle-released" :
                                                        "triangle-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return setup && (!draw || drawn) && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runTriangleDraw(const IgGtTriangleDrawRequest &request,
                                         IgGtTriangleDrawResponse &response) {
    IGU32 validatedVertices[3][6];
    if (!igGtRcsTriangleRgbValidateRequest(&request,validatedVertices))
        return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || !fRuntimeWindowOpen || now>=fRuntimeDeadline ||
        fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=&request;
    fRcsTriangleDrawResp=&response;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;
    setProperty("GTRcsTriangleDrawRequested",true);
    setProperty("GTRcsTriangleRgbRequested",true);
    setProperty("GTRcsTriangleDrawPassed",false);
    if (gIgGtFullFast.fastRcsOwner==this) { gIgGtFullFast.fastRcsStopped=false; gIgGtFullFast.fastCsbSynced=false; }
    const bool drawn=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    setProperty("GTRcsTriangleDrawPassed",drawn);
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS RGB triangle draw") && fWakeReleaseVerified;
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "triangle-released" :
                                                        "triangle-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    if (!drawn || !released) bzero(&response,sizeof(response));
    IOLockUnlock(fQueueLock);
    return drawn && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runRenderPass(const IgGtRenderPassRequest &request,
                                       IgGtRenderPassResponse &response) {
    if (!igGtRcsRenderPassValidate(&request)) return kIOReturnBadArgument;

    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || fRcsRenderPasses>=IGGT_RENDER_PASS_LIMIT ||
        !fRuntimeWindowOpen || now>=fRuntimeDeadline || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=&request;
    fRcsRenderPassResp=&response;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;
    setProperty("GTRcsRenderPassRequested",true);
    setProperty("GTRcsRenderPassDraws",request.drawCount,32);
    setProperty("GTRcsRenderPassVertices",request.vertexCount,32);
    setProperty("GTRcsRenderPassFlags",request.flags,32);
    setProperty("GTRcsRenderPassPassed",false);
    if (gIgGtFullFast.fastRcsOwner==this) { gIgGtFullFast.fastRcsStopped=false; gIgGtFullFast.fastCsbSynced=false; }
    const bool passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;

    const bool releaseNow=!passed ||
        (request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
        (fRcsRenderPasses+1u>=IGGT_RENDER_PASS_LIMIT);
    if (!releaseNow && stopRcsComputeEngine()) {
        ++fRcsRenderPasses;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
        setProperty("GTRcsRenderPassPassed",true);
        setProperty("GTExperimentalRuntimeState","render-idle");
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS 3D render pass session") && fWakeReleaseVerified;
    if (passed && released) {
        ++fRcsRenderPasses;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        bzero(&response,sizeof(response));
    }
    setProperty("GTRcsRenderPassPassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runHighResRenderPass(const IgGtHighResPassRequest &request,
                                              IgGtHighResPassResponse *fullOut,
                                              IgGtHighResPresentResponse *presOut) {
    IOLockLock(fQueueLock);
    UInt64 now=0;
    clock_get_uptime(&now);
    if (!fRcsTriangleRequested || !fHighResReady || !fHighResCPU ||
        fRcsRenderPasses>=IGGT_HIGHRES_PASS_LIMIT ||
        !fRuntimeWindowOpen || now>=fRuntimeDeadline || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }
    if (!igGtRcsHighResValidateRequest(&request,fHighResTexUploaded)) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    const bool wantPresent=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT)!=0u;
    if (presOut && !wantPresent) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    IgGtRcsScanoutPresentSpec presentSpec={};
    UInt32 scanW=0u, scanH=0u;
    if (wantPresent) {
        IGGtPresentTarget target={};
        IGGtScanoutFill fill={};
        if (!scanoutPresentTarget(&target) || !validateScanoutMapping()) {
            IOLockUnlock(fQueueLock);
            return kIOReturnNotReady;
        }
        if (igGtScanoutFillRect32(&target.plan,target.width,target.height,
                                  target.strideBytes,target.bytesPerPixel,
                                  request.presentX,request.presentY,
                                  request.presentWidth,request.presentHeight,&fill)!=IG_GTSCAN_FILL_OK ||
            (fill.gpuAddress & 63u)!=0u || (target.strideBytes & 63u)!=0u) {
            IOLockUnlock(fQueueLock);
            return kIOReturnBadArgument;
        }
        presentSpec.dstGpuAddr=fill.gpuAddress;
        presentSpec.dstPitchBytes=target.strideBytes;
        presentSpec.dstWidth=request.presentWidth;
        presentSpec.dstHeight=request.presentHeight;
        presentSpec.linearFilter=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_LINEAR)!=0u;
        scanW=target.width;
        scanH=target.height;
    }

    if (fullOut) bzero(fullOut,sizeof(*fullOut));
    if (presOut) bzero(presOut,sizeof(*presOut));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=&request;
    fRcsHighResResp=fullOut;
    fRcsHighResPresentAddr=presentSpec.dstGpuAddr;
    fRcsHighResPresentPitch=presentSpec.dstPitchBytes;
    fRcsHighResPresentW=presentSpec.dstWidth;
    fRcsHighResPresentH=presentSpec.dstHeight;
    fRcsHighResPresentLinear=presentSpec.linearFilter;
    fRcsHighResPresentActive=wantPresent;
    setProperty("GTRcsHighResPassRequested",true);
    setProperty("GTRcsHighResLivePresentActive",wantPresent);
    if (gIgGtFullFast.fastRcsOwner==this) { gIgGtFullFast.fastRcsStopped=false; gIgGtFullFast.fastCsbSynced=false; }
    const bool passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentActive=false;

    if (passed && (request.flags & IGGT_RENDER_FLAG_TEX_ENABLE)!=0u &&
        (request.flags & IGGT_HIGHRES_FLAG_KEEP_TEXTURE)==0u) {
        fHighResTexUploaded=true;
    }

    const UInt32 completedIndex=fRcsRenderPasses+1u;
    if (passed) {
        if (fullOut) {
            fullOut->presented=wantPresent ? 1u : 0u;
            fullOut->presentX=wantPresent ? request.presentX : 0u;
            fullOut->presentY=wantPresent ? request.presentY : 0u;
            fullOut->presentWidth=wantPresent ? request.presentWidth : 0u;
            fullOut->presentHeight=wantPresent ? request.presentHeight : 0u;
            fullOut->passIndex=completedIndex;
        }
        if (presOut) {
            presOut->width=request.width;
            presOut->height=request.height;
            presOut->presented=1u;
            presOut->presentX=request.presentX;
            presOut->presentY=request.presentY;
            presOut->presentWidth=request.presentWidth;
            presOut->presentHeight=request.presentHeight;
            presOut->scanoutWidth=scanW;
            presOut->scanoutHeight=scanH;
            presOut->passIndex=completedIndex;
        }
    }

    const bool releaseNow=!passed ||
        (request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
        (completedIndex>=IGGT_HIGHRES_PASS_LIMIT);
    if (!releaseNow && stopRcsComputeEngine()) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
        setProperty("GTRcsRenderPassPassed",true);
        setProperty("GTExperimentalRuntimeState","render-idle");
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS high-res 3D session") && fWakeReleaseVerified;
    if (passed && released) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        if (fullOut) bzero(fullOut,sizeof(*fullOut));
        if (presOut) bzero(presOut,sizeof(*presOut));
    }
    setProperty("GTRcsRenderPassPassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runFullRenderPass(const IgGtFullRenderRequest &request,
                                           IgGtFullRenderResponse &response,
                                           SInt32 clientSlot, bool isAdmin) {
    IOLockLock(fQueueLock);
    UInt64 now=0;
    if (!fFullMetalMultiClient) clock_get_uptime(&now);
    const UInt32 slot=(clientSlot>=0 && clientSlot<(SInt32)IGGT_FULL_MAX_CLIENTS) ? (UInt32)clientSlot : 0u;
    const bool expired=!fFullMetalMultiClient &&
        (now>=fRuntimeDeadline || fRcsRenderPasses>=IGGT_FULL_PASS_LIMIT);
    if (!fRcsTriangleRequested || !fFullArenaReady || !fClientArenas[slot].ready || !fClientArenas[slot].cpu ||
        !fRuntimeWindowOpen || expired || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }
    const bool wantPresent=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_SCANOUT)!=0u;
    if (wantPresent && !isAdmin) {
        // Non-root desktop apps render into their own IOSurface/CAMetalLayer, never raw eDP scanout.
        IOLockUnlock(fQueueLock);
        return kIOReturnNotPrivileged;
    }
    UInt8 *arenaCpu=fClientArenas[slot].cpu;
    // Skip flushing up to 519 KiB of custom shaders when Tiger Lake WB-MOCS LLC coherence is active
    // (STATE_BASE_ADDRESS Instruction Base uses IG_GTRT_WB_MOCS; pass 0 still flushes before claim).
    const bool llcCodeCoh=fRcsClaimed && igGtUseLlcCoherent(this,false);
    if (!llcCodeCoh &&
        (request.flags & IGGT_FULL_FLAG_FLUSH_CODE)!=0u && request.flushCodeBytes!=0u &&
        request.flushCodeOffset<=IGGT_FULL_CODE_BYTES &&
        request.flushCodeBytes<=IGGT_FULL_CODE_BYTES-request.flushCodeOffset) {
        const UInt32 codeAvail=IGGT_FULL_CODE_BYTES-request.flushCodeOffset;
        const UInt32 codeFlush=(request.flushCodeBytes+128u<=codeAvail) ? (request.flushCodeBytes+128u) : codeAvail;
        igGtHighResFlushCpuRange(arenaCpu+IGGT_FULL_CODE_OFFSET+request.flushCodeOffset,codeFlush);
    }
    const IGU32 *codeHeap=reinterpret_cast<const IGU32 *>(arenaCpu+IGGT_FULL_CODE_OFFSET);
    if (!igGtRcsFullValidateRenderRequest(&request,codeHeap)) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    IgGtRcsScanoutPresentSpec presentSpec={};
    UInt32 scanW=0u, scanH=0u;
    fQuietFastPath=(fRcsRenderPasses>0u);
    if (wantPresent) {
        IGGtPresentTarget target={};
        IGGtScanoutFill fill={};
        if (!scanoutPresentTarget(&target)) {
            fQuietFastPath=false;
            IOLockUnlock(fQueueLock);
            return kIOReturnNotReady;
        }
        // Avoid walking 2,025 uncached BAR0 GGTT PTEs on every 60-144 FPS flip (~1.2-1.6 ms!).
        // Validate in full on the first present, every 256th present, plan change, or whenever
        // Pipe A Plane 1 CTL/SURF/SURFLIVE diverges from the verified snapshot.
        const bool sameScanout=
            gIgGtFullFast.scanoutOwner==this &&
            gIgGtFullFast.scanoutValidatedCount!=0u &&
            gIgGtFullFast.scanoutFirstGgttIndex==target.plan.firstGgttIndex &&
            gIgGtFullFast.scanoutPageCount==target.plan.pageCount &&
            gIgGtFullFast.scanoutGpuBase==target.plan.gpuBase;
        bool needFullValidate=!sameScanout || ((gIgGtFullFast.scanoutValidatedCount & 255u)==0u);
        if (!needFullValidate) {
            const UInt32 ctlNow=irqRead32(igPlaneReg(0u,0u,IG_PLANE_CTL));
            const UInt32 surfNow=irqRead32(igPlaneReg(0u,0u,IG_PLANE_SURF));
            const UInt32 liveNow=irqRead32(igPlaneReg(0u,0u,IG_PLANE_SURFLIVE));
            if (ctlNow==0xFFFFFFFFu || surfNow==0xFFFFFFFFu || liveNow==0xFFFFFFFFu ||
                ctlNow!=gIgGtFullFast.scanoutPlaneCtl ||
                surfNow!=gIgGtFullFast.scanoutPlaneSurf ||
                liveNow!=gIgGtFullFast.scanoutPlaneLive) {
                needFullValidate=true;
            }
        }
        if (needFullValidate) {
            if (!validateScanoutMapping()) {
                gIgGtFullFast.scanoutOwner=nullptr;
                gIgGtFullFast.scanoutValidatedCount=0u;
                fQuietFastPath=false;
                IOLockUnlock(fQueueLock);
                return kIOReturnNotReady;
            }
            gIgGtFullFast.scanoutOwner=this;
            gIgGtFullFast.scanoutFirstGgttIndex=target.plan.firstGgttIndex;
            gIgGtFullFast.scanoutPageCount=target.plan.pageCount;
            gIgGtFullFast.scanoutGpuBase=target.plan.gpuBase;
            gIgGtFullFast.scanoutPlaneCtl=irqRead32(igPlaneReg(0u,0u,IG_PLANE_CTL));
            gIgGtFullFast.scanoutPlaneSurf=irqRead32(igPlaneReg(0u,0u,IG_PLANE_SURF));
            gIgGtFullFast.scanoutPlaneLive=irqRead32(igPlaneReg(0u,0u,IG_PLANE_SURFLIVE));
        }
        ++gIgGtFullFast.scanoutValidatedCount;
        if (igGtScanoutFillRect32(&target.plan,target.width,target.height,
                                  target.strideBytes,target.bytesPerPixel,
                                  request.presentX,request.presentY,
                                  request.presentWidth,request.presentHeight,&fill)!=IG_GTSCAN_FILL_OK ||
            (fill.gpuAddress & 63u)!=0u || (target.strideBytes & 63u)!=0u) {
            fQuietFastPath=false;
            IOLockUnlock(fQueueLock);
            return kIOReturnBadArgument;
        }
        presentSpec.dstGpuAddr=fill.gpuAddress;
        presentSpec.dstPitchBytes=target.strideBytes;
        presentSpec.dstWidth=request.presentWidth;
        presentSpec.dstHeight=request.presentHeight;
        presentSpec.linearFilter=(request.flags & IGGT_HIGHRES_FLAG_PRESENT_LINEAR)!=0u;
        scanW=target.width;
        scanH=target.height;
    }

    // Switch both PPGTT windows together on a client change.
    if (gIgGtFullFast.installedArenaOwner!=this || gIgGtFullFast.installedArenaSlot!=(SInt32)slot) {
        volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
        for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
            pd[igGtFullArenaPdIndex(k)]=fClientArenas[slot].pdEntries[k];
        barrier();
        gIgGtFullFast.installedArenaOwner=this;
        gIgGtFullFast.installedArenaSlot=(SInt32)slot;
    }
    fActiveFullArenaCPU=arenaCpu;

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=&request;
    fRcsFullComputeReq=nullptr;
    fRcsHighResPresentAddr=presentSpec.dstGpuAddr;
    fRcsHighResPresentPitch=presentSpec.dstPitchBytes;
    fRcsHighResPresentW=presentSpec.dstWidth;
    fRcsHighResPresentH=presentSpec.dstHeight;
    fRcsHighResPresentLinear=presentSpec.linearFilter;
    fRcsHighResPresentActive=wantPresent;
    fQuietFastPath=(fRcsRenderPasses>0u);
    if (!fQuietFastPath) setProperty("GTRcsFullMetalPassRequested",true);
    igGtRpsBoostOnce(this,this,fMMIO,fBarBytes,fOpened,fGTWake);

    bool useFastRcs=
        fRcsRenderPasses>0u && igGtUseFastRcs() &&
        gIgGtFullFast.fastRcsOwner==this &&
        fRcsClaimed && fRcsConfigured && fRcsSubmitted && fRcsRetired &&
        !fRcsRecoveryUncertain && !fQuarantined &&
        fCPU!=nullptr && fMMIO!=nullptr && fOpened && fGTWake && fRenderWake &&
        igGtRcsComputeLayoutFits(PoolBytes);
    if (useFastRcs && !gIgGtFullFast.fastCsbSynced) {
        const UInt32 csbPtr=igGtMmioRead32(fMMIO,fBarBytes,RCS+IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0);
        if (csbPtr==0xFFFFFFFFu || !igGtCsbWritePointerOk(csbPtr)) {
            useFastRcs=false;
        } else {
            fRcsCsbHead=igGtCsbWritePointer(csbPtr);
            gIgGtFullFast.fastCsbSynced=true;
        }
    }

    bool passed=false;
    if (useFastRcs) {
        bool fastOk=true;
        if (!gIgGtFullFast.fastRcsStopped) {
            fastOk=igGtFastStopRcsEngine(this,fMMIO,fBarBytes,fOpened,
                                         fRcsClaimed,fRcsConfigured,fRcsSubmitted,fRcsRetired,
                                         fQuarantined,fRcsRecoveryUncertain,
                                         fQuietFastPath,fRcsRenderPasses);
            if (!fastOk) fail("RCS compute proof: stopped-engine idle not proven; DMA retained");
        }
        if (fastOk) {
            gIgGtFullFast.fastRcsStopped=false;
            fastOk=igGtFastEnsureLrcTemplate(this,fCPU,fGGTTBase,fBusAddress+Pml4);
            if (!fastOk) fail("RCS compute proof: fast LRC template construction refused");
        }
        if (fastOk) {
            fRcsProofJobIndex=fRcsRenderPasses;
            fRcsContextId=1u+(fRcsRenderPasses & 1023u);
            fRcsSequence=0x52435331u+fRcsRenderPasses;
            if (fRcsSequence==0u) fRcsSequence=1u;
            fRcsSubmitted=false;
            fRcsRetired=false;
            memcpy(fCPU+4096u,gIgGtFullFast.lrcTemplate,
                   IG_GTRCS_CLOSED_DWORDS_I915_0xBA*sizeof(UInt32));
            if (!stageTriangleImage()) {
                fail("RCS compute proof: private context or shader packet construction refused");
                fastOk=false;
            }
        }
        if (fastOk) {
            bool fastCompleted=false;
            const bool subOk=igGtFastSubmitAfterStage(
                this,fMMIO,fBarBytes,fOpened,fCPU,fGGTTBase,
                fRcsContextId,fRcsSequence,fRcsCsbHead,fRuntimeSubmissions,
                fRcsSubmitted,fRcsRetired,fQuarantined,fRcsRecoveryUncertain,
                fastCompleted);
            if (!subOk) {
                if (!getProperty("GTBringupError"))
                    fail("RCS compute proof: fast submit or CSB retirement failed; RCS context and DMA retained");
                fastOk=false;
            } else {
                fastOk=checkTriangleReadback(
                    fastCompleted,reinterpret_cast<const volatile UInt32 *>(fCPU+Fence));
            }
        }
        passed=fastOk;
    } else {
        if (gIgGtFullFast.fastRcsOwner==this) {
            gIgGtFullFast.fastRcsStopped=false;
            gIgGtFullFast.fastCsbSynced=false;
        }
        passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    }

    fRcsFullRenderReq=nullptr;
    fRcsHighResPresentActive=false;
    fActiveFullArenaCPU=nullptr;

    const UInt32 completedIndex=fRcsRenderPasses+1u;
    if (passed) {
        if (!gIgGtFullFast.rpsActiveSampled || (completedIndex & 63u)==0u) {
            igGtRpsRefreshTelemetry(this,fMMIO,fBarBytes,!gIgGtFullFast.rpsActiveSampled);
            gIgGtFullFast.rpsActiveSampled=true;
        }
        response.width=request.width;
        response.height=request.height;
        response.pitchBytes=((request.flags & (IGGT_FULL_FLAG_RT_TILEY|IGGT_FULL_FLAG_POOL_COLOR))!=0u && request.rtPitchBytes)
            ? request.rtPitchBytes
            : igGtRcsFullRtPitchBytes(request.width,request.colorFormat);
        response.presented=wantPresent ? 1u : 0u;
        response.presentX=wantPresent ? request.presentX : 0u;
        response.presentY=wantPresent ? request.presentY : 0u;
        response.presentWidth=wantPresent ? request.presentWidth : 0u;
        response.presentHeight=wantPresent ? request.presentHeight : 0u;
        response.scanoutWidth=scanW;
        response.scanoutHeight=scanH;
        response.passIndex=completedIndex;
        response.fenceValue=fRcsSequence;
    }

    const bool releaseNow=!passed ||
        (!fFullMetalMultiClient && ((request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
                                    completedIndex>=IGGT_FULL_PASS_LIMIT));
    bool stoppedOk=false;
    if (!releaseNow) {
        if (useFastRcs) {
            stoppedOk=igGtFastStopRcsEngine(this,fMMIO,fBarBytes,fOpened,
                                            fRcsClaimed,fRcsConfigured,fRcsSubmitted,fRcsRetired,
                                            fQuarantined,fRcsRecoveryUncertain,
                                            fQuietFastPath,completedIndex);
            if (!stoppedOk) fail("RCS compute proof: stopped-engine idle not proven; DMA retained");
        } else {
            stoppedOk=stopRcsComputeEngine();
            if (stoppedOk) {
                gIgGtFullFast.fastRcsOwner=this;
                gIgGtFullFast.fastRcsStopped=true;
                gIgGtFullFast.fastCsbSynced=false;
            }
        }
    }
    if (!releaseNow && stoppedOk) {
        fRcsRenderPasses=completedIndex;
        if (!fQuietFastPath || (fRcsRenderPasses & 63u)==0u) {
            setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
            setProperty("GTRcsRenderPassPassed",true);
            setProperty("GTExperimentalRuntimeState","render-idle");
        }
        fQuietFastPath=false;
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }
    fQuietFastPath=false;

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS Full Metal session") && fWakeReleaseVerified;
    if (passed && released) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        bzero(&response,sizeof(response));
    }
    setProperty("GTRcsRenderPassPassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

IOReturn IntelGtBringup::runFullCompute(const IgGtFullComputeRequest &request,
                                        IgGtFullComputeResponse &response,
                                        SInt32 clientSlot) {
    IOLockLock(fQueueLock);
    UInt64 now=0;
    if (!fFullMetalMultiClient) clock_get_uptime(&now);
    const UInt32 slot=(clientSlot>=0 && clientSlot<(SInt32)IGGT_FULL_MAX_CLIENTS) ? (UInt32)clientSlot : 0u;
    const bool expired=!fFullMetalMultiClient &&
        (now>=fRuntimeDeadline || fRcsRenderPasses>=IGGT_FULL_PASS_LIMIT);
    if (!fRcsTriangleRequested || !fFullArenaReady || !fClientArenas[slot].ready || !fClientArenas[slot].cpu ||
        !fRuntimeWindowOpen || expired || fFaulted || !fCompleted) {
        IOLockUnlock(fQueueLock);
        return kIOReturnNotReady;
    }
    UInt8 *arenaCpu=fClientArenas[slot].cpu;
    const bool llcCodeCoh=fRcsClaimed && igGtUseLlcCoherent(this,false);
    if (!llcCodeCoh &&
        (request.flags & IGGT_FULL_FLAG_FLUSH_CODE)!=0u &&
        request.csCodeOffset<=IGGT_FULL_CODE_BYTES &&
        request.csCodeBytes<=IGGT_FULL_CODE_BYTES-request.csCodeOffset) {
        const UInt32 codeAvail=IGGT_FULL_CODE_BYTES-request.csCodeOffset;
        const UInt32 codeFlush=(request.csCodeBytes+128u<=codeAvail) ? (request.csCodeBytes+128u) : codeAvail;
        igGtHighResFlushCpuRange(arenaCpu+IGGT_FULL_CODE_OFFSET+request.csCodeOffset,codeFlush);
    }
    const IGU32 *codeHeap=reinterpret_cast<const IGU32 *>(arenaCpu+IGGT_FULL_CODE_OFFSET);
    if (!igGtRcsFullValidateComputeRequest(&request,codeHeap)) {
        IOLockUnlock(fQueueLock);
        return kIOReturnBadArgument;
    }

    if (gIgGtFullFast.installedArenaOwner!=this || gIgGtFullFast.installedArenaSlot!=(SInt32)slot) {
        volatile UInt64 *pd=reinterpret_cast<volatile UInt64 *>(fCPU+Pd);
        for (UInt32 k=0u; k<IGGT_FULL_ARENA_PT_COUNT; ++k)
            pd[igGtFullArenaPdIndex(k)]=fClientArenas[slot].pdEntries[k];
        barrier();
        gIgGtFullFast.installedArenaOwner=this;
        gIgGtFullFast.installedArenaSlot=(SInt32)slot;
    }
    fActiveFullArenaCPU=arenaCpu;

    bzero(&response,sizeof(response));
    fRcsTriangleDrawReq=nullptr;
    fRcsTriangleDrawResp=nullptr;
    fRcsRenderPassReq=nullptr;
    fRcsRenderPassResp=nullptr;
    fRcsHighResReq=nullptr;
    fRcsHighResResp=nullptr;
    fRcsFullRenderReq=nullptr;
    fRcsFullComputeReq=&request;
    fRcsHighResPresentActive=false;
    fQuietFastPath=(fRcsRenderPasses>0u);
    if (!fQuietFastPath) setProperty("GTRcsFullComputeRequested",true);
    igGtRpsBoostOnce(this,this,fMMIO,fBarBytes,fOpened,fGTWake);

    bool useFastRcs=
        fRcsRenderPasses>0u && igGtUseFastRcs() &&
        gIgGtFullFast.fastRcsOwner==this &&
        fRcsClaimed && fRcsConfigured && fRcsSubmitted && fRcsRetired &&
        !fRcsRecoveryUncertain && !fQuarantined &&
        fCPU!=nullptr && fMMIO!=nullptr && fOpened && fGTWake && fRenderWake &&
        igGtRcsComputeLayoutFits(PoolBytes);
    if (useFastRcs && !gIgGtFullFast.fastCsbSynced) {
        const UInt32 csbPtr=igGtMmioRead32(fMMIO,fBarBytes,RCS+IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0);
        if (csbPtr==0xFFFFFFFFu || !igGtCsbWritePointerOk(csbPtr)) {
            useFastRcs=false;
        } else {
            fRcsCsbHead=igGtCsbWritePointer(csbPtr);
            gIgGtFullFast.fastCsbSynced=true;
        }
    }

    bool passed=false;
    if (useFastRcs) {
        bool fastOk=true;
        if (!gIgGtFullFast.fastRcsStopped) {
            fastOk=igGtFastStopRcsEngine(this,fMMIO,fBarBytes,fOpened,
                                         fRcsClaimed,fRcsConfigured,fRcsSubmitted,fRcsRetired,
                                         fQuarantined,fRcsRecoveryUncertain,
                                         fQuietFastPath,fRcsRenderPasses);
            if (!fastOk) fail("RCS compute proof: stopped-engine idle not proven; DMA retained");
        }
        if (fastOk) {
            gIgGtFullFast.fastRcsStopped=false;
            fastOk=igGtFastEnsureLrcTemplate(this,fCPU,fGGTTBase,fBusAddress+Pml4);
            if (!fastOk) fail("RCS compute proof: fast LRC template construction refused");
        }
        if (fastOk) {
            fRcsProofJobIndex=fRcsRenderPasses;
            fRcsContextId=1u+(fRcsRenderPasses & 1023u);
            fRcsSequence=0x52435331u+fRcsRenderPasses;
            if (fRcsSequence==0u) fRcsSequence=1u;
            fRcsSubmitted=false;
            fRcsRetired=false;
            memcpy(fCPU+4096u,gIgGtFullFast.lrcTemplate,
                   IG_GTRCS_CLOSED_DWORDS_I915_0xBA*sizeof(UInt32));
            if (!stageTriangleImage()) {
                fail("RCS compute proof: private context or shader packet construction refused");
                fastOk=false;
            }
        }
        if (fastOk) {
            bool fastCompleted=false;
            const bool subOk=igGtFastSubmitAfterStage(
                this,fMMIO,fBarBytes,fOpened,fCPU,fGGTTBase,
                fRcsContextId,fRcsSequence,fRcsCsbHead,fRuntimeSubmissions,
                fRcsSubmitted,fRcsRetired,fQuarantined,fRcsRecoveryUncertain,
                fastCompleted);
            if (!subOk) {
                if (!getProperty("GTBringupError"))
                    fail("RCS compute proof: fast submit or CSB retirement failed; RCS context and DMA retained");
                fastOk=false;
            } else {
                fastOk=checkTriangleReadback(
                    fastCompleted,reinterpret_cast<const volatile UInt32 *>(fCPU+Fence));
            }
        }
        passed=fastOk;
    } else {
        if (gIgGtFullFast.fastRcsOwner==this) {
            gIgGtFullFast.fastRcsStopped=false;
            gIgGtFullFast.fastCsbSynced=false;
        }
        passed=(fRcsClaimed || claimRcsComputeEngine()) && runRcsComputeProof(fRcsRenderPasses);
    }

    fRcsFullComputeReq=nullptr;
    fActiveFullArenaCPU=nullptr;

    const UInt32 completedIndex=fRcsRenderPasses+1u;
    if (passed) {
        if (!gIgGtFullFast.rpsActiveSampled || (completedIndex & 63u)==0u) {
            igGtRpsRefreshTelemetry(this,fMMIO,fBarBytes,!gIgGtFullFast.rpsActiveSampled);
            gIgGtFullFast.rpsActiveSampled=true;
        }
        const UInt32 gz=request.groupCountZ ? request.groupCountZ : 1u;
        response.groupsExecuted=request.groupCountX*request.groupCountY*gz;
        response.passIndex=completedIndex;
        response.fenceValue=fRcsSequence;
    }

    const bool releaseNow=!passed ||
        (!fFullMetalMultiClient && ((request.flags & IGGT_RENDER_FLAG_RELEASE_AFTER)!=0u ||
                                    completedIndex>=IGGT_FULL_PASS_LIMIT));
    bool stoppedOk=false;
    if (!releaseNow) {
        if (useFastRcs) {
            stoppedOk=igGtFastStopRcsEngine(this,fMMIO,fBarBytes,fOpened,
                                            fRcsClaimed,fRcsConfigured,fRcsSubmitted,fRcsRetired,
                                            fQuarantined,fRcsRecoveryUncertain,
                                            fQuietFastPath,completedIndex);
            if (!stoppedOk) fail("RCS compute proof: stopped-engine idle not proven; DMA retained");
        } else {
            stoppedOk=stopRcsComputeEngine();
            if (stoppedOk) {
                gIgGtFullFast.fastRcsOwner=this;
                gIgGtFullFast.fastRcsStopped=true;
                gIgGtFullFast.fastCsbSynced=false;
            }
        }
    }
    if (!releaseNow && stoppedOk) {
        fRcsRenderPasses=completedIndex;
        if (!fQuietFastPath || (fRcsRenderPasses & 63u)==0u) {
            setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
            setProperty("GTRcsFullComputePassed",true);
            setProperty("GTExperimentalRuntimeState","render-idle");
        }
        fQuietFastPath=false;
        IOLockUnlock(fQueueLock);
        return kIOReturnSuccess;
    }
    fQuietFastPath=false;

    fRuntimeWindowOpen=false;
    fFaulted=true;
    const bool released=releaseOwnedEngine("RCS Full Compute session") && fWakeReleaseVerified;
    if (passed && released) {
        fRcsRenderPasses=completedIndex;
        setProperty("GTRcsRenderPassesCompleted",fRcsRenderPasses,32);
    } else {
        bzero(&response,sizeof(response));
    }
    setProperty("GTRcsFullComputePassed",passed && released);
    setProperty("GTRcsTriangleReleased",released);
    setProperty("GTExperimentalRuntimeReleased",released);
    setProperty("GTExperimentalRuntimeState",released ? "render-released" :
                                                        "render-release-unverified");
    if (released) {
        dropIdleSleepAssertion();
        setProperty("GTTeardownIdleSleepAssertion",false);
    }
    IOLockUnlock(fQueueLock);
    return passed && released ? kIOReturnSuccess : kIOReturnIOError;
}

bool IntelGtBringup::stageTriangleImage() {
    static_assert(IG_GTRT_VERTEX_VA==Source && IG_GTRT_TARGET_VA==Dest &&
                  IG_GTRT_FENCE_VA==Fence && IG_GTRT_BATCH_VA==Batch &&
                  IG_GTRT_SURFACE_VA==SurfaceState && IG_GTRT_DYNAMIC_VA==DynamicState &&
                  IG_GTR3D_UNIFORM_VA==IndirectObject && IG_GTRT_KERNEL_VA==Kernel &&
                  IG_GTR3D_TEX_VA+4096u<=PoolBytes,
                  "3D render image must match private PPGTT pool layout");
    if (fRcsFullComputeReq) {
        if (!fFullArenaReady || !fActiveFullArenaCPU) return false;
        IGU32 batchWords=0u;
        if (!igGtRcsFullWriteComputeImage(
                reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                reinterpret_cast<UInt32 *>(fActiveFullArenaCPU),IGGT_FULL_ARENA_BYTES,
                fRcsFullComputeReq,fRcsSequence,&batchWords))
            return false;
        const bool llcCoh=igGtUseLlcCoherent(this);
        if (!llcCoh) {
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+fRcsFullComputeReq->inBufOffset,
                                     fRcsFullComputeReq->inBufBytes);
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+fRcsFullComputeReq->outBufOffset,
                                     fRcsFullComputeReq->outBufBytes);
            if ((fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_BIND_TEX)!=0u) {
                const bool texTileY=(fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_TEX_TILEY)!=0u;
                const UInt32 texBaseOff=igGtFullComputeTexOffset(fRcsFullComputeReq->flags);
                if (fRcsFullComputeReq->texWidth!=0u && fRcsFullComputeReq->texHeight!=0u) {
                    const UInt32 texRows=texTileY ? ((fRcsFullComputeReq->texHeight+31u)&~31u) : fRcsFullComputeReq->texHeight;
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texOffset,
                                             fRcsFullComputeReq->texPitchBytes*texRows);
                }
                if (fRcsFullComputeReq->texInWidth!=0u && fRcsFullComputeReq->texInHeight!=0u) {
                    const UInt32 inRows=texTileY ? ((fRcsFullComputeReq->texInHeight+31u)&~31u) : fRcsFullComputeReq->texInHeight;
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texInOffset,
                                             fRcsFullComputeReq->texInPitchBytes*inRows);
                }
                if (fRcsFullComputeReq->texIn2Width!=0u && fRcsFullComputeReq->texIn2Height!=0u) {
                    const UInt32 in2Rows=texTileY ? ((fRcsFullComputeReq->texIn2Height+31u)&~31u) : fRcsFullComputeReq->texIn2Height;
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texIn2Offset,
                                             fRcsFullComputeReq->texIn2PitchBytes*in2Rows);
                }
            }
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET,256u);
            const UInt32 uniFlushBytes=((fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_RAW_INDIRECT)!=0u)
                ? fRcsFullComputeReq->indirectDataBytes : 256u;
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_UNI_OFFSET,uniFlushBytes);
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET,768u);
        } else {
            __asm__ volatile("sfence" ::: "memory");
        }
        igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_BATCH_OFFSET,batchWords*4u);
        return true;
    }
    UInt32 l3=0u;
    const bool useCachedL3=fQuietFastPath && fRcsFullRenderReq!=nullptr &&
        gIgGtFullFast.l3Owner==this && (fRcsRenderPasses & 63u)!=0u;
    if (useCachedL3) {
        l3=gIgGtFullFast.cachedL3;
    } else {
        l3=fQuietFastPath ? irqRead32(0xB134u) : read32(0xB134u);
        const UInt32 l3Confirm=fQuietFastPath ? irqRead32(0xB134u) : read32(0xB134u);
        const bool l3Ready=igGtRcsTriangleL3Ready(l3) && l3Confirm==l3;
        const UInt32 gtMode=fQuietFastPath ? irqRead32(0x7008u) : read32(0x7008u);
        const UInt32 gtModeConfirm=fQuietFastPath ? irqRead32(0x7008u) : read32(0x7008u);
        const bool gtModeReady=gtMode!=0xFFFFFFFFu && (gtMode&(1u<<10))==0u && gtModeConfirm==gtMode;
        const UInt32 ffMode2=(!fQuietFastPath || !l3Ready || !gtModeReady)
            ? read32(0x6604u) : gIgGtFullFast.cachedFfMode2;
        if (!fQuietFastPath || !l3Ready || !gtModeReady) {
            setProperty("GTRcsTriangleL3Allocation",l3,32);
            setProperty("GTRcsTriangleL3Ready",l3Ready);
            setProperty("GTRcsTriangleGtMode",gtMode,32);
            setProperty("GTRcsTriangleGtModeReady",gtModeReady);
            setProperty("GTRcsTriangleFfMode2",ffMode2,32);
        }
        if (!l3Ready || !gtModeReady) {
            if (gIgGtFullFast.l3Owner==this) gIgGtFullFast.l3Owner=nullptr;
            return false;
        }
        gIgGtFullFast.l3Owner=this;
        gIgGtFullFast.cachedL3=l3;
        gIgGtFullFast.cachedGtMode=gtMode;
        gIgGtFullFast.cachedFfMode2=ffMode2;
    }
    if (fRcsFullRenderReq) {
        if (!fFullArenaReady || !fActiveFullArenaCPU) return false;
        if (!fQuietFastPath) {
            setProperty("GTRcsTriangleDrawWidth",fRcsFullRenderReq->width,32);
            setProperty("GTRcsTriangleDrawHeight",fRcsFullRenderReq->height,32);
            setProperty("GTRcsTriangleDrawClearColor",fRcsFullRenderReq->clearColor,32);
        }
        IgGtRcsScanoutPresentSpec presentSpec={
            fRcsHighResPresentAddr,fRcsHighResPresentPitch,
            fRcsHighResPresentW,fRcsHighResPresentH,fRcsHighResPresentLinear
        };
        IGU32 batchWords=0u;
        if (!igGtRcsFullWriteRenderImage(
                reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                reinterpret_cast<UInt32 *>(fActiveFullArenaCPU),IGGT_FULL_ARENA_BYTES,
                fRcsFullRenderReq,
                fRcsHighResPresentActive ? &presentSpec : nullptr,
                fRcsSequence,l3,&batchWords))
            return false;
        const bool gpuClear=(fRcsFullRenderReq->loadAction==IGGT_LOAD_ACTION_CLEAR) &&
                            ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_GPU_CLEAR)!=0u);
        const bool rt1En=(fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_ENABLE)!=0u;
        const bool rt1Clr=rt1En && ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_CLEAR)!=0u);
        const bool stClr=igGtRcsFullAnyStencilClear(fRcsFullRenderReq);
        const bool llcCoh=igGtUseLlcCoherent(this);
        if (!llcCoh) {
            const bool rtTy=(fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT_TILEY)!=0u;
            const bool rt1Ty=(fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_TILEY)!=0u;
            if (!gpuClear || (rtTy && (fRcsFullRenderReq->rtSurfMeta & 0x80000000u)!=0u &&
                              ((fRcsFullRenderReq->rtSurfMeta & 0xFu)!=0u || ((fRcsFullRenderReq->rtSurfMeta >> 16) & 0xFu)!=0u))) {
                const UInt32 rtPitch=fRcsFullRenderReq->rtPitchBytes
                    ? fRcsFullRenderReq->rtPitchBytes
                    : igGtRcsFullRtPitchBytes(fRcsFullRenderReq->width,fRcsFullRenderReq->colorFormat);
                if (rtTy) {
                    const UInt32 rtLod=(fRcsFullRenderReq->rtSurfMeta & 0x80000000u) ? (fRcsFullRenderReq->rtSurfMeta & 0xFu) : 0u;
                    const UInt32 rtMipsM1=(fRcsFullRenderReq->rtSurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rtSurfMeta >> 16) & 0xFu) : 0u;
                    const UInt32 rtVa=(fRcsFullRenderReq->rtSurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rtSurfMeta >> 14) & 3u) : 1u;
                    const UInt32 totalMips=(rtMipsM1+1u > rtLod+1u) ? (rtMipsM1+1u) : (rtLod+1u);
                    const UInt32 totalRows=igGtGen12TileYMipTotalRows(fRcsFullRenderReq->height,totalMips,rtVa);
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+igGtFullColorOffset(fRcsFullRenderReq),totalRows*rtPitch);
                } else {
                    const UInt32 colorRowBytes=fRcsFullRenderReq->width*igGtFullColorFmtBpp(fRcsFullRenderReq->colorFormat);
                    igGtHighResFlushRect(fActiveFullArenaCPU+igGtFullColorOffset(fRcsFullRenderReq),
                                         rtPitch,colorRowBytes,fRcsFullRenderReq->height);
                }
                if (fRcsFullRenderReq->loadAction==IGGT_LOAD_ACTION_CLEAR &&
                    (fRcsFullRenderReq->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE)!=0u) {
                    const UInt32 dPitch=(fRcsFullRenderReq->width<=1920u) ? IGGT_FULL_PITCH_BYTES : ((fRcsFullRenderReq->width*4u+127u)&~127u);
                    const UInt32 alignedRows=(fRcsFullRenderReq->height+31u)&~31u;
                    igGtHighResFlushRect(fActiveFullArenaCPU+igGtFullAuxOffset(fRcsFullRenderReq->flags),
                                         dPitch,fRcsFullRenderReq->width*4u,alignedRows);
                }
            }
            if (rt1En && !rt1Clr) {
                const UInt32 rt1Fmt=fRcsFullRenderReq->rt1Format ? fRcsFullRenderReq->rt1Format : IGGT_SURF_FMT_RG16_FLOAT;
                const UInt32 rt1Pitch=(rt1Ty && fRcsFullRenderReq->rt1PitchBytes)
                    ? fRcsFullRenderReq->rt1PitchBytes
                    : igGtRcsFullRt1PitchBytes(fRcsFullRenderReq->width,rt1Fmt);
                if (rt1Ty) {
                    const UInt32 r1Lod=(fRcsFullRenderReq->rt1SurfMeta & 0x80000000u) ? (fRcsFullRenderReq->rt1SurfMeta & 0xFu) : 0u;
                    const UInt32 r1MipsM1=(fRcsFullRenderReq->rt1SurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rt1SurfMeta >> 16) & 0xFu) : 0u;
                    const UInt32 r1Va=(fRcsFullRenderReq->rt1SurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rt1SurfMeta >> 14) & 3u) : 1u;
                    const UInt32 totalMips=(r1MipsM1+1u > r1Lod+1u) ? (r1MipsM1+1u) : (r1Lod+1u);
                    const UInt32 totalRows=igGtGen12TileYMipTotalRows(fRcsFullRenderReq->height,totalMips,r1Va);
                    igGtHighResFlushCpuRange(fActiveFullArenaCPU+igGtFullAuxOffset(fRcsFullRenderReq->flags),totalRows*rt1Pitch);
                } else {
                    igGtHighResFlushRect(fActiveFullArenaCPU+igGtFullAuxOffset(fRcsFullRenderReq->flags),
                                         rt1Pitch,fRcsFullRenderReq->width*igGtFullColorFmtBpp(rt1Fmt),fRcsFullRenderReq->height);
                }
            }
            if (gpuClear || stClr) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+
                                         IG_GTFM_CLEAR_QUAD_VERT*sizeof(IgGtRenderVertex3DBits),128u);
            }
            if (fRcsHighResPresentActive || rt1Clr) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+
                                         IG_GTFM_PRESENT_QUAD_VERT*sizeof(IgGtRenderVertex3DBits),128u);
            }
            if (fRcsFullRenderReq->flushVertBytes!=0u) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET,
                                         fRcsFullRenderReq->flushVertBytes);
            }
            if ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_FLUSH_TEX)!=0u &&
                fRcsFullRenderReq->flushTexBytes!=0u) {
                const UInt32 texBaseOff = fRcsFullRenderReq->texBaseOffset
                    ? fRcsFullRenderReq->texBaseOffset
                    : ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_TEX_EXTENDED)
                        ? IGGT_FULL_TEX_EXT_OFFSET : IGGT_FULL_TEX_OFFSET);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+texBaseOff+fRcsFullRenderReq->flushTexOffset,
                                         fRcsFullRenderReq->flushTexBytes);
            }
            const UInt32 nDr=fRcsFullRenderReq->drawCount;
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET,256u);
            if (nDr) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_BLEND_BASE_OFFSET,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_SCISSOR_BASE_OFFSET,nDr*32u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_SAMPLER_BASE_OFFSET,nDr*32u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_SFCLIP_BASE_OFFSET,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTHR_CCVP_BASE_OFFSET,nDr*32u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_SAMPLER4_BASE,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_CC_BASE,nDr*64u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_SAMPLER16_BASE,nDr*256u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_UNI_OFFSET,nDr*IG_GTFM_UNI_STRIDE);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET,nDr*IG_GTFM_SURF_STRIDE);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET+IG_GTFM_PSBUF_SURF_BASE,
                                         IG_GTFM_PSBUF_SURF_LIMIT-IG_GTFM_PSBUF_SURF_BASE);
            }
            if (gpuClear || rt1Clr || stClr) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_CLR_BLEND_OFF,0x100u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET+IG_GTFM_CLR_SURF_BASE,0x100u);
            }
            if (fRcsHighResPresentActive) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_DYN_OFFSET+IG_GTFM_PRES_BLEND_OFF,0x100u);
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_SURF_OFFSET+IG_GTFM_PRES_SURF_BASE,0x100u);
            }
            const SInt32 curSlot=(gIgGtFullFast.installedArenaOwner==this) ? gIgGtFullFast.installedArenaSlot : -1;
            const bool needBuiltInCodeFlush=!fQuietFastPath || curSlot<0 || curSlot>=32 ||
                (gIgGtFullFast.builtInCodeFlushedMask & (1u<<static_cast<UInt32>(curSlot)))==0u;
            if (needBuiltInCodeFlush) {
                igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_CODE_OFFSET,4096u);
                if (curSlot>=0 && curSlot<32)
                    gIgGtFullFast.builtInCodeFlushedMask |= (1u<<static_cast<UInt32>(curSlot));
            }
        } else {
            __asm__ volatile("sfence" ::: "memory");
        }
        igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_BATCH_OFFSET,batchWords*4u);
        if (gpuClear || rt1Clr || fRcsHighResPresentActive)
            igGtHighResFlushCpuRange(fActiveFullArenaCPU+IGGT_FULL_UNI_OFFSET+IG_GTFM_IDENT_MVP_OFF,64u);
        return true;
    }
    if (fRcsHighResReq) {
        if (!fHighResReady || !fHighResCPU) return false;
        setProperty("GTRcsTriangleDrawWidth",fRcsHighResReq->width,32);
        setProperty("GTRcsTriangleDrawHeight",fRcsHighResReq->height,32);
        setProperty("GTRcsTriangleDrawClearColor",fRcsHighResReq->clearColor,32);
        IgGtRcsScanoutPresentSpec presentSpec={
            fRcsHighResPresentAddr,fRcsHighResPresentPitch,
            fRcsHighResPresentW,fRcsHighResPresentH,fRcsHighResPresentLinear
        };
        if (!igGtRcsHighResWriteSessionImage(
                reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                reinterpret_cast<UInt32 *>(fHighResCPU),IG_GTHR_EXTRA_BYTES,
                fRcsHighResReq,
                fRcsHighResPresentActive ? &presentSpec : nullptr,
                fRcsSequence,l3,fHighResTexUploaded))
            return false;
        igGtHighResFlushCpuRange(fHighResCPU,0x40000u);
        if ((fRcsHighResReq->flags & IGGT_RENDER_FLAG_DEPTH_ENABLE)!=0u)
            igGtHighResFlushCpuRange(fHighResCPU+0x40000u,0x40000u);
        if ((fRcsHighResReq->flags & IGGT_RENDER_FLAG_TEX_ENABLE)!=0u &&
            (fRcsHighResReq->flags & IGGT_HIGHRES_FLAG_KEEP_TEXTURE)==0u)
            igGtHighResFlushCpuRange(fHighResCPU+0x80000u,fRcsHighResReq->texHeight*IG_GTHR_PITCH_BYTES);
        igGtHighResFlushCpuRange(fHighResCPU+(IG_GTHR_VERTEX_VA-IG_GTHR_BASE_BYTES),
                                 IG_GTHR_EXTRA_BYTES-(IG_GTHR_VERTEX_VA-IG_GTHR_BASE_BYTES));
        return true;
    }
    if (fRcsRenderPassReq) {
        setProperty("GTRcsTriangleDrawWidth",fRcsRenderPassReq->width,32);
        setProperty("GTRcsTriangleDrawHeight",fRcsRenderPassReq->height,32);
        setProperty("GTRcsTriangleDrawClearColor",fRcsRenderPassReq->clearColor,32);
        return igGtRcsRenderPassWriteImage(reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                                           fRcsRenderPassReq,fRcsSequence,l3);
    }
    if (fRcsTriangleDrawReq) {
        setProperty("GTRcsTriangleDrawWidth",fRcsTriangleDrawReq->width,32);
        setProperty("GTRcsTriangleDrawHeight",fRcsTriangleDrawReq->height,32);
        setProperty("GTRcsTriangleDrawClearColor",fRcsTriangleDrawReq->clearColor,32);
        return igGtRcsTriangleRgbWriteImage(reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                                            fRcsTriangleDrawReq,fRcsSequence,l3);
    }
    const auto mode=fRcsProofJobIndex ? IG_GTRT_DRAW : IG_GTRT_SETUP_ONLY;
    return igGtRcsTriangleWriteImage(reinterpret_cast<UInt32 *>(fCPU),PoolBytes,
                                     mode,fRcsSequence,l3);
}

bool IntelGtBringup::checkTriangleReadback(bool completed, const volatile UInt32 *fence) {
    const UInt32 entry=fence[IG_GTRT_ENTRY_MARKER/sizeof(UInt32)];
    const UInt32 state=fence[IG_GTRT_STATE_MARKER/sizeof(UInt32)];
    const UInt32 flush=fence[IG_GTRT_FLUSH_MARKER/sizeof(UInt32)];
    const bool markers=completed && entry==fRcsSequence && state==fRcsSequence;
    if (!fQuietFastPath || !fRcsRetired || !markers) {
        setProperty("GTRcsTriangleEntryCheckpoint",entry,32);
        setProperty("GTRcsTriangleStateCheckpoint",state,32);
        setProperty("GTRcsTriangleFlushCheckpoint",flush,32);
        setProperty("GTRcsTriangleMarkersPassed",markers);
    }
    if (!fRcsRetired || !markers) return false;

    if (fRcsFullComputeReq) {
        const bool ok=(flush==fRcsSequence);
        if (ok && fActiveFullArenaCPU) {
            if (!igGtUseLlcCoherent(this)) {
                igGtHighResFlushCpuRange(
                    fActiveFullArenaCPU+IGGT_FULL_DATA_OFFSET+fRcsFullComputeReq->outBufOffset,
                    fRcsFullComputeReq->outBufBytes);
                if ((fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_BIND_TEX)!=0u) {
                    const bool texTileY=(fRcsFullComputeReq->flags & IGGT_FULL_COMPUTE_TEX_TILEY)!=0u;
                    const UInt32 texBaseOff=igGtFullComputeTexOffset(fRcsFullComputeReq->flags);
                    if (fRcsFullComputeReq->texWidth!=0u && fRcsFullComputeReq->texHeight!=0u) {
                        const UInt32 texRows=texTileY ? ((fRcsFullComputeReq->texHeight+31u)&~31u) : fRcsFullComputeReq->texHeight;
                        igGtHighResFlushCpuRange(
                            fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texOffset,
                            fRcsFullComputeReq->texPitchBytes*texRows);
                    }
                    if (fRcsFullComputeReq->texInWidth!=0u && fRcsFullComputeReq->texInHeight!=0u) {
                        const UInt32 inRows=texTileY ? ((fRcsFullComputeReq->texInHeight+31u)&~31u) : fRcsFullComputeReq->texInHeight;
                        igGtHighResFlushCpuRange(
                            fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texInOffset,
                            fRcsFullComputeReq->texInPitchBytes*inRows);
                    }
                    if (fRcsFullComputeReq->texIn2Width!=0u && fRcsFullComputeReq->texIn2Height!=0u) {
                        const UInt32 in2Rows=texTileY ? ((fRcsFullComputeReq->texIn2Height+31u)&~31u) : fRcsFullComputeReq->texIn2Height;
                        igGtHighResFlushCpuRange(
                            fActiveFullArenaCPU+texBaseOff+fRcsFullComputeReq->texIn2Offset,
                            fRcsFullComputeReq->texIn2PitchBytes*in2Rows);
                    }
                }
            } else {
                __asm__ volatile("lfence" ::: "memory");
            }
        }
        if (!fQuietFastPath || !ok) setProperty("GTRcsTriangleReadbackPassed",ok);
        return ok;
    }

    if (fRcsFullRenderReq) {
        const bool ok=(flush==fRcsSequence);
        if (ok && fActiveFullArenaCPU) {
            if (!igGtUseLlcCoherent(this)) {
                if ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_READBACK_COLOR)!=0u) {
                    const bool rtTy=(fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT_TILEY)!=0u;
                    const UInt32 rtPitch=fRcsFullRenderReq->rtPitchBytes
                        ? fRcsFullRenderReq->rtPitchBytes
                        : igGtRcsFullRtPitchBytes(fRcsFullRenderReq->width,fRcsFullRenderReq->colorFormat);
                    if (rtTy) {
                        const UInt32 rtLod=(fRcsFullRenderReq->rtSurfMeta & 0x80000000u) ? (fRcsFullRenderReq->rtSurfMeta & 0xFu) : 0u;
                        const UInt32 rtMipsM1=(fRcsFullRenderReq->rtSurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rtSurfMeta >> 16) & 0xFu) : 0u;
                        const UInt32 rtVa=(fRcsFullRenderReq->rtSurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rtSurfMeta >> 14) & 3u) : 1u;
                        const UInt32 totalMips=(rtMipsM1+1u > rtLod+1u) ? (rtMipsM1+1u) : (rtLod+1u);
                        const UInt32 totalRows=igGtGen12TileYMipTotalRows(fRcsFullRenderReq->height,totalMips,rtVa);
                        igGtHighResFlushCpuRange(fActiveFullArenaCPU+igGtFullColorOffset(fRcsFullRenderReq),totalRows*rtPitch);
                    } else {
                        const UInt32 colorRowBytes=fRcsFullRenderReq->width*igGtFullColorFmtBpp(fRcsFullRenderReq->colorFormat);
                        igGtHighResFlushRect(
                            fActiveFullArenaCPU+igGtFullColorOffset(fRcsFullRenderReq),
                            rtPitch,colorRowBytes,fRcsFullRenderReq->height);
                    }
                }
                if ((fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_ENABLE)!=0u &&
                    (fRcsFullRenderReq->flags & IGGT_FULL_FLAG_READBACK_RT1)!=0u) {
                    const bool rt1Ty=(fRcsFullRenderReq->flags & IGGT_FULL_FLAG_RT1_TILEY)!=0u;
                    const UInt32 rt1Fmt=fRcsFullRenderReq->rt1Format ? fRcsFullRenderReq->rt1Format : IGGT_SURF_FMT_RG16_FLOAT;
                    const UInt32 rt1Pitch=(rt1Ty && fRcsFullRenderReq->rt1PitchBytes)
                        ? fRcsFullRenderReq->rt1PitchBytes
                        : igGtRcsFullRt1PitchBytes(fRcsFullRenderReq->width,rt1Fmt);
                    if (rt1Ty) {
                        const UInt32 r1Lod=(fRcsFullRenderReq->rt1SurfMeta & 0x80000000u) ? (fRcsFullRenderReq->rt1SurfMeta & 0xFu) : 0u;
                        const UInt32 r1MipsM1=(fRcsFullRenderReq->rt1SurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rt1SurfMeta >> 16) & 0xFu) : 0u;
                        const UInt32 r1Va=(fRcsFullRenderReq->rt1SurfMeta & 0x80000000u) ? ((fRcsFullRenderReq->rt1SurfMeta >> 14) & 3u) : 1u;
                        const UInt32 totalMips=(r1MipsM1+1u > r1Lod+1u) ? (r1MipsM1+1u) : (r1Lod+1u);
                        const UInt32 totalRows=igGtGen12TileYMipTotalRows(fRcsFullRenderReq->height,totalMips,r1Va);
                        igGtHighResFlushCpuRange(fActiveFullArenaCPU+igGtFullAuxOffset(fRcsFullRenderReq->flags),totalRows*rt1Pitch);
                    } else {
                        igGtHighResFlushRect(
                            fActiveFullArenaCPU+igGtFullAuxOffset(fRcsFullRenderReq->flags),
                            rt1Pitch,fRcsFullRenderReq->width*igGtFullColorFmtBpp(rt1Fmt),fRcsFullRenderReq->height);
                    }
                }
            } else {
                __asm__ volatile("lfence" ::: "memory");
            }
        }
        if (!fQuietFastPath || !ok) {
            setProperty("GTRcsTrianglePaddingMismatches",(UInt64)0u,32);
            setProperty("GTRcsTriangleReadbackPassed",ok);
        }
        return ok;
    }

    if (fRcsHighResReq) {
        if (fRcsHighResResp || fRcsHighResReq->width<IG_GTHR_MAX_DIM || fRcsHighResReq->height<IG_GTHR_MAX_DIM)
            igGtHighResFlushCpuRange(fHighResCPU,0x40000u);
        IGU32 padBad=0u;
        const volatile UInt32 *hiTarget=reinterpret_cast<const volatile UInt32 *>(fHighResCPU);
        const bool passed=igGtRcsHighResReadbackColor(
            hiTarget,IG_GTHR_EXTRA_BYTES/sizeof(UInt32),
            fRcsHighResReq->width,fRcsHighResReq->height,fRcsHighResResp,&padBad);
        setProperty("GTRcsTrianglePaddingMismatches",padBad,32);
        setProperty("GTRcsTriangleReadbackPassed",passed);
        if (!passed) fail("RCS high-res 3D: target row padding modified outside bounds");
        return passed;
    }

    const volatile UInt32 *target=reinterpret_cast<const volatile UInt32 *>(fCPU+Dest);
    if (fRcsRenderPassReq && fRcsRenderPassResp) {
        IGU32 padBad=0u;
        const bool passed=igGtRcsRenderPassReadback(
            target,IG_GTRT_TARGET_DWORDS,fRcsRenderPassReq->width,
            fRcsRenderPassReq->height,fRcsRenderPassResp,&padBad);
        UInt32 nonClear=0u;
        if (passed) {
            const UInt32 count=fRcsRenderPassReq->width*fRcsRenderPassReq->height;
            for (UInt32 i=0u; i<count; ++i)
                if (fRcsRenderPassResp->pixels[i]!=fRcsRenderPassReq->clearColor) ++nonClear;
        }
        setProperty("GTRcsTrianglePaddingMismatches",padBad,32);
        setProperty("GTRcsTriangleDrawNonClearPixels",nonClear,32);
        setProperty("GTRcsTriangleReadbackPassed",passed);
        if (!passed) fail("RCS 3D render pass: target row padding or tail modified outside bounds");
        return passed;
    }

    if (fRcsTriangleDrawReq && fRcsTriangleDrawResp) {
        IGU32 padBad=0u;
        const bool passed=igGtRcsTriangleRgbReadback(
            target,IG_GTRT_TARGET_DWORDS,fRcsTriangleDrawReq->width,
            fRcsTriangleDrawReq->height,fRcsTriangleDrawResp,&padBad);
        UInt32 nonClear=0u;
        if (passed) {
            const UInt32 count=fRcsTriangleDrawReq->width*fRcsTriangleDrawReq->height;
            for (UInt32 i=0u; i<count; ++i)
                if (fRcsTriangleDrawResp->pixels[i]!=fRcsTriangleDrawReq->clearColor) ++nonClear;
        }
        setProperty("GTRcsTrianglePaddingMismatches",padBad,32);
        setProperty("GTRcsTriangleDrawNonClearPixels",nonClear,32);
        setProperty("GTRcsTriangleReadbackPassed",passed);
        if (!passed) fail("RCS RGB triangle: target row padding or tail modified outside bounds");
        return passed;
    }

    UInt32 redPixels=0u, clearPixels=0u, otherPixels=0u, paddingMismatches=0u;
    for (UInt32 i=0u; i<IG_GTRT_TARGET_DWORDS; ++i) {
        const UInt32 row=i/IG_GTRT_ROW_DWORDS;
        const UInt32 col=i%IG_GTRT_ROW_DWORDS;
        const UInt32 word=target[i];
        if (row<IG_GTRT_HEIGHT && col<IG_GTRT_WIDTH) {
            if (word==IG_GTRT_DRAW_BGRA) ++redPixels;
            else if (word==IG_GTRT_CLEAR_BGRA) ++clearPixels;
            else ++otherPixels;
        } else if (word!=IG_GTRT_PADDING) {
            ++paddingMismatches;
        }
    }
    setProperty("GTRcsTriangleRedPixels",redPixels,32);
    setProperty("GTRcsTriangleClearPixels",clearPixels,32);
    setProperty("GTRcsTriangleOtherPixels",otherPixels,32);
    setProperty("GTRcsTrianglePaddingMismatches",paddingMismatches,32);

    IgGtRcsTriangleMismatch mismatch={};
    const bool passed=igGtRcsTriangleCheckTarget(
        target,IG_GTRT_TARGET_DWORDS,&mismatch,fRcsProofJobIndex!=0u);
    setProperty("GTRcsTriangleReadbackPassed",passed);
    if (!passed) {
        setProperty("GTRcsTriangleMismatchOffset",mismatch.byteOffset,32);
        setProperty("GTRcsTriangleMismatchExpected",mismatch.expected,32);
        setProperty("GTRcsTriangleMismatchActual",mismatch.actual,32);
        fail("RCS triangle: target or padding did not match the reference");
    }
    return passed;
}
