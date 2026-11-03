// Host tests for NVGspRpcTransaction.hpp. No IOKit, shared memory or MMIO required.
#include <cstdio>
#include <cstring>
#include "NVGspRpcTransaction.hpp"

static int gChecks=0, gFailures=0;
static void check(const char *label, bool ok) {
    ++gChecks; if (!ok) { ++gFailures; std::printf("  FAIL %s\n",label); }
}
static void checkU32(const char *label, NVGspTxnU32 got, NVGspTxnU32 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%08x want 0x%08x\n",label,got,want); }
}

static NVGspQueuePlan normalLayout(void) {
    NVGspQueuePlan p={};
    checkU32("layout",nvGspBuildQueuePlan(true,false,0u,&p),NV_GSP_QUEUE_PLAN_OK);
    return p;
}

static void testOneSlotRoundTrip(void) {
    std::printf("\n1. one-slot request and one-slot response transport rehearsal\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspRpcTransportPlan p={};
    checkU32("txn verdict",
        nvGspPlanRpcTransport(&layout,0x1234u,7u,0u,
                              0u,0u,0u,
                              0u,0u,1u,
                              56u,&p),NV_GSP_RPC_TXN_OK);
    checkU32("function",p.function,0x1234u);
    checkU32("sequence",p.sequence,7u);
    checkU32("request bytes",p.requestRecordBytes,56u);
    checkU32("request elements",p.requestTx.elementCount,1u);
    checkU32("request slot",p.requestTx.slot[0],0u);
    checkU32("request head",p.requestPublish.commandHeadValue,1u);
    checkU32("request HEAD register",p.requestPublish.commandHeadRegister,0x00110c00u);
    check("request store fence",p.requestPublish.storeFenceBeforeHeadWrite);
    check("request notifies GSP",p.requestPublish.commandHeadWriteNotifiesGsp);
    checkU32("response elements",p.responseElementCount,1u);
    checkU32("response slot",p.responseElement[0].slot,0u);
    checkU32("response shared offset",p.responseElement[0].sharedByteOffset,0x42000u);
    checkU32("response tail",p.responseConsume.messageTailValue,1u);
    checkU32("response TAIL register",p.responseConsume.messageTailRegister,0x00110c84u);
    check("response load fence",p.responseAvailable.loadFenceAfterHeadRead);
    check("response store fence",p.responseConsume.storeFenceBeforeTailWrite);
    check("semantic validation remains false",!p.responseSemanticallyValidated);
}

static void testWrappedMultiSlotRoundTrip(void) {
    std::printf("\n2. request and response both wrap slot 62 to slot 0\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspRpcTransportPlan p={};
    checkU32("wrapped txn",
        nvGspPlanRpcTransport(&layout,0x55aau,0xffffffffu,5000u,
                              62u,61u,61u,
                              62u,64u,64u,
                              8192u,&p),NV_GSP_RPC_TXN_OK);
    checkU32("request record bytes",p.requestRecordBytes,5056u);
    checkU32("request two slots",p.requestTx.elementCount,2u);
    checkU32("request slot 62",p.requestTx.slot[0],62u);
    checkU32("request slot 0",p.requestTx.slot[1],0u);
    checkU32("request monotonic head",p.requestPublish.commandHeadValue,64u);
    checkU32("response two slots",p.responseElementCount,2u);
    checkU32("response slot 62",p.responseElement[0].slot,62u);
    checkU32("response slot 0",p.responseElement[1].slot,0u);
    checkU32("response shared 62",p.responseElement[0].sharedByteOffset,0x80000u);
    checkU32("response shared 0",p.responseElement[1].sharedByteOffset,0x42000u);
    checkU32("response monotonic tail",p.responseConsume.messageTailValue,64u);
}

static void testResponseCounterWrap(void) {
    std::printf("\n3. response consume crosses NvU32 rollover\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspRpcTransportPlan p={};
    checkU32("counter wrap txn",
        nvGspPlanRpcTransport(&layout,1u,2u,0u,
                              0u,0u,0u,
                              0xfffffffeu,1u,1u,
                              8192u,&p),NV_GSP_RPC_TXN_OK);
    checkU32("response slot 2",p.responseElement[0].slot,2u);
    checkU32("response slot 3",p.responseElement[1].slot,3u);
    checkU32("tail wraps",p.responseConsume.messageTailValue,0u);
    checkU32("one response slot remains",p.responseConsume.remainingAvailable,1u);
}

static void testRefusalPropagation(void) {
    std::printf("\n4. queue failures propagate without partial output\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspRpcTransportPlan p;
    std::memset(&p,0xa5,sizeof(p));
    const NVGspRpcTransportPlan before=p;

    checkU32("TX full",
        nvGspPlanRpcTransport(&layout,1u,1u,0u,
                              63u,0u,0u,
                              0u,0u,1u,
                              56u,&p),NV_GSP_RPC_TXN_TX_FAILED);
    check("TX failure atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("short response",
        nvGspPlanRpcTransport(&layout,1u,1u,0u,
                              0u,0u,0u,
                              0u,0u,1u,
                              8192u,&p),NV_GSP_RPC_TXN_RESPONSE_SHORT);
    check("short response atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("zero response size",
        nvGspPlanRpcTransport(&layout,1u,1u,0u,
                              0u,0u,0u,
                              0u,0u,1u,
                              0u,&p),NV_GSP_RPC_TXN_BAD_RESPONSE_SIZE);
    check("zero response atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("oversized response",
        nvGspPlanRpcTransport(&layout,1u,1u,0u,
                              0u,0u,0u,
                              0u,0u,16u,
                              65537u,&p),NV_GSP_RPC_TXN_BAD_RESPONSE_SIZE);
    check("oversize atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("oversized request parameters",
        nvGspPlanRpcTransport(&layout,1u,1u,NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC+1u,
                              0u,0u,0u,
                              0u,0u,1u,
                              56u,&p),NV_GSP_RPC_TXN_FRAME_FAILED);
    check("frame failure atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("null layout",
        nvGspPlanRpcTransport(nullptr,1u,1u,0u,0u,0u,0u,0u,0u,1u,56u,&p),
        NV_GSP_RPC_TXN_NULL_INPUT);
    checkU32("null output",
        nvGspPlanRpcTransport(&layout,1u,1u,0u,0u,0u,0u,0u,0u,1u,56u,nullptr),
        NV_GSP_RPC_TXN_NULL_OUTPUT);
}

static void testVerdicts(void) {
    std::printf("\n5. verdict family\n");
    for (NVGspTxnU32 v=0u;v<NV_GSP_RPC_TXN_LIMIT;++v) {
        check("verdict named",std::strcmp(nvGspRpcTxnVerdictName(v),"unknown")!=0);
        check("success equality",nvGspRpcTxnSucceeded(v)==(v==NV_GSP_RPC_TXN_OK));
    }
}

static void testInitRpcOrderAndCount(void) {
    std::printf("\n6. boot init RPCs: SET_SYSTEM_INFO then SET_REGISTRY, two async sends\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspInitRpcPlan p={};
    checkU32("init verdict",
        nvGspPlanInitRpcs(&layout,10u,1000u,5000u,
                          0u,0u,0u,&p),NV_GSP_RPC_TXN_OK);
    checkU32("fn 72 constant",NV_GSP_RPC_FUNCTION_GSP_SET_SYSTEM_INFO,72u);
    checkU32("fn 73 constant",NV_GSP_RPC_FUNCTION_SET_REGISTRY,73u);
    checkU32("count constant",NV_GSP_INIT_RPC_COUNT,2u);
    checkU32("exactly two RPCs",p.rpcCount,2u);
    checkU32("first is SET_SYSTEM_INFO",p.rpc[0].function,72u);
    checkU32("second is SET_REGISTRY",p.rpc[1].function,73u);
    checkU32("first frame function",p.rpc[0].requestFrame.prefix[9],72u);
    checkU32("second frame function",p.rpc[1].requestFrame.prefix[9],73u);
    checkU32("first sequence",p.rpc[0].sequence,10u);
    checkU32("second sequence",p.rpc[1].sequence,11u);
    checkU32("first frame sequence",p.rpc[0].requestFrame.prefix[12],10u);
    checkU32("second frame sequence",p.rpc[1].requestFrame.prefix[12],11u);
    checkU32("system info params",p.rpc[0].requestParameterBytes,1000u);
    checkU32("registry params",p.rpc[1].requestParameterBytes,5000u);
    checkU32("system info record",p.rpc[0].requestRecordBytes,1056u);
    checkU32("registry record",p.rpc[1].requestRecordBytes,5056u);
    checkU32("system info one slot",p.rpc[0].requestTx.elementCount,1u);
    checkU32("system info slot 0",p.rpc[0].requestTx.slot[0],0u);
    checkU32("system info head",p.rpc[0].requestPublish.commandHeadValue,1u);
    checkU32("registry two slots",p.rpc[1].requestTx.elementCount,2u);
    checkU32("registry starts after system info",p.rpc[1].requestTx.slot[0],1u);
    checkU32("registry slot 2",p.rpc[1].requestTx.slot[1],2u);
    checkU32("registry head",p.rpc[1].requestPublish.commandHeadValue,3u);
    checkU32("final head",p.finalCommandHeadValue,3u);
    for (NVGspTxnU32 i=0u;i<NV_GSP_INIT_RPC_COUNT;++i) {
        checkU32("RM queue HEAD register",p.rpc[i].requestPublish.commandHeadRegister,0x00110c00u);
        check("store fence before HEAD",p.rpc[i].requestPublish.storeFenceBeforeHeadWrite);
        check("HEAD write notifies GSP",p.rpc[i].requestPublish.commandHeadWriteNotifiesGsp);
    }
    check("no response awaited",!p.awaitsResponse);
}

static void testInitRpcMatchesTransportRequest(void) {
    std::printf("\n7. each init send equals the request half of nvGspPlanRpcTransport\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspInitRpcPlan p={};
    checkU32("init verdict",
        nvGspPlanInitRpcs(&layout,10u,1000u,5000u,
                          0u,0u,0u,&p),NV_GSP_RPC_TXN_OK);
    const NVGspTxnU32 startWrite[NV_GSP_INIT_RPC_COUNT]={0u,1u};
    for (NVGspTxnU32 i=0u;i<NV_GSP_INIT_RPC_COUNT;++i) {
        NVGspRpcTransportPlan t={};
        checkU32("transport verdict",
            nvGspPlanRpcTransport(&layout,p.rpc[i].function,p.rpc[i].sequence,
                                  p.rpc[i].requestParameterBytes,
                                  startWrite[i],0u,0u,
                                  0u,0u,1u,
                                  56u,&t),NV_GSP_RPC_TXN_OK);
        check("same frame prefix",
            std::memcmp(p.rpc[i].requestFrame.prefix,t.requestFrame.prefix,
                        sizeof(t.requestFrame.prefix))==0);
        checkU32("same record bytes",p.rpc[i].requestRecordBytes,t.requestRecordBytes);
        checkU32("same element count",p.rpc[i].requestTx.elementCount,t.requestTx.elementCount);
        for (NVGspTxnU32 e=0u;e<t.requestTx.elementCount;++e)
            checkU32("same slot",p.rpc[i].requestTx.slot[e],t.requestTx.slot[e]);
        checkU32("same head",p.rpc[i].requestPublish.commandHeadValue,
                 t.requestPublish.commandHeadValue);
    }
}

static void testInitRpcWrap(void) {
    std::printf("\n8. init sends wrap slot 62 to slot 0 and the NvU32 sequence\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspInitRpcPlan p={};
    checkU32("wrap verdict",
        nvGspPlanInitRpcs(&layout,0xffffffffu,1000u,5000u,
                          62u,61u,61u,&p),NV_GSP_RPC_TXN_OK);
    checkU32("system info slot 62",p.rpc[0].requestTx.slot[0],62u);
    checkU32("system info head",p.rpc[0].requestPublish.commandHeadValue,63u);
    checkU32("registry slot 0",p.rpc[1].requestTx.slot[0],0u);
    checkU32("registry slot 1",p.rpc[1].requestTx.slot[1],1u);
    checkU32("registry monotonic head",p.rpc[1].requestPublish.commandHeadValue,65u);
    checkU32("final head",p.finalCommandHeadValue,65u);
    checkU32("first sequence",p.rpc[0].sequence,0xffffffffu);
    checkU32("second sequence wraps",p.rpc[1].sequence,0u);
    checkU32("wrapped frame sequence",p.rpc[1].requestFrame.prefix[12],0u);
}

static void testInitRpcRefusal(void) {
    std::printf("\n9. init plan refusals are all-or-nothing\n");
    const NVGspQueuePlan layout=normalLayout();
    NVGspInitRpcPlan p;
    std::memset(&p,0xa5,sizeof(p));
    const NVGspInitRpcPlan before=p;

    checkU32("oversized registry",
        nvGspPlanInitRpcs(&layout,1u,1000u,NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC+1u,
                          0u,0u,0u,&p),NV_GSP_RPC_TXN_FRAME_FAILED);
    check("SET_SYSTEM_INFO never planned alone",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("oversized system info",
        nvGspPlanInitRpcs(&layout,1u,NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC+1u,1000u,
                          0u,0u,0u,&p),NV_GSP_RPC_TXN_FRAME_FAILED);
    check("oversized system info atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("zero system info",
        nvGspPlanInitRpcs(&layout,1u,0u,1000u,
                          0u,0u,0u,&p),NV_GSP_RPC_TXN_FRAME_FAILED);
    check("zero system info atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("zero registry",
        nvGspPlanInitRpcs(&layout,1u,1000u,0u,
                          0u,0u,0u,&p),NV_GSP_RPC_TXN_FRAME_FAILED);
    check("zero registry atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("command queue full",
        nvGspPlanInitRpcs(&layout,1u,1000u,1000u,
                          62u,0u,0u,&p),NV_GSP_RPC_TXN_TX_FAILED);
    check("queue full atomic",std::memcmp(&p,&before,sizeof(p))==0);

    checkU32("init null layout",
        nvGspPlanInitRpcs(nullptr,1u,1000u,1000u,0u,0u,0u,&p),
        NV_GSP_RPC_TXN_NULL_INPUT);
    checkU32("init null output",
        nvGspPlanInitRpcs(&layout,1u,1000u,1000u,0u,0u,0u,nullptr),
        NV_GSP_RPC_TXN_NULL_OUTPUT);

    NVGspRpcSendPlan s;
    std::memset(&s,0xa5,sizeof(s));
    const NVGspRpcSendPlan sBefore=s;
    checkU32("send oversized",
        nvGspPlanRpcSend(&layout,72u,1u,NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC+1u,
                         0u,0u,0u,&s),NV_GSP_RPC_TXN_FRAME_FAILED);
    check("send frame failure atomic",std::memcmp(&s,&sBefore,sizeof(s))==0);
    checkU32("send TX full",
        nvGspPlanRpcSend(&layout,72u,1u,1000u,
                         63u,0u,0u,&s),NV_GSP_RPC_TXN_TX_FAILED);
    check("send TX failure atomic",std::memcmp(&s,&sBefore,sizeof(s))==0);
    checkU32("send null layout",
        nvGspPlanRpcSend(nullptr,72u,1u,1000u,0u,0u,0u,&s),
        NV_GSP_RPC_TXN_NULL_INPUT);
    checkU32("send null output",
        nvGspPlanRpcSend(&layout,72u,1u,1000u,0u,0u,0u,nullptr),
        NV_GSP_RPC_TXN_NULL_OUTPUT);
}

int main(void) {
    std::printf("NVGspRpcTransaction.hpp -- end-to-end GSP-RM transport rehearsal\n");
    testOneSlotRoundTrip();
    testWrappedMultiSlotRoundTrip();
    testResponseCounterWrap();
    testRefusalPropagation();
    testVerdicts();
    testInitRpcOrderAndCount();
    testInitRpcMatchesTransportRequest();
    testInitRpcWrap();
    testInitRpcRefusal();
    std::printf("\n%d checks, %d failures\n",gChecks,gFailures);
    return gFailures?1:0;
}
