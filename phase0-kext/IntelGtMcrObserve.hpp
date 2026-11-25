// SPDX-License-Identifier: MIT
// Read-only startup observation of the TGL MCR plan. Fixed reads through a
// callback; no store callback, allocation, delays, or physical MMIO here.
#ifndef IntelGtMcrObserve_hpp
#define IntelGtMcrObserve_hpp

#include "IntelGtMcr.hpp"
#include "IntelGtForcewake.hpp"

// POLICY: two complete snapshots, in slice/DSS/L3-fuse/selector order. An
// unreadable read still completes the bounded capture for diagnostics, but
// neither unreadable nor transitional data reaches the decoder/planner.
#define IG_GTMCO_SAMPLES_POLICY_2              2u
#define IG_GTMCO_FIELDS_POLICY_4               4u
#define IG_GTMCO_SLICE                         0u
#define IG_GTMCO_DSS                           1u
#define IG_GTMCO_L3                            2u
#define IG_GTMCO_SELECTOR                      3u

#define IG_GTMCO_NOT_ATTEMPTED                  0u
#define IG_GTMCO_OK                             1u
#define IG_GTMCO_BAD_IO                         2u
#define IG_GTMCO_BAD_PREREQUISITES              3u
#define IG_GTMCO_NOT_OWNED                      4u
#define IG_GTMCO_UNSUPPORTED_DEVICE             5u
#define IG_GTMCO_BAD_BAR                        6u
#define IG_GTMCO_WAKE_NOT_HELD                  7u
#define IG_GTMCO_BAD_DOMAIN                     8u
#define IG_GTMCO_READ_FAILED                    9u
#define IG_GTMCO_UNSTABLE                      10u
#define IG_GTMCO_PLAN_REFUSED                  11u
#define IG_GTMCO_LIMIT                         12u

struct IGGtMcrObservePrerequisites {
    IGU32 vendorId;
    IGU32 deviceId;
    bool stageEnabled;
    bool providerOwned;
    bool barMapped;
    IGU64 barBytes;
    // Caller-certified successful acquisitions, not mere request bits. The
    // live caller runs only after both acquireWake calls have returned true.
    bool gtForcewakeHeld;
    bool renderForcewakeHeld;
};

struct IGGtMcrObserveIo {
    void *context;
    bool (*read32)(void *, IGU32, IGU32 *);
};

struct IGGtMcrObservation {
    IGU32 verdict;
    IGU32 vendorId;
    IGU32 deviceId;
    IGU32 readCount;       // attempts, not successful reads
    IGU32 readableMask;    // bit sample*4+field, only callback-success/non-sentinel
    bool requiresGt;
    bool requiresRender;
    IGGtMcrReadFact reads[IG_GTMCO_SAMPLES_POLICY_2][IG_GTMCO_FIELDS_POLICY_4];
    bool samplesStable;
    IGU32 decodeVerdict;
    IGU32 planVerdict;
    bool decodeValid;
    bool planValid;
    IGGtMcrTglTopology topology;
    IGGtMcrDefaultPlan plan;
    bool steeringApplied; // always false; observation cannot apply a plan
};

static inline bool igGtMcrObserveSucceeded(IGU32 verdict) { return verdict == IG_GTMCO_OK; }

static inline const char *igGtMcrObserveVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTMCO_NOT_ATTEMPTED:      return "not-attempted";
    case IG_GTMCO_OK:                 return "stable-read-only-plan";
    case IG_GTMCO_BAD_IO:             return "invalid-observation-io-or-output";
    case IG_GTMCO_BAD_PREREQUISITES:  return "missing-observation-prerequisites";
    case IG_GTMCO_NOT_OWNED:          return "startup-stage-and-provider-ownership-required";
    case IG_GTMCO_UNSUPPORTED_DEVICE: return "unsupported-observation-target";
    case IG_GTMCO_BAD_BAR:            return "observation-outside-owned-BAR";
    case IG_GTMCO_WAKE_NOT_HELD:      return "startup-forcewake-not-held";
    case IG_GTMCO_BAD_DOMAIN:         return "unsupported-observation-forcewake-domain";
    case IG_GTMCO_READ_FAILED:        return "unreadable-observation";
    case IG_GTMCO_UNSTABLE:           return "observation-changed-between-samples";
    case IG_GTMCO_PLAN_REFUSED:       return "stable-observation-plan-refused";
    default:                         return "unknown-mcr-observation-verdict";
    }
}

static inline IGU32 igGtMcrObserveOffset(IGU32 field)
{
    switch (field) {
    case IG_GTMCO_SLICE:    return IG_GTMCR_SLICE_ENABLE_REG_I915_0x9138;
    case IG_GTMCO_DSS:      return IG_GTMCR_DSS_ENABLE_REG_I915_0x913C;
    case IG_GTMCO_L3:       return IG_GTMCR_L3_FUSE_REG_I915_0x9118;
    case IG_GTMCO_SELECTOR: return IG_GTMCR_SELECTOR_REG_I915_0xFDC;
    default:                return IG_GT_BASE_INVALID;
    }
}

// IG_GTW_DOMAIN_* are enum values, NOT a bitmask (MEDIA happens to be 3).
static inline bool igGtMcrObserveDomainHeld(IGU32 domain, bool gtHeld, bool renderHeld)
{
    switch (domain) {
    case IG_GTW_DOMAIN_NONE:   return true;
    case IG_GTW_DOMAIN_GT:     return gtHeld;
    case IG_GTW_DOMAIN_RENDER: return renderHeld;
    default:                   return false;
    }
}

// intel_uncore.c:1338-1340 marks 0xfdc always-on. :1360-1364 places the three
// fuse addresses in FORCEWAKE_GT. Query the existing source-checked range owner
// for each whole dword instead of creating another range table. Requiring BOTH
// acknowledged startup wake holds is additional caller policy; selector access
// itself is not incorrectly described as requiring render forcewake.
//
// Fresh output on every path: unread/unattempted values are all-ones with false
// readable markers, and old successful decode/plan/applied flags cannot survive
// a failed observation. Success reports a stable plan, never permission to write.
static inline IGU32 igGtMcrObserveTgl(const IGGtMcrObserveIo *io,
                                     const IGGtMcrObservePrerequisites *p,
                                     IGGtMcrObservation *out)
{
    if (!out) return IG_GTMCO_BAD_IO;
    *out = IGGtMcrObservation{};
    for (IGU32 sample = 0u; sample < IG_GTMCO_SAMPLES_POLICY_2; ++sample)
        for (IGU32 field = 0u; field < IG_GTMCO_FIELDS_POLICY_4; ++field)
            out->reads[sample][field] = {igGtMcrObserveOffset(field), sizeof(IGU32) * 8u, 0xFFFFFFFFu, false};
    if (!p) return out->verdict = IG_GTMCO_BAD_PREREQUISITES;
    out->vendorId = p->vendorId;
    out->deviceId = p->deviceId;
    if (!igGtMcrSupportsDevice(p->vendorId, p->deviceId))
        return out->verdict = IG_GTMCO_UNSUPPORTED_DEVICE;
    if (!p->stageEnabled || !p->providerOwned) return out->verdict = IG_GTMCO_NOT_OWNED;
    if (!p->barMapped) return out->verdict = IG_GTMCO_BAD_BAR;
    if (!io || !io->context || !io->read32) return out->verdict = IG_GTMCO_BAD_IO;

    bool domainsHeld = true;
    for (IGU32 field = 0u; field < IG_GTMCO_FIELDS_POLICY_4; ++field) {
        const IGU32 offset = igGtMcrObserveOffset(field);
        if ((offset & 3u) || (IGU64)offset + sizeof(IGU32) > p->barBytes)
            return out->verdict = IG_GTMCO_BAD_BAR;
        const IGU32 domain = igGtwDomainForOffset(offset);
        if (domain != igGtwDomainForOffset(offset + sizeof(IGU32) - 1u) ||
            (domain != IG_GTW_DOMAIN_NONE && !igGtwDomainHoldable(domain)))
            return out->verdict = IG_GTMCO_BAD_DOMAIN;
        out->requiresGt |= domain == IG_GTW_DOMAIN_GT;
        out->requiresRender |= domain == IG_GTW_DOMAIN_RENDER;
        domainsHeld &= igGtMcrObserveDomainHeld(domain, p->gtForcewakeHeld, p->renderForcewakeHeld);
    }
    if (!domainsHeld || !p->gtForcewakeHeld || !p->renderForcewakeHeld)
        return out->verdict = IG_GTMCO_WAKE_NOT_HELD;

    const IGGtMcrObserveIo ops = *io;
    for (IGU32 sample = 0u; sample < IG_GTMCO_SAMPLES_POLICY_2; ++sample) {
        for (IGU32 field = 0u; field < IG_GTMCO_FIELDS_POLICY_4; ++field) {
            const IGU32 offset = igGtMcrObserveOffset(field);
            IGU32 value = 0xFFFFFFFFu; // a callback that forgets the output cannot reuse old data
            const bool read = ops.read32(ops.context, offset, &value);
            const bool readable = read && value != 0xFFFFFFFFu;
            out->reads[sample][field] = {offset, sizeof(IGU32) * 8u, value, readable};
            ++out->readCount;
            if (readable) out->readableMask |= 1u << (sample * IG_GTMCO_FIELDS_POLICY_4 + field);
        }
    }
    const IGU32 allReads = (1u << (IG_GTMCO_SAMPLES_POLICY_2 * IG_GTMCO_FIELDS_POLICY_4)) - 1u;
    if (out->readableMask != allReads) return out->verdict = IG_GTMCO_READ_FAILED;
    for (IGU32 field = 0u; field < IG_GTMCO_FIELDS_POLICY_4; ++field)
        if (out->reads[0][field].value != out->reads[1][field].value)
            return out->verdict = IG_GTMCO_UNSTABLE;
    out->samplesStable = true;
    const IGGtMcrFuseFacts facts = {p->vendorId, p->deviceId,
        out->reads[0][IG_GTMCO_SLICE], out->reads[0][IG_GTMCO_DSS], out->reads[0][IG_GTMCO_L3]};
    out->decodeVerdict = igGtMcrDecodeTgl(&facts, &out->topology);
    out->decodeValid = igGtMcrSucceeded(out->decodeVerdict);
    out->planVerdict = igGtMcrPlanDefaultTgl(&facts, &out->reads[0][IG_GTMCO_SELECTOR], &out->plan);
    out->planValid = igGtMcrSucceeded(out->planVerdict);
    return out->verdict = out->planValid ? IG_GTMCO_OK : IG_GTMCO_PLAN_REFUSED;
}

#endif // IntelGtMcrObserve_hpp
