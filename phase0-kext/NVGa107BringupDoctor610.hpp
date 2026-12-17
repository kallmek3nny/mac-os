// SPDX-License-Identifier: MIT
// GA107 (RTX 3050 Mobile) Live Bring-Up Pre-Flight Diagnostics & Readiness
// Doctor: synthesizes PCI/BAR0 identity, silicon BOOT_0 decode, Bus/PCIe/BAR1
// topology, GSP-RM & Event health, GDDR6 VRAM pool, SM 8.6 capabilities,
// thermal/P-state safety, and Tiger Lake PRIME offload readiness into a single
// deterministic verdict & bitmask report.
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_GA107_BRINGUP_DOCTOR610_HPP
#define NV_GA107_BRINGUP_DOCTOR610_HPP

#include "NVDecode.hpp"
#include "NVGa107BusClock610.hpp"
#include "NVGa107CapsAndIntr610.hpp"
#include "NVGa107DriverLifecycle.hpp"
#include "NVGa107PerfThermal610.hpp"
#include "NVGa107SharedOffload610.hpp"
#include "NVGa107VramAllocator610.hpp"

#define NV_GA107_DOCTOR_MIN_VRAM_BYTES           (256ull * 1024ull * 1024ull)
#define NV_GA107_DOCTOR_MAX_SAFE_TEMP_C          95
#define NV_GA107_DOCTOR_MIN_SAFE_TEMP_C          (-20)
#define NV_GA107_DOCTOR_SM86_VERSION             0x0806u

// Diagnostic pass/fail check bitmask flags.
#define NV_DOC_CHK_PCI_NVIDIA_BIT                (1u << 0)
#define NV_DOC_CHK_SILICON_GA107_BIT             (1u << 1)
#define NV_DOC_CHK_BAR0_SIZE_BIT                 (1u << 2)
#define NV_DOC_CHK_LINK_ALIVE_BIT                (1u << 3)
#define NV_DOC_CHK_GSP_LIVE_BIT                  (1u << 4)
#define NV_DOC_CHK_EVENTS_HEALTHY_BIT            (1u << 5)
#define NV_DOC_CHK_USABLE_VRAM_BIT               (1u << 6)
#define NV_DOC_CHK_ENGINES_GR_CE_BIT             (1u << 7)
#define NV_DOC_CHK_SM86_CAPS_BIT                 (1u << 8)
#define NV_DOC_CHK_THERMAL_SAFE_BIT              (1u << 9)
#define NV_DOC_CHK_PRIME_SINK_BIT                (1u << 10)
#define NV_DOC_CHK_REBAR1_BIT                    (1u << 11)

enum NVGa107BringupVerdict610 : NVU32 {
    NV_DOC_VERDICT_READY_FULL_PRIME_3D   = 0u, // All compute/3D + Tiger Lake PRIME ready!
    NV_DOC_VERDICT_READY_OFFSCREEN_3D    = 1u, // Compute + 3D ready (no Intel PRIME sink yet)
    NV_DOC_VERDICT_BLOCKED_LINK_LOST     = 2u, // PCIe link lost or dead BAR0 read (0xFFFFFFFF)
    NV_DOC_VERDICT_BLOCKED_WRONG_SILICON = 3u, // Non-NVIDIA or non-GA107 silicon
    NV_DOC_VERDICT_BLOCKED_SHORT_BAR0    = 4u, // BAR0 < 16 MiB
    NV_DOC_VERDICT_BLOCKED_GSP_UNREADY   = 5u, // GSP session inactive/faulted or lifecycle != LIVE
    NV_DOC_VERDICT_BLOCKED_EVENTS_FAULT  = 6u, // RC fault, lockdown, recovery required, or fatal GSP event
    NV_DOC_VERDICT_BLOCKED_NO_VRAM       = 7u, // < 256 MiB usable GDDR6 VRAM
    NV_DOC_VERDICT_BLOCKED_MISSING_ENG   = 8u, // Missing GR0, Copy Engine, or non-SM86 caps
    NV_DOC_VERDICT_BLOCKED_THERMAL       = 9u  // Missing thermal telemetry or >= 95 C overheat!
};

struct NVGa107BringupInput610 {
    NVU32 pciVendorId;
    NVU32 pciDeviceId;
    NVGspWprU64 bar0LengthBytes;
    NVU32 boot0Word;
    const NVGa107DriverLifecycle610 *lifecycle;
    const NVGa107GpuRuntime610 *runtime;
    const NVGa107VramAllocator610 *vram;
    const NVGa107EngineRoster610 *engines;
    const NVGa107GrCaps610 *grCaps;
    const NVGa107BusBarTopology610 *barTopo;     // optional
    const NVGa107PerfThermalTelemetry610 *telemetry; // optional
    const NVGa107SharedSinkTarget610 *intelSink; // optional
};

struct NVGa107BringupReport610 {
    NVGa107BringupVerdict610 verdict;
    NVU32 passedMask;
    NVU32 failedMask;
    NVPartVerdict siliconPartVerdict;
    bool computeAnd3dReady;
    bool primeOffloadReady;
    bool resizableBar1Detected;
    signed int observedTempC;
    NVU32 observedPstateLevel;
    NVGspWprU64 usableVramBytes;
};

static inline const char *nvGa107BringupVerdictName610(NVGa107BringupVerdict610 v)
{
    switch (v) {
    case NV_DOC_VERDICT_READY_FULL_PRIME_3D:   return "READY_FULL_PRIME_3D";
    case NV_DOC_VERDICT_READY_OFFSCREEN_3D:    return "READY_OFFSCREEN_3D";
    case NV_DOC_VERDICT_BLOCKED_LINK_LOST:     return "BLOCKED_LINK_LOST";
    case NV_DOC_VERDICT_BLOCKED_WRONG_SILICON: return "BLOCKED_WRONG_SILICON";
    case NV_DOC_VERDICT_BLOCKED_SHORT_BAR0:    return "BLOCKED_SHORT_BAR0";
    case NV_DOC_VERDICT_BLOCKED_GSP_UNREADY:   return "BLOCKED_GSP_UNREADY";
    case NV_DOC_VERDICT_BLOCKED_EVENTS_FAULT:  return "BLOCKED_EVENTS_FAULT";
    case NV_DOC_VERDICT_BLOCKED_NO_VRAM:       return "BLOCKED_NO_VRAM";
    case NV_DOC_VERDICT_BLOCKED_MISSING_ENG:   return "BLOCKED_MISSING_ENG";
    case NV_DOC_VERDICT_BLOCKED_THERMAL:       return "BLOCKED_THERMAL";
    default:                                   return "UNKNOWN";
    }
}

static inline bool nvGa107EvaluateBringupDoctor610(
    const NVGa107BringupInput610 *in, NVGa107BringupReport610 *out)
{
    if (!in || !out) return false;
    NVGa107BringupReport610 rep = {};

    // 1. PCIe link & BAR0 liveness check (highest priority blocker).
    const bool boot0Alive = !nvLooksLikeDeadRead(in->boot0Word);
    const bool linkAlive = boot0Alive &&
                           (!in->lifecycle || in->lifecycle->state != NV_DRV_STATE_LINK_LOST);
    if (linkAlive) rep.passedMask |= NV_DOC_CHK_LINK_ALIVE_BIT;
    else rep.failedMask |= NV_DOC_CHK_LINK_ALIVE_BIT;

    // 2. PCI NVIDIA vendor + GA107 silicon identity (via NVDecode.hpp).
    const bool pciOk = (in->pciVendorId == NV_GA107_PCI_VENDOR_NVIDIA) &&
                       in->pciDeviceId != 0u && in->pciDeviceId != 0xffffu;
    if (pciOk) rep.passedMask |= NV_DOC_CHK_PCI_NVIDIA_BIT;
    else rep.failedMask |= NV_DOC_CHK_PCI_NVIDIA_BIT;

    rep.siliconPartVerdict = nvPartVerdict(in->boot0Word);
    const bool siliconOk = boot0Alive && (rep.siliconPartVerdict == NV_PART_TARGET);
    if (siliconOk) rep.passedMask |= NV_DOC_CHK_SILICON_GA107_BIT;
    else rep.failedMask |= NV_DOC_CHK_SILICON_GA107_BIT;

    // 3. BAR0 >= 16 MiB & optional ReBAR1 detection.
    const bool bar0Ok = (in->bar0LengthBytes >= 16ull * 1024ull * 1024ull);
    if (bar0Ok) rep.passedMask |= NV_DOC_CHK_BAR0_SIZE_BIT;
    else rep.failedMask |= NV_DOC_CHK_BAR0_SIZE_BIT;
    if (in->barTopo && in->barTopo->valid && in->barTopo->resizableBar1) {
        rep.resizableBar1Detected = true;
        rep.passedMask |= NV_DOC_CHK_REBAR1_BIT;
    }

    // 4. GSP-RM session & lifecycle LIVE check.
    const bool gspLive = in->runtime && in->runtime->initialized && in->runtime->coreReady &&
                         in->runtime->session.active && !in->runtime->session.faulted &&
                         (!in->lifecycle || in->lifecycle->state == NV_DRV_STATE_LIVE);
    if (gspLive) rep.passedMask |= NV_DOC_CHK_GSP_LIVE_BIT;
    else rep.failedMask |= NV_DOC_CHK_GSP_LIVE_BIT;

    // 5. GSP async event health check (no RC fault, lockdown, recoveryAction, or fatal event).
    const bool evOk = in->runtime && nvGspEventTracker610SubmissionAllowed(&in->runtime->events);
    if (evOk) rep.passedMask |= NV_DOC_CHK_EVENTS_HEALTHY_BIT;
    else rep.failedMask |= NV_DOC_CHK_EVENTS_HEALTHY_BIT;

    // 6. GDDR6 VRAM pool usability check (>= 256 MiB usable!).
    if (in->vram && in->vram->initialized) rep.usableVramBytes = in->vram->totalUsableBytes;
    const bool vramOk = (rep.usableVramBytes >= NV_GA107_DOCTOR_MIN_VRAM_BYTES);
    if (vramOk) rep.passedMask |= NV_DOC_CHK_USABLE_VRAM_BIT;
    else rep.failedMask |= NV_DOC_CHK_USABLE_VRAM_BIT;

    // 7. Hardware engine roster (GR0 + CE) & SM 8.6 (0x0806) capabilities.
    const bool engOk = in->engines && in->engines->hasGr0 && in->engines->copyEngineCount > 0u;
    if (engOk) rep.passedMask |= NV_DOC_CHK_ENGINES_GR_CE_BIT;
    else rep.failedMask |= NV_DOC_CHK_ENGINES_GR_CE_BIT;

    const bool smOk = in->grCaps && in->grCaps->smVersion == NV_GA107_DOCTOR_SM86_VERSION &&
                      in->grCaps->shaderPipeSubCount > 0u && in->grCaps->maxThreadsPerWarp == 32u;
    if (smOk) rep.passedMask |= NV_DOC_CHK_SM86_CAPS_BIT;
    else rep.failedMask |= NV_DOC_CHK_SM86_CAPS_BIT;

    // 8. Thermal safety check (optional telemetry: if supplied, MUST be valid & < 95 C!).
    bool thermalOk = true;
    if (in->telemetry) {
        if (in->telemetry->pstateValid) rep.observedPstateLevel = in->telemetry->currentPstateLevel;
        if (!in->telemetry->thermal.valid) {
            thermalOk = false;
        } else {
            rep.observedTempC = in->telemetry->thermal.currentTempC;
            if (rep.observedTempC < NV_GA107_DOCTOR_MIN_SAFE_TEMP_C ||
                rep.observedTempC >= NV_GA107_DOCTOR_MAX_SAFE_TEMP_C)
                thermalOk = false;
        }
    }
    if (thermalOk) rep.passedMask |= NV_DOC_CHK_THERMAL_SAFE_BIT;
    else rep.failedMask |= NV_DOC_CHK_THERMAL_SAFE_BIT;

    // 9. Optional Tiger Lake PRIME sink readiness.
    const bool primeOk = in->intelSink && in->intelSink->peerMappingValidated &&
                         in->intelSink->peerDmaAddress != 0ull &&
                         in->intelSink->widthPixels > 0u && in->intelSink->heightPixels > 0u &&
                         in->intelSink->sinkCapacityBytes >=
                             static_cast<NVGspWprU64>(in->intelSink->strideBytes) * in->intelSink->heightPixels;
    if (primeOk) rep.passedMask |= NV_DOC_CHK_PRIME_SINK_BIT;

    // Priority-ordered verdict selection (hardware/link errors outrank software/thermal!).
    if (!linkAlive) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_LINK_LOST;
    } else if (!pciOk || !siliconOk) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_WRONG_SILICON;
    } else if (!bar0Ok) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_SHORT_BAR0;
    } else if (!gspLive) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_GSP_UNREADY;
    } else if (!evOk) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_EVENTS_FAULT;
    } else if (!vramOk) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_NO_VRAM;
    } else if (!engOk || !smOk) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_MISSING_ENG;
    } else if (!thermalOk) {
        rep.verdict = NV_DOC_VERDICT_BLOCKED_THERMAL;
    } else if (primeOk) {
        rep.verdict = NV_DOC_VERDICT_READY_FULL_PRIME_3D;
        rep.computeAnd3dReady = true;
        rep.primeOffloadReady = true;
    } else {
        rep.verdict = NV_DOC_VERDICT_READY_OFFSCREEN_3D;
        rep.computeAnd3dReady = true;
    }

    *out = rep;
    return true;
}

#endif // NV_GA107_BRINGUP_DOCTOR610_HPP
