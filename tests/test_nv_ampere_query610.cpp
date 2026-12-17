// SPDX-License-Identifier: MIT
// Host-only verification of NVAmpereQuery610.hpp:
//   - GPU timestamp reports (GPUStartTime / GPUEndTime, 16-byte 4-word PTIMER record)
//   - 64-bit hardware occlusion queries (ZPASS_PIXEL_CNT64 + CLEAR_REPORT_VALUE + ZPASS enable/disable)
//   - Hardware pipeline statistics (DA_VERTICES, DA_PRIMITIVES, VS/PS invocations)
//   - Hardware conditional/predicated rendering (SET_RENDER_ENABLE_A/B/C)
//   - 16-byte report decoder & elapsed GPU duration underflow refusal.
#include "NVAmpereQuery610.hpp"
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
    NVAmpere3dStream610 s = {};

    // 1. GPU start & end timestamp reports (5 dwords each, 16B aligned 40-bit VA).
    nvAmpere3dStreamReset(&s);
    checkBool("GPU timestamp report emits 5 dwords with REPORT_ONLY|AFTER_WRITES|LOC_ALL|TIMESTAMP|4WORDS",
              nvAmpere3dEmitTimestampReport(&s, 0x001200000010ull, 0xaaaau, true) == NV_GSP_RM610_OK &&
              s.count == 5u &&
              s.push[0] == nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_REPORT_SEMAPHORE_A, 4u) &&
              s.push[1] == 0x12u && s.push[2] == 0x10u && s.push[3] == 0xaaaau &&
              s.push[4] == (NV_C797_SEM_D_OP_REPORT_ONLY | NV_C797_SEM_D_RELEASE_AFTER_WRITES_BIT |
                            NV_C797_SEM_D_LOC_ALL | (NV_C797_SEM_D_RPT_TIMESTAMP << 23) |
                            NV_C797_SEM_D_STRUCT_FOUR_WORDS));

    // 2. Unaligned (<16B) and >40-bit timestamp report VA refused!
    checkBool("misaligned (<16B) and >40-bit timestamp report VAs refused",
              nvAmpere3dEmitTimestampReport(&s, 0x001200000008ull, 1u, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitTimestampReport(&s, 1ull << 40, 1u, true) == NV_GSP_RM610_ERR_ARGUMENT);

    // 3. Begin + End 64-bit hardware occlusion query!
    nvAmpere3dStreamReset(&s);
    checkBool("beginOcclusionQuery(clear=true) emits 4 dwords (CLEAR_REPORT_VALUE + ZPASS_ENABLE=1)",
              nvAmpere3dEmitBeginOcclusionQuery(&s, true) == NV_GSP_RM610_OK && s.count == 4u &&
              s.push[1] == NV_C797_CLEAR_RPT_ZPASS_PIXEL_CNT && s.push[3] == 1u);

    checkBool("endOcclusionQuery(disable=true) emits 7 dwords (ZPASS_PIXEL_CNT64 report + ZPASS_ENABLE=0)",
              nvAmpere3dEmitEndOcclusionQuery(&s, 0x001200000020ull, true) == NV_GSP_RM610_OK &&
              s.count == 11u &&
              s.push[8] == (NV_C797_SEM_D_OP_REPORT_ONLY | NV_C797_SEM_D_RELEASE_AFTER_WRITES_BIT |
                            NV_C797_SEM_D_LOC_DEPTH_TEST | (NV_C797_SEM_D_RPT_ZPASS_PIXEL_CNT64 << 23) |
                            NV_C797_SEM_D_STRUCT_FOUR_WORDS) &&
              s.push[10] == 0u);

    // 4. Begin without clear (2 dwords) & end without disable (5 dwords).
    nvAmpere3dStreamReset(&s);
    checkBool("beginOcclusionQuery(clear=false) & endOcclusionQuery(disable=false) emit 2 + 5 dwords",
              nvAmpere3dEmitBeginOcclusionQuery(&s, false) == NV_GSP_RM610_OK && s.count == 2u &&
              nvAmpere3dEmitEndOcclusionQuery(&s, 0x001200000030ull, false) == NV_GSP_RM610_OK && s.count == 7u);

    // 5. Pipeline statistics counter clear + report (PS_INVOCATIONS & VS_INVOCATIONS).
    nvAmpere3dStreamReset(&s);
    checkBool("pipeline statistics counter clear + report encode PS_INVOCATIONS & VS_INVOCATIONS",
              nvAmpere3dEmitClearCounter(&s, NV_C797_CLEAR_RPT_PS_INVOCATIONS) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitPipelineStatReport(&s, 0x001200000040ull, NV_C797_SEM_D_RPT_PS_INVOCATIONS,
                                               NV_C797_SEM_D_LOC_PIXEL_SHADER) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitClearCounter(&s, NV_C797_CLEAR_RPT_VS_INVOCATIONS) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitPipelineStatReport(&s, 0x001200000050ull, NV_C797_SEM_D_RPT_VS_INVOCATIONS,
                                               NV_C797_SEM_D_LOC_VERTEX_SHADER) == NV_GSP_RM610_OK &&
              s.count == 14u);

    // 6. Invalid counter clear type or report code refused!
    checkBool("invalid counter clearType (0x1c) and reportCode (0x1f) refused",
              nvAmpere3dEmitClearCounter(&s, 0x1cu) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitPipelineStatReport(&s, 0x001200000040ull, 0x1fu, NV_C797_SEM_D_LOC_ALL) == NV_GSP_RM610_ERR_ARGUMENT);

    // 7. Conditional rendering: CONDITIONAL requires 16B aligned 40-bit VA; TRUE/FALSE takes 2 dwords!
    nvAmpere3dStreamReset(&s);
    checkBool("SET_RENDER_ENABLE CONDITIONAL emits 4 dwords (A/B/C) & TRUE resets unconditionally in 2 dwords",
              nvAmpere3dEmitRenderEnable(&s, NV_C797_RENDER_ENABLE_CONDITIONAL, 0x001200000060ull) == NV_GSP_RM610_OK &&
              s.count == 4u && s.push[1] == 0x12u && s.push[2] == 0x60u && s.push[3] == NV_C797_RENDER_ENABLE_CONDITIONAL &&
              nvAmpere3dEmitRenderEnable(&s, NV_C797_RENDER_ENABLE_TRUE, 0ull) == NV_GSP_RM610_OK &&
              s.count == 6u && s.push[5] == NV_C797_RENDER_ENABLE_TRUE);

    // 8. RENDER_IF_EQUAL and RENDER_IF_NOT_EQUAL + invalid mode (>4) / misaligned predicate VA refusal.
    nvAmpere3dStreamReset(&s);
    checkBool("RENDER_IF_EQUAL/NOT_EQUAL succeed; mode>4 & misaligned predicate VA refused",
              nvAmpere3dEmitRenderEnable(&s, NV_C797_RENDER_ENABLE_IF_EQUAL, 0x001200000070ull) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitRenderEnable(&s, NV_C797_RENDER_ENABLE_IF_NOT_EQUAL, 0x001200000080ull) == NV_GSP_RM610_OK &&
              nvAmpere3dEmitRenderEnable(&s, 5u, 0x001200000080ull) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitRenderEnable(&s, NV_C797_RENDER_ENABLE_CONDITIONAL, 0x001200000088ull) == NV_GSP_RM610_ERR_ARGUMENT);

    // 9. 16-byte query report decoder + GPU elapsed nanosecond computation!
    const NVAmpereQueryReport16B rStart = {0x00000001u, 0x00000000u, 0x00001000u, 0x00000002u};
    const NVAmpereQueryReport16B rEnd   = {0x0001e000u, 0x00000001u, 0x00401000u, 0x00000002u}; // +4,194,304 ns (~4.19 ms)
    NVAmpereQueryDecoded610 dec = {};
    NVGspWprU64 elapsedNs = 0ull;
    checkBool("16-byte hardware report decodes full 64-bit pixel counter and 64-bit PTIMER ns",
              nvAmpereDecodeQueryReport16B(&rEnd, &dec) &&
              dec.counterOrPayload == 0x000000010001e000ull &&
              dec.ptimerTimestampNs == 0x0000000200401000ull);
    checkBool("nvAmpereComputeGpuElapsedNs computes exact 4,194,304 ns frame time",
              nvAmpereComputeGpuElapsedNs(&rStart, &rEnd, &elapsedNs) && elapsedNs == 0x00400000ull);

    // 10. Non-monotonic timestamp (end < start) fails closed!
    checkBool("backward GPU timestamp (end < start) fails closed cleanly",
              !nvAmpereComputeGpuElapsedNs(&rEnd, &rStart, &elapsedNs));

    // 11. Equal start/end timestamps compute 0 ns elapsed cleanly.
    checkBool("identical start/end timestamps compute 0 ns elapsed",
              nvAmpereComputeGpuElapsedNs(&rStart, &rStart, &elapsedNs) && elapsedNs == 0ull);

    // 12. Timestamp report with afterAllWrites=false clears RELEASE_AFTER_WRITES_BIT.
    nvAmpere3dStreamReset(&s);
    checkBool("timestamp report with afterAllWrites=false clears RELEASE_AFTER_WRITES_BIT",
              nvAmpere3dEmitTimestampReport(&s, 0x001200000090ull, 0u, false) == NV_GSP_RM610_OK &&
              (s.push[4] & NV_C797_SEM_D_RELEASE_AFTER_WRITES_BIT) == 0u);

    // 13. All 5 valid clear report types accepted.
    checkBool("all 5 CLEAR_REPORT_VALUE types accepted by validator",
              nvAmpere3dClearReportTypeValid(NV_C797_CLEAR_RPT_ZPASS_PIXEL_CNT) &&
              nvAmpere3dClearReportTypeValid(NV_C797_CLEAR_RPT_DA_VERTICES) &&
              nvAmpere3dClearReportTypeValid(NV_C797_CLEAR_RPT_DA_PRIMITIVES) &&
              nvAmpere3dClearReportTypeValid(NV_C797_CLEAR_RPT_VS_INVOCATIONS) &&
              nvAmpere3dClearReportTypeValid(NV_C797_CLEAR_RPT_PS_INVOCATIONS));

    // 14. All 7 verified report codes accepted.
    checkBool("all 7 SET_REPORT_SEMAPHORE_D report codes accepted by validator",
              nvAmpere3dQueryReportCodeValid(NV_C797_SEM_D_RPT_NONE) &&
              nvAmpere3dQueryReportCodeValid(NV_C797_SEM_D_RPT_DA_VERTICES) &&
              nvAmpere3dQueryReportCodeValid(NV_C797_SEM_D_RPT_DA_PRIMITIVES) &&
              nvAmpere3dQueryReportCodeValid(NV_C797_SEM_D_RPT_VS_INVOCATIONS) &&
              nvAmpere3dQueryReportCodeValid(NV_C797_SEM_D_RPT_PS_INVOCATIONS) &&
              nvAmpere3dQueryReportCodeValid(NV_C797_SEM_D_RPT_TIMESTAMP) &&
              nvAmpere3dQueryReportCodeValid(NV_C797_SEM_D_RPT_ZPASS_PIXEL_CNT64));

    // 15. Unaligned endOcclusionQuery & pipelineStatReport VAs refused.
    checkBool("misaligned occlusion and pipeline-stat report VAs refused",
              nvAmpere3dEmitEndOcclusionQuery(&s, 0x001200000004ull, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitPipelineStatReport(&s, 0x001200000008ull, NV_C797_SEM_D_RPT_DA_VERTICES, NV_C797_SEM_D_LOC_ALL) == NV_GSP_RM610_ERR_ARGUMENT);

    // 16. RENDER_ENABLE_FALSE emits 2 dwords with mode=0.
    nvAmpere3dStreamReset(&s);
    checkBool("RENDER_ENABLE_FALSE emits 2 dwords with mode=0",
              nvAmpere3dEmitRenderEnable(&s, NV_C797_RENDER_ENABLE_FALSE, 0ull) == NV_GSP_RM610_OK &&
              s.count == 2u && s.push[1] == 0u);

    // 17. Stream overflow returns ERR_SIZE cleanly.
    s.count = NV_C797_STREAM_MAX_DWORDS - NV_C797_STREAM_FENCE_RESERVE_DWORDS - 1u;
    checkBool("stream overflow returns ERR_SIZE across query & conditional-render emitters",
              nvAmpere3dEmitTimestampReport(&s, 0x001200000010ull, 0u, true) == NV_GSP_RM610_ERR_SIZE &&
              nvAmpere3dEmitBeginOcclusionQuery(&s, true) == NV_GSP_RM610_ERR_SIZE &&
              nvAmpere3dEmitEndOcclusionQuery(&s, 0x001200000020ull, true) == NV_GSP_RM610_ERR_SIZE &&
              nvAmpere3dEmitRenderEnable(&s, NV_C797_RENDER_ENABLE_TRUE, 0ull) == NV_GSP_RM610_ERR_SIZE);

    // 18. Finalized stream refuses query emissions.
    nvAmpere3dStreamReset(&s);
    s.finalized = true;
    checkBool("finalized stream refuses query emissions",
              nvAmpere3dEmitTimestampReport(&s, 0x001200000010ull, 0u, true) == NV_GSP_RM610_ERR_SIZE &&
              nvAmpere3dEmitClearCounter(&s, NV_C797_CLEAR_RPT_ZPASS_PIXEL_CNT) == NV_GSP_RM610_ERR_SIZE);

    // 19. Null pointer guards across all query & decoder helpers.
    checkBool("null pointers refused across all query encoders & decoders",
              nvAmpere3dEmitTimestampReport(nullptr, 0x001200000010ull, 0u, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitBeginOcclusionQuery(nullptr, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitEndOcclusionQuery(nullptr, 0x001200000020ull, true) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitClearCounter(nullptr, NV_C797_CLEAR_RPT_ZPASS_PIXEL_CNT) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitPipelineStatReport(nullptr, 0x001200000040ull, NV_C797_SEM_D_RPT_PS_INVOCATIONS, NV_C797_SEM_D_LOC_ALL) == NV_GSP_RM610_ERR_ARGUMENT &&
              nvAmpere3dEmitRenderEnable(nullptr, NV_C797_RENDER_ENABLE_TRUE, 0ull) == NV_GSP_RM610_ERR_ARGUMENT &&
              !nvAmpereDecodeQueryReport16B(nullptr, &dec) &&
              !nvAmpereDecodeQueryReport16B(&rStart, nullptr) &&
              !nvAmpereComputeGpuElapsedNs(nullptr, &rEnd, &elapsedNs) &&
              !nvAmpereComputeGpuElapsedNs(&rStart, &rEnd, nullptr));

    // 20. Hardware 16-byte query record static_assert size pin.
    checkBool("NVAmpereQueryReport16B size pinned to exact 16 bytes (4 hardware words)",
              sizeof(NVAmpereQueryReport16B) == 16u);

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
