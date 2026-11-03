// SPDX-License-Identifier: MIT
#ifndef NV_GSP_BOOT_WRITE_LIST_HPP
#define NV_GSP_BOOT_WRITE_LIST_HPP

#include "NVGspBooterExecSequencePlan.hpp"
#include "NVFalcon.hpp"

// ===========================================================================
// GSP bootstrap write list, normal boot (gap doc rows 10-11).
//
// nvGspPlanGa107BootstrapWriteOrder (NVGspBooterExecSequencePlan.hpp:397)
// names the five bootstrap steps and emits no register offset. This planner
// turns its four GSP-side steps into ordered absolute BAR0 offset/value pairs.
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
//   ENGINE    RESET_TRUE then RESET_FALSE (NVFalcon.hpp:459-462): the assert
//             and release pair NVGspBoot.hpp:697-705 writes and
//             tests/test_gsp_boot.cpp:570-571 journals. kflcnResetHw's GA102
//             body is still unread (NVGspBooterExecSequencePlan.hpp:301-302),
//             so this pair is the kext's sequence, not a citation of RM's.
//             PreResetWait and WaitForResetToFinish are polls, not writes, and
//             have no entry here; a consumer must still perform them.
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
#define NV_GSP_BOOT_WRITELIST_VERDICT_LIMIT         6u

#define NV_GSP_BOOT_WRITE_NONE                      0u
#define NV_GSP_BOOT_WRITE_ENGINE_RESET_ASSERT       1u
#define NV_GSP_BOOT_WRITE_ENGINE_RESET_RELEASE      2u
#define NV_GSP_BOOT_WRITE_BCR_CTRL                  3u
#define NV_GSP_BOOT_WRITE_LIBOS_MAILBOX0            4u
#define NV_GSP_BOOT_WRITE_LIBOS_MAILBOX1            5u
#define NV_GSP_BOOT_WRITE_LIMIT                     5u

// Five writes, then the named, offset-free SEC2 Booter Load step.
#define NV_GSP_BOOT_WRITELIST_ENTRY_COUNT           6u
#define NV_GSP_BOOT_WRITELIST_WRITE_COUNT           5u

struct NVGspBootWriteListEntry {
    NVGspBooterHsU32 step;    // NV_GSP_BOOTSTRAP_STEP_*
    NVGspBooterHsU32 engine;  // NV_GSP_BOOTSTRAP_ENGINE_*
    NVGspBooterHsU32 write;   // NV_GSP_BOOT_WRITE_*; NONE means no offset
    NVGspBooterHsU32 reg;     // absolute BAR0 offset, 0 when write is NONE
    NVGspBooterHsU32 value;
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
    default:                                     return "unknown";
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
        if (got.value != want.value) return NV_GSP_BOOT_WRITELIST_ERR_VALUE;
        if (got.write != NV_GSP_BOOT_WRITE_NONE) ++writes;
    }
    if (writes != list->writeCount) return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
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

    NVGspBootWriteListPlan staged = {};
    for (NVGspBooterHsU32 i = 0u; i < NV_GSP_BOOT_WRITELIST_ENTRY_COUNT; ++i) {
        if (!nvGspBootWriteListExpected(i, &mailbox, &staged.entries[i]))
            return NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER;
        if (staged.entries[i].write != NV_GSP_BOOT_WRITE_NONE)
            ++staged.writeCount;
    }
    staged.entryCount = NV_GSP_BOOT_WRITELIST_ENTRY_COUNT;
    staged.libosListGpuAddress = mailbox.listGpuAddress;
    staged.runtimeWriteAuthorized = false;

    const NVGspBooterHsU32 verdict = nvGspValidateBootWriteList(&staged);
    if (!nvGspBootWriteListSucceeded(verdict))
        return verdict;

    staged.everyWriteInGspAperture = true;
    staged.valid = true;
    *out = staged;
    return NV_GSP_BOOT_WRITELIST_OK;
}

#endif // NV_GSP_BOOT_WRITE_LIST_HPP
