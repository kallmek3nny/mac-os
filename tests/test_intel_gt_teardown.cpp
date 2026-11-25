//
//  test_intel_gt_teardown.cpp
//  Host-side suite over phase0-kext/IntelGtTeardown.hpp -- the release,
//  quarantine and sleep policy for the opt-in BCS0 bring-up (t-5110bd).
//
//  WHY THIS FILE EXISTS
//  --------------------
//  INTEL-GT-BRINGUP.md:41: after the first submission DMA, forcewake and the
//  service stay retained until reboot, and sleep/wake or unload is unsafe.
//  IntelGtTeardown.hpp states the one condition under which a submitted engine
//  may be released and refuses everything else. IntelGtBringup.cpp includes
//  it and calls it from stop() and setPowerState(); this suite is the only
//  thing that runs it off the target.
//
//  The dangerous direction is a verdict that RELEASES, or ALLOWS SLEEP, when it
//  should refuse. A wrong refusal costs a reboot. A wrong release frees pages
//  that an engine never proven stopped may still be walking.
//
//  PROPERTIES
//  ----------
//    1. Each verdict family and the step names are total below their own
//       _LIMIT and pairwise distinct, and the _LIMIT value itself reads as
//       unknown, so a family that grows reddens on the commit that grows it.
//    2. The offsets and bits by value, and the STOP_RING request word: a
//       masked write whose mask half equals its value half, MODE_IDLE in
//       neither half.
//    3. igGtTeardownPrecheck() refusal ORDER, arm by arm.
//    4. igGtTeardownPrecheck() over all 256 flag states: restore uncertainty
//       wins over everything, each of the two non-quarantine verdicts is
//       reached by exactly one flag shape, and forcewakeHeld / dmaHeld never
//       move it (they are the sleep verdict's business).
//    5. igGtTeardownIdleVerdict() refusal ORDER, arm by arm: the all-ones
//       refusal ahead of the bit tests (an all-ones MI_MODE has both bits
//       set), a timed-out wait refused even when HEAD equals TAIL, and the
//       per-register HEAD_ADDR / TAIL_ADDR masks.
//    6. igGtTeardownMayRelease() over the whole (pre, idle) grid including both
//       _LIMIT values: true on exactly the pairs it names.
//    7. The stop and release step lists: exact contents by INDEX, END after
//       the count, the two lists partition the step ids, and the release
//       order's stated dependencies one pair at a time.
//    8. igGtTeardownSleepVerdict() refusal ORDER, and over all 256 flag states:
//       exactly one state may sleep, that state is also a direct release, and
//       every state that must stop the ring refuses sleep as submitted.
//    9. Fail closed: a value-initialised state, sample or verdict pair refuses.
//   10. Negative controls: five plausible wrong versions of the subject, each
//       paired with an input from the tables above that separates it from the
//       real function, and the wrong answer it gives there. All five are wrong
//       in the release / sleep direction. An input set that never separates a
//       wrong implementation from the right one is a set that cannot fail.
//
//  NOT COVERED
//  -----------
//  The shell. IntelGtBringup.cpp calls these functions from stop() and
//  setPowerState() (step 3 of t-5110bd); this suite exercises only the
//  header, not those call sites or the MMIO they drive.
//
#include <cstdio>
#include <cstring>

#include "../phase0-kext/IntelGtTeardown.hpp"

#define COUNT_OF(a) ((IGU32)(sizeof(a) / sizeof((a)[0])))

static int gChecks = 0;
static int gFailures = 0;

static void checkTrue(const char *label, bool condition)
{
    gChecks++;
    if (!condition) {
        gFailures++;
        std::printf("  FAIL  %s\n", label);
    }
}

static void checkU32(const char *label, IGU32 got, IGU32 want)
{
    gChecks++;
    if (got != want) {
        gFailures++;
        std::printf("  FAIL  %s: got 0x%08X want 0x%08X\n",
                    label, (unsigned)got, (unsigned)want);
    }
}

static bool sameName(const char *a, const char *b)
{
    return a != 0 && b != 0 && std::strcmp(a, b) == 0;
}

// One bit per IGGtTeardownState field, in declaration order, so flag word 0 is
// the value-initialised struct and the walks below visit every state once.
static const IGU32 kClaimed   = 0x01u;
static const IGU32 kSubmitted = 0x02u;
static const IGU32 kPending   = 0x04u;
static const IGU32 kRetired   = 0x08u;
static const IGU32 kHang      = 0x10u;
static const IGU32 kRestore   = 0x20u;
static const IGU32 kWake      = 0x40u;
static const IGU32 kDma       = 0x80u;
static const IGU32 kStates    = 0x100u;

static bool has(IGU32 flags, IGU32 bit)
{
    return (flags & bit) != 0;
}

static IGGtTeardownState makeState(IGU32 flags)
{
    IGGtTeardownState s;
    s.engineClaimed     = has(flags, kClaimed);
    s.submitted         = has(flags, kSubmitted);
    s.submissionPending = has(flags, kPending);
    s.retired           = has(flags, kRetired);
    s.hangObserved      = has(flags, kHang);
    s.restoreUncertain  = has(flags, kRestore);
    s.forcewakeHeld     = has(flags, kWake);
    s.dmaHeld           = has(flags, kDma);
    s.resetQuiesced     = false;
    return s;
}

static IGGtTeardownIdleSample makeSample(bool idleWaitOk, IGU32 miMode,
                                         IGU32 ringHead, IGU32 ringTail)
{
    IGGtTeardownIdleSample s;
    s.idleWaitOk = idleWaitOk;
    s.miMode     = miMode;
    s.ringHead   = ringHead;
    s.ringTail   = ringTail;
    return s;
}

static const IGU32 kStopBit = IG_GTTD_STOP_RING_BIT_I915_0x100;
static const IGU32 kIdleBit = IG_GTTD_MODE_IDLE_BIT_I915_0x200;
static const IGU32 kStopped = kStopBit | kIdleBit;
static const IGU32 kOnes    = IG_GTTD_ALL_ONES_READ;
static const IGU32 kHeadMask = IG_GTTD_HEAD_ADDR_MASK_I915_0x1FFFFC;
static const IGU32 kTailMask = IG_GTTD_TAIL_ADDR_MASK_I915_0x1FFFF8;

struct FlagCase {
    const char *label;
    IGU32 flags;
    IGU32 want;
};

// ---------------------------------------------------------------------------
// Property 1 -- every family is total below its own limit
// ---------------------------------------------------------------------------
typedef const char *(*NameFn)(IGU32);

static void checkNameFamily(const char *family, NameFn name, IGU32 limit,
                            const char *unknown)
{
    char label[192];
    for (IGU32 v = 0; v < limit; v++) {
        const char *n = name(v);
        std::snprintf(label, sizeof label, "%s %u has a non-empty name",
                      family, (unsigned)v);
        checkTrue(label, n != 0 && n[0] != '\0');
        std::snprintf(label, sizeof label, "%s %u is not named unknown",
                      family, (unsigned)v);
        checkTrue(label, !sameName(n, unknown));
        for (IGU32 w = 0; w < v; w++) {
            std::snprintf(label, sizeof label, "%s %u and %u have distinct names",
                          family, (unsigned)w, (unsigned)v);
            checkTrue(label, !sameName(n, name(w)));
        }
    }
    std::snprintf(label, sizeof label, "%s _LIMIT %u is named unknown",
                  family, (unsigned)limit);
    checkTrue(label, sameName(name(limit), unknown));
    std::snprintf(label, sizeof label, "%s 0xFFFFFFFF is named unknown", family);
    checkTrue(label, sameName(name(0xFFFFFFFFu), unknown));
}

static void testVerdictNames(void)
{
    std::printf("testVerdictNames\n");
    checkNameFamily("pre-check verdict", igGtTeardownPreVerdictName,
                    IG_GTTD_PRE_LIMIT, "unknown teardown pre-check verdict");
    checkNameFamily("idle verdict", igGtTeardownIdleVerdictName,
                    IG_GTTD_IDLE_LIMIT, "unknown teardown idle verdict");
    checkNameFamily("sleep verdict", igGtTeardownSleepVerdictName,
                    IG_GTTD_SLEEP_LIMIT, "unknown teardown sleep verdict");
    checkNameFamily("step", igGtTeardownStepName,
                    IG_GTTD_STEP_LIMIT, "unknown teardown step");
}

// ---------------------------------------------------------------------------
// Property 2 -- constants by value, and the one register write
// ---------------------------------------------------------------------------
static void testConstants(void)
{
    std::printf("testConstants\n");
    checkU32("RING_TAIL offset", IG_GTTD_RING_TAIL_OFFSET_I915_0x30, 0x30u);
    checkU32("RING_HEAD offset", IG_GTTD_RING_HEAD_OFFSET_I915_0x34, 0x34u);
    checkU32("RING_MI_MODE offset", IG_GTTD_RING_MI_MODE_OFFSET_I915_0x9C, 0x9Cu);
    checkU32("TAIL_ADDR mask", kTailMask, 0x001FFFF8u);
    checkU32("HEAD_ADDR mask", kHeadMask, 0x001FFFFCu);
    checkU32("MODE_IDLE is bit 9", kIdleBit, 1u << 9);
    checkU32("STOP_RING is bit 8", kStopBit, 1u << 8);
    checkU32("masked-write shift", IG_GTTD_MASK_SHIFT_I915_16, 16u);
    checkU32("all-ones read", kOnes, 0xFFFFFFFFu);
    checkU32("idle poll budget is 100 polls of 1 ms", IG_GTTD_IDLE_POLLS_POLICY_100, 100u);

    // TAIL is qword aligned and HEAD dword aligned, so bit 2 is the one
    // address bit the two masks disagree on. testIdleOrder and the swapped-mask
    // control below separate a transposed pair exactly there.
    checkU32("HEAD_ADDR keeps exactly bit 2 that TAIL_ADDR drops",
             kHeadMask & ~kTailMask, 0x4u);
    checkU32("TAIL_ADDR is a subset of HEAD_ADDR", kTailMask & ~kHeadMask, 0u);

    const IGU32 word = igGtTeardownStopRingWord();
    checkU32("STOP_RING request word", word, 0x01000100u);
    checkU32("request word: mask half equals value half", word >> 16, word & 0xFFFFu);
    checkU32("request word: the value half is STOP_RING alone", word & 0xFFFFu, kStopBit);
    checkU32("request word: hardware-owned MODE_IDLE is in neither half",
             word & ((kIdleBit << 16) | kIdleBit), 0u);
}

// ---------------------------------------------------------------------------
// Property 3 -- pre-check refusal order, arm by arm
// ---------------------------------------------------------------------------
static const FlagCase kPrecheckOrder[] = {
    { "submitted, claimed, retired, resources held: stop and sample",
      kClaimed | kSubmitted | kRetired | kWake | kDma, IG_GTTD_PRE_STOP_AND_SAMPLE },
    { "never submitted, retired: release directly",
      kRetired, IG_GTTD_PRE_RELEASE_UNSUBMITTED },
    { "never submitted, claimed, resources held: release directly",
      kClaimed | kRetired | kWake | kDma, IG_GTTD_PRE_RELEASE_UNSUBMITTED },
    { "restore uncertain beats a clean submitted state",
      kClaimed | kSubmitted | kRetired | kRestore, IG_GTTD_PRE_QUARANTINE_RESTORE },
    { "restore uncertain beats a clean unsubmitted state",
      kRetired | kRestore, IG_GTTD_PRE_QUARANTINE_RESTORE },
    { "restore uncertain beats hang and pending",
      kClaimed | kSubmitted | kPending | kHang | kRestore, IG_GTTD_PRE_QUARANTINE_RESTORE },
    { "never submitted but pending is inconsistent",
      kRetired | kPending, IG_GTTD_PRE_QUARANTINE_INCONSISTENT },
    { "never submitted but not retired is inconsistent",
      0u, IG_GTTD_PRE_QUARANTINE_INCONSISTENT },
    { "never submitted but hung is inconsistent, not a hang",
      kRetired | kHang, IG_GTTD_PRE_QUARANTINE_INCONSISTENT },
    { "submitted without a claimed engine is inconsistent",
      kSubmitted | kRetired, IG_GTTD_PRE_QUARANTINE_INCONSISTENT },
    { "an unclaimed engine beats a hang",
      kSubmitted | kRetired | kHang, IG_GTTD_PRE_QUARANTINE_INCONSISTENT },
    { "an unclaimed engine beats pending",
      kSubmitted | kPending, IG_GTTD_PRE_QUARANTINE_INCONSISTENT },
    { "a hang after a retirement is still a hang",
      kClaimed | kSubmitted | kRetired | kHang, IG_GTTD_PRE_QUARANTINE_HANG },
    { "a hang beats pending",
      kClaimed | kSubmitted | kPending | kHang, IG_GTTD_PRE_QUARANTINE_HANG },
    { "pending after a retirement is not retired",
      kClaimed | kSubmitted | kRetired | kPending, IG_GTTD_PRE_QUARANTINE_PENDING },
    { "never retired is pending",
      kClaimed | kSubmitted, IG_GTTD_PRE_QUARANTINE_PENDING },
};

static void testPrecheckOrder(void)
{
    std::printf("testPrecheckOrder\n");
    checkU32("null state", igGtTeardownPrecheck(0), IG_GTTD_PRE_NULL_STATE);
    for (IGU32 i = 0; i < COUNT_OF(kPrecheckOrder); i++) {
        const IGGtTeardownState s = makeState(kPrecheckOrder[i].flags);
        checkU32(kPrecheckOrder[i].label, igGtTeardownPrecheck(&s), kPrecheckOrder[i].want);
    }
}

// ---------------------------------------------------------------------------
// Property 4 -- pre-check over every flag state
// ---------------------------------------------------------------------------
static void testPrecheckWalk(void)
{
    std::printf("testPrecheckWalk\n");
    char label[192];
    IGU32 direct = 0;
    IGU32 stop = 0;
    for (IGU32 f = 0; f < kStates; f++) {
        const IGGtTeardownState s = makeState(f);
        const IGGtTeardownState bare = makeState(f & ~(kWake | kDma));
        const IGU32 v = igGtTeardownPrecheck(&s);

        std::snprintf(label, sizeof label, "pre 0x%02X is a non-null verdict below the limit",
                      (unsigned)f);
        checkTrue(label, v != IG_GTTD_PRE_NOT_ATTEMPTED && v != IG_GTTD_PRE_NULL_STATE &&
                         v < IG_GTTD_PRE_LIMIT);

        std::snprintf(label, sizeof label, "pre 0x%02X ignores forcewakeHeld and dmaHeld",
                      (unsigned)f);
        checkU32(label, v, igGtTeardownPrecheck(&bare));

        if (has(f, kRestore)) {
            std::snprintf(label, sizeof label, "pre 0x%02X: restore uncertainty wins",
                          (unsigned)f);
            checkU32(label, v, IG_GTTD_PRE_QUARANTINE_RESTORE);
        }

        const bool wantDirect = !has(f, kRestore) && !has(f, kSubmitted) &&
                                !has(f, kPending) && has(f, kRetired) && !has(f, kHang);
        std::snprintf(label, sizeof label,
                      "pre 0x%02X: direct release iff clean and never submitted", (unsigned)f);
        checkTrue(label, (v == IG_GTTD_PRE_RELEASE_UNSUBMITTED) == wantDirect);

        const bool wantStop = !has(f, kRestore) && has(f, kSubmitted) && has(f, kClaimed) &&
                              !has(f, kPending) && has(f, kRetired) && !has(f, kHang);
        std::snprintf(label, sizeof label,
                      "pre 0x%02X: stop and sample iff claimed, submitted, retired, clean",
                      (unsigned)f);
        checkTrue(label, (v == IG_GTTD_PRE_STOP_AND_SAMPLE) == wantStop);

        if (v == IG_GTTD_PRE_RELEASE_UNSUBMITTED) direct++;
        if (v == IG_GTTD_PRE_STOP_AND_SAMPLE) stop++;
    }
    // Free fields: a direct release ignores engineClaimed (a claim with no
    // submission restores the registers it changed), forcewakeHeld and dmaHeld.
    checkU32("direct release is reached by 8 states (claimed, forcewake, DMA free)", direct, 8u);
    checkU32("stop and sample is reached by 4 states (forcewake, DMA free)", stop, 4u);
}

// ---------------------------------------------------------------------------
// Property 5 -- idle verdict refusal order, arm by arm
// ---------------------------------------------------------------------------
struct IdleCase {
    const char *label;
    bool idleWaitOk;
    IGU32 miMode;
    IGU32 ringHead;
    IGU32 ringTail;
    IGU32 want;
};

static const IdleCase kIdleOrder[] = {
    { "stopped, idle, HEAD == TAIL: proven",
      true,  kStopped, 0x1000u, 0x1000u, IG_GTTD_IDLE_PROVEN },
    { "proven at ring offset zero",
      true,  kStopped, 0u, 0u, IG_GTTD_IDLE_PROVEN },
    // All-ones first: an all-ones MI_MODE has both bits set, and a device that
    // reads all-ones also ends the MODE_IDLE poll on its first read.
    { "all-ones MI_MODE is device gone, not proven",
      true,  kOnes, 0x1000u, 0x1000u, IG_GTTD_IDLE_DEVICE_GONE },
    { "all-ones RING_HEAD is device gone",
      true,  kStopped, kOnes, 0x1000u, IG_GTTD_IDLE_DEVICE_GONE },
    { "all-ones RING_TAIL is device gone",
      true,  kStopped, 0x1000u, kOnes, IG_GTTD_IDLE_DEVICE_GONE },
    { "all three all-ones is device gone",
      true,  kOnes, kOnes, kOnes, IG_GTTD_IDLE_DEVICE_GONE },
    { "device gone beats a timed-out wait",
      false, kOnes, 0x1000u, 0x1000u, IG_GTTD_IDLE_DEVICE_GONE },
    // Stricter than i915: no reset follows, so HEAD == TAIL does not rescue a
    // timed-out wait.
    { "timed-out wait with HEAD == TAIL is still a timeout",
      false, kStopped, 0x1000u, 0x1000u, IG_GTTD_IDLE_WAIT_TIMEOUT },
    { "timeout beats STOP_RING missing",
      false, kIdleBit, 0x1000u, 0x1000u, IG_GTTD_IDLE_WAIT_TIMEOUT },
    { "timeout beats a non-empty ring",
      false, kStopped, 0x1000u, 0x2000u, IG_GTTD_IDLE_WAIT_TIMEOUT },
    { "MODE_IDLE without STOP_RING is not latched",
      true,  kIdleBit, 0x1000u, 0x1000u, IG_GTTD_IDLE_STOP_NOT_LATCHED },
    { "neither bit: not latched beats not idle",
      true,  0u, 0x1000u, 0x1000u, IG_GTTD_IDLE_STOP_NOT_LATCHED },
    { "not latched beats a non-empty ring",
      true,  kIdleBit, 0x1000u, 0x2000u, IG_GTTD_IDLE_STOP_NOT_LATCHED },
    { "STOP_RING without MODE_IDLE is not idle",
      true,  kStopBit, 0x1000u, 0x1000u, IG_GTTD_IDLE_NOT_IDLE },
    { "not idle beats a non-empty ring",
      true,  kStopBit, 0x1000u, 0x2000u, IG_GTTD_IDLE_NOT_IDLE },
    { "HEAD behind TAIL is not empty",
      true,  kStopped, 0x1000u, 0x2000u, IG_GTTD_IDLE_RING_NOT_EMPTY },
    { "HEAD bit 20 is inside HEAD_ADDR",
      true,  kStopped, 0x101000u, 0x1000u, IG_GTTD_IDLE_RING_NOT_EMPTY },
    { "TAIL bit 20 is inside TAIL_ADDR",
      true,  kStopped, 0x1000u, 0x101000u, IG_GTTD_IDLE_RING_NOT_EMPTY },
    { "HEAD bit 2 is inside HEAD_ADDR",
      true,  kStopped, 0x1004u, 0x1000u, IG_GTTD_IDLE_RING_NOT_EMPTY },
    { "TAIL bit 2 is outside TAIL_ADDR",
      true,  kStopped, 0x1000u, 0x1004u, IG_GTTD_IDLE_PROVEN },
    { "HEAD bits 1:0 are outside HEAD_ADDR",
      true,  kStopped, 0x1003u, 0x1000u, IG_GTTD_IDLE_PROVEN },
    { "TAIL bits 1:0 are outside TAIL_ADDR",
      true,  kStopped, 0x1000u, 0x1003u, IG_GTTD_IDLE_PROVEN },
    { "HEAD wrap count, bits 31:21, is outside HEAD_ADDR",
      true,  kStopped, 0xFFE01000u, 0x1000u, IG_GTTD_IDLE_PROVEN },
    { "TAIL bits 31:21 are outside TAIL_ADDR",
      true,  kStopped, 0x1000u, 0xFFE01000u, IG_GTTD_IDLE_PROVEN },
};

static void testIdleOrder(void)
{
    std::printf("testIdleOrder\n");
    checkU32("null sample", igGtTeardownIdleVerdict(0), IG_GTTD_IDLE_NULL_SAMPLE);
    for (IGU32 i = 0; i < COUNT_OF(kIdleOrder); i++) {
        const IdleCase &c = kIdleOrder[i];
        const IGGtTeardownIdleSample s = makeSample(c.idleWaitOk, c.miMode, c.ringHead, c.ringTail);
        checkU32(c.label, igGtTeardownIdleVerdict(&s), c.want);
    }
}

// ---------------------------------------------------------------------------
// Property 6 -- the release predicate over the whole verdict grid
// ---------------------------------------------------------------------------
static void testMayReleaseGrid(void)
{
    std::printf("testMayReleaseGrid\n");
    char label[192];
    IGU32 releases = 0;
    for (IGU32 p = 0; p <= IG_GTTD_PRE_LIMIT; p++) {
        for (IGU32 i = 0; i <= IG_GTTD_IDLE_LIMIT; i++) {
            const bool want = p == IG_GTTD_PRE_RELEASE_UNSUBMITTED ||
                              (p == IG_GTTD_PRE_STOP_AND_SAMPLE && i == IG_GTTD_IDLE_PROVEN);
            const bool got = igGtTeardownMayRelease(p, i);
            std::snprintf(label, sizeof label, "mayRelease(pre %u, idle %u) is %s",
                          (unsigned)p, (unsigned)i, want ? "true" : "false");
            checkTrue(label, got == want);
            if (got) releases++;
        }
    }
    // A direct release never samples the idle verdict, so it holds for every
    // idle value; a submitted engine releases on exactly one.
    checkU32("mayRelease is true on exactly (IDLE_LIMIT + 1) + 1 grid pairs",
             releases, (IG_GTTD_IDLE_LIMIT + 1u) + 1u);
    checkTrue("an out-of-range pre-check never releases",
              !igGtTeardownMayRelease(0xFFFFFFFFu, IG_GTTD_IDLE_PROVEN));
    checkTrue("an out-of-range idle verdict never releases a submitted engine",
              !igGtTeardownMayRelease(IG_GTTD_PRE_STOP_AND_SAMPLE, 0xFFFFFFFFu));
}

// ---------------------------------------------------------------------------
// Property 7 -- the two step lists
// ---------------------------------------------------------------------------
static const IGU32 kStopOrder[] = {
    IG_GTTD_STEP_REQUEST_STOP_RING,
    IG_GTTD_STEP_WAIT_MODE_IDLE,
    IG_GTTD_STEP_POSTING_READ_MI_MODE,
    IG_GTTD_STEP_SAMPLE_HEAD_TAIL,
};

static const IGU32 kReleaseOrder[] = {
    IG_GTTD_STEP_RESTORE_IRQ_MASKS,
    IG_GTTD_STEP_RESTORE_ENGINE_REGS,
    IG_GTTD_STEP_RELEASE_SCANOUT_PD,
    IG_GTTD_STEP_RELEASE_SURFACE_PPGTT,
    IG_GTTD_STEP_RESTORE_GGTT,
    IG_GTTD_STEP_RELEASE_DMA,
    IG_GTTD_STEP_RESTORE_PCI_COMMAND,
    IG_GTTD_STEP_RELEASE_FORCEWAKE,
    IG_GTTD_STEP_UNMAP_BAR,
    IG_GTTD_STEP_CLOSE_PCI,
};

struct StepBefore {
    const char *why;
    IGU32 first;
    IGU32 second;
};

// The dependencies the header's release-order comment states, one pair each,
// so a reorder names the dependency it broke rather than only an index.
static const StepBefore kReleaseBefore[] = {
    { "engine registers before forcewake: those stores need the GT awake",
      IG_GTTD_STEP_RESTORE_ENGINE_REGS, IG_GTTD_STEP_RELEASE_FORCEWAKE },
    { "engine registers before the BAR unmap",
      IG_GTTD_STEP_RESTORE_ENGINE_REGS, IG_GTTD_STEP_UNMAP_BAR },
    { "engine registers before the DMA: HWS and the CSB pointer stop naming the pool",
      IG_GTTD_STEP_RESTORE_ENGINE_REGS, IG_GTTD_STEP_RELEASE_DMA },
    { "scanout PD entries before the DMA that maps the root",
      IG_GTTD_STEP_RELEASE_SCANOUT_PD, IG_GTTD_STEP_RELEASE_DMA },
    { "surface PPGTT leaves before the DMA that maps the root",
      IG_GTTD_STEP_RELEASE_SURFACE_PPGTT, IG_GTTD_STEP_RELEASE_DMA },
    { "GGTT PTEs before the DMA they point at",
      IG_GTTD_STEP_RESTORE_GGTT, IG_GTTD_STEP_RELEASE_DMA },
    { "GGTT PTEs before forcewake: the last GGTT store",
      IG_GTTD_STEP_RESTORE_GGTT, IG_GTTD_STEP_RELEASE_FORCEWAKE },
    { "DMA before the PCI command word",
      IG_GTTD_STEP_RELEASE_DMA, IG_GTTD_STEP_RESTORE_PCI_COMMAND },
    { "forcewake before the BAR unmap: its release is an MMIO store",
      IG_GTTD_STEP_RELEASE_FORCEWAKE, IG_GTTD_STEP_UNMAP_BAR },
    { "BAR unmap before the PCI close",
      IG_GTTD_STEP_UNMAP_BAR, IG_GTTD_STEP_CLOSE_PCI },
};

static IGU32 releaseIndexOf(IGU32 step)
{
    for (IGU32 i = 0; i < IG_GTTD_RELEASE_STEP_COUNT; i++) {
        if (igGtTeardownReleaseStep(i) == step) return i;
    }
    return 0xFFFFFFFFu;
}

static void testStepLists(void)
{
    std::printf("testStepLists\n");
    char label[192];
    IGU32 seen[IG_GTTD_STEP_LIMIT];
    std::memset(seen, 0, sizeof seen);

    checkU32("stop table length is IG_GTTD_STOP_STEP_COUNT",
             COUNT_OF(kStopOrder), IG_GTTD_STOP_STEP_COUNT);
    checkU32("release table length is IG_GTTD_RELEASE_STEP_COUNT",
             COUNT_OF(kReleaseOrder), IG_GTTD_RELEASE_STEP_COUNT);
    checkU32("the two lists together name every step id",
             IG_GTTD_STOP_STEP_COUNT + IG_GTTD_RELEASE_STEP_COUNT, IG_GTTD_STEP_LIMIT - 1u);

    for (IGU32 i = 0; i < COUNT_OF(kStopOrder); i++) {
        const IGU32 st = igGtTeardownStopStep(i);
        std::snprintf(label, sizeof label, "stop step %u is %s",
                      (unsigned)i, igGtTeardownStepName(kStopOrder[i]));
        checkU32(label, st, kStopOrder[i]);
        std::snprintf(label, sizeof label, "stop step %u is a stop-phase id", (unsigned)i);
        checkTrue(label, st >= IG_GTTD_STEP_REQUEST_STOP_RING &&
                         st < IG_GTTD_STEP_RESTORE_IRQ_MASKS);
        if (st < IG_GTTD_STEP_LIMIT) seen[st]++;
    }
    checkU32("stop list ends at its count",
             igGtTeardownStopStep(IG_GTTD_STOP_STEP_COUNT), IG_GTTD_STEP_END);
    checkU32("stop list stays ended past its count",
             igGtTeardownStopStep(IG_GTTD_STOP_STEP_COUNT + 1u), IG_GTTD_STEP_END);
    checkU32("stop list is ended at 0xFFFFFFFF",
             igGtTeardownStopStep(0xFFFFFFFFu), IG_GTTD_STEP_END);

    for (IGU32 i = 0; i < COUNT_OF(kReleaseOrder); i++) {
        const IGU32 st = igGtTeardownReleaseStep(i);
        std::snprintf(label, sizeof label, "release step %u is %s",
                      (unsigned)i, igGtTeardownStepName(kReleaseOrder[i]));
        checkU32(label, st, kReleaseOrder[i]);
        std::snprintf(label, sizeof label, "release step %u is a release-phase id", (unsigned)i);
        checkTrue(label, st >= IG_GTTD_STEP_RESTORE_IRQ_MASKS && st < IG_GTTD_STEP_LIMIT);
        if (st < IG_GTTD_STEP_LIMIT) seen[st]++;
    }
    checkU32("release list ends at its count",
             igGtTeardownReleaseStep(IG_GTTD_RELEASE_STEP_COUNT), IG_GTTD_STEP_END);
    checkU32("release list stays ended past its count",
             igGtTeardownReleaseStep(IG_GTTD_RELEASE_STEP_COUNT + 1u), IG_GTTD_STEP_END);
    checkU32("release list is ended at 0xFFFFFFFF",
             igGtTeardownReleaseStep(0xFFFFFFFFu), IG_GTTD_STEP_END);

    checkU32("END is in neither list", seen[IG_GTTD_STEP_END], 0u);
    for (IGU32 st = 1u; st < IG_GTTD_STEP_LIMIT; st++) {
        std::snprintf(label, sizeof label, "step %u (%s) is listed exactly once",
                      (unsigned)st, igGtTeardownStepName(st));
        checkU32(label, seen[st], 1u);
    }

    for (IGU32 i = 0; i < COUNT_OF(kReleaseBefore); i++) {
        const IGU32 a = releaseIndexOf(kReleaseBefore[i].first);
        const IGU32 b = releaseIndexOf(kReleaseBefore[i].second);
        checkTrue(kReleaseBefore[i].why, a != 0xFFFFFFFFu && b != 0xFFFFFFFFu && a < b);
    }
}

// ---------------------------------------------------------------------------
// Property 8 -- sleep refusal order, and the sleep verdict over every state
// ---------------------------------------------------------------------------
static const FlagCase kSleepOrder[] = {
    { "nothing held: sleep allowed",
      kRetired, IG_GTTD_SLEEP_ALLOW },
    { "restore uncertain: quarantined",
      kRetired | kRestore, IG_GTTD_SLEEP_REFUSE_QUARANTINED },
    { "hang observed: quarantined",
      kRetired | kHang, IG_GTTD_SLEEP_REFUSE_QUARANTINED },
    { "quarantine beats submitted",
      kClaimed | kSubmitted | kRetired | kHang, IG_GTTD_SLEEP_REFUSE_QUARANTINED },
    { "submitted and retired still refuses",
      kClaimed | kSubmitted | kRetired, IG_GTTD_SLEEP_REFUSE_SUBMITTED },
    { "pending refuses as submitted",
      kRetired | kPending, IG_GTTD_SLEEP_REFUSE_SUBMITTED },
    { "never retired refuses as submitted",
      0u, IG_GTTD_SLEEP_REFUSE_SUBMITTED },
    { "submitted beats engine owned and resources held",
      kClaimed | kSubmitted | kRetired | kWake | kDma, IG_GTTD_SLEEP_REFUSE_SUBMITTED },
    { "a claimed engine refuses",
      kClaimed | kRetired, IG_GTTD_SLEEP_REFUSE_ENGINE_OWNED },
    { "engine owned beats resources held",
      kClaimed | kRetired | kWake | kDma, IG_GTTD_SLEEP_REFUSE_ENGINE_OWNED },
    { "forcewake held refuses",
      kRetired | kWake, IG_GTTD_SLEEP_REFUSE_RESOURCES },
    { "DMA held refuses",
      kRetired | kDma, IG_GTTD_SLEEP_REFUSE_RESOURCES },
};

static void testSleepOrder(void)
{
    std::printf("testSleepOrder\n");
    checkU32("null sleep state", igGtTeardownSleepVerdict(0), IG_GTTD_SLEEP_REFUSE_NULL);
    for (IGU32 i = 0; i < COUNT_OF(kSleepOrder); i++) {
        const IGGtTeardownState s = makeState(kSleepOrder[i].flags);
        checkU32(kSleepOrder[i].label, igGtTeardownSleepVerdict(&s), kSleepOrder[i].want);
    }
}

static void testSleepWalk(void)
{
    std::printf("testSleepWalk\n");
    char label[192];
    IGU32 allowed = 0;
    for (IGU32 f = 0; f < kStates; f++) {
        const IGGtTeardownState s = makeState(f);
        const IGU32 v = igGtTeardownSleepVerdict(&s);
        const IGU32 pre = igGtTeardownPrecheck(&s);

        std::snprintf(label, sizeof label, "sleep 0x%02X is a non-null verdict below the limit",
                      (unsigned)f);
        checkTrue(label, v != IG_GTTD_SLEEP_NOT_ATTEMPTED && v != IG_GTTD_SLEEP_REFUSE_NULL &&
                         v < IG_GTTD_SLEEP_LIMIT);

        std::snprintf(label, sizeof label, "sleep 0x%02X: allowed iff retired is the only flag",
                      (unsigned)f);
        checkTrue(label, (v == IG_GTTD_SLEEP_ALLOW) == (f == kRetired));

        if (has(f, kRestore) || has(f, kHang)) {
            std::snprintf(label, sizeof label, "sleep 0x%02X: quarantine is reported first",
                          (unsigned)f);
            checkU32(label, v, IG_GTTD_SLEEP_REFUSE_QUARANTINED);
        }
        if (pre == IG_GTTD_PRE_STOP_AND_SAMPLE) {
            std::snprintf(label, sizeof label,
                          "sleep 0x%02X: an engine that must stop its ring refuses as submitted",
                          (unsigned)f);
            checkU32(label, v, IG_GTTD_SLEEP_REFUSE_SUBMITTED);
        }
        if (v == IG_GTTD_SLEEP_ALLOW) {
            allowed++;
            std::snprintf(label, sizeof label,
                          "sleep 0x%02X: a state that may sleep is also a direct release",
                          (unsigned)f);
            checkU32(label, pre, IG_GTTD_PRE_RELEASE_UNSUBMITTED);
        }
    }
    checkU32("exactly one of the 256 states may sleep", allowed, 1u);
}

// ---------------------------------------------------------------------------
// Property 9 -- fail closed
// ---------------------------------------------------------------------------
static void testFailClosed(void)
{
    std::printf("testFailClosed\n");
    const IGGtTeardownState s = IGGtTeardownState();
    checkU32("value-initialised state: the pre-check is a quarantine",
             igGtTeardownPrecheck(&s), IG_GTTD_PRE_QUARANTINE_INCONSISTENT);
    checkU32("value-initialised state: sleep refused",
             igGtTeardownSleepVerdict(&s), IG_GTTD_SLEEP_REFUSE_SUBMITTED);
    const IGGtTeardownIdleSample i = IGGtTeardownIdleSample();
    checkU32("value-initialised sample: a timeout, not proven",
             igGtTeardownIdleVerdict(&i), IG_GTTD_IDLE_WAIT_TIMEOUT);
    checkTrue("value-initialised verdict pair never releases",
              !igGtTeardownMayRelease(IG_GTTD_PRE_NOT_ATTEMPTED, IG_GTTD_IDLE_NOT_ATTEMPTED));
    checkTrue("stop and sample with the idle verdict never taken never releases",
              !igGtTeardownMayRelease(IG_GTTD_PRE_STOP_AND_SAMPLE, IG_GTTD_IDLE_NOT_ATTEMPTED));
    checkTrue("a null state never releases, even beside a proven idle verdict",
              !igGtTeardownMayRelease(igGtTeardownPrecheck(0), IG_GTTD_IDLE_PROVEN));
}

// ---------------------------------------------------------------------------
// Property 10 -- negative controls
// ---------------------------------------------------------------------------
//
// A. i915's acceptance (intel_engine_cs.c:1681-1688): a timed-out wait still
//    succeeds when HEAD and TAIL agree. Correct there because a reset follows.
static IGU32 mutantLenientIdle(const IGGtTeardownIdleSample *s)
{
    const IGU32 v = igGtTeardownIdleVerdict(s);
    if (v == IG_GTTD_IDLE_WAIT_TIMEOUT &&
        (s->ringHead & kHeadMask) == (s->ringTail & kTailMask))
        return IG_GTTD_IDLE_PROVEN;
    return v;
}

// B. The same arms without the all-ones refusal.
static IGU32 mutantNoAllOnesIdle(const IGGtTeardownIdleSample *s)
{
    if (!s) return IG_GTTD_IDLE_NULL_SAMPLE;
    if (!s->idleWaitOk) return IG_GTTD_IDLE_WAIT_TIMEOUT;
    if (!(s->miMode & kStopBit)) return IG_GTTD_IDLE_STOP_NOT_LATCHED;
    if (!(s->miMode & kIdleBit)) return IG_GTTD_IDLE_NOT_IDLE;
    if ((s->ringHead & kHeadMask) != (s->ringTail & kTailMask))
        return IG_GTTD_IDLE_RING_NOT_EMPTY;
    return IG_GTTD_IDLE_PROVEN;
}

// C. HEAD_ADDR and TAIL_ADDR transposed in the ring-empty compare.
static IGU32 mutantSwappedMaskIdle(const IGGtTeardownIdleSample *s)
{
    const IGU32 v = igGtTeardownIdleVerdict(s);
    if (v != IG_GTTD_IDLE_PROVEN && v != IG_GTTD_IDLE_RING_NOT_EMPTY) return v;
    return (s->ringHead & kTailMask) == (s->ringTail & kHeadMask)
               ? IG_GTTD_IDLE_PROVEN : IG_GTTD_IDLE_RING_NOT_EMPTY;
}

// D. A release predicate that reads only the pre-check.
static bool mutantMayReleaseIgnoresIdle(IGU32 pre, IGU32 idle)
{
    (void)idle;
    return pre == IG_GTTD_PRE_RELEASE_UNSUBMITTED || pre == IG_GTTD_PRE_STOP_AND_SAMPLE;
}

// E. "Refuse sleep after submission" read as the submitted flag alone.
static IGU32 mutantSleepSubmittedOnly(const IGGtTeardownState *s)
{
    if (!s) return IG_GTTD_SLEEP_REFUSE_NULL;
    if (s->submitted) return IG_GTTD_SLEEP_REFUSE_SUBMITTED;
    return IG_GTTD_SLEEP_ALLOW;
}

static void testNegativeControls(void)
{
    std::printf("testNegativeControls\n");
    const IGGtTeardownIdleSample proven = makeSample(true, kStopped, 0x1000u, 0x1000u);

    const IGGtTeardownIdleSample timedOut = makeSample(false, kStopped, 0x1000u, 0x1000u);
    checkU32("A: lenient idle agrees on the proven sample",
             mutantLenientIdle(&proven), IG_GTTD_IDLE_PROVEN);
    checkU32("A: lenient idle RELEASES a timed-out engine with HEAD == TAIL",
             mutantLenientIdle(&timedOut), IG_GTTD_IDLE_PROVEN);
    checkU32("A: the real verdict refuses that sample as a timeout",
             igGtTeardownIdleVerdict(&timedOut), IG_GTTD_IDLE_WAIT_TIMEOUT);

    const IGGtTeardownIdleSample gone = makeSample(true, kOnes, 0x1000u, 0x1000u);
    checkU32("B: no-all-ones idle agrees on the proven sample",
             mutantNoAllOnesIdle(&proven), IG_GTTD_IDLE_PROVEN);
    checkU32("B: no-all-ones idle RELEASES on an all-ones MI_MODE",
             mutantNoAllOnesIdle(&gone), IG_GTTD_IDLE_PROVEN);
    checkU32("B: the real verdict refuses that sample as device gone",
             igGtTeardownIdleVerdict(&gone), IG_GTTD_IDLE_DEVICE_GONE);

    const IGGtTeardownIdleSample headAhead = makeSample(true, kStopped, 0x1004u, 0x1000u);
    checkU32("C: swapped-mask idle agrees on the proven sample",
             mutantSwappedMaskIdle(&proven), IG_GTTD_IDLE_PROVEN);
    checkU32("C: swapped-mask idle RELEASES with HEAD bit 2 set",
             mutantSwappedMaskIdle(&headAhead), IG_GTTD_IDLE_PROVEN);
    checkU32("C: the real verdict refuses that sample as ring not empty",
             igGtTeardownIdleVerdict(&headAhead), IG_GTTD_IDLE_RING_NOT_EMPTY);

    checkTrue("D: idle-blind release agrees on stop and sample + proven",
              mutantMayReleaseIgnoresIdle(IG_GTTD_PRE_STOP_AND_SAMPLE, IG_GTTD_IDLE_PROVEN));
    checkTrue("D: idle-blind release RELEASES an engine whose MODE_IDLE is clear",
              mutantMayReleaseIgnoresIdle(IG_GTTD_PRE_STOP_AND_SAMPLE, IG_GTTD_IDLE_NOT_IDLE));
    checkTrue("D: the real predicate refuses that pair",
              !igGtTeardownMayRelease(IG_GTTD_PRE_STOP_AND_SAMPLE, IG_GTTD_IDLE_NOT_IDLE));

    const IGGtTeardownState idleState = makeState(kRetired);
    const IGGtTeardownState wakeHeld = makeState(kRetired | kWake);
    const IGGtTeardownState claimed = makeState(kClaimed | kRetired);
    checkU32("E: submitted-only sleep agrees on the nothing-held state",
             mutantSleepSubmittedOnly(&idleState), IG_GTTD_SLEEP_ALLOW);
    checkU32("E: submitted-only sleep ALLOWS sleep with forcewake held",
             mutantSleepSubmittedOnly(&wakeHeld), IG_GTTD_SLEEP_ALLOW);
    checkU32("E: the real verdict refuses that state as resources held",
             igGtTeardownSleepVerdict(&wakeHeld), IG_GTTD_SLEEP_REFUSE_RESOURCES);
    checkU32("E: submitted-only sleep ALLOWS sleep with BCS0 claimed",
             mutantSleepSubmittedOnly(&claimed), IG_GTTD_SLEEP_ALLOW);
    checkU32("E: the real verdict refuses that state as engine owned",
             igGtTeardownSleepVerdict(&claimed), IG_GTTD_SLEEP_REFUSE_ENGINE_OWNED);
}

static void testResetQuiescence(void)
{
    IGGtTeardownState s=makeState(kClaimed|kSubmitted|kHang|kWake|kDma);
    checkU32("unretired hang is quarantined",igGtTeardownPrecheck(&s),IG_GTTD_PRE_QUARANTINE_HANG);
    s.resetQuiesced=true;
    checkU32("proven reset allows only an idle check",igGtTeardownPrecheck(&s),IG_GTTD_PRE_STOP_AND_SAMPLE);
    checkTrue("reset never invents CSB retirement",!s.retired);
    checkTrue("reset retains the failed-job diagnosis",s.hangObserved);
    checkTrue("reset alone does not release",!igGtTeardownMayRelease(igGtTeardownPrecheck(&s),IG_GTTD_IDLE_NOT_ATTEMPTED));
    checkTrue("reset plus failed idle probe stays held",!igGtTeardownMayRelease(igGtTeardownPrecheck(&s),IG_GTTD_IDLE_RING_NOT_EMPTY));
    checkTrue("reset plus fresh idle proof permits release",igGtTeardownMayRelease(igGtTeardownPrecheck(&s),IG_GTTD_IDLE_PROVEN));
    checkU32("reset does not allow sleep with backing held",igGtTeardownSleepVerdict(&s),IG_GTTD_SLEEP_REFUSE_QUARANTINED);
    s.restoreUncertain=true;
    checkU32("reset cannot cure uncertain mapping restores",igGtTeardownPrecheck(&s),IG_GTTD_PRE_QUARANTINE_RESTORE);
    s.restoreUncertain=false; s.submissionPending=true;
    checkU32("reset proof with pending work contradicts itself",igGtTeardownPrecheck(&s),IG_GTTD_PRE_QUARANTINE_INCONSISTENT);
    s.submissionPending=false; s.engineClaimed=false;
    checkU32("reset cannot authorize an unowned release",igGtTeardownPrecheck(&s),IG_GTTD_PRE_QUARANTINE_INCONSISTENT);
    s=makeState(kRetired); s.resetQuiesced=true;
    checkU32("unsubmitted reset proof is inconsistent",igGtTeardownPrecheck(&s),IG_GTTD_PRE_QUARANTINE_INCONSISTENT);
}

int main(void)
{
    testVerdictNames();
    testConstants();
    testPrecheckOrder();
    testPrecheckWalk();
    testIdleOrder();
    testMayReleaseGrid();
    testStepLists();
    testSleepOrder();
    testSleepWalk();
    testFailClosed();
    testNegativeControls();
    testResetQuiescence();

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
