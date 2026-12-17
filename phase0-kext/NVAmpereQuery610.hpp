// SPDX-License-Identifier: MIT
// GA107 Ampere 3D Graphics Engine (AMPERE_B = 0xC797, SM 8.6) Hardware GPU
// Timestamp Profiling (GPUStartTime / GPUEndTime), 64-Bit Occlusion & Pipeline
// Statistics Queries, Counter Reset, and Predicated/Conditional Rendering.
//
// All method offsets and bitfields verified directly against
// reference/open-gpu-kernel-modules/src/common/sdk/nvidia/inc/class/clc797.h:
//   SET_ZPASS_PIXEL_COUNT = 0x1514 (:3000-3003)
//   CLEAR_REPORT_VALUE    = 0x1530 (:3023-3043: ZPASS_PIXEL_CNT=0x01, DA_VERTICES=0x12,
//                                    DA_PRIMITIVES=0x13, VS_INVOC=0x15, PS_INVOC=0x1E)
//   SET_RENDER_ENABLE_A/B/C = 0x1550/0x1554/0x1558 (:3061-3073: 40-bit VA, MODE 2:0)
//   SET_REPORT_SEMAPHORE_A/B/C/D = 0x1b00..0x1b0c (:3911-4010:
//       OP[1:0]: RELEASE=0, REPORT_ONLY=2; RELEASE[4]=1 (ALL_WRITES);
//       PIPELINE_LOC[15:12]: ALL=0xF, DEPTH_TEST=0xC, PIXEL_SHADER=0xA;
//       REPORT[27:23]: NONE=0x00, DA_VERTICES=0x01, DA_PRIMITIVES=0x03,
//                      VS_INVOC=0x05, PS_INVOC=0x13, TIMESTAMP=0x14, ZPASS_64=0x15;
//       STRUCTURE_SIZE[28]: FOUR_WORDS=0 (16B {u64 value, u64 timestampNs}), ONE_WORD=1).
//
// Dependency-free: no IOKit headers, no heap allocation, no direct MMIO.

#ifndef NV_AMPERE_QUERY610_HPP
#define NV_AMPERE_QUERY610_HPP

#include "NVAmpere3dState610.hpp"

// Verified clc797.h query & conditional-render method offsets.
#define NV_C797_SET_ZPASS_PIXEL_COUNT                 0x1514u
#define NV_C797_CLEAR_REPORT_VALUE                    0x1530u
#define NV_C797_SET_RENDER_ENABLE_A                   0x1550u
#define NV_C797_SET_RENDER_ENABLE_C                   0x1558u

// Verified CLEAR_REPORT_VALUE_TYPE values.
#define NV_C797_CLEAR_RPT_ZPASS_PIXEL_CNT             0x01u
#define NV_C797_CLEAR_RPT_DA_VERTICES                 0x12u
#define NV_C797_CLEAR_RPT_DA_PRIMITIVES               0x13u
#define NV_C797_CLEAR_RPT_VS_INVOCATIONS              0x15u
#define NV_C797_CLEAR_RPT_PS_INVOCATIONS              0x1eu

// Verified SET_REPORT_SEMAPHORE_D report & pipeline encodings.
#define NV_C797_SEM_D_OP_RELEASE                      0x0u
#define NV_C797_SEM_D_OP_REPORT_ONLY                  0x2u
#define NV_C797_SEM_D_RELEASE_AFTER_WRITES_BIT        (1u << 4)
#define NV_C797_SEM_D_LOC_VERTEX_SHADER               (0x2u << 12)
#define NV_C797_SEM_D_LOC_PIXEL_SHADER                (0xau << 12)
#define NV_C797_SEM_D_LOC_DEPTH_TEST                  (0xcu << 12)
#define NV_C797_SEM_D_LOC_ALL                         (0xfu << 12)
#define NV_C797_SEM_D_REPORT_SHIFT                    23u
#define NV_C797_SEM_D_RPT_NONE                        0x00u
#define NV_C797_SEM_D_RPT_DA_VERTICES                 0x01u
#define NV_C797_SEM_D_RPT_DA_PRIMITIVES               0x03u
#define NV_C797_SEM_D_RPT_VS_INVOCATIONS              0x05u
#define NV_C797_SEM_D_RPT_PS_INVOCATIONS              0x13u
#define NV_C797_SEM_D_RPT_TIMESTAMP                   0x14u
#define NV_C797_SEM_D_RPT_ZPASS_PIXEL_CNT64           0x15u
#define NV_C797_SEM_D_STRUCT_FOUR_WORDS               (0u << 28) // 16-byte {u64 val, u64 ts}
#define NV_C797_SEM_D_STRUCT_ONE_WORD                 (1u << 28)

// Verified SET_RENDER_ENABLE_C_MODE values.
#define NV_C797_RENDER_ENABLE_FALSE                   0x0u
#define NV_C797_RENDER_ENABLE_TRUE                    0x1u
#define NV_C797_RENDER_ENABLE_CONDITIONAL             0x2u
#define NV_C797_RENDER_ENABLE_IF_EQUAL                0x3u
#define NV_C797_RENDER_ENABLE_IF_NOT_EQUAL            0x4u

// 16-byte hardware 4-word query/timestamp record written by SET_REPORT_SEMAPHORE_D
// when STRUCTURE_SIZE_FOUR_WORDS (bit 28 = 0) is selected.
struct NVAmpereQueryReport16B {
    NVU32 valueLo;
    NVU32 valueHi;
    NVU32 timestampLo;
    NVU32 timestampHi;
};
static_assert(sizeof(NVAmpereQueryReport16B) == 16u, "NVAmpereQueryReport16B must be 16 bytes");

struct NVAmpereQueryDecoded610 {
    NVGspWprU64 counterOrPayload;
    NVGspWprU64 ptimerTimestampNs;
};

static inline bool nvAmpere3dQueryReportCodeValid(NVU32 rptCode)
{
    return rptCode == NV_C797_SEM_D_RPT_NONE ||
           rptCode == NV_C797_SEM_D_RPT_DA_VERTICES ||
           rptCode == NV_C797_SEM_D_RPT_DA_PRIMITIVES ||
           rptCode == NV_C797_SEM_D_RPT_VS_INVOCATIONS ||
           rptCode == NV_C797_SEM_D_RPT_PS_INVOCATIONS ||
           rptCode == NV_C797_SEM_D_RPT_TIMESTAMP ||
           rptCode == NV_C797_SEM_D_RPT_ZPASS_PIXEL_CNT64;
}

static inline bool nvAmpere3dClearReportTypeValid(NVU32 clearType)
{
    return clearType == NV_C797_CLEAR_RPT_ZPASS_PIXEL_CNT ||
           clearType == NV_C797_CLEAR_RPT_DA_VERTICES ||
           clearType == NV_C797_CLEAR_RPT_DA_PRIMITIVES ||
           clearType == NV_C797_CLEAR_RPT_VS_INVOCATIONS ||
           clearType == NV_C797_CLEAR_RPT_PS_INVOCATIONS;
}

// Emit a 5-dword hardware 16-byte GPU timestamp report (for Metal GPUStartTime / GPUEndTime!).
// Enforces 40-bit VA and 16-byte alignment for STRUCTURE_SIZE_FOUR_WORDS.
static inline NVGspRm610Status nvAmpere3dEmitTimestampReport(
    NVAmpere3dStream610 *s, NVGspWprU64 reportGpuVa, NVU32 tagPayload, bool afterAllWrites)
{
    if (!s || !nvAmpereComputeVa40Valid(reportGpuVa, 16ull, 16u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 5u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_REPORT_SEMAPHORE_A, 4u);
    s->push[p++] = static_cast<NVU32>((reportGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(reportGpuVa & 0xffffffffull);
    s->push[p++] = tagPayload;
    s->push[p++] = NV_C797_SEM_D_OP_REPORT_ONLY |
                   (afterAllWrites ? NV_C797_SEM_D_RELEASE_AFTER_WRITES_BIT : 0u) |
                   NV_C797_SEM_D_LOC_ALL |
                   (NV_C797_SEM_D_RPT_TIMESTAMP << NV_C797_SEM_D_REPORT_SHIFT) |
                   NV_C797_SEM_D_STRUCT_FOUR_WORDS;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Reset hardware occlusion counter and enable ZPASS pixel counting (begin occlusion query).
static inline NVGspRm610Status nvAmpere3dEmitBeginOcclusionQuery(
    NVAmpere3dStream610 *s, bool clearCounterFirst)
{
    if (!s) return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = clearCounterFirst ? 4u : 2u;
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;
    if (clearCounterFirst) {
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_CLEAR_REPORT_VALUE, 1u);
        s->push[s->count++] = NV_C797_CLEAR_RPT_ZPASS_PIXEL_CNT;
    }
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZPASS_PIXEL_COUNT, 1u);
    s->push[s->count++] = 1u;
    return NV_GSP_RM610_OK;
}

// End occlusion query: writes 16-byte ZPASS_PIXEL_CNT64 + PTIMER report and disables counting.
static inline NVGspRm610Status nvAmpere3dEmitEndOcclusionQuery(
    NVAmpere3dStream610 *s, NVGspWprU64 reportGpuVa, bool disableAfterReport)
{
    if (!s || !nvAmpereComputeVa40Valid(reportGpuVa, 16ull, 16u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    const NVU32 need = disableAfterReport ? 7u : 5u;
    if (!nvAmpere3dStreamReserve(s, need)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_REPORT_SEMAPHORE_A, 4u);
    s->push[p++] = static_cast<NVU32>((reportGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(reportGpuVa & 0xffffffffull);
    s->push[p++] = 0u;
    s->push[p++] = NV_C797_SEM_D_OP_REPORT_ONLY |
                   NV_C797_SEM_D_RELEASE_AFTER_WRITES_BIT |
                   NV_C797_SEM_D_LOC_DEPTH_TEST |
                   (NV_C797_SEM_D_RPT_ZPASS_PIXEL_CNT64 << NV_C797_SEM_D_REPORT_SHIFT) |
                   NV_C797_SEM_D_STRUCT_FOUR_WORDS;
    if (disableAfterReport) {
        s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_ZPASS_PIXEL_COUNT, 1u);
        s->push[p++] = 0u;
    }
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Clear a hardware pipeline statistics counter (VERTICES, PRIMITIVES, VS, PS, ZPASS).
static inline NVGspRm610Status nvAmpere3dEmitClearCounter(
    NVAmpere3dStream610 *s, NVU32 clearType)
{
    if (!s || !nvAmpere3dClearReportTypeValid(clearType)) return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
    s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_CLEAR_REPORT_VALUE, 1u);
    s->push[s->count++] = clearType & 0x1fu;
    return NV_GSP_RM610_OK;
}

// Emit any verified 16-byte pipeline statistics report (VS/PS invocations, vertices, primitives, etc.).
static inline NVGspRm610Status nvAmpere3dEmitPipelineStatReport(
    NVAmpere3dStream610 *s, NVGspWprU64 reportGpuVa, NVU32 reportCode, NVU32 pipelineLocMask)
{
    if (!s || !nvAmpere3dQueryReportCodeValid(reportCode) ||
        !nvAmpereComputeVa40Valid(reportGpuVa, 16ull, 16u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 5u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_REPORT_SEMAPHORE_A, 4u);
    s->push[p++] = static_cast<NVU32>((reportGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(reportGpuVa & 0xffffffffull);
    s->push[p++] = 0u;
    s->push[p++] = NV_C797_SEM_D_OP_REPORT_ONLY |
                   NV_C797_SEM_D_RELEASE_AFTER_WRITES_BIT |
                   (pipelineLocMask & (0xfu << 12)) |
                   ((reportCode & 0x1fu) << NV_C797_SEM_D_REPORT_SHIFT) |
                   NV_C797_SEM_D_STRUCT_FOUR_WORDS;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Emit hardware conditional / predicated rendering (SET_RENDER_ENABLE_A/B/C):
//   - TRUE/FALSE: unconditional enable/disable (no VA required)
//   - CONDITIONAL / IF_EQUAL / IF_NOT_EQUAL: requires 16-byte aligned 40-bit predicate VA!
static inline NVGspRm610Status nvAmpere3dEmitRenderEnable(
    NVAmpere3dStream610 *s, NVU32 mode, NVGspWprU64 predicateGpuVa)
{
    if (!s || mode > NV_C797_RENDER_ENABLE_IF_NOT_EQUAL) return NV_GSP_RM610_ERR_ARGUMENT;
    if (mode == NV_C797_RENDER_ENABLE_TRUE || mode == NV_C797_RENDER_ENABLE_FALSE) {
        if (!nvAmpere3dStreamReserve(s, 2u)) return NV_GSP_RM610_ERR_SIZE;
        s->push[s->count++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_RENDER_ENABLE_C, 1u);
        s->push[s->count++] = mode;
        return NV_GSP_RM610_OK;
    }
    if (!nvAmpereComputeVa40Valid(predicateGpuVa, 16ull, 16u))
        return NV_GSP_RM610_ERR_ARGUMENT;
    if (!nvAmpere3dStreamReserve(s, 4u)) return NV_GSP_RM610_ERR_SIZE;
    NVU32 p = s->count;
    s->push[p++] = nvPbHeader(NV_PB_SEC_OP_INC_METHOD, NV_3D_SUBCHANNEL, NV_C797_SET_RENDER_ENABLE_A, 3u);
    s->push[p++] = static_cast<NVU32>((predicateGpuVa >> 32) & 0xffu);
    s->push[p++] = static_cast<NVU32>(predicateGpuVa & 0xffffffffull);
    s->push[p++] = mode;
    s->count = p;
    return NV_GSP_RM610_OK;
}

// Decode a 16-byte hardware query/timestamp report record.
static inline bool nvAmpereDecodeQueryReport16B(
    const NVAmpereQueryReport16B *raw, NVAmpereQueryDecoded610 *out)
{
    if (!raw || !out) return false;
    out->counterOrPayload = static_cast<NVGspWprU64>(raw->valueLo) |
                            (static_cast<NVGspWprU64>(raw->valueHi) << 32);
    out->ptimerTimestampNs = static_cast<NVGspWprU64>(raw->timestampLo) |
                             (static_cast<NVGspWprU64>(raw->timestampHi) << 32);
    return true;
}

// Compute GPU elapsed nanoseconds between start & end hardware timestamp reports.
static inline bool nvAmpereComputeGpuElapsedNs(
    const NVAmpereQueryReport16B *startRep,
    const NVAmpereQueryReport16B *endRep,
    NVGspWprU64 *elapsedNsOut)
{
    if (!startRep || !endRep || !elapsedNsOut) return false;
    NVAmpereQueryDecoded610 s = {}, e = {};
    if (!nvAmpereDecodeQueryReport16B(startRep, &s) || !nvAmpereDecodeQueryReport16B(endRep, &e))
        return false;
    if (e.ptimerTimestampNs < s.ptimerTimestampNs) return false;
    *elapsedNsOut = e.ptimerTimestampNs - s.ptimerTimestampNs;
    return true;
}

#endif // NV_AMPERE_QUERY610_HPP
