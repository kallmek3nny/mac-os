// Host tests for NVGspStatusQueueInit.hpp. No IOKit, shared-memory or MMIO access.
#include <cstdio>
#include <cstring>
#include "NVGspStatusQueueInit.hpp"

static int gChecks=0, gFailures=0;
static void check(const char *label, bool ok) {
    ++gChecks; if (!ok) { ++gFailures; std::printf("  FAIL %s\n",label); }
}
static void checkU32(const char *label, NVGspStatusInitU32 got, NVGspStatusInitU32 want) {
    ++gChecks; if (got!=want) { ++gFailures; std::printf("  FAIL %s: got 0x%08x want 0x%08x\n",label,got,want); }
}

static NVGspQueuePlan normalLayout(void) {
    NVGspQueuePlan q={};
    const NVGspQueueU32 v=nvGspBuildQueuePlan(true,false,0u,&q);
    if (v!=NV_GSP_QUEUE_PLAN_OK) std::printf("  INTERNAL setup failed: %u\n",v);
    return q;
}

// GSP-initialized status-queue msgqTxHeader in msgq_priv.h order.
static void goldenPeerHeader(NVGspInitU32 out[8]) {
    out[0]=0x00000000u; // version (MSGQ_VERSION)
    out[1]=0x00040000u; // size
    out[2]=0x00001000u; // msgSize
    out[3]=0x0000003fu; // msgCount
    out[4]=0x00000000u; // writePtr
    out[5]=0x00000001u; // flags (SWAP_RX)
    out[6]=0x00000020u; // rxHdrOff
    out[7]=0x00001000u; // entryOff
}

// GSP has not written the status-queue header yet. Its zero version now
// matches MSGQ_VERSION, so msgSize 0 (< 16) is what rejects it.
static const NVGspInitU32 kUnreadyHeader[8]={0u,0u,0u,0u,0u,0u,0u,0u};

static NVGspStatusQueueInitResult poisoned(void) {
    NVGspStatusQueueInitResult r;
    std::memset(&r,0xa5,sizeof(r));
    return r;
}

static void testPolicy(void) {
    std::printf("\n1. timeout policy\n");
    const NVGspStatusQueueInitPolicy hw=nvGspStatusQueueInitPolicy(false);
    checkU32("hardware timeout 4 s",hw.timeoutUs,4000000u);
    check("hardware keeps thread-state timeout",!hw.bypassThreadState);
    const NVGspStatusQueueInitPolicy emu=nvGspStatusQueueInitPolicy(true);
    checkU32("emu/sim timeout NV_U32_MAX",emu.timeoutUs,0xffffffffu);
    check("emu/sim bypasses thread state",emu.bypassThreadState);
}

static void testFirstAttemptLinks(void) {
    std::printf("\n2. first attempt links the GSP-initialized status queue\n");
    const NVGspQueuePlan q=normalLayout();
    NVGspInitU32 peer[8]; goldenPeerHeader(peer);
    const NVGspStatusQueueAttempt a[1]={{peer,0u,true}};
    NVGspStatusQueueInitResult r=poisoned();
    checkU32("verdict",nvGspReplayStatusQueueInit(&q,0u,false,a,1u,&r),NV_GSP_STATUS_QUEUE_INIT_LINKED);
    checkU32("stored verdict",r.verdict,NV_GSP_STATUS_QUEUE_INIT_LINKED);
    checkU32("one link attempt",r.linkAttempts,1u);
    checkU32("last link ok",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_OK);
    checkU32("no log dumps",r.logDumps,0u);
    check("no cleanup",!r.cleanupQueue);
    check("no thread-state reset on hardware",!r.resetThreadStateTimeout);
    checkU32("policy timeout",r.policy.timeoutUs,4000000u);
    check("policy no bypass",!r.policy.bypassThreadState);

    NVGspQueueRxLinkPlan direct={};
    checkU32("direct link ok",nvGspPlanQueueRxLink(&q,0u,peer,&direct),NV_GSP_QUEUE_INIT_OK);
    check("link plan equals msgqRxLink plan",std::memcmp(&r.link,&direct,sizeof(direct))==0);
    checkU32("status header offset",r.link.sharedHeaderOffset,0x00041000u);
    checkU32("message head register",r.link.messageHeadRegister,0x00110c80u);
    checkU32("message tail register",r.link.messageTailRegister,0x00110c84u);
    checkU32("peer count",r.link.peerMessageCount,63u);
    checkU32("step0 reads header",r.link.steps[0].kind,NV_GSP_QUEUE_INIT_STEP_READ_SHARED);
    checkU32("step2 publishes tail",r.link.steps[2].offset,0x00110c84u);
    checkU32("step2 tail zero",r.link.steps[2].value,0u);
}

static void testLinkAfterPending(void) {
    std::printf("\n3. unready headers spin, dump logs, then link\n");
    const NVGspQueuePlan q=normalLayout();
    NVGspInitU32 peer[8]; goldenPeerHeader(peer);
    const NVGspStatusQueueAttempt a[3]={
        {nullptr,1000u,true},
        {kUnreadyHeader,2000u,true},
        {peer,3000u,true},
    };
    NVGspStatusQueueInitResult r=poisoned();
    checkU32("verdict",nvGspReplayStatusQueueInit(&q,0u,false,a,3u,&r),NV_GSP_STATUS_QUEUE_INIT_LINKED);
    checkU32("three link attempts",r.linkAttempts,3u);
    checkU32("two log dumps",r.logDumps,2u);
    checkU32("last link ok",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_OK);
    check("no cleanup",!r.cleanupQueue);
    checkU32("peer count",r.link.peerMessageCount,63u);
}

static void testDeadlineOrdering(void) {
    std::printf("\n4. deadline and health ordering\n");
    const NVGspQueuePlan q=normalLayout();
    NVGspInitU32 peer[8]; goldenPeerHeader(peer);
    NVGspStatusQueueInitResult r=poisoned();

    const NVGspStatusQueueAttempt late[1]={{peer,5000000u,false}};
    checkU32("link ignores later samples",nvGspReplayStatusQueueInit(&q,0u,false,late,1u,&r),NV_GSP_STATUS_QUEUE_INIT_LINKED);
    checkU32("late link one attempt",r.linkAttempts,1u);
    checkU32("late link no dump",r.logDumps,0u);
    check("late link no cleanup",!r.cleanupQueue);

    r=poisoned();
    const NVGspStatusQueueAttempt edge[1]={{kUnreadyHeader,4000000u,true}};
    checkU32("deadline tick times out",nvGspReplayStatusQueueInit(&q,0u,false,edge,1u,&r),NV_GSP_STATUS_QUEUE_INIT_TIMEOUT);
    checkU32("timeout stored",r.verdict,NV_GSP_STATUS_QUEUE_INIT_TIMEOUT);
    checkU32("timeout one attempt",r.linkAttempts,1u);
    checkU32("timeout before log dump",r.logDumps,0u);
    check("timeout cleans up",r.cleanupQueue);
    checkU32("timeout last link rejected header",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_BAD_RX_HEADER);
    check("timeout no thread-state reset",!r.resetThreadStateTimeout);
    checkU32("timeout link plan empty",r.link.messageTailRegister,0u);

    r=poisoned();
    const NVGspStatusQueueAttempt before[1]={{kUnreadyHeader,3999999u,true}};
    checkU32("tick before deadline pends",nvGspReplayStatusQueueInit(&q,0u,false,before,1u,&r),NV_GSP_STATUS_QUEUE_INIT_PENDING);
    checkU32("pending dumped logs",r.logDumps,1u);
    check("pending no cleanup",!r.cleanupQueue);

    r=poisoned();
    const NVGspStatusQueueAttempt both[1]={{kUnreadyHeader,4000001u,false}};
    checkU32("timeout outranks unhealthy",nvGspReplayStatusQueueInit(&q,0u,false,both,1u,&r),NV_GSP_STATUS_QUEUE_INIT_TIMEOUT);
    checkU32("no health check dump",r.logDumps,0u);
    check("outranked timeout cleans up",r.cleanupQueue);
}

static void testResetRequired(void) {
    std::printf("\n5. unhealthy GSP requires reset\n");
    const NVGspQueuePlan q=normalLayout();
    NVGspInitU32 peer[8]; goldenPeerHeader(peer);
    NVGspStatusQueueInitResult r=poisoned();

    const NVGspStatusQueueAttempt sick[1]={{nullptr,100u,false}};
    checkU32("unhealthy verdict",nvGspReplayStatusQueueInit(&q,0u,false,sick,1u,&r),NV_GSP_STATUS_QUEUE_INIT_RESET_REQUIRED);
    checkU32("unhealthy one attempt",r.linkAttempts,1u);
    checkU32("logs dumped before health check",r.logDumps,1u);
    check("reset cleans up",r.cleanupQueue);
    checkU32("reset last link rejected header",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_BAD_RX_HEADER);

    r=poisoned();
    const NVGspStatusQueueAttempt later[3]={
        {kUnreadyHeader,100u,true},
        {nullptr,200u,false},
        {peer,300u,true},
    };
    checkU32("second-iteration reset",nvGspReplayStatusQueueInit(&q,0u,false,later,3u,&r),NV_GSP_STATUS_QUEUE_INIT_RESET_REQUIRED);
    checkU32("third observation unused",r.linkAttempts,2u);
    checkU32("two log dumps",r.logDumps,2u);
    check("second-iteration cleanup",r.cleanupQueue);
}

static void testEmulationPolicy(void) {
    std::printf("\n6. emulation/simulation policy\n");
    const NVGspQueuePlan q=normalLayout();
    NVGspInitU32 peer[8]; goldenPeerHeader(peer);
    NVGspStatusQueueInitResult r=poisoned();

    const NVGspStatusQueueAttempt linkLate[2]={
        {kUnreadyHeader,0xfffffffeu,true},
        {peer,0xffffffffu,true},
    };
    checkU32("emu links",nvGspReplayStatusQueueInit(&q,0u,true,linkLate,2u,&r),NV_GSP_STATUS_QUEUE_INIT_LINKED);
    checkU32("emu two attempts",r.linkAttempts,2u);
    checkU32("emu one dump",r.logDumps,1u);
    check("emu resets thread-state timeout",r.resetThreadStateTimeout);
    checkU32("emu policy timeout",r.policy.timeoutUs,0xffffffffu);
    check("emu policy bypass",r.policy.bypassThreadState);

    r=poisoned();
    const NVGspStatusQueueAttempt hwDeadline[1]={{kUnreadyHeader,4000000u,true}};
    checkU32("hardware deadline does not apply",nvGspReplayStatusQueueInit(&q,0u,true,hwDeadline,1u,&r),NV_GSP_STATUS_QUEUE_INIT_PENDING);

    r=poisoned();
    const NVGspStatusQueueAttempt maxed[1]={{kUnreadyHeader,0xffffffffu,true}};
    checkU32("emu max tick times out",nvGspReplayStatusQueueInit(&q,0u,true,maxed,1u,&r),NV_GSP_STATUS_QUEUE_INIT_TIMEOUT);
    check("emu timeout cleans up",r.cleanupQueue);
    check("emu timeout no thread-state reset",!r.resetThreadStateTimeout);
}

static void testExhaustedObservations(void) {
    std::printf("\n7. exhausted observations stay pending\n");
    const NVGspQueuePlan q=normalLayout();
    NVGspStatusQueueInitResult r=poisoned();
    checkU32("no observations pend",nvGspReplayStatusQueueInit(&q,0u,false,nullptr,0u,&r),NV_GSP_STATUS_QUEUE_INIT_PENDING);
    checkU32("no attempts",r.linkAttempts,0u);
    checkU32("link not attempted",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_NOT_ATTEMPTED);
    checkU32("no dumps",r.logDumps,0u);
    check("no cleanup",!r.cleanupQueue);
    checkU32("policy still staged",r.policy.timeoutUs,4000000u);

    r=poisoned();
    const NVGspStatusQueueAttempt spin[3]={
        {kUnreadyHeader,10u,true},
        {nullptr,20u,true},
        {kUnreadyHeader,30u,true},
    };
    checkU32("three spins pend",nvGspReplayStatusQueueInit(&q,0u,false,spin,3u,&r),NV_GSP_STATUS_QUEUE_INIT_PENDING);
    checkU32("three attempts",r.linkAttempts,3u);
    checkU32("three dumps",r.logDumps,3u);
    check("spin no cleanup",!r.cleanupQueue);
    checkU32("spin last link rejected header",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_BAD_RX_HEADER);
    check("pending not terminal",!nvGspStatusQueueInitTerminal(r.verdict));
}

static void testBadLayoutRetriesToDeadline(void) {
    std::printf("\n8. a layout msgqRxLink() never accepts retries until exit\n");
    NVGspQueuePlan q=normalLayout();
    NVGspInitU32 peer[8]; goldenPeerHeader(peer);
    q.sharedBytes=q.statusQueueOffset;
    NVGspStatusQueueInitResult r=poisoned();
    const NVGspStatusQueueAttempt a[2]={
        {peer,10u,true},
        {peer,4000000u,true},
    };
    checkU32("short layout times out",nvGspReplayStatusQueueInit(&q,0u,false,a,2u,&r),NV_GSP_STATUS_QUEUE_INIT_TIMEOUT);
    checkU32("short layout two attempts",r.linkAttempts,2u);
    checkU32("short layout one dump",r.logDumps,1u);
    check("short layout cleans up",r.cleanupQueue);
    checkU32("short layout last link",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_BAD_LAYOUT);

    r=poisoned();
    const NVGspStatusQueueAttempt sick[1]={{peer,10u,false}};
    checkU32("null layout reset",nvGspReplayStatusQueueInit(nullptr,0u,false,sick,1u,&r),NV_GSP_STATUS_QUEUE_INIT_RESET_REQUIRED);
    checkU32("null layout last link",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_BAD_LAYOUT);
    checkU32("null layout one attempt",r.linkAttempts,1u);
}

static void testRefusals(void) {
    std::printf("\n9. pre-loop refusals\n");
    const NVGspQueuePlan q=normalLayout();
    NVGspInitU32 peer[8]; goldenPeerHeader(peer);
    const NVGspStatusQueueAttempt a[1]={{peer,0u,true}};
    checkU32("null output",nvGspReplayStatusQueueInit(&q,0u,false,a,1u,nullptr),NV_GSP_STATUS_QUEUE_INIT_NULL_OUTPUT);

    NVGspStatusQueueInitResult r=poisoned();
    checkU32("bad index",nvGspReplayStatusQueueInit(&q,8u,false,a,1u,&r),NV_GSP_STATUS_QUEUE_INIT_BAD_REGISTERS);
    checkU32("bad index stored",r.verdict,NV_GSP_STATUS_QUEUE_INIT_BAD_REGISTERS);
    checkU32("bad index no attempt",r.linkAttempts,0u);
    checkU32("bad index link not attempted",r.lastLinkVerdict,NV_GSP_QUEUE_INIT_NOT_ATTEMPTED);
    checkU32("bad index no dumps",r.logDumps,0u);
    check("bad index no cleanup",!r.cleanupQueue);
    check("bad index no thread-state reset",!r.resetThreadStateTimeout);
    checkU32("bad index policy staged",r.policy.timeoutUs,4000000u);
    checkU32("bad index link plan empty",r.link.messageTailRegister,0u);

    r=poisoned();
    checkU32("registers checked before attempts",nvGspReplayStatusQueueInit(&q,8u,false,nullptr,1u,&r),NV_GSP_STATUS_QUEUE_INIT_BAD_REGISTERS);

    r=poisoned();
    checkU32("null attempts",nvGspReplayStatusQueueInit(&q,0u,true,nullptr,1u,&r),NV_GSP_STATUS_QUEUE_INIT_NULL_ATTEMPTS);
    checkU32("null attempts stored",r.verdict,NV_GSP_STATUS_QUEUE_INIT_NULL_ATTEMPTS);
    checkU32("null attempts no attempt",r.linkAttempts,0u);
    check("null attempts no cleanup",!r.cleanupQueue);
    checkU32("null attempts emu policy",r.policy.timeoutUs,0xffffffffu);
    check("null attempts emu bypass",r.policy.bypassThreadState);
    check("null attempts terminal",nvGspStatusQueueInitTerminal(r.verdict));
}

static void testVerdictFamilies(void) {
    std::printf("\n10. verdict families\n");
    for (NVGspStatusInitU32 v=0u;v<NV_GSP_STATUS_QUEUE_INIT_LIMIT;++v) {
        check("verdict named",std::strcmp(nvGspStatusQueueInitVerdictName(v),"unknown")!=0);
        check("success equality",nvGspStatusQueueInitSucceeded(v)==(v==NV_GSP_STATUS_QUEUE_INIT_LINKED));
        check("terminal family",nvGspStatusQueueInitTerminal(v)==
              (v!=NV_GSP_STATUS_QUEUE_INIT_NOT_ATTEMPTED && v!=NV_GSP_STATUS_QUEUE_INIT_PENDING));
    }
    check("limit unnamed",std::strcmp(nvGspStatusQueueInitVerdictName(NV_GSP_STATUS_QUEUE_INIT_LIMIT),"unknown")==0);
    check("limit not terminal",!nvGspStatusQueueInitTerminal(NV_GSP_STATUS_QUEUE_INIT_LIMIT));
    check("limit not success",!nvGspStatusQueueInitSucceeded(NV_GSP_STATUS_QUEUE_INIT_LIMIT));
}

int main(void) {
    std::printf("NVGspStatusQueueInit.hpp -- GspStatusQueueInit() replay contract\n");
    testPolicy();
    testFirstAttemptLinks();
    testLinkAfterPending();
    testDeadlineOrdering();
    testResetRequired();
    testEmulationPolicy();
    testExhaustedObservations();
    testBadLayoutRetriesToDeadline();
    testRefusals();
    testVerdictFamilies();
    std::printf("\n%d checks, %d failures\n",gChecks,gFailures);
    return gFailures?1:0;
}
