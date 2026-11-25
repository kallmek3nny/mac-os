// Host-only TGL MCR fuse/steering-plan tests. No IOKit or hardware accesses.
// Expected addresses, masks and words are independent literals from v6.12.
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "IntelGtMcr.hpp"
#include "IntelGtMcrObserve.hpp"
#include "IntelGtRegSemantics.hpp"

static int gChecks = 0, gFailures = 0;
static void check(const char *name, bool ok)
{
    ++gChecks;
    if (!ok) { ++gFailures; std::printf("FAIL %s\n", name); }
}
static void checkU32(const char *name, IGU32 got, IGU32 want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL %s: got %08x want %08x\n", name, got, want);
    }
}

static IGGtMcrFuseFacts facts(IGU32 dss = 0x3Fu, IGU32 l3Disabled = 0u)
{
    return {0x8086u, 0x9A68u,
            {0x9138ull, 32u, 1u, true},
            {0x913Cull, 32u, dss, true},
            {0x9118ull, 32u, l3Disabled, true}};
}
static IGGtMcrReadFact selector(IGU32 value = 0xD5A1B2C3u)
{
    return {0xFDCull, 32u, value, true};
}
static IGGtMcrTglTopology poisonTopology()
{
    return {0x10u, 0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, true};
}
static IGGtMcrDefaultPlan poisonPlan()
{
    return {poisonTopology(), 0x11111111u, 64u, 0x22222222u,
            0x33333333u, 0x44444444u, 0x55555555u, true};
}
static bool sameTopology(const IGGtMcrTglTopology &a, const IGGtMcrTglTopology &b)
{
    return a.sliceMask == b.sliceMask && a.dssMask == b.dssMask &&
           a.l3BankMask == b.l3BankMask && a.overlapMask == b.overlapMask &&
           a.defaultSlice == b.defaultSlice && a.defaultSubslice == b.defaultSubslice &&
           a.lowestL3Bank == b.lowestL3Bank && a.l3BankSteeringRequired == b.l3BankSteeringRequired;
}
static bool samePlan(const IGGtMcrDefaultPlan &a, const IGGtMcrDefaultPlan &b)
{
    return sameTopology(a.topology, b.topology) && a.offset == b.offset &&
           a.widthBits == b.widthBits && a.expectedOldValue == b.expectedOldValue &&
           a.clearMask == b.clearMask && a.setBits == b.setBits &&
           a.writeValue == b.writeValue && a.changesSelector == b.changesSelector;
}

static void lowestEnabledDss()
{
    std::printf("\n1. each fused-off lowest DSS case, using enable polarity\n");
    const IGU32 enabled[] = {0x3Fu, 0x3Eu, 0x3Cu, 0x38u, 0x30u, 0x20u};
    const IGU32 overlaps[] = {0xFu, 0xEu, 0xCu, 0x8u, 0u, 0u};
    const IGU32 values[] = {0x80A1B2C3u, 0x81A1B2C3u, 0x82A1B2C3u,
                           0x83A1B2C3u, 0x84A1B2C3u, 0x85A1B2C3u};
    for (IGU32 first = 0u; first < 6u; ++first) {
        const IGGtMcrFuseFacts input = facts(enabled[first]);
        const IGGtMcrReadFact old = selector();
        IGGtMcrDefaultPlan plan = poisonPlan();
        checkU32("TGL default plan", igGtMcrPlanDefaultTgl(&input, &old, &plan), IG_GTMCR_OK);
        checkU32("source slice mask", plan.topology.sliceMask, 1u);
        checkU32("DSS mask not inverted or split into SS", plan.topology.dssMask, enabled[first]);
        checkU32("zero L3-disable fuse means four enabled banks", plan.topology.l3BankMask, 0xFu);
        checkU32("default slice is zero", plan.topology.defaultSlice, 0u);
        checkU32("lowest actually enabled DSS selected", plan.topology.defaultSubslice, first);
        checkU32("L3 overlap reported independently", plan.topology.overlapMask, overlaps[first]);
        checkU32("lowest L3 bank", plan.topology.lowestL3Bank, 0u);
        check("DSS 4/5 need separate L3 steering", plan.topology.l3BankSteeringRequired == (first >= 4u));
        checkU32("exact selector address", plan.offset, 0xFDCu);
        checkU32("selector access width", plan.widthBits, 32u);
        checkU32("original selector observation retained", plan.expectedOldValue, 0xD5A1B2C3u);
        checkU32("only Gen11 fields cleared", plan.clearMask, 0x7F000000u);
        checkU32("source-derived whole-register RMW", plan.writeValue, values[first]);
        checkU32("set bits are inside the clear mask", plan.setBits & ~0x7F000000u, 0u);
    }
}

static void l3PolarityAndOverlap()
{
    std::printf("\n2. L3 disable polarity and default-vs-explicit steering\n");
    const IGU32 disabled[] = {0u, 1u, 2u, 4u, 8u, 0xEu, 0xDu, 0xBu, 0x7u};
    const IGU32 enabled[] = {0xFu, 0xEu, 0xDu, 0xBu, 0x7u, 1u, 2u, 4u, 8u};
    for (IGU32 i = 0u; i < 9u; ++i) {
        const IGGtMcrFuseFacts input = facts(0x3Fu, disabled[i]);
        IGGtMcrTglTopology topology = {};
        checkU32("L3 fuse decodes", igGtMcrDecodeTgl(&input, &topology), IG_GTMCR_OK);
        checkU32("L3 is complement within four bits, not bank-pair expansion", topology.l3BankMask, enabled[i]);
    }
    struct Case { IGU32 dss, disabled, firstDss, banks, overlap, firstL3; bool separate; };
    const Case cases[] = {
        {0x3u, 0xDu, 0u, 0x2u, 0x2u, 1u, true}, // higher overlapping DSS must not win
        {0xAu, 0x7u, 1u, 0x8u, 0x8u, 3u, true},
        {0x8u, 0x7u, 3u, 0x8u, 0x8u, 3u, false},
        {0x20u, 0xAu, 5u, 0x5u, 0u, 0u, true},
        {0x4u, 0xAu, 2u, 0x5u, 0x4u, 0u, false}, // default works; lowest L3 is different
    };
    for (const Case &c : cases) {
        const IGGtMcrFuseFacts input = facts(c.dss, c.disabled);
        const IGGtMcrReadFact old = selector(0u);
        IGGtMcrDefaultPlan plan = {};
        checkU32("overlap case plans", igGtMcrPlanDefaultTgl(&input, &old, &plan), IG_GTMCR_OK);
        checkU32("minconfig default does not chase an L3 intersection", plan.topology.defaultSubslice, c.firstDss);
        checkU32("exact enabled L3 mask", plan.topology.l3BankMask, c.banks);
        checkU32("reported intersection", plan.topology.overlapMask, c.overlap);
        checkU32("explicit L3 candidate is first enabled bank", plan.topology.lowestL3Bank, c.firstL3);
        check("only selected-DSS overlap avoids explicit L3 steering", plan.topology.l3BankSteeringRequired == c.separate);
    }
}

static void exactMasksAndPreservation()
{
    std::printf("\n3. exact fuse masks and selector RMW preservation\n");
    IGGtMcrFuseFacts input = facts();
    input.sliceEnable.value = 0xABCD0001u;
    input.geometryDssEnable.value = 0xABCDEF21u;
    input.l3MirrorFuse.value = 0x1234567Cu;
    IGGtMcrTglTopology topology = {};
    checkU32("unused fuse bits masked as in Linux", igGtMcrDecodeTgl(&input, &topology), IG_GTMCR_OK);
    checkU32("slice mask limited to low byte", topology.sliceMask, 1u);
    checkU32("DSS mask limited to six bits", topology.dssMask, 0x21u);
    checkU32("L3 mask limited to low four bits", topology.l3BankMask, 3u);
    input = facts(4u);
    for (IGU32 raw : {0u, 1u, 0x00FFFFFFu, 0x80000000u, 0x7F123456u, 0xD5A1B2C3u, 0x82000001u}) {
        const IGGtMcrReadFact old = selector(raw);
        IGGtMcrDefaultPlan plan = {};
        checkU32("preservation case plans", igGtMcrPlanDefaultTgl(&input, &old, &plan), IG_GTMCR_OK);
        checkU32("unrelated low bits and multicast bit unchanged", (plan.writeValue ^ raw) & 0x80FFFFFFu, 0u);
        checkU32("exact slice/subslice field result", plan.writeValue & 0x7F000000u, 0x02000000u);
        check("change marker reflects actual arithmetic", plan.changesSelector == ((raw & 0x7F000000u) != 0x02000000u));
    }
    checkU32("GEN11 field mask", igGtMcrSelectorMask(), 0x7F000000u);
    checkU32("zero selector fields are valid", igGtMcrGen11Fields(0u, 0u), 0u);
    checkU32("maximum encodable IDs do not touch bit 31", igGtMcrGen11Fields(15u, 7u), 0x7F000000u);
    checkU32("slice field overflow not truncated", igGtMcrGen11Fields(16u, 0u), 0xFFFFFFFFu);
    checkU32("subslice field overflow not truncated", igGtMcrGen11Fields(0u, 8u), 0xFFFFFFFFu);
    checkU32("unbounded IDs not truncated", igGtMcrGen11Fields(0xFFFFFFFFu, 0xFFFFFFFFu), 0xFFFFFFFFu);
    checkU32("empty first-instance mask has no fabricated index zero", igGtMcrFirstInstance(0u), 0xFFFFFFFFu);
    checkU32("highest unsigned bitmap bit handled without overflow", igGtMcrFirstInstance(0x80000000u), 31u);
}

static void refuse(const IGGtMcrFuseFacts &input, const IGGtMcrReadFact &old, IGU32 wanted)
{
    IGGtMcrDefaultPlan plan = poisonPlan();
    const IGGtMcrDefaultPlan before = plan;
    checkU32("exact refusal", igGtMcrPlanDefaultTgl(&input, &old, &plan), wanted);
    check("refusal leaves every plan field untouched", samePlan(plan, before));
}

static void metadataRefusals()
{
    std::printf("\n4. wrong platform, address, width and unknown read facts\n");
    const IGGtMcrReadFact old = selector();
    for (IGU32 device : {0u, 0x9A60u, 0x9A49u, 0x4905u, 0x46A6u, 0xFFFFFFFFu}) {
        IGGtMcrFuseFacts input = facts(); input.deviceId = device;
        refuse(input, old, IG_GTMCR_UNSUPPORTED_DEVICE);
    }
    for (IGU32 vendor : {0u, 0x10DEu, 0xFFFFFFFFu}) {
        IGGtMcrFuseFacts input = facts(); input.vendorId = vendor;
        refuse(input, old, IG_GTMCR_UNSUPPORTED_DEVICE);
    }
    for (IGU32 which = 0u; which < 4u; ++which) {
        for (IGU32 width : {0u, 8u, 16u, 64u}) {
            IGGtMcrFuseFacts input = facts(); IGGtMcrReadFact sel = old;
            IGGtMcrReadFact *reads[] = {&input.sliceEnable, &input.geometryDssEnable, &input.l3MirrorFuse, &sel};
            reads[which]->widthBits = width;
            refuse(input, sel, IG_GTMCR_BAD_READ_WIDTH);
        }
        for (IGU64 delta : {1ull, 2ull, 4ull, 0x22000ull, 0x100000000ull}) {
            IGGtMcrFuseFacts input = facts(); IGGtMcrReadFact sel = old;
            IGGtMcrReadFact *reads[] = {&input.sliceEnable, &input.geometryDssEnable, &input.l3MirrorFuse, &sel};
            reads[which]->offset += delta;
            refuse(input, sel, IG_GTMCR_BAD_READ_ADDRESS);
        }
        for (bool marker : {false, true}) {
            IGGtMcrFuseFacts input = facts(); IGGtMcrReadFact sel = old;
            IGGtMcrReadFact *reads[] = {&input.sliceEnable, &input.geometryDssEnable, &input.l3MirrorFuse, &sel};
            if (marker) reads[which]->value = 0xFFFFFFFFu;
            else reads[which]->readable = false;
            refuse(input, sel, IG_GTMCR_UNREADABLE);
        }
    }
    IGGtMcrFuseFacts input = facts();
    input.geometryDssEnable.offset = 0x9144ull; // newer compute-DSS read is not TGL's observation
    refuse(input, old, IG_GTMCR_BAD_READ_ADDRESS);
}

static void emptyAndUnsupportedTopology()
{
    std::printf("\n5. known zero versus missing facts; reject unusable topology\n");
    const IGGtMcrReadFact old = selector(0u);
    for (IGU32 slices : {0u, 2u, 3u, 0xFFu}) {
        IGGtMcrFuseFacts input = facts(); input.sliceEnable.value = slices;
        refuse(input, old, IG_GTMCR_BAD_SLICE);
    }
    for (IGU32 dss : {0u, 0x40u, 0x80u, 0xFFFFFFC0u}) {
        const IGGtMcrFuseFacts input = facts(dss);
        refuse(input, old, IG_GTMCR_NO_DSS);
    }
    const IGGtMcrFuseFacts noL3 = facts(1u, 0xFu);
    refuse(noL3, old, IG_GTMCR_NO_L3_BANKS);
    const IGGtMcrFuseFacts good = facts(1u, 0u);
    IGGtMcrDefaultPlan plan = {};
    checkU32("known zero L3 fuse and selector are usable", igGtMcrPlanDefaultTgl(&good, &old, &plan), IG_GTMCR_OK);
    checkU32("already-correct zero selector remains zero", plan.writeValue, 0u);
    check("already-correct selector does not request a change", !plan.changesSelector);
    const IGGtMcrFuseFacts unknown = {};
    refuse(unknown, old, IG_GTMCR_UNSUPPORTED_DEVICE);
    IGGtMcrTglTopology topo = poisonTopology();
    const IGGtMcrTglTopology before = topo;
    checkU32("decode refusal is independently atomic", igGtMcrDecodeTgl(&noL3, &topo), IG_GTMCR_NO_L3_BANKS);
    check("no partial topology on decode refusal", sameTopology(topo, before));
    plan = poisonPlan();
    checkU32("null fuse facts refused", igGtMcrPlanDefaultTgl(nullptr, &old, &plan), IG_GTMCR_NULL_FACTS);
    check("null fuse facts do not publish plan", samePlan(plan, poisonPlan()));
    checkU32("null selector refused", igGtMcrPlanDefaultTgl(&good, nullptr, &plan), IG_GTMCR_NULL_FACTS);
    check("valid topology not published with missing selector", samePlan(plan, poisonPlan()));
    checkU32("null plan output refused", igGtMcrPlanDefaultTgl(&good, &old, nullptr), IG_GTMCR_NULL_OUTPUT);
    checkU32("null topology output refused", igGtMcrDecodeTgl(&good, nullptr), IG_GTMCR_NULL_OUTPUT);
}

static void planOnlyAndVerdicts()
{
    std::printf("\n6. planning does not authorize global MMIO writes\n");
    for (IGU32 address : {0xFDCu, 0x9138u, 0x913Cu, 0x9118u})
        check("MCR/fuse address absent from live write table", !igGtRegSemanticsForMmio(address, 32u, 0x1000000ull));
    checkU32("verdict family bound", IG_GTMCR_LIMIT, 12u);
    for (IGU32 v = 0u; v <= 12u; ++v) {
        check("only plan-composed succeeds", igGtMcrSucceeded(v) == (v == 1u));
        check("all defined verdicts named",
              (std::strcmp(igGtMcrVerdictName(v), "unknown-mcr-verdict") != 0) == (v < 12u));
    }
    check("all-ones verdict cannot authorize a plan", !igGtMcrSucceeded(0xFFFFFFFFu));
}

struct ObserveFixture {
    IGU32 values[8] = {1u, 0xAu, 7u, 0xD5A1B2C3u, 1u, 0xAu, 7u, 0xD5A1B2C3u};
    bool readable[8] = {true, true, true, true, true, true, true, true};
    bool assign[8] = {true, true, true, true, true, true, true, true};
    IGU32 journal[8] = {};
    IGU32 initialValues[8] = {};
    IGU32 calls = 0u;
    bool wrongOrder = false;

    static bool read(void *context, IGU32 offset, IGU32 *value)
    {
        ObserveFixture &f = *static_cast<ObserveFixture *>(context);
        const IGU32 expected[8] = {0x9138u, 0x913Cu, 0x9118u, 0xFDCu,
                                   0x9138u, 0x913Cu, 0x9118u, 0xFDCu};
        const IGU32 i = f.calls++;
        if (i >= 8u || !value) { f.wrongOrder = true; return false; }
        f.journal[i] = offset;
        f.initialValues[i] = *value;
        if (offset != expected[i]) f.wrongOrder = true;
        if (f.assign[i]) *value = f.values[i];
        return f.readable[i];
    }
    IGGtMcrObserveIo io() { return {this, &read}; }
};

static IGGtMcrObservePrerequisites readyObservation()
{
    return {0x8086u, 0x9A68u, true, true, true, 0x1000000ull, true, true};
}

static IGGtMcrObservation poisonObservation()
{
    IGGtMcrObservation out = {};
    out.verdict = IG_GTMCO_OK;
    out.vendorId = out.deviceId = 0x1234u;
    out.readCount = 99u; out.readableMask = 0xFFFFFFFFu;
    out.requiresGt = out.requiresRender = true;
    out.samplesStable = out.decodeValid = out.planValid = out.steeringApplied = true;
    out.decodeVerdict = out.planVerdict = IG_GTMCR_OK;
    out.topology = poisonTopology(); out.plan = poisonPlan();
    for (IGU32 sample = 0u; sample < 2u; ++sample)
        for (IGU32 field = 0u; field < 4u; ++field)
            out.reads[sample][field] = {0x1234ull, 64u, 0x12345678u, true};
    return out;
}

static void noObservationPlan(const IGGtMcrObservation &out)
{
    check("failed observation exposes no valid plan or applied steering", !out.decodeValid && !out.planValid && !out.steeringApplied);
    check("old topology cleared", sameTopology(out.topology, IGGtMcrTglTopology{}));
    check("old plan cleared", samePlan(out.plan, IGGtMcrDefaultPlan{}));
}

static void observationSuccess()
{
    std::printf("\n7. actual read-only observer journal, domain proof and planner result\n");
    ObserveFixture f;
    const IGGtMcrObserveIo io = f.io();
    const IGGtMcrObservePrerequisites p = readyObservation();
    IGGtMcrObservation out = poisonObservation();
    checkU32("stable capture succeeds", igGtMcrObserveTgl(&io, &p, &out), IG_GTMCO_OK);
    checkU32("result verdict matches", out.verdict, IG_GTMCO_OK);
    checkU32("exactly two complete four-register reads", f.calls, 8u);
    checkU32("read attempts reported", out.readCount, 8u);
    checkU32("readability mask reported", out.readableMask, 0xFFu);
    check("journal order is slice/DSS/L3/selector twice", !f.wrongOrder);
    const IGU32 offsets[4] = {0x9138u, 0x913Cu, 0x9118u, 0xFDCu};
    for (IGU32 i = 0u; i < 8u; ++i) {
        checkU32("callback uses exact source address", f.journal[i], offsets[i % 4u]);
        checkU32("each callback gets a fresh unavailable sentinel", f.initialValues[i], 0xFFFFFFFFu);
        const IGGtMcrReadFact &fact = out.reads[i / 4u][i % 4u];
        checkU32("raw result retained", fact.value, f.values[i]);
        checkU32("full dword captured", fact.widthBits, 32u);
        check("successful read marked readable", fact.readable);
        checkU32("domain derives from existing forcewake table", igGtwDomainForOffset(offsets[i % 4u]), i % 4u == 3u ? 0u : 2u);
    }
    check("source domain is GT, selector is always-on", out.requiresGt && !out.requiresRender);
    check("stable data decoded and planned", out.samplesStable && out.decodeValid && out.planValid);
    checkU32("real vendor retained", out.vendorId, 0x8086u);
    checkU32("real device retained", out.deviceId, 0x9A68u);
    checkU32("decode owner succeeded", out.decodeVerdict, IG_GTMCR_OK);
    checkU32("plan owner succeeded", out.planVerdict, IG_GTMCR_OK);
    checkU32("observer reports minimum DSS", out.topology.defaultSubslice, 1u);
    checkU32("observer reports L3 bank", out.topology.lowestL3Bank, 3u);
    check("L3 overlap does not override minimum DSS", out.topology.l3BankSteeringRequired);
    checkU32("planned selector matches pure owner", out.plan.writeValue, 0x81A1B2C3u);
    checkU32("plan mask is not a masked-register store", out.plan.clearMask, 0x7F000000u);
    check("observation never applies steering", !out.steeringApplied);
    checkU32("out-of-range observation field refused", igGtMcrObserveOffset(4u), 0xFFFFFFFFu);
    check("always-on domain needs neither hold", igGtMcrObserveDomainHeld(0u, false, false));
    check("GT needs GT hold", igGtMcrObserveDomainHeld(2u, true, false));
    check("render needs render hold", igGtMcrObserveDomainHeld(1u, false, true));
    check("GT not satisfied by render hold", !igGtMcrObserveDomainHeld(2u, false, true));
    check("render not satisfied by GT hold", !igGtMcrObserveDomainHeld(1u, true, false));
    check("enum MEDIA=3 is not a GT|render bitmask", !igGtMcrObserveDomainHeld(3u, true, true));
    check("out-of-table domain refused", !igGtMcrObserveDomainHeld(4u, true, true));
    check("unknown domain refused", !igGtMcrObserveDomainHeld(0xFFFFFFFFu, true, true));
}

static void observationPrerequisites()
{
    std::printf("\n8. missing startup prerequisites cause no I/O and fresh output\n");
    for (IGU32 which = 0u; which < 9u; ++which) {
        ObserveFixture f;
        const IGGtMcrObserveIo io = f.io();
        IGGtMcrObservePrerequisites p = readyObservation();
        IGU32 expected = IG_GTMCO_NOT_OWNED;
        switch (which) {
        case 0u: p.stageEnabled = false; break;
        case 1u: p.providerOwned = false; break;
        case 2u: p.barMapped = false; expected = IG_GTMCO_BAD_BAR; break;
        case 3u: p.barBytes = 0u; expected = IG_GTMCO_BAD_BAR; break;
        case 4u: p.barBytes = 0x913Full; expected = IG_GTMCO_BAD_BAR; break;
        case 5u: p.gtForcewakeHeld = false; expected = IG_GTMCO_WAKE_NOT_HELD; break;
        case 6u: p.renderForcewakeHeld = false; expected = IG_GTMCO_WAKE_NOT_HELD; break;
        case 7u: p.vendorId = 0x10DEu; expected = IG_GTMCO_UNSUPPORTED_DEVICE; break;
        default: p.deviceId = 0x9A49u; expected = IG_GTMCO_UNSUPPORTED_DEVICE; break;
        }
        IGGtMcrObservation out = poisonObservation();
        checkU32("prerequisite refusal", igGtMcrObserveTgl(&io, &p, &out), expected);
        checkU32("no read callback before all gates pass", f.calls, 0u);
        checkU32("no read attempts claimed", out.readCount, 0u);
        checkU32("no readability claimed", out.readableMask, 0u);
        checkU32("provided vendor is not fabricated", out.vendorId, p.vendorId);
        checkU32("provided device is not fabricated", out.deviceId, p.deviceId);
        check("no old stability survives refusal", !out.samplesStable);
        checkU32("decode not attempted", out.decodeVerdict, IG_GTMCR_NOT_ATTEMPTED);
        checkU32("plan not attempted", out.planVerdict, IG_GTMCR_NOT_ATTEMPTED);
        noObservationPlan(out);
        bool unavailable = true;
        for (IGU32 sample = 0u; sample < 2u; ++sample)
            for (IGU32 field = 0u; field < 4u; ++field)
                unavailable = unavailable && !out.reads[sample][field].readable && out.reads[sample][field].value == 0xFFFFFFFFu;
        check("unattempted raw values cannot look like old observations", unavailable);
    }
    ObserveFixture f;
    IGGtMcrObserveIo io = f.io();
    IGGtMcrObservePrerequisites p = readyObservation();
    IGGtMcrObservation out = poisonObservation();
    checkU32("null output refused", igGtMcrObserveTgl(&io, &p, nullptr), IG_GTMCO_BAD_IO);
    checkU32("null prerequisites refused", igGtMcrObserveTgl(&io, nullptr, &out), IG_GTMCO_BAD_PREREQUISITES);
    noObservationPlan(out);
    checkU32("null IO refused", igGtMcrObserveTgl(nullptr, &p, &out), IG_GTMCO_BAD_IO);
    io.context = nullptr;
    checkU32("null callback context refused", igGtMcrObserveTgl(&io, &p, &out), IG_GTMCO_BAD_IO);
    io = f.io(); io.read32 = nullptr;
    checkU32("missing read callback refused", igGtMcrObserveTgl(&io, &p, &out), IG_GTMCO_BAD_IO);
    checkU32("all IO refusals preceded callbacks", f.calls, 0u);
    noObservationPlan(out);
    io = f.io(); p.barBytes = 0x9140ull;
    checkU32("exact-fit BAR extent accepted", igGtMcrObserveTgl(&io, &p, &out), IG_GTMCO_OK);
    checkU32("successful retry starts a fresh count", out.readCount, 8u);
}

static void observationReadFailures()
{
    std::printf("\n9. failed/all-ones/missing callback outputs cannot become readable facts\n");
    for (IGU32 i = 0u; i < 8u; ++i) {
        for (IGU32 kind = 0u; kind < 3u; ++kind) {
            ObserveFixture f;
            if (kind == 0u) f.readable[i] = false;
            if (kind == 1u) f.values[i] = 0xFFFFFFFFu;
            if (kind == 2u) f.assign[i] = false;
            const IGGtMcrObserveIo io = f.io();
            const IGGtMcrObservePrerequisites p = readyObservation();
            IGGtMcrObservation out = poisonObservation();
            checkU32("read failure is explicit", igGtMcrObserveTgl(&io, &p, &out), IG_GTMCO_READ_FAILED);
            checkU32("bounded diagnostic capture still completes", f.calls, 8u);
            check("failure does not change read order", !f.wrongOrder);
            checkU32("exact readability bit withheld", out.readableMask, 0xFFu & ~(1u << i));
            check("failed word marked unreadable", !out.reads[i / 4u][i % 4u].readable);
            checkU32("raw callback result retained honestly", out.reads[i / 4u][i % 4u].value,
                     kind == 0u ? f.values[i] : 0xFFFFFFFFu);
            check("incomplete data never called stable", !out.samplesStable);
            checkU32("incomplete capture not decoded", out.decodeVerdict, IG_GTMCR_NOT_ATTEMPTED);
            checkU32("incomplete capture not planned", out.planVerdict, IG_GTMCR_NOT_ATTEMPTED);
            noObservationPlan(out);
        }
    }
}

static void observationStabilityAndRefusal()
{
    std::printf("\n10. transition detection and stable-but-invalid topology remain distinct\n");
    for (IGU32 field = 0u; field < 4u; ++field) {
        ObserveFixture f;
        f.values[field + 4u] ^= 1u;
        const IGGtMcrObserveIo io = f.io();
        const IGGtMcrObservePrerequisites p = readyObservation();
        IGGtMcrObservation out = poisonObservation();
        checkU32("changed snapshot refuses planning", igGtMcrObserveTgl(&io, &p, &out), IG_GTMCO_UNSTABLE);
        checkU32("both raw samples retained", out.reads[1][field].value, f.values[field + 4u]);
        checkU32("all changed samples really were readable", out.readableMask, 0xFFu);
        check("transition not called stable", !out.samplesStable);
        checkU32("transitional plan not attempted", out.planVerdict, IG_GTMCR_NOT_ATTEMPTED);
        noObservationPlan(out);
    }
    ObserveFixture unrelated;
    unrelated.values[7] ^= 0x80000000u; // even a multicast-bit change invalidates the snapshot
    const IGGtMcrObserveIo unrelatedIo = unrelated.io();
    const IGGtMcrObservePrerequisites p = readyObservation();
    IGGtMcrObservation out = {};
    checkU32("unrelated selector changes still invalidate stability", igGtMcrObserveTgl(&unrelatedIo, &p, &out), IG_GTMCO_UNSTABLE);
    for (IGU32 field = 0u; field < 3u; ++field) {
        ObserveFixture f;
        f.values[field] = f.values[field + 4u] = field == 2u ? 0xFu : 0u;
        const IGGtMcrObserveIo io = f.io();
        const IGU32 expected = field == 0u ? IG_GTMCR_BAD_SLICE : field == 1u ? IG_GTMCR_NO_DSS : IG_GTMCR_NO_L3_BANKS;
        out = poisonObservation();
        checkU32("stable invalid topology refused", igGtMcrObserveTgl(&io, &p, &out), IG_GTMCO_PLAN_REFUSED);
        check("invalid topology can still be a stable observation", out.samplesStable);
        checkU32("decode refusal comes from existing owner", out.decodeVerdict, expected);
        checkU32("plan refusal comes from existing owner", out.planVerdict, expected);
        noObservationPlan(out);
    }
    for (IGU32 v = 0u; v <= 12u; ++v) {
        check("only a completed observation succeeds", igGtMcrObserveSucceeded(v) == (v == 1u));
        check("observation verdict names cover the family",
              (std::strcmp(igGtMcrObserveVerdictName(v), "unknown-mcr-observation-verdict") != 0) == (v < 12u));
    }
}

int main()
{
    lowestEnabledDss(); l3PolarityAndOverlap(); exactMasksAndPreservation();
    metadataRefusals(); emptyAndUnsupportedTopology(); planOnlyAndVerdicts();
    observationSuccess(); observationPrerequisites(); observationReadFailures(); observationStabilityAndRefusal();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
