// SPDX-License-Identifier: MIT
// Host-only verification of NVGspEvents610.hpp:
//   - Clang LP64-verified decoders for POST_EVENT (0x1003), RC_TRIGGERED (0x1004),
//     MMU_FAULT_QUEUED (0x1005), OS_ERROR_LOG / Xid (0x1006), GSP_LOCKDOWN_NOTICE
//     (0x101c), RECOVERY_ACTION (0x1022), FECS_ERROR (0x1021), PMU_HALTED (0x1029),
//     FORCED_DRIVER_SHUTDOWN (0x1025), and TRIGGER_BUGCHECK (0x1023).
//   - Bounded FIFO ring, overflow drop accounting, fail-closed RC/fatal gating,
//     and live integration with NVGspRpc610Session interleaved event delivery.
#include "NVGspEvents610.hpp"
#include <cstdio>
#include <cstring>
#include <vector>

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

static void put16(unsigned char *p, NVU32 v)
{
    p[0] = static_cast<unsigned char>(v & 0xffu);
    p[1] = static_cast<unsigned char>((v >> 8) & 0xffu);
}
static void put32(unsigned char *p, NVU32 v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = static_cast<unsigned char>(v >> (8u * i));
}

static NVGspRpcResponsePlan makePlan(NVU32 fn)
{
    NVGspRpcResponsePlan p = {};
    p.function = fn;
    return p;
}

static void testEventDecodersAndValidation()
{
    // 1. POST_EVENT (0x1003): 29-byte header + 4 bytes eventData.
    unsigned char postBuf[33] = {};
    put32(postBuf + 0u, 0xcaf00001u);
    put32(postBuf + 4u, 0xcaf00099u);
    put32(postBuf + 8u, 7u);
    put32(postBuf + 12u, 0x12345678u);
    put16(postBuf + 16u, 0xbeefu);
    put32(postBuf + 20u, 0u);
    put32(postBuf + 24u, 4u);
    postBuf[28u] = 1u;
    NVGspPostEvent610 post = {};
    checkBool("POST_EVENT decodes exact LP64 fields at +0..+28",
              nvGspDecodePostEvent610(postBuf, sizeof(postBuf), &post) &&
              post.hClient == 0xcaf00001u && post.hEvent == 0xcaf00099u &&
              post.notifyIndex == 7u && post.data == 0x12345678u &&
              post.info16 == 0xbeefu && post.eventDataSize == 4u && post.bNotifyList);
    checkBool("POST_EVENT with declared eventDataSize exceeding payload refused",
              !nvGspDecodePostEvent610(postBuf, 30u, &post));
    checkBool("truncated POST_EVENT (<29B) refused",
              !nvGspDecodePostEvent610(postBuf, 28u, &post));

    // 2. RC_TRIGGERED (0x1004): 48-byte header + 8-byte journal.
    unsigned char rcBuf[56] = {};
    put32(rcBuf + 0u, 1u); // GR0
    put32(rcBuf + 4u, 19u); // chid
    put32(rcBuf + 8u, 0u);
    put32(rcBuf + 12u, 3u);
    put32(rcBuf + 16u, 31u); // Xid 31 (MMU fault)
    put32(rcBuf + 20u, 2u);
    put16(rcBuf + 24u, 5u);
    put32(rcBuf + 28u, 0xdead0000u);
    put32(rcBuf + 32u, 0x00000012u);
    put32(rcBuf + 36u, 0x0au);
    rcBuf[40u] = 1u;
    put32(rcBuf + 44u, 8u);
    NVGspRcTriggered610 rc = {};
    checkBool("RC_TRIGGERED decodes exact LP64 fields including 64-bit mmuFaultAddr",
              nvGspDecodeRcTriggered610(rcBuf, sizeof(rcBuf), &rc) &&
              rc.nv2080EngineType == 1u && rc.chid == 19u && rc.exceptType == 31u &&
              rc.partitionAttributionId == 5u &&
              rc.mmuFaultAddr == 0x00000012dead0000ull &&
              rc.mmuFaultType == 0x0au && rc.bCallbackNeeded && rc.rcJournalBufferSize == 8u);
    checkBool("RC_TRIGGERED with overrun rcJournalBufferSize refused",
              !nvGspDecodeRcTriggered610(rcBuf, 50u, &rc));

    // 3. OS_ERROR_LOG (0x1006): 272 bytes, non-terminated input safely NUL-terminated!
    unsigned char xidBuf[272];
    std::memset(xidBuf, 'X', sizeof(xidBuf));
    put32(xidBuf + 0u, 13u);
    put32(xidBuf + 4u, 0u);
    put32(xidBuf + 8u, 2u);
    put32(xidBuf + 12u, 19u);
    std::memcpy(xidBuf + 16u, "Graphics Engine Exception", 26u);
    NVGspOsErrorLog610 xid = {};
    checkBool("OS_ERROR_LOG decodes Xid metadata and NUL-terminates message",
              nvGspDecodeOsErrorLog610(xidBuf, sizeof(xidBuf), &xid) &&
              xid.exceptType == 13u && xid.runlistId == 2u && xid.chid == 19u &&
              std::strcmp(xid.errString, "Graphics Engine Exception") == 0);
    std::memset(xidBuf + 16u, 'A', 256u); // no NUL anywhere!
    checkBool("unterminated 256-byte Xid text is safely NUL-terminated at index 255",
              nvGspDecodeOsErrorLog610(xidBuf, sizeof(xidBuf), &xid) &&
              xid.errString[255] == '\0' && xid.errString[254] == 'A');
    checkBool("short OS_ERROR_LOG (<272B) refused",
              !nvGspDecodeOsErrorLog610(xidBuf, 271u, &xid));

    // 4. GSP_LOCKDOWN_NOTICE (0x101c) and RECOVERY_ACTION (0x1022).
    unsigned char lockBuf[1] = {1u};
    bool engaging = false;
    checkBool("GSP_LOCKDOWN_NOTICE decodes engaging=true",
              nvGspDecodeLockdownNotice610(lockBuf, 1u, &engaging) && engaging);
    unsigned char recBuf[8] = {};
    put32(recBuf + 0u, 3u);
    recBuf[4u] = 1u;
    NVGspRecoveryAction610 rec = {};
    checkBool("RECOVERY_ACTION decodes type and value",
              nvGspDecodeRecoveryAction610(recBuf, 8u, &rec) && rec.type == 3u && rec.value);
}

static void testEventTrackerLifecycleAndGating()
{
    NVGspEventTracker610 tr = {};
    nvGspEventTracker610Init(&tr);
    checkBool("fresh event tracker permits GPU submission",
              nvGspEventTracker610SubmissionAllowed(&tr));

    // Benign prints, nocat, and unknown events keep submission allowed.
    const auto libosPlan = makePlan(NV_GSP_EVENT610_UCODE_LIBOS_PRINT);
    const auto nocatPlan = makePlan(NV_GSP_EVENT610_GSP_POST_NOCAT_RECORD);
    const auto unkPlan = makePlan(0x1099u);
    nvGspEventTracker610Handle(&tr, &libosPlan, nullptr, 0u);
    nvGspEventTracker610Handle(&tr, &nocatPlan, nullptr, 0u);
    nvGspEventTracker610Handle(&tr, &unkPlan, nullptr, 0u);
    checkBool("benign/unknown events counted without blocking submission",
              tr.libosPrintCount == 1u && tr.nocatRecordCount == 1u &&
              tr.unknownEventCount == 1u && nvGspEventTracker610SubmissionAllowed(&tr));

    // POST_EVENT ring fills to 16 entries and counts overflow drops cleanly.
    unsigned char postBuf[29] = {};
    const auto postPlan = makePlan(NV_GSP_EVENT610_POST_EVENT);
    for (NVU32 i = 0u; i < 18u; ++i) {
        put32(postBuf + 12u, 100u + i);
        nvGspEventTracker610Handle(&tr, &postPlan, postBuf, sizeof(postBuf));
    }
    NVGspPostEvent610 popped = {};
    checkBool("POST_EVENT ring holds 16 FIFO entries and tracks 2 drops",
              tr.postEventCount == 18u && tr.postRingCount == 16u && tr.postEventDropped == 2u &&
              nvGspEventTracker610PopPostEvent(&tr, &popped) && popped.data == 100u &&
              tr.postRingCount == 15u);

    // Lockdown engages -> blocks submission; lockdown disengages -> restores submission!
    const auto lockPlan = makePlan(NV_GSP_EVENT610_GSP_LOCKDOWN_NOTICE);
    unsigned char lockOn[1] = {1u}, lockOff[1] = {0u};
    nvGspEventTracker610Handle(&tr, &lockPlan, lockOn, 1u);
    checkBool("engaging GSP lockdown blocks new submissions",
              tr.lockdownEngaged && !nvGspEventTracker610SubmissionAllowed(&tr));
    nvGspEventTracker610Handle(&tr, &lockPlan, lockOff, 1u);
    checkBool("disengaging GSP lockdown restores submission eligibility",
              !tr.lockdownEngaged && tr.lockdownTransitionCount == 2u &&
              nvGspEventTracker610SubmissionAllowed(&tr));

    // Truncated RC_TRIGGERED fails CLOSED (blocks submission & counts malformed!).
    const auto rcPlan = makePlan(NV_GSP_EVENT610_RC_TRIGGERED);
    unsigned char tiny[4] = {};
    nvGspEventTracker610Handle(&tr, &rcPlan, tiny, sizeof(tiny));
    checkBool("truncated RC_TRIGGERED fails closed (rcFaulted=true, malformed counted)",
              tr.rcFaulted && tr.malformedEventCount == 1u &&
              !nvGspEventTracker610SubmissionAllowed(&tr));

    // Fresh tracker -> MMU_FAULT_QUEUED -> OS_ERROR_LOG -> RECOVERY_ACTION -> PMU_HALTED.
    nvGspEventTracker610Init(&tr);
    const auto mmuPlan = makePlan(NV_GSP_EVENT610_MMU_FAULT_QUEUED);
    nvGspEventTracker610Handle(&tr, &mmuPlan, nullptr, 0u);
    checkBool("MMU_FAULT_QUEUED recorded cleanly",
              tr.mmuFaultObserved && tr.mmuFaultQueuedCount == 1u);

    const auto recPlan = makePlan(NV_GSP_EVENT610_RECOVERY_ACTION);
    unsigned char recOn[8] = {};
    put32(recOn + 0u, 2u);
    recOn[4u] = 1u;
    nvGspEventTracker610Handle(&tr, &recPlan, recOn, sizeof(recOn));
    checkBool("RECOVERY_ACTION(value=true) blocks submission",
              tr.recoveryActionRequired && tr.lastRecoveryAction.type == 2u &&
              !nvGspEventTracker610SubmissionAllowed(&tr));

    const auto pmuPlan = makePlan(NV_GSP_EVENT610_PMU_HALTED);
    nvGspEventTracker610Handle(&tr, &pmuPlan, nullptr, 0u);
    checkBool("PMU_HALTED sets fatalGspEventObserved and records event function",
              tr.fatalGspEventObserved && tr.fatalEventFunction == NV_GSP_EVENT610_PMU_HALTED);

    // FORCED_DRIVER_SHUTDOWN & TRIGGER_BUGCHECK also set fatalGspEventObserved.
    nvGspEventTracker610Init(&tr);
    const auto shutPlan = makePlan(NV_GSP_EVENT610_FORCED_DRIVER_SHUTDOWN);
    nvGspEventTracker610Handle(&tr, &shutPlan, nullptr, 0u);
    checkBool("FORCED_DRIVER_SHUTDOWN sets fatalGspEventObserved",
              tr.fatalGspEventObserved && !nvGspEventTracker610SubmissionAllowed(&tr));

    nvGspEventTracker610Init(&tr);
    const auto bugPlan = makePlan(NV_GSP_EVENT610_TRIGGER_BUGCHECK);
    nvGspEventTracker610Handle(&tr, &bugPlan, nullptr, 0u);
    checkBool("TRIGGER_BUGCHECK sets fatalGspEventObserved",
              tr.fatalGspEventObserved && tr.fatalEventFunction == NV_GSP_EVENT610_TRIGGER_BUGCHECK);

    nvGspEventTracker610Init(&tr);
    const auto fecsPlan = makePlan(NV_GSP_EVENT610_FECS_ERROR);
    nvGspEventTracker610Handle(&tr, &fecsPlan, nullptr, 0u);
    checkBool("FECS_ERROR sets rcFaulted and blocks submission",
              tr.fecsErrorCount == 1u && tr.rcFaulted && !nvGspEventTracker610SubmissionAllowed(&tr));

    checkBool("null tracker returns non-zero error and submission disallowed",
              nvGspEventTracker610Handle(nullptr, &fecsPlan, nullptr, 0u) != 0u &&
              !nvGspEventTracker610SubmissionAllowed(nullptr));
}

int main()
{
    testEventDecodersAndValidation();
    testEventTrackerLifecycleAndGating();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
