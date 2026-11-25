// SPDX-License-Identifier: MIT
// t-e7ecfd: host suite for NVGspBootWriteList.hpp (gap doc rows 10-11).
//
// Golden table: every entry nvGspPlanGa107BootWriteList() emits, checked
// against literal absolute BAR0 offsets and values. Each offset is cited to
// the vendored GA102 reference headers under
// reference/open-gpu-kernel-modules/src/common/inc/swref/published/ampere/ga102/
// and asserted with nvIsInGspAperture(). The literals are written out here
// rather than taken from the planner's macros, so a drifted macro fails.
//
// Negative controls, table-driven: wrong order, out-of-aperture offsets,
// wrong offsets, wrong values and policy against nvGspValidateBootWriteList();
// broken order plans against nvGspPlanGa107BootWriteList(), where every
// refusal must leave the output byte-for-byte untouched.
//
// Pure: nothing here calls nvGspBootWrite() or performs MMIO.
#include "NVGspBootWriteList.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

// ctest runs each suite from tests/build, so CMake injects the source-tree
// firmware path as NV_FIRMWARE_DIR (tests/CMakeLists.txt). The fallback keeps
// a hand-built binary run from the repo root working. A wrong path still
// FAILS, never skips.
#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR "reference/ga107-firmware"
#endif

static unsigned gChecks = 0u;
static unsigned gFailures = 0u;

static void checkThat(bool cond, const char *what)
{
    ++gChecks;
    if (!cond) {
        ++gFailures;
        std::printf("FAIL: %s\n", what);
    }
}

static void checkCase(bool cond, const char *name, const char *what)
{
    ++gChecks;
    if (!cond) {
        ++gFailures;
        std::printf("FAIL: %s: %s\n", name, what);
    }
}

static void checkRow(bool cond, unsigned row, const char *what)
{
    ++gChecks;
    if (!cond) {
        ++gFailures;
        std::printf("FAIL: row %u: %s\n", row, what);
    }
}

static void checkVerdict(NVGspBooterHsU32 got, NVGspBooterHsU32 want, const char *what)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL: %s: verdict %s, want %s\n", what,
                    nvGspBootWriteListVerdictName(got),
                    nvGspBootWriteListVerdictName(want));
    }
}

static std::vector<unsigned char> load(const char *path)
{
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        checkThat(false, "fixture open");
        return {};
    }
    return std::vector<unsigned char>(std::istreambuf_iterator<char>(f), {});
}

// Same fixture as tests/test_nv_gsp_booter_exec_sequence_plan.cpp.
static NVGspBooterFuseObservation observation(unsigned raw)
{
    NVGspBooterFuseObservation observed = {};
    observed.ucodeId = NV_GSP_GA107_BOOTER_HS_UCODE_ID;
    observed.registerOffset = NV_GSP_GA107_SEC2_UCODE_VERSION_BASE_REG +
        (observed.ucodeId - NV_GSP_GA107_SEC2_UCODE_FIRST_ID) *
        NV_GSP_GA107_SEC2_UCODE_VERSION_STRIDE;
    observed.rawFuse = raw;
    observed.fuseVersion = nvGspBooterFuseVersionFromMask(raw);
    observed.valid = true;
    return observed;
}

static std::vector<unsigned char> privateImage(
    const std::vector<unsigned char> &blob,
    const NVGspBooterFuseObservation &observed)
{
    NVGspBooterHsPlan hs = {};
    checkThat(nvGspPlanBooterHs(blob.data(), blob.size(), &hs) == NV_GSP_BOOTER_HS_OK,
              "fixture hs parse");
    std::vector<unsigned char> image(hs.firmwareBytes, 0x5au);
    NVGspBooterFusePatchPlan built = {};
    checkThat(nvGspBuildObservedBooterPrivateImage(
                  blob.data(), blob.size(), &observed,
                  image.data(), image.size(), &built) == NV_GSP_BOOTER_FUSE_PATCH_OK,
              "fixture private image");
    checkThat(built.valid, "fixture patch policy valid");
    return image;
}

struct Fixture {
    std::vector<unsigned char> blob;
    NVGspBooterFuseObservation observed;
    std::vector<unsigned char> image;
};

// Same WPR metadata and LIBOS list addresses as testBootstrapWriteOrder in
// tests/test_nv_gsp_booter_exec_sequence_plan.cpp.
static const std::uint64_t kWprMeta = 0x12345678abcdef01ull;
static const std::uint64_t kLibosList = 0x0000000123450000ull;

static bool planOrder(const Fixture &f, std::uint64_t libosList,
                      NVGspBootstrapWriteOrderPlan *order, const char *what)
{
    const NVGspBooterHsU32 verdict = nvGspPlanGa107BootstrapWriteOrder(
        f.blob.data(), f.blob.size(), &f.observed,
        f.image.data(), f.image.size(), kWprMeta, libosList, order);
    if (verdict != NV_GSP_BOOTSTRAP_ORDER_OK)
        std::printf("FAIL: %s: bootstrap order verdict=%s\n", what,
                    nvGspBootstrapWriteOrderVerdictName(verdict));
    const bool ok = verdict == NV_GSP_BOOTSTRAP_ORDER_OK && order->valid;
    checkCase(ok, what, "bootstrap order fixture accepted");
    return ok;
}

// ---------------------------------------------------------------------------
// Golden table. Offsets are absolute BAR0; values are for kLibosList.
// ---------------------------------------------------------------------------
struct GoldenRow {
    NVGspBooterHsU32 step;
    NVGspBooterHsU32 engine;
    NVGspBooterHsU32 write;
    NVGspBooterHsU32 reg;
    NVGspBooterHsU32 value;
    NVGspBooterHsU32 orderIndex;  // position in nvGspPlanGa107BootstrapWriteOrder
    const char *writeName;
};

static const GoldenRow kGolden[] = {
    // dev_gsp.h:31 NV_PGSP_FALCON_ENGINE 0x1103c0, RESET_TRUE (NVFalcon.hpp:461).
    { NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET, NV_GSP_BOOTSTRAP_ENGINE_GSP,
      NV_GSP_BOOT_WRITE_ENGINE_RESET_ASSERT, 0x001103c0u, 0x00000001u, 0u,
      "engine-reset-assert" },
    // dev_gsp.h:31 NV_PGSP_FALCON_ENGINE 0x1103c0, RESET_FALSE (NVFalcon.hpp:462).
    { NV_GSP_BOOTSTRAP_STEP_GSP_ENGINE_RESET, NV_GSP_BOOTSTRAP_ENGINE_GSP,
      NV_GSP_BOOT_WRITE_ENGINE_RESET_RELEASE, 0x001103c0u, 0x00000000u, 0u,
      "engine-reset-release" },
    // dev_riscv_pri.h:27 NV_FALCON2_GSP_BASE 0x111000 + dev_riscv_pri.h:55
    // NV_PRISCV_RISCV_BCR_CTRL 0x668. CORE_SELECT_RISCV | VALID | BRFETCH = 0x111.
    { NV_GSP_BOOTSTRAP_STEP_GSP_BCR_SELECT_RISCV, NV_GSP_BOOTSTRAP_ENGINE_GSP,
      NV_GSP_BOOT_WRITE_BCR_CTRL, 0x00111668u, 0x00000111u, 1u,
      "bcr-ctrl" },
    // dev_gsp.h:27 NV_PGSP_FALCON_MAILBOX0 0x110040, low 32 bits of kLibosList.
    { NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX0, NV_GSP_BOOTSTRAP_ENGINE_GSP,
      NV_GSP_BOOT_WRITE_LIBOS_MAILBOX0, 0x00110040u, 0x23450000u, 2u,
      "libos-mailbox0" },
    // dev_gsp.h:29 NV_PGSP_FALCON_MAILBOX1 0x110044, high 32 bits of kLibosList.
    { NV_GSP_BOOTSTRAP_STEP_GSP_LIBOS_MAILBOX1, NV_GSP_BOOTSTRAP_ENGINE_GSP,
      NV_GSP_BOOT_WRITE_LIBOS_MAILBOX1, 0x00110044u, 0x00000001u, 3u,
      "libos-mailbox1" },
    // SEC2 Booter Load keeps its name and gets no offset and no value.
    { NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD, NV_GSP_BOOTSTRAP_ENGINE_SEC2,
      NV_GSP_BOOT_WRITE_NONE, 0u, 0u, 4u,
      "none" },
};

static_assert(sizeof(kGolden) / sizeof(kGolden[0]) == NV_GSP_BOOT_WRITELIST_ENTRY_COUNT,
              "golden table covers every write-list entry");

static void testOffsetsMatchReferenceHeaders()
{
    std::puts("1. offsets and values: literals against the reference-header macros");
    checkThat(nvGspFalconReg(NV_PFALCON_FALCON_ENGINE) == 0x001103c0u &&
              static_cast<NVGspBooterHsU32>(NV_PGSP_FALCON_ENGINE) == 0x001103c0u,
              "engine: dev_gsp.h:31 0x1103c0 = nvGspFalconReg(NV_PFALCON_FALCON_ENGINE)");
    checkThat(nvGspRiscvReg(NV_PRISCV_RISCV_BCR_CTRL) == 0x00111668u,
              "bcr_ctrl: dev_riscv_pri.h:27 base 0x111000 + dev_riscv_pri.h:55 0x668");
    checkThat(nvGspFalconReg(NV_PFALCON_FALCON_MAILBOX0) == 0x00110040u &&
              static_cast<NVGspBooterHsU32>(NV_PGSP_FALCON_MAILBOX0) == 0x00110040u &&
              NV_GSP_LIBOS_MAILBOX0_REG_TU102 == 0x00110040u,
              "mailbox0: dev_gsp.h:27 0x110040 = nvGspFalconReg(MAILBOX0) = libos reg");
    checkThat(nvGspFalconReg(NV_PFALCON_FALCON_MAILBOX1) == 0x00110044u &&
              static_cast<NVGspBooterHsU32>(NV_PGSP_FALCON_MAILBOX1) == 0x00110044u &&
              NV_GSP_LIBOS_MAILBOX1_REG_TU102 == 0x00110044u,
              "mailbox1: dev_gsp.h:29 0x110044 = nvGspFalconReg(MAILBOX1) = libos reg");
    checkThat(nvGspBootWriteListBcrSelectRiscv() == 0x00000111u &&
              static_cast<NVGspBooterHsU32>(NV_PRISCV_RISCV_BCR_CTRL_OBSERVED_START) ==
                  0x00000111u,
              "bcr value: riscv | valid | brfetch = 0x111 = observed start");
    checkThat((static_cast<NVGspBooterHsU32>(NV_PGSP_FALCON_ENGINE_RESET_TRUE)
                   << NV_PGSP_FALCON_ENGINE_RESET_SHIFT) == 0x00000001u &&
              (static_cast<NVGspBooterHsU32>(NV_PGSP_FALCON_ENGINE_RESET_FALSE)
                   << NV_PGSP_FALCON_ENGINE_RESET_SHIFT) == 0x00000000u,
              "engine reset: assert 1, release 0 (NVFalcon.hpp:459-462)");
}

// ---------------------------------------------------------------------------
// Aperture. dev_gsp.h:26 gives NV_PGSP as 0x113fff:0x110000.
// ---------------------------------------------------------------------------
struct ApertureRow {
    NVGspBooterHsU32 reg;
    bool inside;
    const char *what;
};

static const ApertureRow kAperture[] = {
    { 0x00110000u, true,  "NV_PGSP base is inside" },
    { 0x00113ffcu, true,  "last dword of NV_PGSP is inside" },
    { 0x0010fffcu, false, "dword below NV_PGSP is outside" },
    { 0x00114000u, false, "first dword past NV_PGSP is outside" },
    { 0x000003c0u, false, "falcon-relative ENGINE 0x3c0, not rebased, is outside" },
    { 0x00000668u, false, "riscv-relative BCR_CTRL 0x668, not rebased, is outside" },
    { 0x00840040u, false, "0x840040, another engine's range, is outside" },
};

static void testAperture()
{
    std::puts("2. aperture: NV_PGSP bounds, then every golden write offset");
    for (const ApertureRow &a : kAperture)
        checkThat(nvIsInGspAperture(a.reg) == a.inside, a.what);
    for (unsigned i = 0u; i < NV_GSP_BOOT_WRITELIST_ENTRY_COUNT; ++i) {
        if (kGolden[i].write == NV_GSP_BOOT_WRITE_NONE)
            continue;
        checkRow(nvIsInGspAperture(kGolden[i].reg), i, "golden write offset inside NV_PGSP");
    }
}

static void testGoldenList(const Fixture &f)
{
    std::puts("3. golden list: four gsp steps as five writes, then sec2 booter load by name");
    NVGspBootstrapWriteOrderPlan order = {};
    if (!planOrder(f, kLibosList, &order, "golden order"))
        return;

    NVGspBootWriteListPlan p;
    std::memset(&p, 0xA5, sizeof(p));
    const NVGspBooterHsU32 verdict = nvGspPlanGa107BootWriteList(&order, &p);
    checkVerdict(verdict, NV_GSP_BOOT_WRITELIST_OK, "golden write list");
    if (!nvGspBootWriteListSucceeded(verdict))
        return;

    checkThat(p.valid, "write list valid");
    checkThat(!p.runtimeWriteAuthorized, "write list never authorizes runtime writes");
    checkThat(p.everyWriteInGspAperture, "write list claims every write inside NV_PGSP");
    checkThat(p.entryCount == NV_GSP_BOOT_WRITELIST_ENTRY_COUNT, "six entries");
    checkThat(p.writeCount == NV_GSP_BOOT_WRITELIST_WRITE_COUNT, "five writes");
    checkThat(p.libosListGpuAddress == kLibosList, "libos list address retained");
    checkVerdict(nvGspValidateBootWriteList(&p), NV_GSP_BOOT_WRITELIST_OK,
                 "planner output revalidates");

    NVGspBooterHsU32 goldenWrites = 0u;
    for (unsigned i = 0u; i < NV_GSP_BOOT_WRITELIST_ENTRY_COUNT; ++i) {
        const GoldenRow &want = kGolden[i];
        const NVGspBootWriteListEntry &got = p.entries[i];
        checkRow(got.step == want.step, i, "step");
        checkRow(got.engine == want.engine, i, "engine");
        checkRow(got.write == want.write, i, "write kind");
        checkRow(got.reg == want.reg, i, "absolute BAR0 offset");
        checkRow(got.value == want.value, i, "value");
        const bool resetField = i < 2u;
        checkRow(got.readModifyWrite == resetField, i, "ENGINE requires RMW, not a blind store");
        checkRow(got.mask == (resetField ? 1u : 0u), i, "only ENGINE RESET bit is replaced");
        checkRow(std::strcmp(nvGspBootWriteName(got.write), want.writeName) == 0, i,
                 "write name");
        checkRow(std::strcmp(nvGspBootstrapWriteStepName(got.step), "unknown") != 0, i,
                 "entry keeps its bootstrap step name");
        checkRow(got.step == order.steps[want.orderIndex].step &&
                     got.engine == order.steps[want.orderIndex].engine,
                 i, "step and engine follow the order plan");
        if (want.write != NV_GSP_BOOT_WRITE_NONE) {
            ++goldenWrites;
            checkRow(nvIsInGspAperture(got.reg), i, "write offset inside NV_PGSP");
        } else {
            checkRow(got.reg == 0u && got.value == 0u, i,
                     "named step carries no offset and no value");
        }
    }
    checkThat(goldenWrites == NV_GSP_BOOT_WRITELIST_WRITE_COUNT,
              "golden table carries exactly the five writes");
    checkThat(p.entries[3].value == order.steps[2].value &&
                  p.entries[4].value == order.steps[3].value,
              "mailbox values are the order plan's values");
    checkThat(p.entries[NV_GSP_BOOT_WRITELIST_ENTRY_COUNT - 1u].step ==
                  NV_GSP_BOOTSTRAP_STEP_SEC2_BOOTER_LOAD,
              "sec2 booter load stays last");
}

// ---------------------------------------------------------------------------
// LIBOS split (NVGspLibosInit.hpp:182-200): MAILBOX0 low, MAILBOX1 high.
// ---------------------------------------------------------------------------
struct SplitRow {
    std::uint64_t address;
    NVGspBooterHsU32 low;
    NVGspBooterHsU32 high;
    const char *what;
};

static const SplitRow kSplits[] = {
    { 0x0000000123450000ull, 0x23450000u, 0x00000001u, "sibling-suite list address" },
    { 0x00000000ffefe000ull, 0xffefe000u, 0x00000000u,
      "pair captured at pgsp-sequence.txt:393-394" },
    { 0x0000000100000000ull, 0x00000000u, 0x00000001u, "zero low word" },
    { 0xfffffffffffff000ull, 0xfffff000u, 0xffffffffu, "top page" },
};

static void testMailboxSplits(const Fixture &f)
{
    std::puts("4. libos mailbox split: low to 0x110040, high to 0x110044");
    for (const SplitRow &s : kSplits) {
        NVGspBootstrapWriteOrderPlan order = {};
        if (!planOrder(f, s.address, &order, s.what))
            continue;
        NVGspBootWriteListPlan p = {};
        checkVerdict(nvGspPlanGa107BootWriteList(&order, &p), NV_GSP_BOOT_WRITELIST_OK,
                     s.what);
        checkCase(p.entries[3].reg == 0x00110040u && p.entries[3].value == s.low,
                  s.what, "mailbox0 carries the low 32 bits at 0x110040");
        checkCase(p.entries[4].reg == 0x00110044u && p.entries[4].value == s.high,
                  s.what, "mailbox1 carries the high 32 bits at 0x110044");
        checkCase(p.libosListGpuAddress == s.address, s.what, "list address retained");
        checkVerdict(nvGspValidateBootWriteList(&p), NV_GSP_BOOT_WRITELIST_OK, s.what);
    }
}

// ---------------------------------------------------------------------------
// Validator negative controls.
// ---------------------------------------------------------------------------
static void swapEntries(NVGspBootWriteListPlan &l, unsigned a, unsigned b)
{
    const NVGspBootWriteListEntry t = l.entries[a];
    l.entries[a] = l.entries[b];
    l.entries[b] = t;
}

struct ListCase {
    const char *what;
    void (*mutate)(NVGspBootWriteListPlan &);
    NVGspBooterHsU32 want;
};

static const ListCase kListCases[] = {
    // Wrong order.
    { "engine release before assert",
      [](NVGspBootWriteListPlan &l) { swapEntries(l, 0u, 1u); },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "bcr before engine release",
      [](NVGspBootWriteListPlan &l) { swapEntries(l, 1u, 2u); },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "mailbox1 before mailbox0",
      [](NVGspBootWriteListPlan &l) { swapEntries(l, 3u, 4u); },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "sec2 booter load before mailbox1",
      [](NVGspBootWriteListPlan &l) { swapEntries(l, 4u, 5u); },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "sec2 booter load moved first",
      [](NVGspBootWriteListPlan &l) {
          const NVGspBootWriteListEntry last = l.entries[5];
          for (unsigned i = 5u; i > 0u; --i)
              l.entries[i] = l.entries[i - 1u];
          l.entries[0] = last;
      },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "sec2 booter load attributed to gsp",
      [](NVGspBootWriteListPlan &l) { l.entries[5].engine = NV_GSP_BOOTSTRAP_ENGINE_GSP; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "engine reset assert attributed to sec2",
      [](NVGspBootWriteListPlan &l) { l.entries[0].engine = NV_GSP_BOOTSTRAP_ENGINE_SEC2; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },

    // Out of aperture.
    { "mailbox0 offset outside NV_PGSP",
      [](NVGspBootWriteListPlan &l) { l.entries[3].reg = 0x00840040u; },
      NV_GSP_BOOT_WRITELIST_ERR_APERTURE },
    { "bcr offset left riscv-relative",
      [](NVGspBootWriteListPlan &l) {
          l.entries[2].reg = static_cast<NVGspBooterHsU32>(NV_PRISCV_RISCV_BCR_CTRL);
      },
      NV_GSP_BOOT_WRITELIST_ERR_APERTURE },
    { "engine offset left falcon-relative",
      [](NVGspBootWriteListPlan &l) {
          l.entries[0].reg = static_cast<NVGspBooterHsU32>(NV_PFALCON_FALCON_ENGINE);
      },
      NV_GSP_BOOT_WRITELIST_ERR_APERTURE },
    { "engine release at the first dword past NV_PGSP",
      [](NVGspBootWriteListPlan &l) { l.entries[1].reg = 0x00114000u; },
      NV_GSP_BOOT_WRITELIST_ERR_APERTURE },
    { "mailbox1 at the dword below NV_PGSP",
      [](NVGspBootWriteListPlan &l) { l.entries[4].reg = 0x0010fffcu; },
      NV_GSP_BOOT_WRITELIST_ERR_APERTURE },
    { "aperture is checked before order",
      [](NVGspBootWriteListPlan &l) {
          swapEntries(l, 3u, 4u);
          l.entries[3].reg = 0x00840044u;
      },
      NV_GSP_BOOT_WRITELIST_ERR_APERTURE },
    { "sec2 booter load given a write at offset 0",
      [](NVGspBootWriteListPlan &l) { l.entries[5].write = NV_GSP_BOOT_WRITE_LIBOS_MAILBOX0; },
      NV_GSP_BOOT_WRITELIST_ERR_APERTURE },

    // Wrong offset inside the aperture.
    { "sec2 booter load given an offset",
      [](NVGspBootWriteListPlan &l) { l.entries[5].reg = 0x00110040u; },
      NV_GSP_BOOT_WRITELIST_ERR_OFFSET },
    { "mailbox0 at the mailbox1 offset",
      [](NVGspBootWriteListPlan &l) { l.entries[3].reg = 0x00110044u; },
      NV_GSP_BOOT_WRITELIST_ERR_OFFSET },
    { "bcr at the falcon engine offset",
      [](NVGspBootWriteListPlan &l) { l.entries[2].reg = 0x001103c0u; },
      NV_GSP_BOOT_WRITELIST_ERR_OFFSET },

    // Wrong value.
    { "engine reset converted to blind full-register write",
      [](NVGspBootWriteListPlan &l) { l.entries[0].readModifyWrite = false; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "engine reset mask widened",
      [](NVGspBootWriteListPlan &l) { l.entries[1].mask = 0xffffffffu; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "mailbox converted to RMW",
      [](NVGspBootWriteListPlan &l) { l.entries[3].readModifyWrite = true; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "engine reset assert written as release",
      [](NVGspBootWriteListPlan &l) { l.entries[0].value = 0u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "engine reset left asserted",
      [](NVGspBootWriteListPlan &l) { l.entries[1].value = 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "bcr with core select cleared",
      [](NVGspBootWriteListPlan &l) { l.entries[2].value = 0x00000110u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "mailbox0 value off by a page",
      [](NVGspBootWriteListPlan &l) { l.entries[3].value += 0x1000u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "mailbox halves swapped",
      [](NVGspBootWriteListPlan &l) {
          const NVGspBooterHsU32 t = l.entries[3].value;
          l.entries[3].value = l.entries[4].value;
          l.entries[4].value = t;
      },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "sec2 booter load given a value",
      [](NVGspBootWriteListPlan &l) { l.entries[5].value = 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "list address disagrees with the mailbox values",
      [](NVGspBootWriteListPlan &l) { l.libosListGpuAddress += 0x1000u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "zero list address",
      [](NVGspBootWriteListPlan &l) { l.libosListGpuAddress = 0u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "unaligned list address",
      [](NVGspBootWriteListPlan &l) { l.libosListGpuAddress += 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },

    // Policy and shape.
    { "runtime write authorized",
      [](NVGspBootWriteListPlan &l) { l.runtimeWriteAuthorized = true; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "policy is checked before shape",
      [](NVGspBootWriteListPlan &l) {
          l.runtimeWriteAuthorized = true;
          l.entryCount = NV_GSP_BOOT_WRITELIST_ENTRY_COUNT - 1u;
      },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "entry count short",
      [](NVGspBootWriteListPlan &l) { l.entryCount = NV_GSP_BOOT_WRITELIST_ENTRY_COUNT - 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "write count inflated",
      [](NVGspBootWriteListPlan &l) { l.writeCount = NV_GSP_BOOT_WRITELIST_WRITE_COUNT + 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "write count short",
      [](NVGspBootWriteListPlan &l) { l.writeCount = NV_GSP_BOOT_WRITELIST_WRITE_COUNT - 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
};

static void testValidatorRefusals(const NVGspBootWriteListPlan &good)
{
    std::puts("5. validator negative controls: order, aperture, offset, value, policy");
    checkVerdict(nvGspValidateBootWriteList(&good), NV_GSP_BOOT_WRITELIST_OK,
                 "unmutated list (positive control)");
    for (const ListCase &c : kListCases) {
        NVGspBootWriteListPlan l = good;
        c.mutate(l);
        checkVerdict(nvGspValidateBootWriteList(&l), c.want, c.what);
    }
}

// ---------------------------------------------------------------------------
// Planner negative controls: broken order plans, refused atomically.
// ---------------------------------------------------------------------------
static void swapSteps(NVGspBootstrapWriteOrderPlan &o, unsigned a, unsigned b)
{
    const auto t = o.steps[a];
    o.steps[a] = o.steps[b];
    o.steps[b] = t;
}

struct OrderCase {
    const char *what;
    void (*mutate)(NVGspBootstrapWriteOrderPlan &);
    NVGspBooterHsU32 want;
};

static const OrderCase kOrderCases[] = {
    // The order plan's own claims (NVGspBooterExecSequencePlan.hpp:452-463).
    { "order plan not valid",
      [](NVGspBootstrapWriteOrderPlan &o) { o.valid = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "order plan authorizes runtime writes",
      [](NVGspBootstrapWriteOrderPlan &o) { o.runtimeWriteAuthorized = true; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "order plan not normal-boot only",
      [](NVGspBootstrapWriteOrderPlan &o) { o.normalBootOnly = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "fwsec-frts planned",
      [](NVGspBootstrapWriteOrderPlan &o) { o.fwsecFrtsPlanned = true; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "engine reset not before bcr",
      [](NVGspBootstrapWriteOrderPlan &o) { o.engineResetBeforeBcr = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "bcr core select not riscv",
      [](NVGspBootstrapWriteOrderPlan &o) { o.bcrCoreSelectRiscv = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "bcr valid cleared",
      [](NVGspBootstrapWriteOrderPlan &o) { o.bcrValid = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "bcr brfetch cleared",
      [](NVGspBootstrapWriteOrderPlan &o) { o.bcrBrFetch = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "hs falcon path writes bcr",
      [](NVGspBootstrapWriteOrderPlan &o) { o.hsFalconPathWritesBcr = true; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "reset into riscv not before the mailboxes",
      [](NVGspBootstrapWriteOrderPlan &o) { o.resetIntoRiscvBeforeLibosMailboxes = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "mailbox0 not before mailbox1",
      [](NVGspBootstrapWriteOrderPlan &o) { o.libosMailbox0BeforeMailbox1 = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "mailboxes not before booter load",
      [](NVGspBootstrapWriteOrderPlan &o) { o.libosMailboxesBeforeBooterLoad = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "booter load plan not valid",
      [](NVGspBootstrapWriteOrderPlan &o) { o.booterLoad.valid = false; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "booter load plan authorizes runtime writes",
      [](NVGspBootstrapWriteOrderPlan &o) { o.booterLoad.runtimeWriteAuthorized = true; },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },
    { "policy is checked before step order",
      [](NVGspBootstrapWriteOrderPlan &o) {
          o.valid = false;
          o.stepCount = NV_GSP_BOOTSTRAP_STEP_COUNT - 1u;
      },
      NV_GSP_BOOT_WRITELIST_ERR_POLICY },

    // Wrong order.
    { "step count short",
      [](NVGspBootstrapWriteOrderPlan &o) { o.stepCount = NV_GSP_BOOTSTRAP_STEP_COUNT - 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "bcr before engine reset",
      [](NVGspBootstrapWriteOrderPlan &o) { swapSteps(o, 0u, 1u); },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "mailbox1 before mailbox0",
      [](NVGspBootstrapWriteOrderPlan &o) { swapSteps(o, 2u, 3u); },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "booter load before mailbox1",
      [](NVGspBootstrapWriteOrderPlan &o) { swapSteps(o, 3u, 4u); },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "booter load attributed to gsp",
      [](NVGspBootstrapWriteOrderPlan &o) { o.steps[4].engine = NV_GSP_BOOTSTRAP_ENGINE_GSP; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },
    { "engine reset attributed to sec2",
      [](NVGspBootstrapWriteOrderPlan &o) { o.steps[0].engine = NV_GSP_BOOTSTRAP_ENGINE_SEC2; },
      NV_GSP_BOOT_WRITELIST_ERR_STEP_ORDER },

    // Wrong value.
    { "mailbox0 value off by a page",
      [](NVGspBootstrapWriteOrderPlan &o) { o.steps[2].value += 0x1000u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "mailbox1 value flipped",
      [](NVGspBootstrapWriteOrderPlan &o) { o.steps[3].value ^= 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "value on the engine reset step",
      [](NVGspBootstrapWriteOrderPlan &o) { o.steps[0].value = 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "value on the bcr step",
      [](NVGspBootstrapWriteOrderPlan &o) { o.steps[1].value = 0x00000111u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "value on the booter load step",
      [](NVGspBootstrapWriteOrderPlan &o) { o.steps[4].value = 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "list address moved a page",
      [](NVGspBootstrapWriteOrderPlan &o) { o.libosListGpuAddress += 0x1000u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "zero list address",
      [](NVGspBootstrapWriteOrderPlan &o) { o.libosListGpuAddress = 0u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
    { "unaligned list address",
      [](NVGspBootstrapWriteOrderPlan &o) { o.libosListGpuAddress += 1u; },
      NV_GSP_BOOT_WRITELIST_ERR_VALUE },
};

static void testPlannerRefusals(const NVGspBootstrapWriteOrderPlan &goodOrder)
{
    std::puts("6. planner negative controls: broken order plans refused atomically");
    NVGspBootWriteListPlan accepted = {};
    checkVerdict(nvGspPlanGa107BootWriteList(&goodOrder, &accepted),
                 NV_GSP_BOOT_WRITELIST_OK, "unmutated order (positive control)");
    for (const OrderCase &c : kOrderCases) {
        NVGspBootstrapWriteOrderPlan o = goodOrder;
        c.mutate(o);
        NVGspBootWriteListPlan out;
        std::memset(&out, 0xA5, sizeof(out));
        unsigned char before[sizeof(out)];
        std::memcpy(before, &out, sizeof(out));
        checkVerdict(nvGspPlanGa107BootWriteList(&o, &out), c.want, c.what);
        checkCase(std::memcmp(&out, before, sizeof(out)) == 0, c.what,
                  "refusal leaves output byte-for-byte untouched");
    }
}

static void testNullsAndNames(const NVGspBootstrapWriteOrderPlan &order)
{
    std::puts("7. null inputs and names");
    NVGspBootWriteListPlan out;
    std::memset(&out, 0xA5, sizeof(out));
    unsigned char before[sizeof(out)];
    std::memcpy(before, &out, sizeof(out));
    checkVerdict(nvGspPlanGa107BootWriteList(nullptr, &out), NV_GSP_BOOT_WRITELIST_ERR_NULL,
                 "null order plan");
    checkVerdict(nvGspPlanGa107BootWriteList(&order, nullptr), NV_GSP_BOOT_WRITELIST_ERR_NULL,
                 "null output");
    checkThat(std::memcmp(&out, before, sizeof(out)) == 0,
              "null refusal leaves output byte-for-byte untouched");
    checkVerdict(nvGspValidateBootWriteList(nullptr), NV_GSP_BOOT_WRITELIST_ERR_NULL,
                 "null list");

    checkThat(nvGspBootWriteListSucceeded(NV_GSP_BOOT_WRITELIST_OK), "ok succeeds");
    for (NVGspBooterHsU32 v = 1u; v <= NV_GSP_BOOT_WRITELIST_VERDICT_LIMIT; ++v)
        checkThat(!nvGspBootWriteListSucceeded(v), "every error verdict fails");
    for (NVGspBooterHsU32 v = 0u; v <= NV_GSP_BOOT_WRITELIST_VERDICT_LIMIT; ++v)
        checkThat(std::strcmp(nvGspBootWriteListVerdictName(v), "unknown") != 0,
                  "in-range write-list verdict named");
    checkThat(std::strcmp(nvGspBootWriteListVerdictName(
                              NV_GSP_BOOT_WRITELIST_VERDICT_LIMIT + 1u), "unknown") == 0,
              "out-of-range write-list verdict unknown");
    for (NVGspBooterHsU32 w = 0u; w <= NV_GSP_BOOT_WRITE_LIMIT; ++w)
        checkThat(std::strcmp(nvGspBootWriteName(w), "unknown") != 0,
                  "in-range write kind named");
    checkThat(std::strcmp(nvGspBootWriteName(NV_GSP_BOOT_WRITE_LIMIT + 1u), "unknown") == 0,
              "out-of-range write kind unknown");
    for (NVGspBooterHsU32 a = 0u; a <= NV_GSP_BOOT_WRITE_LIMIT; ++a)
        for (NVGspBooterHsU32 b = a + 1u; b <= NV_GSP_BOOT_WRITE_LIMIT; ++b)
            checkThat(std::strcmp(nvGspBootWriteName(a), nvGspBootWriteName(b)) != 0,
                      "write kind names are distinct");
}

static void runTests()
{
    Fixture f;
    static const char kBlobPath[] = NV_FIRMWARE_DIR "/booter_load-570.144.bin";
    f.blob = load(kBlobPath);
    if (f.blob.empty()) {
        checkThat(false, "fixture loaded and non-empty");
        std::fprintf(stderr, "fixture missing or empty: %s\n", kBlobPath);
        return;
    }
    f.observed = observation(0u);
    f.image = privateImage(f.blob, f.observed);

    testOffsetsMatchReferenceHeaders();
    testAperture();
    testGoldenList(f);
    testMailboxSplits(f);

    NVGspBootstrapWriteOrderPlan order = {};
    NVGspBootWriteListPlan good = {};
    if (planOrder(f, kLibosList, &order, "negative-control order") &&
        nvGspPlanGa107BootWriteList(&order, &good) == NV_GSP_BOOT_WRITELIST_OK) {
        testValidatorRefusals(good);
        testPlannerRefusals(order);
    } else {
        checkThat(false, "negative-control fixtures");
    }
    testNullsAndNames(order);
}

int main()
{
    runTests();
    std::printf("\n%d checks, %d failures\n", static_cast<int>(gChecks), static_cast<int>(gFailures));
    return gFailures == 0 ? 0 : 1;
}
