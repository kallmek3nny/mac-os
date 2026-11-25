// SPDX-License-Identifier: MIT
#ifndef NV_GSP_BOOT_WRITE_LIST_HPP
#define NV_GSP_BOOT_WRITE_LIST_HPP

#include "NVGspBooterExecSequencePlan.hpp"
#include "NVFalcon.hpp"
// Row 14 tail: nvRiscvFalconOsValue() (NVRiscvUcode.hpp:529) re-derives
// RM_RISCV_UCODE_DESC.appVersion for the FALCON_OS write. Included here so
// this header still parses standalone (tools/check-header-coverage.py).
#include "NVRiscvUcode.hpp"

// ===========================================================================
// GSP bootstrap write list, normal boot (gap doc rows 10-11).
//
// nvGspPlanGa107BootstrapWriteOrder (NVGspBooterExecSequencePlan.hpp:397)
// names the five bootstrap steps and emits no register offset. This planner
// turns its four GSP-side steps into ordered absolute BAR0 values. ENGINE's
// 0/1 values are masked field replacements, NEVER full-register stores. The
// complete indexed preparation operations are defined at the end of this file.
// The SEC2 Booter Load step stays in the list under its own name with no
// offset and no value: its internal order is NVGspBooterExecSequencePlan, and
// none of it is a GSP write.
//
// Offsets. The reference headers are the vendored GA102 copies under
// reference/open-gpu-kernel-modules/src/common/inc/swref/published/ampere/ga102/.
//
//   ENGINE    dev_gsp.h:31        NV_PGSP_FALCON_ENGINE      0x1103c0 absolute
//             = nvGspFalconReg(NV_PFALCON_FALCON_ENGINE), NVFalcon.hpp:456
//   BCR_CTRL  dev_riscv_pri.h:55  NV_PRISCV_RISCV_BCR_CTRL   0x668, relative to
//             dev_riscv_pri.h:27  NV_FALCON2_GSP_BASE        0x111000
//             = nvGspRiscvReg(NV_PRISCV_RISCV_BCR_CTRL) = 0x111668
//   MAILBOX0  dev_gsp.h:27        NV_PGSP_FALCON_MAILBOX0    0x110040 absolute
//             = nvGspFalconReg(dev_falcon_v4.h:44 NV_PFALCON_FALCON_MAILBOX0)
//   MAILBOX1  dev_gsp.h:29        NV_PGSP_FALCON_MAILBOX1    0x110044 absolute
//             = nvGspFalconReg(dev_falcon_v4.h:45 NV_PFALCON_FALCON_MAILBOX1)
//
// dev_gsp.h:26 gives NV_PGSP as 0x113fff:0x110000, the range
// nvIsInGspAperture() (NVFalcon.hpp:540) tests. Every write offset is checked
// against it before anything else, so an escaped offset is reported as an
// aperture failure rather than as a plain mismatch.
//
// Values.
//   ENGINE    kernel_gsp_tu102.c:953-967 uses GPU_FLD_WR_DRF_DEF to replace
//             only RESET (dev_gsp.h:32-34), with ten propagation reads after
//             each edge (falcon_common.h:64). The RMW macro is defined at
//             generated/g_gpu_access_nvoc.h:322. The value summary below does
//             not contain polls/read cycles; consumers use the indexed plan.
//   BCR_CTRL  CORE_SELECT_RISCV | VALID_TRUE | BRFETCH_TRUE, composed from the
//             NVFalcon.hpp:314-324 fields (kernel_falcon_ga102.c:106-120 per
//             NVGspBooterExecSequencePlan.hpp:290-298). That is 0x111, and the
//             composition is checked against
//             NV_PRISCV_RISCV_BCR_CTRL_OBSERVED_START (NVFalcon.hpp:334).
//   MAILBOX0  low 32 bits of the LIBOS list GPU address
//   MAILBOX1  high 32 bits. Both are re-derived through
//             nvGspPlanLibosMailboxWrites() (NVGspLibosInit.hpp:182-200) and
//             must match the values the order plan carries.
//
// Pure: no MMIO. Nothing here calls nvGspBootWrite() (NVGspBoot.hpp:485-504)
// and runtimeWriteAuthorized is always false.
// ===========================================================================

#define NV_GSP_BOOT_WRITELIST_OK                    0u
#define NV_GSP_BOOT_WRITELIST_ERR_NULL              1u
#define NV_GSP_BOOT_WRITELIST_ERR_POLICY            2u
#define NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER        3u
#define NV_GSP_BOOT_WRITELIST_ERR_APERTURE          4u
#define NV_GSP_BOOT_WRITELIST_ERR_OFFSET            5u
#define NV_GSP_BOOT_WRITELIST_ERR_VALUE             6u
// Row 14 tail only: the bootloader blob failed nvRiscvUcodeVerdict(), so no
// RM_RISCV_UCODE_DESC.appVersion exists to stage as FALCON_OS.
#define NV_GSP_BOOT_WRITELIST_ERR_UCODE             7u
#define NV_GSP_BOOT_WRITELIST_VERDICT_LIMIT         7u

#define NV_GSP_BOOT_WRITE_NONE                      0u
#define NV_GSP_BOOT_WRITE_ENGINE_RESET_ASSERT       1u
#define NV_GSP_BOOT_WRITE_ENGINE_RESET_RELEASE      2u
#define NV_GSP_BOOT_WRITE_BCR_CTRL                  3u
#define NV_GSP_BOOT_WRITE_LIBOS_MAILBOX0            4u
#define NV_GSP_BOOT_WRITE_LIBOS_MAILBOX1            5u
// Emitted only by the row 14 tail (nvGspPlanGa107BootFalconOsTail), never by
// the rows 10-11 list below.
#define NV_GSP_BOOT_WRITE_FALCON_OS                 6u
#define NV_GSP_BOOT_WRITE_LIMIT                     6u

// Five writes, then the named, offset-free SEC2 Booter Load step.
#define NV_GSP_BOOT_WRITELIST_ENTRY_COUNT           6u
#define NV_GSP_BOOT_WRITELIST_WRITE_COUNT           5u

// Row 14 tail: the named, offset-free init-RPC step (row 13), then the one
// FALCON_OS write. Tail steps are their own namespace, deliberately not
// NV_GSP_BOOTSTRAP_STEP_*, so a tail entry cannot alias a rows 10-11 step.
#define NV_GSP_BOOT_TAIL_STEP_NONE                  0u
#define NV_GSP_BOOT_TAIL_STEP_INIT_RPCS             1u
#define NV_GSP_BOOT_TAIL_STEP_FALCON_OS             2u
#define NV_GSP_BOOT_TAIL_STEP_LIMIT                 2u
#define NV_GSP_BOOT_TAIL_ENTRY_COUNT                2u
#define NV_GSP_BOOT_TAIL_WRITE_COUNT                1u

struct NVGspBootWriteListEntry {
    NVGspBooterHsU32 step;    // NV_GSP_BOOTSTRAP_STEP_*
    NVGspBooterHsU32 engine;  // NV_GSP_BOOTSTRAP_ENGINE_*
    NVGspBooterHsU32 write;   // NV_GSP_BOOT_WRITE_*; NONE means no offset
    NVGspBooterHsU32 reg;     // absolute BAR0 offset, 0 when write is NONE
    NVGspBooterHsU32 value;
    NVGspBooterHsU32 mask;    // replaced bits for RMW; zero for full stores/NONE
    bool readModifyWrite;
};

struct NVGspBootWriteListPlan {
    NVGspBootWriteListEntry entries[NV_GSP_BOOT_WRITELIST_ENTRY_COUNT];
    NVGspBooterHsU32 entryCount;
    NVGspBooterHsU32 writeCount;
    NVGspLibosU64 libosListGpuAddress;
    bool everyWriteInGspAperture;
    bool runtimeWriteAuthorized;
    bool valid;
};

// One row 14 tail entry: the same five fields as NVGspBootWriteListEntry, but
// step is NV_GSP_BOOT_TAIL_STEP_*. A separate type, so the compiler refuses a
// tail entry where a rows 10-11 entry is expected.
struct NVGspBootTailEntry {
    NVGspBooterHsU32 step;    // NV_GSP_BOOT_TAIL_STEP_*
    NVGspBooterHsU32 engine;  // NV_GSP_BOOTSTRAP_ENGINE_*
    NVGspBooterHsU32 write;   // NV_GSP_BOOT_WRITE_*; NONE means no offset
    NVGspBooterHsU32 reg;     // absolute BAR0 offset, 0 when write is NONE
    NVGspBooterHsU32 value;
};

struct NVGspBootTailPlan {
    NVGspBootTailEntry entries[NV_GSP_BOOT_TAIL_ENTRY_COUNT];
    NVGspBooterHsU32 entryCount;
    NVGspBooterHsU32 writeCount;
    NVGspBooterHsU32 falconOs;      // RM_RISCV_UCODE_DESC.appVersion, re-derived
    bool followsBooterLoad;         // planned from a valid rows 10-11 list
    bool everyWriteInGspAperture;
    bool runtimeWriteAuthorized;    // always false
    bool valid;
};

static inline bool nvGspBootWriteListSucceeded(NVGspBooterHsU32 verdict)
{
    return verdict == NV_GSP_BOOT_WRITELIST_OK;
}

static inline const char *nvGspBootWriteListVerdictName(NVGspBooterHsU32 verdict)
{
    switch (verdict) {
    case NV_GSP_BOOT_WRITELIST_OK:             return "ok";
    case NV_GSP_BOOT_WRITELIST_ERR_NULL:       return "null";
    case NV_GSP_BOOT_WRITELIST_ERR_POLICY:     return "policy";
    case NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER: return "step-order";
    case NV_GSP_BOOT_WRITELIST_ERR_APERTURE:   return "aperture";
    case NV_GSP_BOOT_WRITELIST_ERR_OFFSET:     return "offset";
    case NV_GSP_BOOT_WRITELIST_ERR_VALUE:      return "value";
    case NV_GSP_BOOT_WRITELIST_ERR_UCODE:      return "ucode";
    default:                                   return "unknown";
    }
}

static inline const char *nvGspBootWriteName(NVGspBooterHsU32 write)
{
    switch (write) {
    case NV_GSP_BOOT_WRITE_NONE:                 return "none";
    case NV_GSP_BOOT_WRITE_ENGINE_RESET_ASSERT:  return "engine-reset-assert";
    case NV_GSP_BOOT_WRITE_ENGINE_RESET_RELEASE: return "engine-reset-release";
    case NV_GSP_BOOT_WRITE_BCR_CTRL:             return "bcr-ctrl";
    case NV_GSP_BOOT_WRITE_LIBOS_MAILBOX0:       return "libos-mailbox0";
    case NV_GSP_BOOT_WRITE_LIBOS_MAILBOX1:       return "libos-mailbox1";
    case NV_GSP_BOOT_WRITE_FALCON_OS:            return "falcon-os";
    default:                                     return "unknown";
    }
}

static inline const char *nvGspBootTailStepName(NVGspBooterHsU32 step)
{
    switch (step) {
    case NV_GSP_BOOT_TAIL_STEP_NONE:      return "none";
    case NV_GSP_BOOT_TAIL_STEP_INIT_RPCS: return "init-rpcs";
    case NV_GSP_BOOT_TAIL_STEP_FALCON_OS: return "falcon-os";
    default:                              return "unknown";
    }
}

// CORE_SELECT_RISCV | VALID_TRUE | BRFETCH_TRUE from the NVFalcon.hpp fields.
static inline NVGspBooterHsU32 nvGspBootWriteListBcrSelectRiscv()
{
    return ((NVGspBooterHsU32)NV_PRISCV_RISCV_BCR_CTRL_CORE_SELECT_RISCV
                << NV_PRISCV_RISCV_BCR_CTRL_CORE_SELECT_SHIFT) |
           ((NVGspBooterHsU32)NV_PRISCV_RISCV_BCR_CTRL_VALID_TRUE
                << NV_PRISCV_RISCV_BCR_CTRL_VALID_SHIFT) |
           ((NVGspBooterHsU32)NV_PRISCV_RISCV_BCR_CTRL_BRFETCH_TRUE
                << NV_PRISCV_RISCV_BCR_CTRL_BRFETCH_SHIFT);
}

// Position i of the order plan (NVGspBooterExecSequencePlan.hpp:433-446).
static inline NVGspBooterHsU32 nvGspBootWriteListOrderStep(NVGspBooterHsU32 index)
{
    switch (index) {
    case 0u: return NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET;
    case 1u: return NV_GSP_BOOTSTRAP_STEP_GSP_BCR_SELECT_RISCV;
    case 2u: return NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX0;
    case 3u: return NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX1;
    case 4u: return NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD;
    default: return NV_GSP_BOOTSTRAP_STEP_NONE;
    }
}

static inline NVGspBootWriteListEntry nvGspBootWriteListEntry(
    NVGspBooterHsU32 step,
    NVGspBooterHsU32 engine,
    NVGspBooterHsU32 write,
    NVGspBooterHsU32 reg,
    NVGspBooterHsU32 value)
{
    NVGspBootWriteListEntry e = {};
    e.step = step;
    e.engine = engine;
    e.write = write;
    e.reg = reg;
    e.value = value;
    e.readModifyWrite = write == NV_GSP_BOOT_WRITE_ENGINE_RESET_ASSERT ||
                        write == NV_GSP_BOOT_WRITE_ENGINE_RESET_RELEASE;
    e.mask = e.readModifyWrite ?
        NV_PGSP_FALCON_ENGINE_RESET_MASK << NV_PGSP_FALCON_ENGINE_RESET_SHIFT : 0u;
    return e;
}

// The one table the planner and the validator both read. index is the
// position in the list; mailbox supplies the two LIBOS values.
static inline bool nvGspBootWriteListExpected(
    NVGspBooterHsU32 index,
    const NVGspLibosMailboxPlan *mailbox,
    NVGspBootWriteListEntry *out)
{
    if (!mailbox || !out) return false;
    switch (index) {
    case 0u:
        *out = nvGspBootWriteListEntry(
            NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET, NV_GSP_BOOTSTRAP_ENGINE_GSP,
            NV_GSP_BOOT_WRITE_ENGINE_RESET_ASSERT,
            nvGspFalconReg(NV_PFALCON_FALCON_ENGINE),
            (NVGspBooterHsU32)NV_PGSP_FALCON_ENGINE_RESET_TRUE
                << NV_PGSP_FALCON_ENGINE_RESET_SHIFT);
        return true;
    case 1u:
        *out = nvGspBootWriteListEntry(
            NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET, NV_GSP_BOOTSTRAP_ENGINE_GSP,
            NV_GSP_BOOT_WRITE_ENGINE_RESET_RELEASE,
            nvGspFalconReg(NV_PFALCON_FALCON_ENGINE),
            (NVGspBooterHsU32)NV_PGSP_FALCON_ENGINE_RESET_FALSE
                << NV_PGSP_FALCON_ENGINE_RESET_SHIFT);
        return true;
    case 2u:
        *out = nvGspBootWriteListEntry(
            NV_GSP_BOOTSTRAP_STEP_GSP_BCR_SELECT_RISCV, NV_GSP_BOOTSTRAP_ENGINE_GSP,
            NV_GSP_BOOT_WRITE_BCR_CTRL,
            nvGspRiscvReg(NV_PRISCV_RISCV_BCR_CTRL),
            nvGspBootWriteListBcrSelectRiscv());
        return true;
    case 3u:
        *out = nvGspBootWriteListEntry(
            NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX0, NV_GSP_BOOTSTRAP_ENGINE_GSP,
            NV_GSP_BOOT_WRITE_LIBOS_MAILBOX0,
            nvGspFalconReg(NV_PFALCON_FALCON_MAILBOX0),
            mailbox->writes[0].value);
        return true;
    case 4u:
        *out = nvGspBootWriteListEntry(
            NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX1, NV_GSP_BOOTSTRAP_ENGINE_GSP,
            NV_GSP_BOOT_WRITE_LIBOS_MAILBOX1,
            nvGspFalconReg(NV_PFALCON_FALCON_MAILBOX1),
            mailbox->writes[1].value);
        return true;
    case 5u:
        *out = nvGspBootWriteListEntry(
            NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD, NV_GSP_BOOTSTRAP_ENGINE_SEC2,
            NV_GSP_BOOT_WRITE_NONE, 0u, 0u);
        return true;
    default:
        return false;
    }
}

// Checks a list as a consumer would receive it. Aperture first, over every
// entry that carries a write; then sequence, then offset, then value.
static inline NVGspBooterHsU32 nvGspValidateBootWriteList(
    const NVGspBootWriteListPlan *list)
{
    if (!list) return NV_GSP_BOOT_WRITELIST_ERR_NULL;
    if (list->runtimeWriteAuthorized) return NV_GSP_BOOT_WRITELIST_ERR_POLICY;
    if (list->entryCount != NV_GSP_BOOT_WRITELIST_ENTRY_COUNT ||
        list->writeCount != NV_GSP_BOOT_WRITELIST_WRITE_COUNT)
        return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;

    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOT_WRITELIST_ENTRY_COUNT; ++i) {
        const NVGspBootWriteListEntry &e = list->entries[i];
        if (e.write != NV_GSP_BOOT_WRITE_NONE && !nvIsInGspAperture(e.reg))
            return NV_GSP_BOOT_WRITELIST_ERR_APERTURE;
    }

    NVGspLibosMailboxPlan mailbox = {};
    if (!nvGspLibosMailboxSucceeded(
            nvGspPlanLibosMailboxWrites(list->libosListGpuAddress, &mailbox)))
        return NV_GSP_BOOT_WRITELIST_ERR_VALUE;
    if (nvGspBootWriteListBcrSelectRiscv() !=
        (NVGspBooterHsU32)NV_PRISCV_RISCV_BCR_CTRL_OBSERVED_START)
        return NV_GSP_BOOT_WRITELIST_ERR_VALUE;

    NVGspBooterHsU32 writes = 0u;
    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOT_WRITELIST_ENTRY_COUNT; ++i) {
        NVGspBootWriteListEntry want = {};
        if (!nvGspBootWriteListExpected(i, &mailbox, &want))
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
        const NVGspBootWriteListEntry &got = list->entries[i];
        if (got.step != want.step || got.engine != want.engine ||
            got.write != want.write)
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
        if (got.reg != want.reg) return NV_GSP_BOOT_WRITELIST_ERR_OFFSET;
        if (got.value != want.value || got.mask != want.mask || got.readModifyWrite != want.readModifyWrite)
            return NV_GSP_BOOT_WRITELIST_ERR_VALUE;
        if (got.write != NV_GSP_BOOT_WRITE_NONE) ++writes;
    }
    if (writes != list->writeCount) return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
    return NV_GSP_BOOT_WRITELIST_OK;
}

// One value-summary builder shared by the legacy order adapter and the complete
// GSP preparation plan. It grants no permission to execute anything.
static inline NVGspBooterHsU32 nvGspPlanBootWritesForLibos(
    NVGspLibosU64 listGpuAddress, NVGspBootWriteListPlan *out)
{
    if (!out) return NV_GSP_BOOT_WRITELIST_ERR_NULL;
    NVGspLibosMailboxPlan mailbox = {};
    if (!nvGspLibosMailboxSucceeded(nvGspPlanLibosMailboxWrites(listGpuAddress, &mailbox)))
        return NV_GSP_BOOT_WRITELIST_ERR_VALUE;
    NVGspBootWriteListPlan staged = {};
    for (NVGspBooterHsU32 i = 0; i < NV_GSP_BOOT_WRITELIST_ENTRY_COUNT; ++i) {
        if (!nvGspBootWriteListExpected(i, &mailbox, &staged.entries[i]))
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
        if (staged.entries[i].write != NV_GSP_BOOT_WRITE_NONE) ++staged.writeCount;
    }
    staged.entryCount = NV_GSP_BOOT_WRITELIST_ENTRY_COUNT;
    staged.libosListGpuAddress = listGpuAddress;
    const NVGspBooterHsU32 verdict = nvGspValidateBootWriteList(&staged);
    if (verdict != NV_GSP_BOOT_WRITELIST_OK) return verdict;
    staged.everyWriteInGspAperture = true;
    staged.valid = true;
    *out = staged;
    return NV_GSP_BOOT_WRITELIST_OK;
}

// Atomic refusal: *out is assigned only after the order plan's claims, its
// step sequence, the LIBOS split and every staged entry have been revalidated.
static inline NVGspBooterHsU32 nvGspPlanGa107BootWriteList(
    const NVGspBootstrapWriteOrderPlan *order,
    NVGspBootWriteListPlan *out)
{
    if (!order || !out) return NV_GSP_BOOT_WRITELIST_ERR_NULL;

    // The order plan's own claims, NVGspBooterExecSequencePlan.hpp:452-463.
    if (!order->valid || order->runtimeWriteAuthorized ||
        !order->normalBootOnly || order->fwsecFrtsPlanned ||
        !order->engineResetBeforeBcr || !order->bcrCoreSelectRiscv ||
        !order->bcrValid || !order->bcrBrFetch || order->hsFalconPathWritesBcr ||
        !order->resetIntoRiscvBeforeLibosMailboxes ||
        !order->libosMailbox0BeforeMailbox1 ||
        !order->libosMailboxesBeforeBooterLoad ||
        !order->booterLoad.valid || order->booterLoad.runtimeWriteAuthorized)
        return NV_GSP_BOOT_WRITELIST_ERR_POLICY;

    if (order->stepCount != NV_GSP_BOOTSTRAP_STEP_COUNT)
        return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOTSTRAP_STEP_COUNT; ++i) {
        const NVGspBooterHsU32 want = nvGspBootWriteListOrderStep(i);
        const NVGspBooterHsU32 engine =
            want == NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD
                ? NV_GSP_BOOTSTRAP_ENGINE_SEC2 : NV_GSP_BOOTSTRAP_ENGINE_GSP;
        if (order->steps[i].step != want || order->steps[i].engine != engine)
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
    }

    // Order positions 2 and 3 are the two LIBOS mailbox steps; only they
    // carry a value (NVGspBooterExecSequencePlan.hpp:300-301).
    NVGspLibosMailboxPlan mailbox = {};
    if (!nvGspLibosMailboxSucceeded(
            nvGspPlanLibosMailboxWrites(order->libosListGpuAddress, &mailbox)) ||
        order->steps[2].value != mailbox.writes[0].value ||
        order->steps[3].value != mailbox.writes[1].value ||
        order->steps[0].value != 0u || order->steps[1].value != 0u ||
        order->steps[4].value != 0u)
        return NV_GSP_BOOT_WRITELIST_ERR_VALUE;

    return nvGspPlanBootWritesForLibos(mailbox.listGpuAddress, out);
}

// ===========================================================================
// Row 14 tail: init RPCs, then FALCON_OS (gap doc rows 13-14, §4b item 6).
//
// After Booter Load (tu102.c:565-572), kgspBootstrap_TU102() sends the init
// RPCs (tu102.c:576-584 -> kernel_gsp.c:4686 kgspSendInitRpcs_IMPL, row 13),
// then writes RM_RISCV_UCODE_DESC.appVersion to NV_PFALCON_FALCON_OS
// (tu102.c:586-588, row 14), then checks that RISC-V started (tu102.c:592,
// row 15). This tail covers the first two, in that order. It is planned only
// from a valid rows 10-11 list, so it cannot be staged ahead of Booter Load.
//
//   INIT_RPCS  a named step with no offset and no value, as SEC2 Booter Load
//              is in the rows 10-11 list. Its frames are NVGspInitRpcPlan.hpp's
//              (fn 72, then fn 73); none of it is a register write.
//   FALCON_OS  nvGspFalconReg(NV_PFALCON_FALCON_OS): engine-relative 0x080
//              (NVFalcon.hpp:127) on the GSP falcon, so 0x110080 absolute,
//              which nvIsInGspAperture() must accept. The value is re-derived
//              here through nvRiscvFalconOsValue() (NVRiscvUcode.hpp:529) from
//              the bootloader blob, so it comes only from a blob whose
//              RM_RISCV_UCODE_DESC type was established. Any other verdict is
//              NV_GSP_BOOT_WRITELIST_ERR_UCODE and stages nothing.
//
// Pure, like the list above: no MMIO, nothing calls nvGspBootWrite(), and
// runtimeWriteAuthorized is always false. Tail verdicts share the
// NV_GSP_BOOT_WRITELIST_* space.
// ===========================================================================

static inline NVGspBootTailEntry nvGspBootTailEntry(
    NVGspBooterHsU32 step,
    NVGspBooterHsU32 engine,
    NVGspBooterHsU32 write,
    NVGspBooterHsU32 reg,
    NVGspBooterHsU32 value)
{
    NVGspBootTailEntry e = {};
    e.step = step;
    e.engine = engine;
    e.write = write;
    e.reg = reg;
    e.value = value;
    return e;
}

// The one tail table the planner and the validator both read. index is the
// position in the tail; falconOs is the staged appVersion.
static inline bool nvGspBootTailExpected(
    NVGspBooterHsU32 index,
    NVGspBooterHsU32 falconOs,
    NVGspBootTailEntry *out)
{
    if (!out) return false;
    switch (index) {
    case 0u:
        *out = nvGspBootTailEntry(
            NV_GSP_BOOT_TAIL_STEP_INIT_RPCS, NV_GSP_BOOTSTRAP_ENGINE_GSP,
            NV_GSP_BOOT_WRITE_NONE, 0u, 0u);
        return true;
    case 1u:
        *out = nvGspBootTailEntry(
            NV_GSP_BOOT_TAIL_STEP_FALCON_OS, NV_GSP_BOOTSTRAP_ENGINE_GSP,
            NV_GSP_BOOT_WRITE_FALCON_OS,
            nvGspFalconReg(NV_PFALCON_FALCON_OS), falconOs);
        return true;
    default:
        return false;
    }
}

// Checks a tail as a consumer would receive it, in the list validator's
// order: policy, counts, aperture over every entry that carries a write, then
// sequence, offset and value. Without the blob the FALCON_OS value can only be
// checked against tail->falconOs; re-deriving it is the planner's job.
static inline NVGspBooterHsU32 nvGspValidateBootTail(const NVGspBootTailPlan *tail)
{
    if (!tail) return NV_GSP_BOOT_WRITELIST_ERR_NULL;
    if (tail->runtimeWriteAuthorized || !tail->followsBooterLoad)
        return NV_GSP_BOOT_WRITELIST_ERR_POLICY;
    if (tail->entryCount != NV_GSP_BOOT_TAIL_ENTRY_COUNT ||
        tail->writeCount != NV_GSP_BOOT_TAIL_WRITE_COUNT)
        return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;

    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOT_TAIL_ENTRY_COUNT; ++i) {
        const NVGspBootTailEntry &e = tail->entries[i];
        if (e.write != NV_GSP_BOOT_WRITE_NONE && !nvIsInGspAperture(e.reg))
            return NV_GSP_BOOT_WRITELIST_ERR_APERTURE;
    }

    NVGspBooterHsU32 writes = 0u;
    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOT_TAIL_ENTRY_COUNT; ++i) {
        NVGspBootTailEntry want = {};
        if (!nvGspBootTailExpected(i, tail->falconOs, &want))
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
        const NVGspBootTailEntry &got = tail->entries[i];
        if (got.step != want.step || got.engine != want.engine ||
            got.write != want.write)
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
        if (got.reg != want.reg) return NV_GSP_BOOT_WRITELIST_ERR_OFFSET;
        if (got.value != want.value) return NV_GSP_BOOT_WRITELIST_ERR_VALUE;
        if (got.write != NV_GSP_BOOT_WRITE_NONE) ++writes;
    }
    if (writes != tail->writeCount) return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
    return NV_GSP_BOOT_WRITELIST_OK;
}

// Atomic refusal: *out is assigned only after the rows 10-11 list has been
// revalidated as received, the bootloader blob has passed
// nvRiscvUcodeVerdict(), and the staged tail has passed nvGspValidateBootTail().
static inline NVGspBooterHsU32 nvGspPlanGa107BootFalconOsTail(
    const NVGspBootWriteListPlan *list,
    const unsigned char *bootloader,
    NVU32 bootloaderLen,
    NVGspBootTailPlan *out)
{
    if (!list || !bootloader || !out) return NV_GSP_BOOT_WRITELIST_ERR_NULL;

    // Booter Load first (tu102.c:565-572 before :576-588): only a list the
    // rows 10-11 planner marked valid, and that still validates, is followed.
    if (!list->valid || list->runtimeWriteAuthorized ||
        !list->everyWriteInGspAperture)
        return NV_GSP_BOOT_WRITELIST_ERR_POLICY;
    const NVGspBooterHsU32 listVerdict = nvGspValidateBootWriteList(list);
    if (!nvGspBootWriteListSucceeded(listVerdict))
        return listVerdict;

    NVU32 falconOs = 0u;
    if (nvRiscvFalconOsValue(bootloader, bootloaderLen, &falconOs) !=
        NV_RISCV_UCODE_OK)
        return NV_GSP_BOOT_WRITELIST_ERR_UCODE;

    NVGspBootTailPlan staged = {};
    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOT_TAIL_ENTRY_COUNT; ++i) {
        if (!nvGspBootTailExpected(i, falconOs, &staged.entries[i]))
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
        if (staged.entries[i].write != NV_GSP_BOOT_WRITE_NONE)
            ++staged.writeCount;
    }
    staged.entryCount = NV_GSP_BOOT_TAIL_ENTRY_COUNT;
    staged.falconOs = falconOs;
    staged.followsBooterLoad = true;
    staged.runtimeWriteAuthorized = false;

    const NVGspBooterHsU32 verdict = nvGspValidateBootTail(&staged);
    if (!nvGspBootWriteListSucceeded(verdict))
        return verdict;

    staged.everyWriteInGspAperture = true;
    staged.valid = true;
    *out = staged;
    return NV_GSP_BOOT_WRITELIST_OK;
}

// Complete normal-boot GSP preparation, kernel_gsp_tu102.c:559-562.
// kernel_falcon_ga102.c:90-95: PreResetWait -> ResetHw -> scrub -> BCR(BRFETCH)
// -> SetRiscvMode. The latter ONLY assigns a software tristate
// (generated/g_kernel_falcon_nvoc.h:957-960); there is NO BCR-valid/ACTIVE poll,
// FALCON_RM seed, IMEM load, or STARTCPU call on this path. This list records
// issued preparation, not acknowledgement that GSP has started executing.
// RESET_READY is best effort for 150 us on silicon (ga102.c:39-40,201-224).
// Scrub is HWCFG2.MEM_SCRUBBING==DONE (ga102.c:243-264), with a caller budget
// replacing GPU_TIMEOUT_DEFAULT. The indexed expansion uses the SAME values
// above, so ENGINE cannot silently revert to blind 0/1 stores.
#define NV_GSP_BOOT_PREP_STEP_COUNT 28u

enum NVGspBootPrepareVerdict {
    NV_GSP_PREP_OK, NV_GSP_PREP_ERR_INPUT, NV_GSP_PREP_ERR_OUTPUT,
    NV_GSP_PREP_ERR_POLICY, NV_GSP_PREP_ERR_WRITES, NV_GSP_PREP_ERR_INDEX, NV_GSP_PREP_ERR_ALIAS
};
enum NVGspBootPrepareName {
    NV_GSP_PREP_RESET_READY, NV_GSP_PREP_ASSERT, NV_GSP_PREP_ASSERT_PROPAGATION,
    NV_GSP_PREP_RELEASE, NV_GSP_PREP_RELEASE_PROPAGATION, NV_GSP_PREP_SCRUB,
    NV_GSP_PREP_BCR, NV_GSP_PREP_TRACK_RISCV, NV_GSP_PREP_MAILBOX0, NV_GSP_PREP_MAILBOX1
};
enum NVGspBootPrepareKind {
    NV_GSP_PREP_READ, NV_GSP_PREP_RMW, NV_GSP_PREP_WRITE, NV_GSP_PREP_POLL,
    NV_GSP_PREP_SOFTWARE_MODE
};
struct NVGspBootPrepareOperation {
    NVGspBootPrepareName name;
    NVGspBootPrepareKind kind;
    NVU32 reg, value, mask, timeoutUs;
    bool timeoutNonfatal;
};
struct NVGspBootPreparePlan {
    NVGspBootWriteListPlan writes;
    NVU32 chipId0;
    NVU32 scrubTimeoutUs;
    bool valid;
};

static inline NVGspBootPrepareVerdict nvGspValidateBootPrepare(const NVGspBootPreparePlan *p)
{
    if (!p) return NV_GSP_PREP_ERR_INPUT;
    if (!p->valid || !p->scrubTimeoutUs || nvPartVerdict(p->chipId0) != NV_PART_TARGET)
        return NV_GSP_PREP_ERR_POLICY;
    if (!p->writes.valid || !p->writes.everyWriteInGspAperture ||
        nvGspValidateBootWriteList(&p->writes) != NV_GSP_BOOT_WRITELIST_OK)
        return NV_GSP_PREP_ERR_WRITES;
    return NV_GSP_PREP_OK;
}

static inline NVGspBootPrepareVerdict nvGspPlanGa107BootPrepare(NVU32 chipId0,
    NVGspLibosU64 libosAddress, NVU32 scrubTimeoutUs, NVGspBootPreparePlan *out)
{
    if (!out) return NV_GSP_PREP_ERR_OUTPUT;
    NVGspBootPreparePlan p = {};
    if (nvGspPlanBootWritesForLibos(libosAddress, &p.writes) != NV_GSP_BOOT_WRITELIST_OK)
        return NV_GSP_PREP_ERR_WRITES;
    p.chipId0 = chipId0; p.scrubTimeoutUs = scrubTimeoutUs; p.valid = true;
    const NVGspBootPrepareVerdict v = nvGspValidateBootPrepare(&p);
    if (v != NV_GSP_PREP_OK) return v;
    *out = p;
    return NV_GSP_PREP_OK;
}

static inline NVGspBootPrepareVerdict nvGspBootPrepareOperationAt(
    const NVGspBootPreparePlan *p, NVU32 index, NVGspBootPrepareOperation *out)
{
    if (!out) return NV_GSP_PREP_ERR_OUTPUT;
    const NVGspBootPrepareVerdict v = nvGspValidateBootPrepare(p);
    if (v != NV_GSP_PREP_OK) return v;
    if (index >= NV_GSP_BOOT_PREP_STEP_COUNT) return NV_GSP_PREP_ERR_INDEX;
    if (nvGspBooterPatchRangesOverlap((const unsigned char *)out, sizeof(*out),
                                      (const unsigned char *)p, sizeof(*p))) return NV_GSP_PREP_ERR_ALIAS;
    NVGspBootPrepareOperation op = {};
    if (index == 0 || index == 23) {
        op.name = index == 0 ? NV_GSP_PREP_RESET_READY : NV_GSP_PREP_SCRUB;
        op.kind = NV_GSP_PREP_POLL;
        op.reg = nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2);
        op.mask = index == 0 ? (NVU32)NV_PFALCON_FALCON_HWCFG2_RESET_READY_MASK << NV_PFALCON_FALCON_HWCFG2_RESET_READY_SHIFT :
            NV_PFALCON_FALCON_HWCFG2_MEM_SCRUBBING_MASK << NV_PFALCON_FALCON_HWCFG2_MEM_SCRUBBING_SHIFT;
        op.value = index == 0 ? op.mask : 0;
        op.timeoutUs = index == 0 ? NV_GSP_BOOTER_EXEC_RESET_READY_BEST_EFFORT_US : p->scrubTimeoutUs;
        op.timeoutNonfatal = index == 0;
    } else if ((index >= 2 && index <= 11) || (index >= 13 && index <= 22)) {
        op.name = index < 12 ? NV_GSP_PREP_ASSERT_PROPAGATION : NV_GSP_PREP_RELEASE_PROPAGATION;
        op.kind = NV_GSP_PREP_READ;
        op.reg = p->writes.entries[0].reg;
    } else if (index == 25) {
        op.name = NV_GSP_PREP_TRACK_RISCV; op.kind = NV_GSP_PREP_SOFTWARE_MODE;
    } else {
        const NVU32 row = index == 1 ? 0u : index == 12 ? 1u : index == 24 ? 2u : index == 26 ? 3u : 4u;
        const NVGspBootWriteListEntry &e = p->writes.entries[row];
        op.name = row == 0 ? NV_GSP_PREP_ASSERT : row == 1 ? NV_GSP_PREP_RELEASE :
            row == 2 ? NV_GSP_PREP_BCR : row == 3 ? NV_GSP_PREP_MAILBOX0 : NV_GSP_PREP_MAILBOX1;
        op.kind = e.readModifyWrite ? NV_GSP_PREP_RMW : NV_GSP_PREP_WRITE;
        op.reg = e.reg; op.value = e.value; op.mask = e.mask;
    }
    *out = op;
    return NV_GSP_PREP_OK;
}

#endif // NV_GSP_BOOT_WRITE_LIST_HPP
