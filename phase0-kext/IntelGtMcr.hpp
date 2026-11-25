// SPDX-License-Identifier: MIT
// Tiger Lake 8086:9a68 fuse decode and DEFAULT MCR steering plan only.
// No I/O, callbacks, register writes, ownership or locking claims. A later
// owner must obtain exclusivity and a fresh selector sample before applying
// any RMW. expectedOldValue records a supplied observation, not a live proof.
#ifndef IntelGtMcr_hpp
#define IntelGtMcr_hpp

#include "IntelGtCmd.hpp"
#include "IntelGpuId.hpp"

// Linux v6.12: intel_gt_regs.h:618-625,577-579. The address 0x913c is a
// DISABLE register on Gen11, but TGL gen12_sseu_info_init() reads it as geometry
// DSS ENABLE (intel_sseu.c:251-290). Do not invert it or use Xe_HP compute DSS.
#define IG_GTMCR_SLICE_ENABLE_REG_I915_0x9138    0x9138u
#define IG_GTMCR_SLICE_ENABLE_MASK_I915_0xFF     0xFFu
#define IG_GTMCR_DSS_ENABLE_REG_I915_0x913C      0x913Cu
#define IG_GTMCR_L3_FUSE_REG_I915_0x9118         0x9118u
#define IG_GTMCR_L3_DISABLE_MASK_I915_0xF        0xFu
// intel_sseu.c:266,272-286: one slice, six DSS, sixteen EUs per DSS. Steering
// uses only the DSS mask: gen11_compute_sseu_info() (:150-165) computes it
// independently of EU availability and masks to max_subslices bits.
#define IG_GTMCR_TGL_SLICE_MASK_I915_0x1         0x1u
#define IG_GTMCR_TGL_MAX_DSS_I915_6              6u
// intel_gt_regs.h:72,79-82. Default setup uses GEN11 field encodings even
// though the register is named GEN8_MCR_SELECTOR. Bit 31 is not in either
// field; preserve it along with bits 23:0, as __set_mcr_steering() does
// (intel_workarounds.c:1237-1247).
#define IG_GTMCR_SELECTOR_REG_I915_0xFDC        0xFDCu
#define IG_GTMCR_SLICE_MAX_I915_0xF             0xFu
#define IG_GTMCR_SLICE_SHIFT_I915_27            27u
#define IG_GTMCR_SUBSLICE_MAX_I915_0x7          0x7u
#define IG_GTMCR_SUBSLICE_SHIFT_I915_24         24u
// intel_workarounds.c:1287,1294-1297: slice 0, FIRST enabled DSS. Picking a
// higher enabled DSS for L3 overlap is unsafe under minconfig forcewake
// (:1278-1286). L3BANK uses its own lowest enabled instance if needed
// (intel_gt_mcr.c:600-603), for the range at :50-53, not every L3-named register.
#define IG_GTMCR_DEFAULT_SLICE_I915_0           0u

#define IG_GTMCR_NOT_ATTEMPTED                  0u
#define IG_GTMCR_OK                             1u
#define IG_GTMCR_NULL_FACTS                     2u
#define IG_GTMCR_NULL_OUTPUT                    3u
#define IG_GTMCR_UNSUPPORTED_DEVICE             4u
#define IG_GTMCR_BAD_READ_ADDRESS               5u
#define IG_GTMCR_BAD_READ_WIDTH                 6u
#define IG_GTMCR_UNREADABLE                     7u
#define IG_GTMCR_BAD_SLICE                      8u
#define IG_GTMCR_NO_DSS                         9u
#define IG_GTMCR_NO_L3_BANKS                   10u
#define IG_GTMCR_UNREPRESENTABLE               11u
#define IG_GTMCR_LIMIT                         12u

struct IGGtMcrReadFact {
    IGU64 offset;     // full address, never truncate a high-half alias to MMIO
    IGU32 widthBits;
    IGU32 value;
    bool readable;   // caller actually obtained a complete value of this width
};

struct IGGtMcrFuseFacts {
    IGU32 vendorId;
    IGU32 deviceId;
    IGGtMcrReadFact sliceEnable;
    IGGtMcrReadFact geometryDssEnable;
    IGGtMcrReadFact l3MirrorFuse;
};

struct IGGtMcrTglTopology {
    IGU32 sliceMask;
    IGU32 dssMask;       // TGL's SSEU "subslice" bits denote DSS, not split SS
    IGU32 l3BankMask;    // Linux's four-bit steering bitmap; no pair expansion
    IGU32 overlapMask;
    IGU32 defaultSlice;
    IGU32 defaultSubslice;
    IGU32 lowestL3Bank;
    bool l3BankSteeringRequired;
};

struct IGGtMcrDefaultPlan {
    IGGtMcrTglTopology topology;
    IGU32 offset;
    IGU32 widthBits;
    IGU32 expectedOldValue;
    IGU32 clearMask;
    IGU32 setBits;
    IGU32 writeValue;    // whole-register RMW value, NOT a masked-16-bit write
    bool changesSelector;
};

static inline bool igGtMcrSucceeded(IGU32 verdict) { return verdict == IG_GTMCR_OK; }

static inline bool igGtMcrSupportsDevice(IGU32 vendorId, IGU32 deviceId)
{
    return igIsSupportedDevice(vendorId, deviceId) && deviceId == IG_TGL_GT1_ID_1;
}

static inline const char *igGtMcrVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTMCR_NOT_ATTEMPTED:      return "not-attempted";
    case IG_GTMCR_OK:                 return "plan-composed";
    case IG_GTMCR_NULL_FACTS:         return "null-read-facts";
    case IG_GTMCR_NULL_OUTPUT:        return "null-output";
    case IG_GTMCR_UNSUPPORTED_DEVICE: return "unsupported-topology-device";
    case IG_GTMCR_BAD_READ_ADDRESS:   return "wrong-read-address";
    case IG_GTMCR_BAD_READ_WIDTH:     return "wrong-read-width";
    case IG_GTMCR_UNREADABLE:         return "unknown-or-all-ones-read";
    case IG_GTMCR_BAD_SLICE:          return "TGL-requires-slice-zero-only";
    case IG_GTMCR_NO_DSS:             return "no-enabled-TGL-DSS";
    case IG_GTMCR_NO_L3_BANKS:        return "no-enabled-TGL-L3-bank";
    case IG_GTMCR_UNREPRESENTABLE:    return "steering-fields-out-of-range";
    default:                         return "unknown-mcr-verdict";
    }
}

static inline IGU32 igGtMcrReadFactVerdict(const IGGtMcrReadFact *fact, IGU32 expectedOffset)
{
    if (!fact) return IG_GTMCR_NULL_FACTS;
    if ((fact->offset & 3u) || fact->offset != expectedOffset) return IG_GTMCR_BAD_READ_ADDRESS;
    if (fact->widthBits != sizeof(IGU32) * 8u) return IG_GTMCR_BAD_READ_WIDTH;
    // Conservative unavailable convention, including an ambiguous all-ones
    // selector configuration. A readable marker alone cannot disambiguate it.
    if (!fact->readable || fact->value == 0xFFFFFFFFu) return IG_GTMCR_UNREADABLE;
    return IG_GTMCR_OK;
}

static inline IGU32 igGtMcrFirstInstance(IGU32 mask)
{
    for (IGU32 bit = 0u; bit < 32u; ++bit)
        if (mask & (1u << bit)) return bit;
    return IG_GT_BASE_INVALID;
}

static inline IGU32 igGtMcrSelectorMask()
{
    return (IG_GTMCR_SLICE_MAX_I915_0xF << IG_GTMCR_SLICE_SHIFT_I915_27) |
           (IG_GTMCR_SUBSLICE_MAX_I915_0x7 << IG_GTMCR_SUBSLICE_SHIFT_I915_24);
}

// Encoding only, not a topology or access authorization. Never silently mask
// an unrepresentable ID into a different instance. The complete TGL planner
// below obtains slice/DSS from validated fuses rather than caller-chosen IDs.
static inline IGU32 igGtMcrGen11Fields(IGU32 slice, IGU32 subslice)
{
    if (slice > IG_GTMCR_SLICE_MAX_I915_0xF || subslice > IG_GTMCR_SUBSLICE_MAX_I915_0x7)
        return IG_GT_BASE_INVALID;
    return (slice << IG_GTMCR_SLICE_SHIFT_I915_27) |
           (subslice << IG_GTMCR_SUBSLICE_SHIFT_I915_24);
}

// POLICY: bind this helper only to 8086:9a68 using the existing PCI-ID owner.
// Linux merely warns about the single-slice expectation and an empty L3 mask;
// this planner refuses either inconsistency and empty DSS before any __ffs-
// equivalent operation. Bits outside the cited fuse masks are ignored exactly
// as in Linux; they are not interpreted as additional topology.
// All refusals leave the output untouched. EU topology is not needed to derive
// the steering DSS bitmap and is not inferred by this helper.
static inline IGU32 igGtMcrDecodeTgl(const IGGtMcrFuseFacts *facts, IGGtMcrTglTopology *out)
{
    if (!out) return IG_GTMCR_NULL_OUTPUT;
    if (!facts) return IG_GTMCR_NULL_FACTS;
    if (!igGtMcrSupportsDevice(facts->vendorId, facts->deviceId))
        return IG_GTMCR_UNSUPPORTED_DEVICE;
    IGU32 verdict = igGtMcrReadFactVerdict(&facts->sliceEnable, IG_GTMCR_SLICE_ENABLE_REG_I915_0x9138);
    if (!igGtMcrSucceeded(verdict)) return verdict;
    verdict = igGtMcrReadFactVerdict(&facts->geometryDssEnable, IG_GTMCR_DSS_ENABLE_REG_I915_0x913C);
    if (!igGtMcrSucceeded(verdict)) return verdict;
    verdict = igGtMcrReadFactVerdict(&facts->l3MirrorFuse, IG_GTMCR_L3_FUSE_REG_I915_0x9118);
    if (!igGtMcrSucceeded(verdict)) return verdict;

    IGGtMcrTglTopology topology = {};
    topology.sliceMask = facts->sliceEnable.value & IG_GTMCR_SLICE_ENABLE_MASK_I915_0xFF;
    if (topology.sliceMask != IG_GTMCR_TGL_SLICE_MASK_I915_0x1) return IG_GTMCR_BAD_SLICE;
    topology.dssMask = facts->geometryDssEnable.value & ((1u << IG_GTMCR_TGL_MAX_DSS_I915_6) - 1u);
    if (!topology.dssMask) return IG_GTMCR_NO_DSS;
    // intel_gt_mcr.c:163-170: pre-12.55 L3 disable fuses are active-low.
    topology.l3BankMask = ~facts->l3MirrorFuse.value & IG_GTMCR_L3_DISABLE_MASK_I915_0xF;
    if (!topology.l3BankMask) return IG_GTMCR_NO_L3_BANKS;
    topology.overlapMask = topology.dssMask & topology.l3BankMask;
    topology.defaultSlice = IG_GTMCR_DEFAULT_SLICE_I915_0;
    topology.defaultSubslice = igGtMcrFirstInstance(topology.dssMask);
    topology.lowestL3Bank = igGtMcrFirstInstance(topology.l3BankMask);
    topology.l3BankSteeringRequired = !(topology.l3BankMask & (1u << topology.defaultSubslice));
    *out = topology;
    return IG_GTMCR_OK;
}

static inline IGU32 igGtMcrPlanDefaultTgl(const IGGtMcrFuseFacts *facts,
                                         const IGGtMcrReadFact *selector,
                                         IGGtMcrDefaultPlan *out)
{
    if (!out) return IG_GTMCR_NULL_OUTPUT;
    IGGtMcrDefaultPlan plan = {};
    IGU32 verdict = igGtMcrDecodeTgl(facts, &plan.topology);
    if (!igGtMcrSucceeded(verdict)) return verdict;
    verdict = igGtMcrReadFactVerdict(selector, IG_GTMCR_SELECTOR_REG_I915_0xFDC);
    if (!igGtMcrSucceeded(verdict)) return verdict;
    plan.setBits = igGtMcrGen11Fields(plan.topology.defaultSlice, plan.topology.defaultSubslice);
    if (plan.setBits == IG_GT_BASE_INVALID) return IG_GTMCR_UNREPRESENTABLE;
    plan.offset = IG_GTMCR_SELECTOR_REG_I915_0xFDC;
    plan.widthBits = sizeof(IGU32) * 8u;
    plan.expectedOldValue = selector->value;
    plan.clearMask = igGtMcrSelectorMask();
    plan.writeValue = (selector->value & ~plan.clearMask) | plan.setBits;
    plan.changesSelector = plan.writeValue != selector->value;
    *out = plan;
    return IG_GTMCR_OK;
}

#endif // IntelGtMcr_hpp
