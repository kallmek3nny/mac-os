// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereHostSyncMemOp610.hpp:
//   - C56F MEM_OP_A..D SYS_MEMBAR / LOCAL MEMBAR (5 dwords)
//   - C56F MEM_OP_A..D L2 flush/invalidate/clean-comptags/wait-pending-reads
//   - C56F MEM_OP_A..D in-stream GPU MMU TLB invalidation (ALL PDBs & ONE 4KiB PA PDB, rejecting aperture hole 1)
//   - C56F 64-bit/32-bit timeline semaphore ACQ_STRICT_GEQ / RELEASE (with WFI & 16B PTIMER TS) + atomic REDUCTION
//   - C56F WFI (CURRENT_VEID / ALL), TSG YIELD & NON_STALL_INTERRUPT!
#include "NVAmpereHostSyncMemOp610.hpp"
#include <cstdio>

static int gChecks = 0, gFailures = 0;

static bool checkBool(const char *label, bool ok)
{
    ++gChecks;
    if (!ok) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
    return ok;
}

int main()
{
    NVU32 pb[16] = {};
    NVU32 dw = 0u;

    // 1. SYS_MEMBAR & LOCAL MEMBAR emit exact 5 dwords (MEM_OP_A..D)!
    const bool sysOk = nvC56fBuildMembarPush610(true, pb, 16u, &dw) == NV_GSP_RM610_OK &&
                       dw == NV_C56F_MEM_OP_DWORDS && pb[3] == NV_C56F_MEMBAR_TYPE_SYS &&
                       pb[4] == (NV_C56F_MEM_OP_D_OP_MEMBAR << 27);
    const bool locOk = nvC56fBuildMembarPush610(false, pb, 16u, &dw) == NV_GSP_RM610_OK &&
                       pb[3] == NV_C56F_MEMBAR_TYPE_LOCAL;
    checkBool("C56F SYS_MEMBAR & LOCAL MEMBAR emit exact 5 dwords on host subchannel 0",
              sysOk && locOk && ((pb[0] >> 13) & 0x7u) == NV_C56F_HOST_SUBCHANNEL);

    // 2. All 5 valid L2 cache ops emit exact 5 dwords; invalid op rejected!
    const NVU32 ops[5] = {
        NV_C56F_MEM_OP_D_OP_L2_PEERMEM_INVALIDATE, NV_C56F_MEM_OP_D_OP_L2_SYSMEM_INVALIDATE,
        NV_C56F_MEM_OP_D_OP_L2_CLEAN_COMPTAGS, NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY,
        NV_C56F_MEM_OP_D_OP_L2_WAIT_SYS_PENDING_READS
    };
    bool allL2 = true;
    for (NVU32 i = 0u; i < 5u; ++i) {
        if (nvC56fBuildL2CacheOpPush610(ops[i], pb, 16u, &dw) != NV_GSP_RM610_OK ||
            dw != NV_C56F_MEM_OP_DWORDS || (pb[4] >> 27) != ops[i])
            allL2 = false;
    }
    checkBool("all 5 C56F L2 cache ops accepted & invalid op (0x11) rejected",
              allL2 && nvC56fBuildL2CacheOpPush610(0x11u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. MMU TLB invalidate ALL PDBs with SYSMEMBAR & GLOBALLY ACK encodes exact bits!
    checkBool("C56F MMU TLB invalidate ALL PDBs sets SYSMEMBAR, PDB_ALL & ACK_GLOBALLY",
              nvC56fBuildMmuTlbInvalidatePush610(true, 0ull, 0u, true, true, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C56F_MEM_OP_DWORDS && pb[1] == (1u << 11) && pb[3] == (1u | (1u << 5)) &&
              pb[4] == (NV_C56F_MEM_OP_D_OP_MMU_TLB_INVALIDATE << 27));

    // 4. MMU TLB invalidate ONE PDB (4KiB-aligned 39-bit PA in VIDMEM / SYSMEM_COH)!
    const NVGspWprU64 pdbPa = 0x00000003aabb1000ull;
    checkBool("C56F MMU TLB invalidate ONE PDB encodes 4KiB-aligned PA & aperture cleanly",
              nvC56fBuildMmuTlbInvalidatePush610(false, pdbPa, NV_C56F_PDB_APERTURE_SYSMEM_COH, true, true, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              (pb[3] & 0xfffff000u) == 0xaabb1000u && ((pb[3] >> 10) & 3u) == NV_C56F_PDB_APERTURE_SYSMEM_COH &&
              (pb[4] & 0x07ffffffu) == 0x3u);

    // 5. MMU TLB invalidate ONE refuses zero PA, <4KiB PA, >59-bit PA (bits 26:0 of HI), or clc56f.h aperture hole 1!
    checkBool("ONE-PDB TLB invalidate refuses zero/<4KiB/>59-bit PA & aperture hole 1",
              nvC56fBuildMmuTlbInvalidatePush610(false, 0ull, 0u, true, true, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildMmuTlbInvalidatePush610(false, 0x100800ull, 0u, true, true, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildMmuTlbInvalidatePush610(false, (1ull << 59), 0u, true, true, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildMmuTlbInvalidatePush610(false, 0x100000ull, 1u, true, true, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 6. 64-bit timeline ACQ_STRICT_GEQ with TSG switch emits exact 6 dwords!
    checkBool("64-bit host ACQ_STRICT_GEQ with SWITCH_TSG emits exact 6 dwords",
              nvC56fBuildHostSemaphorePush610(0x001b00000008ull, 0x0000000212345678ull,
                                              NV_C56F_SEM_OP_ACQ_STRICT_GEQ, true, true, false, false, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C56F_SEM_EXEC_DWORDS && pb[1] == 8u && pb[2] == 0x1bu &&
              pb[3] == 0x12345678u && pb[4] == 2u &&
              pb[5] == (NV_C56F_SEM_OP_ACQ_STRICT_GEQ | NV_C56F_SEM_EXEC_PAYLOAD_64BIT | NV_C56F_SEM_EXEC_SWITCH_TSG));

    // 7. 64-bit timeline RELEASE with WFI + 16B PTIMER timestamp enforces 16B alignment!
    checkBool("64-bit host RELEASE with WFI + timestamp enforces 16B alignment & sets WFI+TS bits",
              nvC56fBuildHostSemaphorePush610(0x001b00000010ull, 0x1122334455667788ull,
                                              NV_C56F_SEM_OP_RELEASE, true, false, true, true, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              pb[5] == (NV_C56F_SEM_OP_RELEASE | NV_C56F_SEM_EXEC_PAYLOAD_64BIT | NV_C56F_SEM_EXEC_RELEASE_WFI | NV_C56F_SEM_EXEC_RELEASE_TIMESTAMP) &&
              nvC56fBuildHostSemaphorePush610(0x001b00000008ull, 1ull,
                                              NV_C56F_SEM_OP_RELEASE, true, false, true, true, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 8. 32-bit host RELEASE zeros PAYLOAD_HI & accepts 4B alignment!
    checkBool("32-bit host RELEASE accepts 4B alignment & zeros PAYLOAD_HI",
              nvC56fBuildHostSemaphorePush610(0x001b00000004ull, 0xffffffff00000042ull,
                                              NV_C56F_SEM_OP_RELEASE, false, false, true, false, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              pb[3] == 0x42u && pb[4] == 0u && (pb[5] & NV_C56F_SEM_EXEC_PAYLOAD_64BIT) == 0u);

    // 9. Misaligned 8B (for 64-bit), >40-bit VA, or invalid semOp (>5) refused on host semaphore!
    checkBool("misaligned 8B, >40-bit VA, or invalid semOp refused on host semaphore",
              nvC56fBuildHostSemaphorePush610(0x100004ull, 1ull, NV_C56F_SEM_OP_ACQUIRE, true, false, false, false, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildHostSemaphorePush610((1ull << 40), 1ull, NV_C56F_SEM_OP_ACQUIRE, false, false, false, false, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildHostSemaphorePush610(0x100000ull, 1ull, NV_C56F_SEM_OP_REDUCTION, false, false, false, false, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Host 64-bit unsigned IADD atomic reduction with WFI emits exact 6 dwords!
    checkBool("64-bit unsigned host atomic IADD with WFI emits exact 6 dwords",
              nvC56fBuildHostSemaphoreReductionPush610(0x001c00000008ull, 10ull, NV_C56F_SEM_RED_IADD,
                                                       true, true, true, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C56F_SEM_EXEC_DWORDS && pb[3] == 10u && pb[4] == 0u &&
              pb[5] == (NV_C56F_SEM_OP_REDUCTION | NV_C56F_SEM_EXEC_RELEASE_WFI | NV_C56F_SEM_EXEC_PAYLOAD_64BIT |
                        (NV_C56F_SEM_RED_IADD << 27) | NV_C56F_SEM_EXEC_RED_UNSIGNED));

    // 11. All 8 host reduction ops (0..7 IMIN..DEC) accepted; op=8 refused!
    bool redAll = true;
    for (NVU32 op = 0u; op <= NV_C56F_SEM_RED_DEC; ++op) {
        if (nvC56fBuildHostSemaphoreReductionPush610(0x100000ull, 1ull, op, false, false, false, pb, 16u, &dw) != NV_GSP_RM610_OK)
            redAll = false;
    }
    checkBool("all 8 host reduction ops (IMIN..DEC) accepted & op=8 refused",
              redAll && nvC56fBuildHostSemaphoreReductionPush610(0x100000ull, 1ull, 8u, false, false, false, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 12. Host WFI (CURRENT_VEID=0 & ALL=1) emits exact 2 dwords; scope > 1 refused!
    checkBool("C56F WFI accepts CURRENT_VEID(0) & ALL(1), refuses scope > 1",
              nvC56fBuildWfiPush610(NV_C56F_WFI_SCOPE_CURRENT_VEID, pb, 16u, &dw) == NV_GSP_RM610_OK && dw == 2u && pb[1] == 0u &&
              nvC56fBuildWfiPush610(NV_C56F_WFI_SCOPE_ALL, pb, 16u, &dw) == NV_GSP_RM610_OK && pb[1] == 1u &&
              nvC56fBuildWfiPush610(2u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. Host YIELD TSG emits exact 2 dwords with YIELD_OP_TSG (3)!
    checkBool("C56F YIELD TSG emits exact 2 dwords with op=3",
              nvC56fBuildYieldTsgPush610(pb, 16u, &dw) == NV_GSP_RM610_OK && dw == 2u && pb[1] == NV_C56F_YIELD_OP_TSG);

    // 14. Host NON_STALL_INTERRUPT emits exact 2 dwords with handle/token!
    checkBool("C56F NON_STALL_INTERRUPT emits exact 2 dwords with token",
              nvC56fBuildNonStallInterruptPush610(0x12345678u, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == 2u && pb[1] == 0x12345678u);

    // 15. Undersized output pushbuffer capacity refused across all builders!
    checkBool("undersized output buffer refused across all C56F builders",
              nvC56fBuildMembarPush610(true, pb, 4u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildL2CacheOpPush610(NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY, pb, 4u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildMmuTlbInvalidatePush610(true, 0ull, 0u, true, true, pb, 4u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildHostSemaphorePush610(0x100000ull, 1ull, 0u, false, false, false, false, pb, 5u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildHostSemaphoreReductionPush610(0x100000ull, 1ull, 0u, false, false, false, pb, 5u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildWfiPush610(0u, pb, 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildYieldTsgPush610(pb, 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildNonStallInterruptPush610(0u, pb, 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. All 6 host semaphore ops (0..5) accepted cleanly!
    bool semAll = true;
    for (NVU32 op = 0u; op <= NV_C56F_SEM_OP_ACQ_NOR; ++op) {
        if (nvC56fBuildHostSemaphorePush610(0x100000ull, 1ull, op, false, false, false, false, pb, 16u, &dw) != NV_GSP_RM610_OK)
            semAll = false;
    }
    checkBool("all 6 C56F host semaphore ops (ACQUIRE..ACQ_NOR) accepted cleanly", semAll);

    // 17. PDB aperture VIDMEM(0), SYSMEM_COH(2) & SYSMEM_NCOH(3) accepted; hole 1 & >3 rejected!
    checkBool("nvC56fPdbApertureValid accepts 0/2/3 & rejects hole 1 and 4",
              nvC56fPdbApertureValid(0u) && !nvC56fPdbApertureValid(1u) &&
              nvC56fPdbApertureValid(2u) && nvC56fPdbApertureValid(3u) && !nvC56fPdbApertureValid(4u));

    // 18. 39-bit max PDB physical address (0x7f_ffff_f000) accepted cleanly!
    checkBool("top 39-bit PDB PA (0x7ffffff000) accepted cleanly",
              nvC56fBuildMmuTlbInvalidatePush610(false, 0x0000007ffffff000ull, NV_C56F_PDB_APERTURE_VIDMEM, false, false, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              (pb[4] & 0x07ffffffu) == 0x7fu);

    // 19. Null output pointers refused cleanly across all builders!
    checkBool("null outPush / outDwords pointers refused cleanly",
              nvC56fBuildMembarPush610(true, nullptr, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildL2CacheOpPush610(NV_C56F_MEM_OP_D_OP_L2_FLUSH_DIRTY, pb, 16u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildMmuTlbInvalidatePush610(true, 0ull, 0u, true, true, nullptr, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildHostSemaphorePush610(0x100000ull, 1ull, 0u, false, false, false, false, pb, 16u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildWfiPush610(0u, nullptr, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC56fBuildYieldTsgPush610(pb, 16u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc56f.h method byte offsets pinned!
    checkBool("verified clc56f.h host MEM_OP, SEM_EXECUTE, WFI, YIELD & INTR offsets pinned",
              NV_C56F_NON_STALL_INTERRUPT == 0x0020u &&
              NV_C56F_MEM_OP_A == 0x0028u &&
              NV_C56F_SET_REFERENCE == 0x0050u &&
              NV_C56F_SEM_ADDR_LO == 0x005cu &&
              NV_C56F_WFI == 0x0078u &&
              NV_C56F_YIELD == 0x0080u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
