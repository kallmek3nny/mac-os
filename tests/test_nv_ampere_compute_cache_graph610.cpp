// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereComputeCacheGraph610.hpp:
//   - C7C0 shader/data/constant cache invalidation barriers (0x021c)
//   - C7C0 TIC + TSC cache invalidation (ALL & single 22-bit tagged line, NO_WFI)
//   - C7C0 49-bit VA compute TIC/TSC pool + bindless CB slot binding (10 dwords)
//   - C7C0 CWD reference counter + SKED cache control + PCAS2 graph actions (rejecting holes 4 & 5)
//   - C7C0 compute-queue 49-bit VA MME hardware atomic reductions (4B/8B + SYSMEMBAR/SYNC)!
#include "NVAmpereComputeCacheGraph610.hpp"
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

    // 1. Shader cache invalidation encodes INSTRUCTION | DATA | FLUSH_DATA | CONSTANT cleanly!
    const NVU32 maskAll = NV_C7C0_INV_CACHE_INSTRUCTION | NV_C7C0_INV_CACHE_FLUSH_DATA |
                          NV_C7C0_INV_CACHE_DATA | NV_C7C0_INV_CACHE_CONSTANT;
    checkBool("nvC7c0BuildShaderCacheInvalidatePush610 encodes full barrier mask (2 dwords)",
              nvC7c0BuildShaderCacheInvalidatePush610(maskAll, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7C0_SHADER_CACHE_INV_DWORDS && pb[1] == maskAll);

    // 2. Zero or unknown bits in shader cache invalidation mask refused!
    checkBool("zero or reserved shader cache invalidation bits refused",
              nvC7c0BuildShaderCacheInvalidatePush610(0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildShaderCacheInvalidatePush610(1u << 3, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildShaderCacheInvalidatePush610(1u << 16, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. TIC/TSC cache invalidation ALL lines encodes 0x0 for both methods (4 dwords)!
    checkBool("nvC7c0BuildTexSamplerCacheInvalidatePush610(ALL) emits exact 4 dwords",
              nvC7c0BuildTexSamplerCacheInvalidatePush610(false, 0u, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7C0_TEX_SAMPLER_INV_DWORDS && pb[1] == 0u && pb[3] == 0u);

    // 4. Single-line TIC/TSC invalidation encodes bit 0 | (tag22 << 4); tag > 22-bit refused!
    checkBool("single-line TIC/TSC invalidation encodes tag & rejects >22-bit tag",
              nvC7c0BuildTexSamplerCacheInvalidatePush610(true, 0x12345u, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              pb[1] == (1u | (0x12345u << 4)) && pb[3] == (1u | (0x12345u << 4)) &&
              nvC7c0BuildTexSamplerCacheInvalidatePush610(true, 0x400000u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 5. 49-bit VA compute TIC/TSC pool + bindless CB slot 3 emits exact 10 dwords!
    checkBool("nvC7c0BuildTexSamplerPoolBindPush610 binds 49-bit TIC/TSC pools + bindless slot 3 (10 dwords)",
              nvC7c0BuildTexSamplerPoolBindPush610(0x0001800000001000ull, 4095u,
                                                   0x0001800000100000ull, 65535u, 3u,
                                                   pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7C0_TEX_POOL_BIND_DWORDS &&
              pb[1] == 0x00018000u && pb[2] == 0x1000u && pb[3] == 4095u &&
              pb[5] == 0x00018000u && pb[6] == 0x100000u && pb[7] == 65535u && pb[9] == 3u);

    // 6. Misaligned (<32B) pool VA, >20b sampler index, >22b header index, or bindless slot > 7 refused!
    checkBool("pool bind refuses <32B VA, out-of-range maxIndex, or bindlessCbSlot > 7",
              nvC7c0BuildTexSamplerPoolBindPush610(0x10010ull, 15u, 0x20000ull, 15u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildTexSamplerPoolBindPush610(0x10000ull, NV_C7C0_SAMPLER_POOL_MAX_INDEX + 1u, 0x20000ull, 15u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildTexSamplerPoolBindPush610(0x10000ull, 15u, 0x20000ull, NV_C7C0_HEADER_POOL_MAX_INDEX + 1u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildTexSamplerPoolBindPush610(0x10000ull, 15u, 0x20000ull, 15u, 8u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. CWD reference counter + SKED cache control + PCAS2 PREFETCH_SCHEDULE emits exact 8 dwords!
    checkBool("nvC7c0BuildCwdPcas2GraphActionPush610 encodes CWD ref + SKED + PCAS2 (8 dwords)",
              nvC7c0BuildCwdPcas2GraphActionPush610(5u, 0x1234u, true, 0x001200004100ull,
                                                    NV_C7C0_PCAS2_ACTION_PREFETCH_SCHED, 7u, 12u,
                                                    pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == NV_C7C0_CWD_PCAS2_GRAPH_DWORDS &&
              pb[1] == (5u | (0x1234u << 8)) && pb[3] == 1u &&
              pb[5] == static_cast<NVU32>(0x001200004100ull >> 8) &&
              pb[7] == (NV_C7C0_PCAS2_ACTION_PREFETCH_SCHED | (7u << 8) | (12u << 14)));

    // 8. All valid PCAS2 actions (0..3, 6..13) accepted; holes 4, 5 & >=14 rejected!
    bool actOk = true;
    for (NVU32 a = 0u; a <= 3u; ++a) if (!nvC7c0Pcas2ActionValid(a)) actOk = false;
    for (NVU32 a = 6u; a <= 13u; ++a) if (!nvC7c0Pcas2ActionValid(a)) actOk = false;
    const bool holesRej = !nvC7c0Pcas2ActionValid(4u) && !nvC7c0Pcas2ActionValid(5u) && !nvC7c0Pcas2ActionValid(14u);
    checkBool("all 12 valid PCAS2 actions accepted; holes 4, 5 & >=14 rejected", actOk && holesRej);

    // 9. PCAS2 refuses hole action 4, misaligned (<256B) or >40-bit QMD VA, or select > 63!
    checkBool("PCAS2 refuses hole action, <256B/>40-bit QMD VA, or out-of-range select/value/offset",
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 0u, false, 0x100000ull, 4u, 0u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 0u, false, 0x100080ull, 2u, 0u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 0u, false, (1ull << 40), 2u, 0u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildCwdPcas2GraphActionPush610(64u, 0u, false, 0x100000ull, 2u, 0u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 0x10000u, false, 0x100000ull, 2u, 0u, 0u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 0u, false, 0x100000ull, 2u, 0u, 0x400u, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 10. Compute MME 49-bit VA 8B signed MAX atomic reduction + SYSMEMBAR/SYNC (9 dwords)!
    checkBool("C7C0 MME 8B signed MAX + SYSMEMBAR/SYNC emits exact 9 dwords",
              nvC7c0BuildMmeAtomicReductionPush610(0x0001d00000000008ull, 2u, true, true, true, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == 9u && pb[1] == 0x0001d000u && pb[2] == 8u && pb[4] == (2u | (1u << 4) | (1u << 8)));

    // 11. Compute MME 4B unsigned ADD without sync emits exact 5 dwords!
    checkBool("C7C0 MME 4B unsigned ADD without sync emits exact 5 dwords",
              nvC7c0BuildMmeAtomicReductionPush610(0x0001d00000000004ull, 0u, false, false, false, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              dw == 5u && pb[4] == 0u);

    // 12. Compute MME refuses misaligned 8B VA, >49-bit VA, or reductionOp > 7!
    checkBool("C7C0 MME refuses misaligned 8B VA, >49-bit VA, or op > 7",
              nvC7c0BuildMmeAtomicReductionPush610(0x100004ull, 0u, false, true, false, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildMmeAtomicReductionPush610((1ull << 49), 0u, false, false, false, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildMmeAtomicReductionPush610(0x100000ull, 8u, false, false, false, pb, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 13. All 8 MME reduction ops (0..7) accepted cleanly!
    bool mmeAll = true;
    for (NVU32 op = 0u; op <= NV_C7C0_MME_RED_OP_MAX; ++op) {
        if (nvC7c0BuildMmeAtomicReductionPush610(0x100000ull, op, false, false, false, pb, 16u, &dw) != NV_GSP_RM610_OK)
            mmeAll = false;
    }
    checkBool("all 8 compute MME reduction ops (0..7) accepted cleanly", mmeAll);

    // 14. Undersized output pushbuffer capacity refused across all 5 builders!
    checkBool("undersized output pushbuffer capacity refused across all 5 C7C0 builders",
              nvC7c0BuildShaderCacheInvalidatePush610(NV_C7C0_INV_CACHE_DATA, pb, 1u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildTexSamplerCacheInvalidatePush610(false, 0u, pb, 3u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildTexSamplerPoolBindPush610(0x10000ull, 15u, 0x20000ull, 15u, 0u, pb, 9u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 0u, false, 0x100000ull, 2u, 0u, 0u, pb, 7u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildMmeAtomicReductionPush610(0x100000ull, 0u, false, false, true, pb, 8u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 15. Max 22-bit TIC pool index & max 20-bit TSC pool index accepted cleanly!
    checkBool("max 20-bit sampler & 22-bit header pool indices accepted cleanly",
              nvC7c0BuildTexSamplerPoolBindPush610(0x100000000ull, NV_C7C0_SAMPLER_POOL_MAX_INDEX,
                                                   0x200000000ull, NV_C7C0_HEADER_POOL_MAX_INDEX,
                                                   NV_C7C0_BINDLESS_CB_MAX_SLOT, pb, 16u, &dw) == NV_GSP_RM610_OK);

    // 16. CWD INC_CWD_REF_COUNTER (0xd) & DEC_DEPENDENCE (0x7) actions encode cleanly!
    checkBool("CWD INC_CWD_REF_COUNTER (0xd) & DEC_DEPENDENCE (0x7) encode cleanly",
              nvC7c0BuildCwdPcas2GraphActionPush610(63u, 0xffffu, false, 0x200000ull, NV_C7C0_PCAS2_ACTION_INC_CWD_REF_COUNTER, 63u, 0x3ffu, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 1u, false, 0x200000ull, NV_C7C0_PCAS2_ACTION_DEC_DEPENDENCE, 1u, 0u, pb, 16u, &dw) == NV_GSP_RM610_OK);

    // 17. All pushbuffer headers target NV_COMPUTE_SUBCHANNEL (subchannel 1)!
    nvC7c0BuildShaderCacheInvalidatePush610(NV_C7C0_INV_CACHE_DATA, pb, 16u, &dw);
    const NVU32 sc = (pb[0] >> 13) & 0x7u;
    checkBool("emitted headers target NV_COMPUTE_SUBCHANNEL (1)", sc == NV_COMPUTE_SUBCHANNEL);

    // 18. LOCKS-only shader cache invalidation accepted cleanly!
    checkBool("NV_C7C0_INV_CACHE_LOCKS-only invalidation accepted",
              nvC7c0BuildShaderCacheInvalidatePush610(NV_C7C0_INV_CACHE_LOCKS, pb, 16u, &dw) == NV_GSP_RM610_OK &&
              pb[1] == NV_C7C0_INV_CACHE_LOCKS);

    // 19. Null output pointers refused cleanly across all 5 builders!
    checkBool("null outPush / outDwords pointers refused cleanly",
              nvC7c0BuildShaderCacheInvalidatePush610(NV_C7C0_INV_CACHE_DATA, nullptr, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildTexSamplerCacheInvalidatePush610(false, 0u, pb, 16u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildTexSamplerPoolBindPush610(0x10000ull, 15u, 0x20000ull, 15u, 0u, nullptr, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildCwdPcas2GraphActionPush610(0u, 0u, false, 0x100000ull, 2u, 0u, 0u, pb, 16u, nullptr) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvC7c0BuildMmeAtomicReductionPush610(0x100000ull, 0u, false, false, false, nullptr, 16u, &dw) == NV_GSP_RM610_ERR_ARGUMENT);

    // 20. Verified clc7c0.h method byte offsets pinned!
    checkBool("verified clc7c0.h cache, CWD/PCAS2, pool & MME offsets pinned",
              NV_C7C0_INVALIDATE_SHADER_CACHES == 0x021cu &&
              NV_C7C0_INVALIDATE_TEX_HEADER_NO_WFI == 0x0244u &&
              NV_C7C0_SET_CWD_REF_COUNTER == 0x0248u &&
              NV_C7C0_SET_SKED_CACHE_CONTROL == 0x02ccu &&
              NV_C7C0_SET_MME_MEM_ADDRESS_A == 0x0550u &&
              NV_C7C0_INVALIDATE_SAMPLER_NO_WFI == 0x1424u &&
              NV_C7C0_SET_TEX_SAMPLER_POOL_A == 0x155cu &&
              NV_C7C0_SET_TEX_HEADER_POOL_A == 0x1574u &&
              NV_C7C0_SET_BINDLESS_TEXTURE == 0x2608u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
