// Host tests for NVGspRpcResponse.hpp. No IOKit, shared memory or MMIO required.
#include <cstdio>
#include <cstring>
#include "NVGspRpcResponse.hpp"

static int gChecks=0, gFailures=0;
static void check(const char *label, bool ok) {
    ++gChecks; if (!ok) { ++gFailures; std::printf("  FAIL %s\n",label); }
}
static void checkU32(const char *label, NVGspRespU32 got, NVGspRespU32 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%08x want 0x%08x\n",label,got,want); }
}

static NVGspRpcFramePlan frame(NVGspRespU32 function, NVGspRespU32 sequence, NVGspRespU32 params=0u) {
    NVGspRpcFramePlan f={};
    checkU32("build frame",nvGspBuildRmRpcFrameNoCc(function,sequence,params,&f),NV_GSP_RPC_FRAME_OK);
    return f;
}

static void testMatchedSuccess(void) {
    std::printf("\n1. exact function+sequence response succeeds\n");
    NVGspRpcFramePlan f=frame(0x1234u,7u);
    f.prefix[10]=0u;
    f.prefix[11]=0xfeedbeefu;
    NVGspRpcResponsePlan r={};
    checkU32("success verdict",nvGspValidateRpcResponseNoCc(0x1234u,7u,f.prefix,f.queueMessageBytes,&r),
             NV_GSP_RPC_RESPONSE_MATCHED_SUCCESS);
    check("structural",r.structurallyValid);
    check("matched",r.matchesExpected);
    check("succeeded",r.rpcSucceeded);
    check("not event",!r.asyncEvent);
    check("full fence before receive",r.fullFenceBeforeReceive);
    checkU32("function",r.function,0x1234u);
    checkU32("sequence",r.sequence,7u);
    checkU32("result",r.rpcResult,0u);
    checkU32("private result preserved",r.rpcResultPrivate,0xfeedbeefu);
}

static void testEventClassification(void) {
    std::printf("\n2. wrong function or sequence is async traffic, not a failed response\n");
    NVGspRpcFramePlan f=frame(0x200u,9u);
    f.prefix[10]=0u;
    NVGspRpcResponsePlan byFunction={};
    checkU32("wrong function",nvGspValidateRpcResponseNoCc(0x201u,9u,f.prefix,f.queueMessageBytes,&byFunction),
             NV_GSP_RPC_RESPONSE_ASYNC_EVENT);
    check("function event structural",byFunction.structurallyValid);
    check("function event",byFunction.asyncEvent);
    check("function no match",!byFunction.matchesExpected);
    check("function no success",!byFunction.rpcSucceeded);

    NVGspRpcResponsePlan bySequence={};
    checkU32("wrong sequence",nvGspValidateRpcResponseNoCc(0x200u,10u,f.prefix,f.queueMessageBytes,&bySequence),
             NV_GSP_RPC_RESPONSE_ASYNC_EVENT);
    check("sequence event",bySequence.asyncEvent);
    check("sequence no match",!bySequence.matchesExpected);
}

static void testMatchedRemoteError(void) {
    std::printf("\n3. matched nonzero rpc_result stays matched but unsuccessful\n");
    NVGspRpcFramePlan f=frame(0x777u,0xffffffffu);
    f.prefix[10]=0x00000005u;
    f.prefix[11]=0xabcdef01u;
    NVGspRpcResponsePlan r={};
    checkU32("error verdict",nvGspValidateRpcResponseNoCc(0x777u,0xffffffffu,f.prefix,f.queueMessageBytes,&r),
             NV_GSP_RPC_RESPONSE_MATCHED_ERROR);
    check("matched",r.matchesExpected);
    check("not succeeded",!r.rpcSucceeded);
    check("not event",!r.asyncEvent);
    checkU32("remote error",r.rpcResult,5u);
    checkU32("private diagnostics",r.rpcResultPrivate,0xabcdef01u);
}

static void expectMalformed(const char *label, NVGspRpcFramePlan f, NVGspRespU32 recordBytes,
                            NVGspRespU32 want) {
    NVGspRpcResponsePlan r;
    std::memset(&r,0xa5,sizeof(r));
    const NVGspRpcResponsePlan before=r;
    checkU32(label,nvGspValidateRpcResponseNoCc(f.prefix[9],f.prefix[12],f.prefix,recordBytes,&r),want);
    check("malformed atomic",std::memcmp(&r,&before,sizeof(r))==0);
}

static void testStructuralRefusals(void) {
    std::printf("\n4. malformed framing is refused atomically\n");
    NVGspRpcFramePlan base=frame(1u,2u);
    base.prefix[10]=0u;

    NVGspRpcFramePlan f=base; f.prefix[0]^=1u;
    expectMalformed("bad magic",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_MCTP);
    f=base; f.prefix[2]^=1u;
    expectMalformed("bad mctp header",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_MCTP);
    f=base; f.prefix[3]^=1u;
    expectMalformed("bad nvdm",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_NVDM);
    f=base; f.prefix[5]=1u;
    expectMalformed("bad reserved",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_NVDM);
    f=base; f.prefix[1]++;
    expectMalformed("bad outer length",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_LENGTH);
    f=base; f.prefix[4]++;
    expectMalformed("bad nvdm length",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_LENGTH);
    f=base; f.prefix[8]++;
    expectMalformed("bad rpc length",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_LENGTH);
    f=base; f.prefix[6]^=0x01000000u;
    expectMalformed("bad version",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_VERSION);
    f=base; f.prefix[7]^=1u;
    expectMalformed("bad signature",f,f.queueMessageBytes,NV_GSP_RPC_RESPONSE_BAD_SIGNATURE);
    expectMalformed("short record",base,NV_GSP_RPC_PREFIX_BYTES-1u,NV_GSP_RPC_RESPONSE_TOO_SHORT);
    expectMalformed("oversize record",base,NV_GSP_QUEUE_ELEMENT_MAX_BYTES+1u,NV_GSP_RPC_RESPONSE_BAD_RECORD_SIZE);
}

static NVGspRpcTransportPlan transportPlan(void) {
    NVGspQueuePlan layout={};
    checkU32("layout",nvGspBuildQueuePlan(true,false,0u,&layout),NV_GSP_QUEUE_PLAN_OK);
    NVGspRpcTransportPlan p={};
    checkU32("transport",nvGspPlanRpcTransport(&layout,0x4444u,0x55u,0u,
                                               0u,0u,0u,0u,0u,1u,56u,&p),
             NV_GSP_RPC_TXN_OK);
    return p;
}

static void testTransactionValidation(void) {
    std::printf("\n5. transaction layer distinguishes matched success/error/event\n");
    const NVGspRpcTransportPlan t=transportPlan();
    NVGspRpcFramePlan f=frame(t.function,t.sequence);
    f.prefix[10]=0u;

    NVGspRpcValidatedTransaction v={};
    checkU32("validated success",nvGspValidateRpcTransactionResponse(&t,f.prefix,56u,&v),
             NV_GSP_RPC_RESPONSE_MATCHED_SUCCESS);
    check("semantic validated",v.responseSemanticallyValidated);
    check("transaction success",v.responseSucceeded);
    check("transport kept transport-only",!v.transport.responseSemanticallyValidated);

    f.prefix[10]=9u;
    NVGspRpcValidatedTransaction err={};
    checkU32("validated error",nvGspValidateRpcTransactionResponse(&t,f.prefix,56u,&err),
             NV_GSP_RPC_RESPONSE_MATCHED_ERROR);
    check("error still semantic",err.responseSemanticallyValidated);
    check("error not success",!err.responseSucceeded);

    f.prefix[10]=0u;
    f.prefix[12]++;
    NVGspRpcValidatedTransaction event={};
    checkU32("validated event",nvGspValidateRpcTransactionResponse(&t,f.prefix,56u,&event),
             NV_GSP_RPC_RESPONSE_ASYNC_EVENT);
    check("event not semantic response",!event.responseSemanticallyValidated);
    check("event not success",!event.responseSucceeded);

    NVGspRpcValidatedTransaction untouched;
    std::memset(&untouched,0x3c,sizeof(untouched));
    const NVGspRpcValidatedTransaction before=untouched;
    f=frame(t.function,t.sequence);
    f.prefix[10]=0u;
    checkU32("record-size mismatch",nvGspValidateRpcTransactionResponse(&t,f.prefix,60u,&untouched),
             NV_GSP_RPC_RESPONSE_BAD_RECORD_SIZE);
    check("mismatch atomic",std::memcmp(&untouched,&before,sizeof(untouched))==0);
}

static void testPendingAndTransportRefusals(void) {
    std::printf("\n7. pending completion and inconsistent transport never publish evidence\n");
    NVGspRpcFramePlan f=frame(0x456u,22u);
    f.prefix[10]=NV_GSP_RPC_RESULT_PENDING;
    NVGspRpcResponsePlan oneShot;
    std::memset(&oneShot,0xa5,sizeof(oneShot));
    const NVGspRpcResponsePlan old=oneShot;
    checkU32("unfinished request sentinel cannot be an RM error",
        nvGspValidateRpcResponseNoCc(0x456u,22u,f.prefix,f.queueMessageBytes,&oneShot),
        NV_GSP_RPC_RESPONSE_RESULT_PENDING);
    check("pending does not write one-shot evidence",
          std::memcmp(&oneShot,&old,sizeof(old))==0);

    NVGspRpcTransportPlan valid=transportPlan();
    NVGspRpcFramePlan reply=frame(valid.function,valid.sequence);
    NVGspRpcValidatedTransaction out;
    std::memset(&out,0xa5,sizeof(out));
    const NVGspRpcValidatedTransaction prior=out;
    checkU32("pending transaction cannot complete",
        nvGspValidateRpcTransactionResponse(&valid,f.prefix,56u,&out),
        NV_GSP_RPC_RESPONSE_RESULT_PENDING);
    check("pending transport result unchanged",
          std::memcmp(&out,&prior,sizeof(prior))==0);

    reply.prefix[10]=0u;
    auto expectBad=[&](const char *label,const NVGspRpcTransportPlan &plan) {
        checkU32(label,nvGspValidateRpcTransactionResponse(&plan,reply.prefix,56u,&out),
                 NV_GSP_RPC_RESPONSE_BAD_TRANSPORT);
        check("bad transport refuses atomically",
              std::memcmp(&out,&prior,sizeof(prior))==0);
    };
    NVGspRpcTransportPlan bad=valid;
    ++bad.requestFrame.prefix[12]; expectBad("drifted request sequence",bad);
    bad=valid;
    ++bad.requestFrame.prefix[9]; expectBad("drifted request function",bad);
    bad=valid;
    ++bad.requestRecordBytes; expectBad("drifted request record size",bad);
    bad=valid;
    ++bad.requestPublish.commandHeadValue; expectBad("drifted publish head",bad);
    bad=valid;
    ++bad.responseConsume.consumeCount; expectBad("drifted consume amount",bad);
    bad=valid;
    bad.responseSemanticallyValidated=true; expectBad("caller asserted semantic success",bad);
    bad=valid;
    ++bad.responseConsume.messageTailValue; expectBad("drifted consume pointer",bad);

    checkU32("valid transport and completed response remain acceptable",
        nvGspValidateRpcTransactionResponse(&valid,reply.prefix,56u,&out),
        NV_GSP_RPC_RESPONSE_MATCHED_SUCCESS);
    check("completed validation binds original request identity",
          out.responseSucceeded && out.responseSemanticallyValidated);
}

static void testNullsAndVerdicts(void) {
    std::printf("\n6. nulls and verdict family\n");
    NVGspRpcFramePlan f=frame(1u,1u);
    NVGspRpcResponsePlan r={};
    checkU32("null prefix",nvGspValidateRpcResponseNoCc(1u,1u,nullptr,56u,&r),NV_GSP_RPC_RESPONSE_NULL_INPUT);
    checkU32("null output",nvGspValidateRpcResponseNoCc(1u,1u,f.prefix,56u,nullptr),NV_GSP_RPC_RESPONSE_NULL_OUTPUT);
    for (NVGspRespU32 x=0u;x<NV_GSP_RPC_RESPONSE_LIMIT;++x)
        check("verdict named",std::strcmp(nvGspRpcResponseVerdictName(x),"unknown")!=0);
}

// GSP_INIT_DONE is GSP-originated: identity is the function alone, the
// observed sequence is recorded but never judged, and rpc_result is then
// judged like a matched reply.
static void testInitDoneRecognizer(void) {
    std::printf("\n8. GSP_INIT_DONE (0x1001) is recognized by function alone\n");
    checkU32("init-done event id",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0x1001u);

    const NVGspRespU32 sequences[]={0u,1u,0x5a5au,0xffffffffu};
    for (NVGspRespU32 seq : sequences) {
        NVGspRpcFramePlan f=frame(NV_GSP_MSG_EVENT_GSP_INIT_DONE,seq);
        f.prefix[10]=0u;
        f.prefix[11]=0x13572468u;
        NVGspRpcResponsePlan r={};
        checkU32("init done succeeds for any sequence",
                 nvGspRecognizeInitDoneNoCc(f.prefix,f.queueMessageBytes,&r),
                 NV_GSP_RPC_RESPONSE_MATCHED_SUCCESS);
        check("init done structural",r.structurallyValid);
        check("init done matched",r.matchesExpected);
        check("init done succeeded",r.rpcSucceeded);
        check("init done not async",!r.asyncEvent);
        checkU32("init done function",r.function,NV_GSP_MSG_EVENT_GSP_INIT_DONE);
        checkU32("observed sequence recorded",r.sequence,seq);
        checkU32("init done result",r.rpcResult,0u);
        checkU32("init done private result preserved",r.rpcResultPrivate,0x13572468u);
    }

    // Reference: kgspWaitForRmInitDone_IMPL (kernel_gsp.c:6264) resets the
    // thread-state timeout, polls rpcRecvPoll() for
    // NV_VGPU_MSG_EVENT_GSP_INIT_DONE, then returns the record's nonzero
    // rpc_result as the init failure (gspRmInitialized stays false and
    // init_done_v.bIsD3Hot is never read). Every row is a record the
    // recognizer must not accept as a completed INIT_DONE, and no row's
    // verdict may depend on the observed sequence.
    static const NVGspRespU32 kFrameBytes=0xffffffffu; // use the frame's size
    struct InitDoneReject {
        const char *label;
        NVGspRespU32 function;
        NVGspRespU32 rpcResult;
        void (*mutate)(NVGspRpcFramePlan &);
        NVGspRespU32 recordBytes;
        NVGspRespU32 want;
    };
    const InitDoneReject rejects[]={
        // A different message is traffic to drain, never INIT_DONE.
        {"cpu function 0x0001",0x0001u,0u,nullptr,kFrameBytes,
         NV_GSP_RPC_RESPONSE_ASYNC_EVENT},
        {"event base 0x1000",0x1000u,0u,nullptr,kFrameBytes,
         NV_GSP_RPC_RESPONSE_ASYNC_EVENT},
        {"run cpu sequencer 0x1002",0x1002u,0u,nullptr,kFrameBytes,
         NV_GSP_RPC_RESPONSE_ASYNC_EVENT},
        {"unknown function 0x4444",0x4444u,0u,nullptr,kFrameBytes,
         NV_GSP_RPC_RESPONSE_ASYNC_EVENT},
        // INIT_DONE carrying a failure: kernel RM fails init with this status.
        {"init status 0x1",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0x1u,nullptr,kFrameBytes,
         NV_GSP_RPC_RESPONSE_MATCHED_ERROR},
        {"init status 0x40",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0x40u,nullptr,kFrameBytes,
         NV_GSP_RPC_RESPONSE_MATCHED_ERROR},
        // INIT_DONE whose result is still pending has not completed.
        {"pending init done",NV_GSP_MSG_EVENT_GSP_INIT_DONE,NV_GSP_RPC_RESULT_PENDING,
         nullptr,kFrameBytes,NV_GSP_RPC_RESPONSE_RESULT_PENDING},
        // Structurally broken INIT_DONE records.
        {"init done bad magic",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         [](NVGspRpcFramePlan &m){m.prefix[0]^=1u;},kFrameBytes,
         NV_GSP_RPC_RESPONSE_BAD_MCTP},
        {"init done bad nvdm",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         [](NVGspRpcFramePlan &m){m.prefix[3]^=1u;},kFrameBytes,
         NV_GSP_RPC_RESPONSE_BAD_NVDM},
        {"init done bad length",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         [](NVGspRpcFramePlan &m){m.prefix[4]++;},kFrameBytes,
         NV_GSP_RPC_RESPONSE_BAD_LENGTH},
        {"init done bad version",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         [](NVGspRpcFramePlan &m){m.prefix[6]^=0x01000000u;},kFrameBytes,
         NV_GSP_RPC_RESPONSE_BAD_VERSION},
        {"init done bad signature",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         [](NVGspRpcFramePlan &m){m.prefix[7]^=1u;},kFrameBytes,
         NV_GSP_RPC_RESPONSE_BAD_SIGNATURE},
        {"init done one byte short of its header",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         nullptr,NV_GSP_RPC_PREFIX_BYTES-1u,NV_GSP_RPC_RESPONSE_TOO_SHORT},
        {"init done one dword short of its header",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         nullptr,NV_GSP_RPC_PREFIX_BYTES-4u,NV_GSP_RPC_RESPONSE_TOO_SHORT},
        {"init done oversize record",NV_GSP_MSG_EVENT_GSP_INIT_DONE,0u,
         nullptr,NV_GSP_QUEUE_ELEMENT_MAX_BYTES+1u,NV_GSP_RPC_RESPONSE_BAD_RECORD_SIZE},
        // Structure is judged before identity: a broken record is never
        // drained as async traffic (header: ASYNC_EVENT is structurally valid).
        {"other function short record",0x1002u,0u,
         nullptr,NV_GSP_RPC_PREFIX_BYTES-1u,NV_GSP_RPC_RESPONSE_TOO_SHORT},
        {"other function bad signature",0x1002u,0u,
         [](NVGspRpcFramePlan &m){m.prefix[7]^=1u;},kFrameBytes,
         NV_GSP_RPC_RESPONSE_BAD_SIGNATURE},
    };
    for (const InitDoneReject &c : rejects) {
        const bool writesOut=c.want==NV_GSP_RPC_RESPONSE_ASYNC_EVENT ||
                             c.want==NV_GSP_RPC_RESPONSE_MATCHED_ERROR;
        for (NVGspRespU32 seq : sequences) {
            NVGspRpcFramePlan msg=frame(c.function,seq);
            msg.prefix[10]=c.rpcResult;
            if (c.mutate) c.mutate(msg);
            const NVGspRespU32 bytes=
                c.recordBytes==kFrameBytes?msg.queueMessageBytes:c.recordBytes;
            NVGspRpcResponsePlan r={};
            if (!writesOut) std::memset(&r,0xa5,sizeof(r));
            const NVGspRpcResponsePlan before=r;
            const NVGspRespU32 got=nvGspRecognizeInitDoneNoCc(msg.prefix,bytes,&r);
            checkU32(c.label,got,c.want);
            check("rejected record is never init success",!nvGspRpcResponseSucceeded(got));
            if (c.want==NV_GSP_RPC_RESPONSE_ASYNC_EVENT) {
                check("other structural",r.structurallyValid);
                check("other async",r.asyncEvent);
                check("other not matched",!r.matchesExpected);
                check("other not success",!r.rpcSucceeded);
                checkU32("other function recorded",r.function,c.function);
                checkU32("other sequence recorded",r.sequence,seq);
            } else if (c.want==NV_GSP_RPC_RESPONSE_MATCHED_ERROR) {
                check("init error structural",r.structurallyValid);
                check("init error matched",r.matchesExpected);
                check("init error not succeeded",!r.rpcSucceeded);
                check("init error not async",!r.asyncEvent);
                checkU32("init status preserved",r.rpcResult,c.rpcResult);
                checkU32("init error sequence recorded",r.sequence,seq);
            } else {
                check("init-done refusal atomic",std::memcmp(&r,&before,sizeof(r))==0);
            }
        }
    }

    NVGspRpcFramePlan base=frame(NV_GSP_MSG_EVENT_GSP_INIT_DONE,9u);
    base.prefix[10]=0u;

    NVGspRpcResponsePlan n={};
    checkU32("init done null prefix",nvGspRecognizeInitDoneNoCc(nullptr,56u,&n),
             NV_GSP_RPC_RESPONSE_NULL_INPUT);
    checkU32("init done null output",
             nvGspRecognizeInitDoneNoCc(base.prefix,base.queueMessageBytes,nullptr),
             NV_GSP_RPC_RESPONSE_NULL_OUTPUT);
}

int main(void) {
    std::printf("NVGspRpcResponse.hpp -- GSP-RM response semantics\n");
    testMatchedSuccess();
    testEventClassification();
    testMatchedRemoteError();
    testStructuralRefusals();
    testTransactionValidation();
    testPendingAndTransportRefusals();
    testNullsAndVerdicts();
    testInitDoneRecognizer();
    std::printf("\n%d checks, %d failures\n",gChecks,gFailures);
    return gFailures?1:0;
}
