// SPDX-License-Identifier: MIT
// Pure plan for the init RPCs KernelGsp sends before the GSP init-done wait.
// Stages RPC frame prefixes only: no queue writes, no MMIO, no allocation.
#ifndef NV_GSP_INIT_RPC_PLAN_HPP
#define NV_GSP_INIT_RPC_PLAN_HPP

#include "NVGspRpcFrame.hpp"

// Source (card t-5c605c): kgspSendInitRpcs_IMPL kernel_gsp.c:4686-4709, called
// from kgspBootstrap_TU102 kernel_gsp_tu102.c:576-584 in KGSP_BOOT_MODE_NORMAL
// only (suspend/resume skips it). It sends exactly two RPCs, in this order,
// both async with no reply wait. Either failure aborts bootstrap
// (kernel_gsp.c:4695-4705, kernel_gsp_tu102.c:579-583).
//
//   #1 GSP_SET_SYSTEM_INFO, function 72 (rpc_global_enums.h:82)
//      NV_RM_RPC_GSP_SET_SYSTEM_INFO kernel_gsp.c:4694 -> rpc.h:526 ->
//      rpcGspSetSystemInfo_v17_00 rpc.c:10432 -> _issueRpcAsync rpc.c:10466.
//      Payload: GspSystemInfo (gsp_static_config.h:170-229), copied whole,
//      size check rpc.c:10444-10454.
//   #2 SET_REGISTRY, function 73 (rpc_global_enums.h:83)
//      NV_RM_RPC_SET_REGISTRY kernel_gsp.c:4701 -> rpc.h:537 ->
//      rpcSetRegistry_v17_00 rpc.c:10477 -> _issueRpcAsync rpc.c:10538, or
//      _issueRpcAsyncLarge rpc.c:10533 when the table exceeds one message.
//      Payload: PACKED_REGISTRY_TABLE / PACKED_REGISTRY_ENTRY
//      (g_os_nvoc.h:222-235).
//
// Both precede the init-done wait: Booter Load tu102.c:566 -> init RPCs
// tu102.c:578 -> FALCON_OS write tu102.c:588 -> RISCV-active check
// tu102.c:592 -> GspStatusQueueInit tu102.c:611 -> kgspWaitForRmInitDone
// tu102.c:614 (kernel_gsp.c:6264, event GSP_INIT_DONE 0x1001). The receive
// side is nvGspRecognizeInitDoneNoCc in NVGspRpcResponse.hpp.
//
// Not staged here: SET_GUEST_SYSTEM_INFO (kernel_gsp.c:5153) and
// GET_GSP_STATIC_INFO (kernel_gsp.c:5160) are sent outside kgspSendInitRpcs,
// and their order relative to the init-done wait has not been checked.
//
// Project choices, not NVIDIA facts:
//   - Sequence numbers. The caller supplies the first one, because KernelGsp
//     owns that counter (see NVGspRpcFrame.hpp). This plan numbers the two
//     RPCs consecutively, which assumes one counter step per single-message
//     RPC. The increment site in rpc.c is not cited yet.
//   - Large registry tables. Only single-message sends are staged. A table
//     bigger than NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC returns
//     NV_GSP_INIT_RPC_PLAN_REGISTRY_NEEDS_LARGE instead of being split. That
//     bound is this frame's capacity. RM's own split test is rpc.c:10513,
//     regTableSize > remainingMessageSize, where remainingMessageSize is
//     pRpc->maxRpcSize - sizeof(rpc_message_header_v) (rpc.c:10500). A table
//     over it goes to _issueRpcAsyncLarge (rpc.c:10533). rpc.c:10509-10510
//     also asserts header + table < commandQueueSize. Where maxRpcSize is
//     set, and whether it equals this frame's capacity, is not cited yet.
//   - Empty payloads. Neither RM payload can be zero bytes, so a zero size is
//     a caller bug. This guard is not a reproduced NVIDIA check.

// rpc_global_enums.h:82-83. Carried in rpc_message_header_v03_00 dword 3
// (NVGspRpcFramePlan prefix[9]).
#define NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO     72u
#define NV_GSP_INIT_RPC_FN_SET_REGISTRY            73u
// Project sentinel for "no such step"; not an RM function number.
#define NV_GSP_INIT_RPC_FN_NONE                    0xffffffffu

// Send order (kernel_gsp.c:4694, then kernel_gsp.c:4701).
#define NV_GSP_INIT_RPC_STEP_SET_SYSTEM_INFO       0u
#define NV_GSP_INIT_RPC_STEP_SET_REGISTRY          1u
#define NV_GSP_INIT_RPC_COUNT                      2u

// _issueRpcAsync: queued with no reply wait (rpc.c:10466, rpc.c:10538).
#define NV_GSP_INIT_RPC_DELIVERY_ASYNC             1u

#define NV_GSP_INIT_RPC_PLAN_NOT_ATTEMPTED         0u
#define NV_GSP_INIT_RPC_PLAN_OK                    1u
#define NV_GSP_INIT_RPC_PLAN_NULL_OUTPUT           2u
#define NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_EMPTY     3u
#define NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_FRAME     4u
#define NV_GSP_INIT_RPC_PLAN_REGISTRY_EMPTY        5u
#define NV_GSP_INIT_RPC_PLAN_REGISTRY_NEEDS_LARGE  6u
#define NV_GSP_INIT_RPC_PLAN_REGISTRY_FRAME        7u
#define NV_GSP_INIT_RPC_PLAN_LIMIT                 8u

struct NVGspInitRpcStep {
    NVGspRpcU32 function;
    NVGspRpcU32 sequence;
    NVGspRpcU32 delivery;
    NVGspRpcFramePlan frame;   // frame.parameterBytes is the caller's payload size
};

struct NVGspInitRpcFramePlan {
    NVGspRpcU32 count;
    NVGspRpcU32 nextSequence;  // first sequence after the last staged RPC
    NVGspInitRpcStep steps[NV_GSP_INIT_RPC_COUNT];
};

static inline bool nvGspInitRpcPlanSucceeded(NVGspRpcU32 verdict)
{
    return verdict==NV_GSP_INIT_RPC_PLAN_OK;
}

static inline const char *nvGspInitRpcPlanVerdictName(NVGspRpcU32 verdict)
{
    switch (verdict) {
        case NV_GSP_INIT_RPC_PLAN_NOT_ATTEMPTED:        return "not-attempted";
        case NV_GSP_INIT_RPC_PLAN_OK:                   return "ok";
        case NV_GSP_INIT_RPC_PLAN_NULL_OUTPUT:          return "null-output";
        case NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_EMPTY:    return "system-info-empty";
        case NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_FRAME:    return "system-info-frame";
        case NV_GSP_INIT_RPC_PLAN_REGISTRY_EMPTY:       return "registry-empty";
        case NV_GSP_INIT_RPC_PLAN_REGISTRY_NEEDS_LARGE: return "registry-needs-large";
        case NV_GSP_INIT_RPC_PLAN_REGISTRY_FRAME:       return "registry-frame";
        default:                                        return "unknown";
    }
}

// Send order as data: step index -> RM function number.
static inline NVGspRpcU32 nvGspInitRpcFunctionAt(NVGspRpcU32 step)
{
    switch (step) {
        case NV_GSP_INIT_RPC_STEP_SET_SYSTEM_INFO: return NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO;
        case NV_GSP_INIT_RPC_STEP_SET_REGISTRY:    return NV_GSP_INIT_RPC_FN_SET_REGISTRY;
        default:                                   return NV_GSP_INIT_RPC_FN_NONE;
    }
}

static inline const char *nvGspInitRpcName(NVGspRpcU32 function)
{
    switch (function) {
        case NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO: return "GSP_SET_SYSTEM_INFO";
        case NV_GSP_INIT_RPC_FN_SET_REGISTRY:        return "SET_REGISTRY";
        default:                                     return "unknown";
    }
}

// Stage both init RPCs in kgspSendInitRpcs order. The caller supplies the
// payload sizes (sizeof its GspSystemInfo, and the packed registry table size)
// and appends each payload after its step's frame prefix. On any refusal the
// output is left untouched, matching nvGspBuildRmRpcFrameNoCc.
static inline NVGspRpcU32 nvGspPlanInitRpcsNoCc(NVGspRpcU32 firstSequence,
                                                NVGspRpcU32 systemInfoBytes,
                                                NVGspRpcU32 registryBytes,
                                                NVGspInitRpcFramePlan*out)
{
    if (!out) return NV_GSP_INIT_RPC_PLAN_NULL_OUTPUT;

    NVGspInitRpcFramePlan staged={};

    // #1 GSP_SET_SYSTEM_INFO. rpc.c:10444-10454 refuses a GspSystemInfo that
    // does not fit one message; the frame builder's params-too-large verdict
    // is that refusal here.
    if (!systemInfoBytes) return NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_EMPTY;
    NVGspInitRpcStep *info=&staged.steps[NV_GSP_INIT_RPC_STEP_SET_SYSTEM_INFO];
    info->function=NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO;
    info->sequence=firstSequence;
    info->delivery=NV_GSP_INIT_RPC_DELIVERY_ASYNC;
    if (!nvGspRpcFrameSucceeded(nvGspBuildRmRpcFrameNoCc(info->function,
                                                         info->sequence,
                                                         systemInfoBytes,
                                                         &info->frame)))
        return NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_FRAME;

    // #2 SET_REGISTRY, single-message path only (rpc.c:10538).
    if (!registryBytes) return NV_GSP_INIT_RPC_PLAN_REGISTRY_EMPTY;
    if (registryBytes>NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC)
        return NV_GSP_INIT_RPC_PLAN_REGISTRY_NEEDS_LARGE;
    NVGspInitRpcStep *reg=&staged.steps[NV_GSP_INIT_RPC_STEP_SET_REGISTRY];
    reg->function=NV_GSP_INIT_RPC_FN_SET_REGISTRY;
    reg->sequence=firstSequence+1u;
    reg->delivery=NV_GSP_INIT_RPC_DELIVERY_ASYNC;
    // Defensive: unreachable while the bound above matches the frame builder's.
    if (!nvGspRpcFrameSucceeded(nvGspBuildRmRpcFrameNoCc(reg->function,
                                                         reg->sequence,
                                                         registryBytes,
                                                         &reg->frame)))
        return NV_GSP_INIT_RPC_PLAN_REGISTRY_FRAME;

    staged.count=NV_GSP_INIT_RPC_COUNT;
    staged.nextSequence=firstSequence+NV_GSP_INIT_RPC_COUNT;
    *out=staged;
    return NV_GSP_INIT_RPC_PLAN_OK;
}

#endif // NV_GSP_INIT_RPC_PLAN_HPP
