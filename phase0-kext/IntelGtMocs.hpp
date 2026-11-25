// SPDX-License-Identifier: MIT
// Tiger Lake BCS0 cache defaults over an inherited, verified UC MOCS entry.
// No global MOCS/L3 writes or MCR steering. Callbacks own ordered MMIO and the
// semantic write acceptance; the caller owns the cold/stopped-engine proof.
#ifndef IntelGtMocs_hpp
#define IntelGtMocs_hpp

#include "IntelGtWaBb.hpp"
#include "IntelGtTeardown.hpp"

// intel_mocs.c:480-485 selects tgl_mocs_table and UC index 3, with 64 entries
// (:55). Its GEN11_MOCS_ENTRIES (:170-172,275) gives LE_1_UC | LE_TC_1_LLC
// = (1 << 0) | (1 << 2), and L3_1_UC = 1 << 4 (:32-33,50,64,70,76).
#define IG_GTM_UC_INDEX_I915_3                   3u
#define IG_GTM_TABLE_ENTRIES_I915_64             64u
#define IG_GTM_UC_CONTROL_I915_0x5               0x5u
#define IG_GTM_UC_L3CC_I915_0x10                 0x10u
// intel_gt_regs.h:298 GEN12_GLOBAL_MOCS, :959 GEN9_LNCFCMOCS.
#define IG_GTM_GLOBAL_BASE_I915_0x4000           0x4000u
#define IG_GTM_L3_BASE_I915_0xB020               0xB020u
#define IG_GTM_TABLE_STRIDE_I915_4              4u
// intel_mocs.c:601-610 packs entries 2*i / 2*i+1 low / high, 16 bits each.
#define IG_GTM_L3_LANE_SHIFT_I915_16             16u
// intel_engine_regs.h:86,136-143,147-160. MOCS fields take index << 1;
// bit zero is encryption, not an extra index bit.
#define IG_GTM_CMD_OFFSET_I915_0xC4              0xC4u
#define IG_GTM_BLIT_OFFSET_I915_0x204            0x204u
#define IG_GTM_CMD_MASK_I915_0x3FFF              0x3FFFu
#define IG_GTM_BLIT_MASK_I915_0x7F7F             0x7F7Fu
#define IG_GTM_CMD_WRITE_SHIFT_I915_7            7u
#define IG_GTM_BLIT_DST_SHIFT_I915_8             8u
#define IG_GTM_INDEX_SHIFT_I915_1                1u

// intel_workarounds.c:972,1026 surrounds context-register LRI with
// EMIT_BARRIER (intel_engine_types.h:529-531, INVALIDATE | FLUSH).
// TGL COPY's implementation is gen8_engine_cs.c:362-414, including AUX INV.
// MI encodings: intel_gpu_commands.h:384,164,166-169; preparser_disable is
// gen8_engine_cs.c:163-166. Scratch is intel_lrc.h:30-31 (0x34 * sizeof(u32)).
#define IG_GTM_MI_ARB_CHECK_OPCODE_I915_0x5      0x5u
#define IG_GTM_PREPARSER_ENABLE_I915_0x100       0x100u
#define IG_GTM_MI_FLUSH_OPCODE_I915_0x26         0x26u
#define IG_GTM_FLUSH_STORE_INDEX_I915_0x200000   0x200000u
#define IG_GTM_FLUSH_STORE_DW_I915_0x4000        0x4000u
#define IG_GTM_FLUSH_INVALIDATE_I915_0x40000     0x40000u
#define IG_GTM_FLUSH_CCS_I915_0x10000            0x10000u
#define IG_GTM_HWS_SCRATCH_I915_0xD0             0xD0u
#define IG_GTM_BARRIER_DWORDS                   (6u + IG_GTWA_AUX_INV_DWORDS_I915_8)
// Two barriers, required leading NOOP, ordinary three-word LRI and trailing
// NOOP. No FORCE_POSTED/CS_MMIO flags: intel_workarounds.c:991,1006-1009 uses
// an ordinary LRI with the absolute register offset. Leading NOOP is required
// by intel_gpu_commands.h:149-151. This is a privileged, driver-owned ring.
#define IG_GTM_BLIT_PREFIX_DWORDS               (2u * IG_GTM_BARRIER_DWORDS + 5u)

#define IG_GTM_NOT_ATTEMPTED                    0u
#define IG_GTM_OK                               1u
#define IG_GTM_BAD_IO                           2u
#define IG_GTM_BAD_STATE                        3u
#define IG_GTM_NOT_OWNED                        4u
#define IG_GTM_UNAVAILABLE                      5u
#define IG_GTM_UNSTABLE                         6u
#define IG_GTM_WRONG_CONTROL                    7u
#define IG_GTM_WRONG_L3CC                       8u
#define IG_GTM_SNAPSHOT_CHANGED                 9u
#define IG_GTM_STORE_FAILED                     10u
#define IG_GTM_READBACK_FAILED                  11u
#define IG_GTM_UNSAFE_RESTORE                   12u
#define IG_GTM_RESTORE_UNCERTAIN                 13u
#define IG_GTM_NULL_SPAN                        14u
#define IG_GTM_SHORT_SPAN                       15u
#define IG_GTM_LIMIT                            16u

struct IGGtMocsIo {
    void *context;
    IGU32 (*load)(void *, IGU32);
    bool (*store)(void *, IGU32, IGU32);
};

struct IGGtMocsSamples {
    IGU32 control;
    IGU32 l3Pair;
    IGU32 command;
    IGU32 blit;
};

struct IGGtMocsState {
    IGGtMocsSamples saved;
    bool valid;
    bool commandAttempted;
    bool commandReady;
    bool blitMayHaveRun;
    bool restoreUncertain;
};

static inline bool igGtMocsSucceeded(IGU32 verdict) { return verdict == IG_GTM_OK; }

static inline const char *igGtMocsVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTM_NOT_ATTEMPTED:    return "not-attempted";
    case IG_GTM_OK:               return "ok";
    case IG_GTM_BAD_IO:           return "invalid-cache-io";
    case IG_GTM_BAD_STATE:        return "invalid-cache-state";
    case IG_GTM_NOT_OWNED:        return "cold-owned-engine-required";
    case IG_GTM_UNAVAILABLE:      return "cache-register-unavailable";
    case IG_GTM_UNSTABLE:         return "cache-snapshot-unstable";
    case IG_GTM_WRONG_CONTROL:    return "inherited-uc-mocs-control-mismatch";
    case IG_GTM_WRONG_L3CC:       return "inherited-uc-mocs-l3-mismatch";
    case IG_GTM_SNAPSHOT_CHANGED: return "cold-engine-cache-defaults-changed";
    case IG_GTM_STORE_FAILED:     return "cache-default-store-failed";
    case IG_GTM_READBACK_FAILED:  return "cache-default-readback-failed";
    case IG_GTM_UNSAFE_RESTORE:   return "stopped-owned-engine-required";
    case IG_GTM_RESTORE_UNCERTAIN:return "cache-restore-quarantined";
    case IG_GTM_NULL_SPAN:        return "null-cache-prefix-span";
    case IG_GTM_SHORT_SPAN:       return "short-cache-prefix-span";
    default:                      return "unknown-cache-verdict";
    }
}

static inline IGU32 igGtMocsGlobalReg(IGU32 index)
{
    return index < IG_GTM_TABLE_ENTRIES_I915_64
        ? IG_GTM_GLOBAL_BASE_I915_0x4000 + index * IG_GTM_TABLE_STRIDE_I915_4 : 0xFFFFFFFFu;
}

static inline IGU32 igGtMocsL3Reg(IGU32 index)
{
    return index < IG_GTM_TABLE_ENTRIES_I915_64
        ? IG_GTM_L3_BASE_I915_0xB020 + (index / 2u) * IG_GTM_TABLE_STRIDE_I915_4 : 0xFFFFFFFFu;
}

static inline IGU32 igGtMocsL3Lane(IGU32 word, IGU32 index)
{
    if (index >= IG_GTM_TABLE_ENTRIES_I915_64) return 0xFFFFFFFFu;
    return (word >> ((index & 1u) * IG_GTM_L3_LANE_SHIFT_I915_16)) & 0xFFFFu;
}

static inline IGU32 igGtMocsCommandReg()
{
    return IG_GT_BLT_RING_BASE_I915_0x22000 + IG_GTM_CMD_OFFSET_I915_0xC4;
}

static inline IGU32 igGtMocsBlitReg()
{
    return IG_GT_BLT_RING_BASE_I915_0x22000 + IG_GTM_BLIT_OFFSET_I915_0x204;
}

static inline IGU32 igGtMocsCommandFields()
{
    const IGU32 mocs = IG_GTM_UC_INDEX_I915_3 << IG_GTM_INDEX_SHIFT_I915_1;
    return (mocs << IG_GTM_CMD_WRITE_SHIFT_I915_7) | mocs;
}

static inline IGU32 igGtMocsCommandWord(IGU32 fields)
{
    return (IG_GTM_CMD_MASK_I915_0x3FFF << IG_GTLRC_MASK_SHIFT_I915_16) |
           (fields & IG_GTM_CMD_MASK_I915_0x3FFF);
}

static inline IGU32 igGtMocsBlitWord(IGU32 saved)
{
    const IGU32 mocs = IG_GTM_UC_INDEX_I915_3 << IG_GTM_INDEX_SHIFT_I915_1;
    return (saved & ~IG_GTM_BLIT_MASK_I915_0x7F7F) |
           (mocs << IG_GTM_BLIT_DST_SHIFT_I915_8) | mocs;
}

static inline IGU32 igGtMocsCheckUc(IGU32 control, IGU32 l3Pair)
{
    if (control == 0xFFFFFFFFu || l3Pair == 0xFFFFFFFFu) return IG_GTM_UNAVAILABLE;
    if (control != IG_GTM_UC_CONTROL_I915_0x5) return IG_GTM_WRONG_CONTROL;
    if (igGtMocsL3Lane(l3Pair, IG_GTM_UC_INDEX_I915_3) != IG_GTM_UC_L3CC_I915_0x10)
        return IG_GTM_WRONG_L3CC;
    return IG_GTM_OK;
}

static inline bool igGtMocsIoOk(const IGGtMocsIo *io)
{
    return io && io->context && io->load;
}

static inline IGU32 igGtMocsCheckSamples(const IGGtMocsSamples &a, const IGGtMocsSamples &b)
{
    if (a.control == 0xFFFFFFFFu || a.l3Pair == 0xFFFFFFFFu ||
        a.command == 0xFFFFFFFFu || a.blit == 0xFFFFFFFFu ||
        b.control == 0xFFFFFFFFu || b.l3Pair == 0xFFFFFFFFu ||
        b.command == 0xFFFFFFFFu || b.blit == 0xFFFFFFFFu) return IG_GTM_UNAVAILABLE;
    if (a.control != b.control || a.l3Pair != b.l3Pair ||
        a.command != b.command || a.blit != b.blit) return IG_GTM_UNSTABLE;
    return igGtMocsCheckUc(a.control, a.l3Pair);
}

static inline IGU32 igGtMocsReadColdSamples(const IGGtMocsIo &io, IGGtMocsSamples *out)
{
    IGGtMocsSamples samples[2];
    for (IGU32 i = 0u; i < 2u; ++i) {
        samples[i].control = io.load(io.context, igGtMocsGlobalReg(IG_GTM_UC_INDEX_I915_3));
        samples[i].l3Pair = io.load(io.context, igGtMocsL3Reg(IG_GTM_UC_INDEX_I915_3));
        samples[i].command = io.load(io.context, igGtMocsCommandReg());
        samples[i].blit = io.load(io.context, igGtMocsBlitReg());
    }
    const IGU32 verdict = igGtMocsCheckSamples(samples[0], samples[1]);
    if (igGtMocsSucceeded(verdict)) *out = samples[0];
    return verdict;
}

static inline bool igGtMocsNeedsRestore(const IGGtMocsState *s)
{
    return s && (s->commandAttempted || s->blitMayHaveRun);
}

static inline bool igGtMocsSnapshotValid(const IGGtMocsState *s)
{
    return s && s->valid && s->saved.command != 0xFFFFFFFFu &&
           s->saved.blit != 0xFFFFFFFFu &&
           igGtMocsSucceeded(igGtMocsCheckUc(s->saved.control, s->saved.l3Pair));
}

static inline bool igGtMocsReady(const IGGtMocsState *s)
{
    return igGtMocsSnapshotValid(s) && s->commandAttempted && s->commandReady && !s->restoreUncertain;
}

// Snapshot only. Stage 2 can validate/build its context and then release with
// no cache restore obligation. Refusals leave state untouched.
static inline IGU32 igGtMocsPrepare(const IGGtMocsIo *io, bool ownedCold, IGGtMocsState *s)
{
    if (!s || s->valid || igGtMocsNeedsRestore(s) || s->restoreUncertain) return IG_GTM_BAD_STATE;
    if (!ownedCold) return IG_GTM_NOT_OWNED;
    if (!igGtMocsIoOk(io)) return IG_GTM_BAD_IO;
    IGGtMocsSamples samples = {};
    const IGU32 verdict = igGtMocsReadColdSamples(*io, &samples);
    if (!igGtMocsSucceeded(verdict)) return verdict;
    *s = IGGtMocsState{};
    s->saved = samples;
    s->valid = true;
    return IG_GTM_OK;
}

static inline bool igGtMocsCommandMatches(IGU32 sample, IGU32 saved, IGU32 fields)
{
    // Upper half is write-enable, not stored state. Preserve/check unrelated
    // low-half bits too; all-ones is ambiguous and is always refused.
    const IGU32 expected = (saved & ~IG_GTM_CMD_MASK_I915_0x3FFF) | fields;
    return sample != 0xFFFFFFFFu && (sample & 0xFFFFu) == (expected & 0xFFFFu);
}

static inline IGU32 igGtMocsApplyCommand(const IGGtMocsIo *io, bool ownedCold, IGGtMocsState *s)
{
    if (!igGtMocsSnapshotValid(s) || igGtMocsNeedsRestore(s) || s->restoreUncertain) return IG_GTM_BAD_STATE;
    if (!ownedCold) return IG_GTM_NOT_OWNED;
    if (!igGtMocsIoOk(io) || !io->store) return IG_GTM_BAD_IO;
    IGGtMocsSamples samples = {};
    const IGU32 verdict = igGtMocsReadColdSamples(*io, &samples);
    if (!igGtMocsSucceeded(verdict)) return verdict;
    if (samples.command != s->saved.command || samples.blit != s->saved.blit)
        return IG_GTM_SNAPSHOT_CHANGED;
    s->commandAttempted = true; // before the store, even if acceptance fails
    if (!io->store(io->context, igGtMocsCommandReg(), igGtMocsCommandWord(igGtMocsCommandFields())))
        return IG_GTM_STORE_FAILED;
    if (!igGtMocsCommandMatches(io->load(io->context, igGtMocsCommandReg()),
                                 s->saved.command, igGtMocsCommandFields())) return IG_GTM_READBACK_FAILED;
    s->commandReady = true;
    return IG_GTM_OK;
}

// Global tables are borrowed. Revalidate the UC entry before each ring write;
// the other half of the L3 pair is never used as entry 3 or overwritten.
static inline IGU32 igGtMocsValidateDispatch(const IGGtMocsIo *io, bool queueEnabled,
                                            const IGGtMocsState *s)
{
    if (!queueEnabled || !igGtMocsReady(s)) return IG_GTM_BAD_STATE;
    if (!igGtMocsIoOk(io)) return IG_GTM_BAD_IO;
    const IGU32 c0 = io->load(io->context, igGtMocsGlobalReg(IG_GTM_UC_INDEX_I915_3));
    const IGU32 l0 = io->load(io->context, igGtMocsL3Reg(IG_GTM_UC_INDEX_I915_3));
    const IGU32 c1 = io->load(io->context, igGtMocsGlobalReg(IG_GTM_UC_INDEX_I915_3));
    const IGU32 l1 = io->load(io->context, igGtMocsL3Reg(IG_GTM_UC_INDEX_I915_3));
    if (c0 == 0xFFFFFFFFu || l0 == 0xFFFFFFFFu || c1 == 0xFFFFFFFFu || l1 == 0xFFFFFFFFu)
        return IG_GTM_UNAVAILABLE;
    if (c0 != c1 || l0 != l1) return IG_GTM_UNSTABLE;
    return igGtMocsCheckUc(c0, l0);
}

static inline bool igGtMocsNoteDispatch(IGGtMocsState *s)
{
    if (!igGtMocsReady(s)) return false;
    s->blitMayHaveRun = true; // caller invokes before EL_CTRL_LOAD, never after
    return true;
}

// Even a failed first setup with no submission must pass the same existing
// STOP_RING/idle/empty proof before restoring attempted cache changes.
static inline IGU32 igGtMocsReleasePrecheck(const IGGtMocsState *s, IGU32 pre)
{
    return igGtMocsNeedsRestore(s) && pre == IG_GTTD_PRE_RELEASE_UNSUBMITTED
        ? IG_GTTD_PRE_STOP_AND_SAMPLE : pre;
}

static inline IGU32 igGtMocsRestore(const IGGtMocsIo *io, bool owned,
                                    bool stopped, bool queueDisabled, IGGtMocsState *s)
{
    if (!s) return IG_GTM_BAD_STATE;
    if (s->restoreUncertain) return IG_GTM_RESTORE_UNCERTAIN;
    if (!igGtMocsNeedsRestore(s)) return IG_GTM_OK;
    if (!igGtMocsSnapshotValid(s)) return IG_GTM_BAD_STATE;
    if (!owned || !stopped || !queueDisabled) return IG_GTM_UNSAFE_RESTORE;
    if (!igGtMocsIoOk(io) || !io->store) return IG_GTM_BAD_IO;
    s->commandReady = false;
    if (s->blitMayHaveRun) {
        if (!io->store(io->context, igGtMocsBlitReg(), s->saved.blit) ||
            io->load(io->context, igGtMocsBlitReg()) != s->saved.blit) {
            s->restoreUncertain = true;
            return IG_GTM_RESTORE_UNCERTAIN;
        }
        s->blitMayHaveRun = false;
    }
    if (s->commandAttempted) {
        if (!io->store(io->context, igGtMocsCommandReg(), igGtMocsCommandWord(s->saved.command)) ||
            !igGtMocsCommandMatches(io->load(io->context, igGtMocsCommandReg()),
                                     s->saved.command, s->saved.command & IG_GTM_CMD_MASK_I915_0x3FFF)) {
            s->restoreUncertain = true;
            return IG_GTM_RESTORE_UNCERTAIN;
        }
        s->commandAttempted = false;
    }
    s->valid = false;
    return IG_GTM_OK;
}

static inline IGU32 *igGtMocsEmitBcsBarrier(IGU32 *cs)
{
    *cs++ = igGtWaMiInstr(IG_GTM_MI_ARB_CHECK_OPCODE_I915_0x5, 0u) |
            IG_GTM_PREPARSER_ENABLE_I915_0x100 | 1u;
    *cs++ = igGtWaMiInstr(IG_GTM_MI_FLUSH_OPCODE_I915_0x26, 2u) |
            IG_GTM_FLUSH_STORE_INDEX_I915_0x200000 | IG_GTM_FLUSH_STORE_DW_I915_0x4000 |
            IG_GTM_FLUSH_INVALIDATE_I915_0x40000 | IG_GTM_FLUSH_CCS_I915_0x10000;
    *cs++ = IG_GTM_HWS_SCRATCH_I915_0xD0;
    *cs++ = 0u;
    *cs++ = 0u;
    cs = igGtWaEmitAuxTableInvBcs0(cs);
    *cs++ = igGtWaMiInstr(IG_GTM_MI_ARB_CHECK_OPCODE_I915_0x5, 0u) |
            IG_GTM_PREPARSER_ENABLE_I915_0x100;
    return cs;
}

static inline IGU32 igGtMocsWriteBlitPrefix(IGU32 *words, IGU32 capacity,
                                           const IGGtMocsState *s, IGU32 *written)
{
    if (written) *written = 0u;
    if (!words) return IG_GTM_NULL_SPAN;
    if (capacity < IG_GTM_BLIT_PREFIX_DWORDS) return IG_GTM_SHORT_SPAN;
    if (!igGtMocsReady(s)) return IG_GTM_BAD_STATE;
    IGU32 *cs = igGtMocsEmitBcsBarrier(words);
    *cs++ = igGtMiNoop();
    *cs++ = igGtWaLriOneHeader();
    *cs++ = igGtMocsBlitReg();
    *cs++ = igGtMocsBlitWord(s->saved.blit);
    *cs++ = igGtMiNoop();
    cs = igGtMocsEmitBcsBarrier(cs);
    if (written) *written = static_cast<IGU32>(cs - words);
    return IG_GTM_OK;
}

#endif // IntelGtMocs_hpp
