// Host tests for NVGspInitRpcPlan.hpp. No IOKit, GSP, MMIO or GPU required.
// Pins the kgspSendInitRpcs send order (GSP_SET_SYSTEM_INFO, then SET_REGISTRY),
// the RPC count, consecutive sequence numbers and atomic refusals.
#include <cstdio>
#include <cstring>
#include "NVGspInitRpcPlan.hpp"

static int gChecks=0, gFailures=0;
static void check(const char *label, bool ok) {
    ++gChecks; if (!ok) { ++gFailures; std::printf("  FAIL %s\n",label); }
}
static void checkU32(const char *label, NVGspRpcU32 got, NVGspRpcU32 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%08x want 0x%08x\n",label,got,want); }
}

// Arbitrary payload sizes. They are NOT sizeof(GspSystemInfo) or a real packed
// registry size; the plan only forwards them to the frame builder.
static const NVGspRpcU32 kInfoBytes=0x100u;
static const NVGspRpcU32 kRegBytes=0x80u;

static void testConstants(void) {
    std::printf("\n1. init RPC function numbers and plan shape\n");
    checkU32("GSP_SET_SYSTEM_INFO function",NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO,72u);
    checkU32("SET_REGISTRY function",NV_GSP_INIT_RPC_FN_SET_REGISTRY,73u);
    checkU32("system info step index",NV_GSP_INIT_RPC_STEP_SET_SYSTEM_INFO,0u);
    checkU32("registry step index",NV_GSP_INIT_RPC_STEP_SET_REGISTRY,1u);
    checkU32("init RPC count",NV_GSP_INIT_RPC_COUNT,2u);
    checkU32("async delivery",NV_GSP_INIT_RPC_DELIVERY_ASYNC,1u);
    check("none sentinel is not an init RPC",
        NV_GSP_INIT_RPC_FN_NONE!=72u && NV_GSP_INIT_RPC_FN_NONE!=73u);
}

static void testSendOrderTable(void) {
    std::printf("\n2. send order as data (kernel_gsp.c:4694, then :4701)\n");
    checkU32("step 0 is GSP_SET_SYSTEM_INFO",nvGspInitRpcFunctionAt(0u),72u);
    checkU32("step 1 is SET_REGISTRY",nvGspInitRpcFunctionAt(1u),73u);
    checkU32("step 2 does not exist",nvGspInitRpcFunctionAt(2u),NV_GSP_INIT_RPC_FN_NONE);
    checkU32("max step does not exist",
        nvGspInitRpcFunctionAt(0xffffffffu),NV_GSP_INIT_RPC_FN_NONE);
    NVGspRpcU32 existing=0u;
    for (NVGspRpcU32 s=0u;s<16u;++s)
        if (nvGspInitRpcFunctionAt(s)!=NV_GSP_INIT_RPC_FN_NONE) ++existing;
    checkU32("exactly COUNT steps exist",existing,NV_GSP_INIT_RPC_COUNT);
    check("function 72 named",std::strcmp(nvGspInitRpcName(72u),"GSP_SET_SYSTEM_INFO")==0);
    check("function 73 named",std::strcmp(nvGspInitRpcName(73u),"SET_REGISTRY")==0);
    check("function 74 unknown",std::strcmp(nvGspInitRpcName(74u),"unknown")==0);
    check("none sentinel unknown",
        std::strcmp(nvGspInitRpcName(NV_GSP_INIT_RPC_FN_NONE),"unknown")==0);
}

// A staged step must equal what the frame builder produces for the same
// function, sequence and payload size: the plan adds order, not a new layout.
static void checkStep(const char *tag, const NVGspInitRpcStep &step,
                      NVGspRpcU32 function, NVGspRpcU32 sequence,
                      NVGspRpcU32 parameterBytes)
{
    char label[96];
    std::snprintf(label,sizeof(label),"%s function",tag);
    checkU32(label,step.function,function);
    std::snprintf(label,sizeof(label),"%s sequence",tag);
    checkU32(label,step.sequence,sequence);
    std::snprintf(label,sizeof(label),"%s async",tag);
    checkU32(label,step.delivery,NV_GSP_INIT_RPC_DELIVERY_ASYNC);
    std::snprintf(label,sizeof(label),"%s header function",tag);
    checkU32(label,step.frame.prefix[9],function);
    std::snprintf(label,sizeof(label),"%s header sequence",tag);
    checkU32(label,step.frame.prefix[12],sequence);
    std::snprintf(label,sizeof(label),"%s parameter bytes",tag);
    checkU32(label,step.frame.parameterBytes,parameterBytes);
    std::snprintf(label,sizeof(label),"%s RPC bytes",tag);
    checkU32(label,step.frame.rpcBytes,NV_GSP_RPC_HEADER_BYTES+parameterBytes);
    std::snprintf(label,sizeof(label),"%s queue bytes",tag);
    checkU32(label,step.frame.queueMessageBytes,NV_GSP_RPC_PREFIX_BYTES+parameterBytes);

    NVGspRpcFramePlan want={};
    std::snprintf(label,sizeof(label),"%s reference frame",tag);
    checkU32(label,nvGspBuildRmRpcFrameNoCc(function,sequence,parameterBytes,&want),
             NV_GSP_RPC_FRAME_OK);
    std::snprintf(label,sizeof(label),"%s frame equals builder",tag);
    check(label,std::memcmp(&step.frame,&want,sizeof(want))==0);
}

static void testPlanOrderAndCount(void) {
    std::printf("\n3. kgspSendInitRpcs order and count\n");
    NVGspInitRpcFramePlan p={};
    checkU32("plan verdict",nvGspPlanInitRpcsNoCc(5u,kInfoBytes,kRegBytes,&p),
             NV_GSP_INIT_RPC_PLAN_OK);
    checkU32("count",p.count,NV_GSP_INIT_RPC_COUNT);
    checkU32("next sequence",p.nextSequence,7u);
    checkStep("step 0",p.steps[0],NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO,5u,kInfoBytes);
    checkStep("step 1",p.steps[1],NV_GSP_INIT_RPC_FN_SET_REGISTRY,6u,kRegBytes);
    for (NVGspRpcU32 i=0u;i<NV_GSP_INIT_RPC_COUNT;++i) {
        char label[64];
        std::snprintf(label,sizeof(label),"step %u matches order table",i);
        checkU32(label,p.steps[i].function,nvGspInitRpcFunctionAt(i));
    }
    check("system info sequenced before registry",
        p.steps[0].sequence+1u==p.steps[1].sequence);
    checkU32("golden step 0 outer bytes",p.steps[0].frame.prefix[1],312u);
    checkU32("golden step 1 outer bytes",p.steps[1].frame.prefix[1],184u);
}

static void testSequenceNumbering(void) {
    std::printf("\n4. consecutive sequence numbers, including wrap\n");
    NVGspInitRpcFramePlan p={};
    checkU32("zero first sequence",nvGspPlanInitRpcsNoCc(0u,kInfoBytes,kRegBytes,&p),
             NV_GSP_INIT_RPC_PLAN_OK);
    checkU32("zero: step 0 sequence",p.steps[0].sequence,0u);
    checkU32("zero: step 1 sequence",p.steps[1].sequence,1u);
    checkU32("zero: next sequence",p.nextSequence,2u);

    checkU32("wrapping first sequence",
        nvGspPlanInitRpcsNoCc(0xffffffffu,kInfoBytes,kRegBytes,&p),NV_GSP_INIT_RPC_PLAN_OK);
    checkU32("wrap: step 0 sequence",p.steps[0].sequence,0xffffffffu);
    checkU32("wrap: step 1 sequence",p.steps[1].sequence,0u);
    checkU32("wrap: step 1 header sequence",p.steps[1].frame.prefix[12],0u);
    checkU32("wrap: next sequence",p.nextSequence,1u);
}

// Every refusal must leave a poisoned output byte-identical.
static void checkRefusal(const char *tag, NVGspRpcU32 infoBytes, NVGspRpcU32 regBytes,
                         NVGspRpcU32 want)
{
    NVGspInitRpcFramePlan p;
    std::memset(&p,0xa5,sizeof(p));
    NVGspInitRpcFramePlan before;
    std::memcpy(&before,&p,sizeof(p));
    char label[96];
    std::snprintf(label,sizeof(label),"%s verdict",tag);
    checkU32(label,nvGspPlanInitRpcsNoCc(9u,infoBytes,regBytes,&p),want);
    std::snprintf(label,sizeof(label),"%s leaves output",tag);
    check(label,std::memcmp(&p,&before,sizeof(p))==0);
}

static void testPayloadBounds(void) {
    std::printf("\n5. single-message payload bounds\n");
    const NVGspRpcU32 maxBytes=NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC;
    NVGspInitRpcFramePlan p={};
    checkU32("both at max accepted",nvGspPlanInitRpcsNoCc(1u,maxBytes,maxBytes,&p),
             NV_GSP_INIT_RPC_PLAN_OK);
    checkU32("max system info fills 64K",p.steps[0].frame.queueMessageBytes,65536u);
    checkU32("max registry fills 64K",p.steps[1].frame.queueMessageBytes,65536u);
    checkRefusal("system info one over max",maxBytes+1u,kRegBytes,
                 NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_FRAME);
    checkRefusal("registry one over max",kInfoBytes,maxBytes+1u,
                 NV_GSP_INIT_RPC_PLAN_REGISTRY_NEEDS_LARGE);
    checkRefusal("registry max u32",kInfoBytes,0xffffffffu,
                 NV_GSP_INIT_RPC_PLAN_REGISTRY_NEEDS_LARGE);
}

static void testRefusalsAndPrecedence(void) {
    std::printf("\n6. empty payloads, null output, first failure wins\n");
    checkRefusal("empty system info",0u,kRegBytes,NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_EMPTY);
    checkRefusal("empty registry",kInfoBytes,0u,NV_GSP_INIT_RPC_PLAN_REGISTRY_EMPTY);
    checkRefusal("both empty",0u,0u,NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_EMPTY);
    checkRefusal("oversize info, empty registry",
                 NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC+1u,0u,
                 NV_GSP_INIT_RPC_PLAN_SYSTEM_INFO_FRAME);
    checkU32("null output refused",
        nvGspPlanInitRpcsNoCc(0u,kInfoBytes,kRegBytes,nullptr),
        NV_GSP_INIT_RPC_PLAN_NULL_OUTPUT);
    checkU32("null output beats empty payloads",
        nvGspPlanInitRpcsNoCc(0u,0u,0u,nullptr),NV_GSP_INIT_RPC_PLAN_NULL_OUTPUT);
}

static void testVerdicts(void) {
    std::printf("\n7. verdict family\n");
    for (NVGspRpcU32 v=0u;v<NV_GSP_INIT_RPC_PLAN_LIMIT;++v) {
        check("verdict named",std::strcmp(nvGspInitRpcPlanVerdictName(v),"unknown")!=0);
        check("success equality",nvGspInitRpcPlanSucceeded(v)==(v==NV_GSP_INIT_RPC_PLAN_OK));
    }
    check("limit unnamed",
        std::strcmp(nvGspInitRpcPlanVerdictName(NV_GSP_INIT_RPC_PLAN_LIMIT),"unknown")==0);
}

int main(void) {
    std::printf("NVGspInitRpcPlan.hpp -- GSP init RPC send-order rehearsal\n");
    testConstants();
    testSendOrderTable();
    testPlanOrderAndCount();
    testSequenceNumbering();
    testPayloadBounds();
    testRefusalsAndPrecedence();
    testVerdicts();
    std::printf("\n%d checks, %d failures\n",gChecks,gFailures);
    return gFailures?1:0;
}
