// SPDX-License-Identifier: MIT
// Experimental Tiger Lake cache ownership checks for one bounded boot test.
#ifndef IntelGtExperimentalCache_hpp
#define IntelGtExperimentalCache_hpp

#include "IntelGtMocs.hpp"

// Tiger Lake PRM vol. 6 rev. 2, Required PAT & MOCS Tables and Global GTT.
// Display fetches use the GGTT, whose PTEs have no PAT selector. Leave the
// displayable MOCS entry 61, hardware-reserved entries, and PAT 0–2 alone.
constexpr IGU32 IG_GTEX_CACHE_REGS[] = {0x480cu, 0x400cu, 0xb024u};
constexpr IGU32 IG_GTEX_FIRMWARE[] = {3u, 0x31u, 0x00170013u};
constexpr IGU32 IG_GTEX_CACHE_TARGET[] = {
    0u, IG_GTM_UC_CONTROL_I915_0x5,
    (IG_GTEX_FIRMWARE[2] & 0xffffu) | (IG_GTM_UC_L3CC_I915_0x10 << 16)
};
constexpr IGU32 IG_GTEX_CACHE_COUNT = sizeof(IG_GTEX_CACHE_REGS)/sizeof(IGU32);

// intel_engine_regs.h and intel_execlists_submission.c. A legacy ring
// disabled with queued work, or an active execlist, is not a cold engine.
static inline bool igGtExperimentalColdRing(IGU32 ctl, IGU32 mi, IGU32 mode,
                                            IGU32 head, IGU32 tail, IGU32 execlist)
{
    return ctl!=~0u && mi!=~0u && mode!=~0u && head!=~0u && tail!=~0u &&
        execlist!=~0u && !(ctl & 1u) && (mi & 0x200u) &&
        !(mode & 0x8008u) && (head & 0x1ffffcu)==(tail & 0x1ffff8u) &&
        !(execlist & 0xc000u);
}

static inline bool igGtExperimentalGucInReset(IGU32 status)
{
    // intel_guc_reg.h, GS_MIA_IN_RESET. No GuC reset is issued by this test.
    return status!=~0u && (status & 1u);
}

// mode 1 keeps the original headless stage 2 procedure. Mode 2 preserves
// firmware scanout and allows only stage 2 or the existing boot self-tests.
static inline bool igGtExperimentalCacheAllowed(IGU32 stage, IGU32 mode)
{
    return (mode==1u && stage==2u) ||
           (mode==2u && stage>=2u && stage<=4u);
}

struct IGGtExperimentalCacheIo {
    void *context;
    IGU32 (*load)(void *, IGU32 registerOffset);
    bool (*store)(void *, IGU32 index, bool restore);
};

enum class IGGtExperimentalCacheVerdict { applied, snapshotChanged, writeUnverified };

// The complete firmware snapshot is checked before the caller enters this
// function. Recheck each word before issuing its store.
static inline IGGtExperimentalCacheVerdict
igGtExperimentalCacheApply(const IGGtExperimentalCacheIo &io, IGU32 &pending)
{
    for (IGU32 i=0; i<IG_GTEX_CACHE_COUNT; ++i) {
        if (io.load(io.context,IG_GTEX_CACHE_REGS[i])!=IG_GTEX_FIRMWARE[i])
            return IGGtExperimentalCacheVerdict::snapshotChanged;
        pending|=1u<<i;
        if (!io.store(io.context,i,false) ||
            io.load(io.context,IG_GTEX_CACHE_REGS[i])!=IG_GTEX_CACHE_TARGET[i])
            return IGGtExperimentalCacheVerdict::writeUnverified;
    }
    return IGGtExperimentalCacheVerdict::applied;
}

// Try every pending word in reverse order. If a word belongs to neither the
// boot snapshot nor this transaction, retain the obligation without
// overwriting an unrecognized value.
static inline bool
igGtExperimentalCacheRestore(const IGGtExperimentalCacheIo &io, IGU32 &pending)
{
    for (IGU32 count=IG_GTEX_CACHE_COUNT; count>0; --count) {
        const IGU32 i=count-1;
        const IGU32 bit=1u<<i;
        if (!(pending & bit)) continue;
        const IGU32 current=io.load(io.context,IG_GTEX_CACHE_REGS[i]);
        if (current==IG_GTEX_FIRMWARE[i] ||
            (current==IG_GTEX_CACHE_TARGET[i] && io.store(io.context,i,true) &&
             io.load(io.context,IG_GTEX_CACHE_REGS[i])==IG_GTEX_FIRMWARE[i]))
            pending&=~bit;
    }
    return pending==0;
}

#endif
