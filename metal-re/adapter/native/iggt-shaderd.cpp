// SPDX-License-Identifier: MIT
// iggt-shaderd: Root helper daemon that translates unseen Apple Gen11 (Ice Lake)
// compute and 3D VS/PS shader binaries into Tiger Lake Gen12 (12p1) binaries
// using Intel's libiga_s64 (IGA_GEN11 -> rewriter -> IGA_GEN12p1 with SWSB
// auto-dependencies). Results are cached inside IntelGtNativeTest.kext so
// steady-state frames execute 100% in-kernel with zero daemon round-trips.
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
#include "IntelGtGen11Translate.hpp"
#include "IntelGtTranslatorABI.h"

using namespace IntelGtConnection;

namespace {
volatile sig_atomic_t gStop = 0;
void onSignal(int) { gStop = 1; }

bool translateOne(const IgGtTranslateJob &job, IgGtTranslateReply &reply) {
    reply.jobId = job.jobId;
    reply.status = 1u;
    reply.gen12Bytes = 0u;
    reply.reserved = 0u;
    if (!job.gen11Bytes || job.gen11Bytes > IGGT_TRANS_MAX_SHADER_BYTES || (job.gen11Bytes & 7u))
        return false;

    std::vector<unsigned char> out;
    std::string err;
    bool ok = false;
    bool hasRtRead = false;
    if (job.stage == IGGT_TRANS_STAGE_COMPUTE) {
        if (job.curbeDwords > IGGT_TRANS_MAX_CURBE_DWORDS) return false;
        ComputePlan plan = {};
        plan.kernelBytes = job.gen11Bytes;
        std::memcpy(plan.kernel, job.gen11, job.gen11Bytes);
        plan.curbeDwords = job.curbeDwords;
        std::memcpy(plan.curbe, job.curbe, job.curbeDwords * sizeof(U32));
        plan.threadsPerGroup = job.threadsPerGroup;
        plan.groupCountY = job.groupCountY;
        plan.simdWidth = (job.simd16 == 2u) ? 32u : ((job.simd16 == 1u) ? 16u : 8u);
        plan.simd16 = (job.simd16 == 1u);
        plan.simd32 = (job.simd16 == 2u);
        plan.hasLocalPayload = (job.reserved[0] != 0u);
        plan.useRawIndirect = (job.reserved[1] != 0u);
        std::memcpy(plan.localR1, job.localR1, sizeof(plan.localR1));
        std::memcpy(plan.localR2, job.localR2, sizeof(plan.localR2));
        plan.valid = true;
        ok = translateGen11BinaryToGen12(plan, out, &err);
    } else if (job.stage == IGGT_TRANS_STAGE_VS || job.stage == IGGT_TRANS_STAGE_PS) {
        const bool isVs = (job.stage == IGGT_TRANS_STAGE_VS);
        RenderTranslateOptions opts = {};
        opts.constGrfs       = job.constGrfs;
        opts.sbeAttrs        = job.sbeAttrs;
        opts.vsBufBaseVa     = job.vsBufBaseVa;
        opts.vsBufBti        = job.vsBufBti;
        opts.psTexBti        = job.psTexBti;
        opts.isHwVertexFetch = (job.reserved[0] & 1u) != 0u;
        opts.allowA64        = (job.reserved[0] & 2u) != 0u;
        opts.psSimd16        = !isVs && ((job.reserved[0] & 4u) != 0u);
        opts.hwElemCount     = job.reserved[1];
        opts.psAttrStartGrf  = isVs ? 0u : job.reserved[2];
        opts.hwElemMask      = isVs ? job.reserved[2] : 0u;
        opts.psBuf0Va        = (job.curbeDwords >= 1u) ? job.curbe[0] : 0u;
        opts.psBuf1Va        = (job.curbeDwords >= 2u) ? job.curbe[1] : 0u;
        ok = translateGen11RenderBinaryToGen12(job.gen11, job.gen11Bytes,
                                               isVs, opts, out, &err, &hasRtRead);
        if (ok && !isVs && hasRtRead) reply.reserved |= IGGT_TRANS_REPLY_FLAG_RT_READ;
    } else {
        err = "unknown stage";
    }
    if (!ok || out.size() < 16u || out.size() > IGGT_TRANS_MAX_SHADER_BYTES || (out.size() & 15u)) {
        fprintf(stderr, "[iggt-shaderd] job %u stage=%u failed (%uB, texBti=%u, vsBti=%u, psBuf=%#x): %s\n",
                job.jobId, job.stage, job.gen11Bytes, job.psTexBti, job.vsBufBti,
                job.curbeDwords ? job.curbe[0] : 0u, err.c_str());
        {
            mkdir("/var/tmp/iggt-fail", 0755);
            char dumpPath[128];
            std::snprintf(dumpPath, sizeof(dumpPath), "/var/tmp/iggt-fail/iggt-fail-s%u-%uB.bin", job.stage, job.gen11Bytes);
            if (FILE *checkFp = std::fopen(dumpPath, "rb")) {
                std::fclose(checkFp);
            } else if (FILE *dumpFp = std::fopen(dumpPath, "wb")) {
                std::fwrite(job.gen11, 1, job.gen11Bytes, dumpFp);
                std::fclose(dumpFp);
            }
        }
        iga_context_options_t dcopts = IGA_CONTEXT_OPTIONS_INIT(IGA_GEN11);
        iga_context_t dctx = nullptr;
        if (iga_context_create(&dcopts, &dctx) == IGA_SUCCESS) {
            iga_disassemble_options_t dopts = {}; dopts.cb = sizeof(dopts);
            char *txt = nullptr;
            if (iga_context_disassemble(dctx, &dopts, job.gen11, job.gen11Bytes, nullptr, nullptr, &txt) == IGA_SUCCESS && txt) {
                const char *p = txt;
                int printed = 0;
                for (int ln = 0; *p && printed < 24; ++ln) {
                    const char *nl = std::strchr(p, '\n');
                    const size_t n = nl ? size_t(nl - p) : std::strlen(p);
                    auto hasKw = [&](const char *kw) -> bool {
                        const char *m = std::strstr(p, kw);
                        return m && (!nl || m < nl);
                    };
                    if (ln < 12 || hasKw("send") || hasKw("math.") || hasKw("lrp") ||
                        hasKw("mach") || hasKw("mul") || hasKw(":q") || hasKw(":uq")) {
                        fprintf(stderr, "[iggt-shaderd]   g11[%d]: %.*s\n", ln, int(n), p);
                        ++printed;
                    }
                    p = nl ? nl + 1 : p + n;
                }
            }
            iga_context_release(dctx);
        }
        return false;
    }
    std::memcpy(reply.gen12, out.data(), out.size());
    reply.gen12Bytes = static_cast<unsigned int>(out.size());
    reply.status = 0u;
    fprintf(stderr, "[iggt-shaderd] job %u stage=%u translated %uB -> %uB Tiger Lake 12p1\n",
            job.jobId, job.stage, job.gen11Bytes, reply.gen12Bytes);
    return true;
}
} // namespace

int main() {
    std::signal(SIGINT, onSignal);
    std::signal(SIGTERM, onSignal);
    std::signal(SIGPIPE, SIG_IGN);
    setbuf(stdout, nullptr);
    setbuf(stderr, nullptr);

    while (!gStop) {
        io_service_t svc = IOServiceGetMatchingService(kIOMainPortDefault,
                                                       IOServiceMatching("IntelGtNativeTest"));
        if (!svc) {
            sleep(1);
            continue;
        }
        io_connect_t conn = IO_OBJECT_NULL;
        kern_return_t kr = IOServiceOpen(svc, mach_task_self(), IGGT_TRANSLATOR_CLIENT_TYPE, &conn);
        IOObjectRelease(svc);
        if (kr != KERN_SUCCESS || conn == IO_OBJECT_NULL) {
            fprintf(stderr, "[iggt-shaderd] IOServiceOpen(0x4947) failed kr=%#x (need root / service ready)\n", kr);
            sleep(1);
            continue;
        }
        IgGtTranslatorMapReply mapRep = {};
        size_t mapSz = sizeof(mapRep);
        kr = IOConnectCallStructMethod(conn, IGGT_TRANS_SEL_MAP_MAILBOX, nullptr, 0, &mapRep, &mapSz);
        if (kr != KERN_SUCCESS || mapSz != sizeof(mapRep) || !mapRep.userAddress ||
            mapRep.bytes < sizeof(IgGtTranslatorMailbox)) {
            fprintf(stderr, "[iggt-shaderd] mapMailbox failed kr=%#x\n", kr);
            IOServiceClose(conn);
            sleep(1);
            continue;
        }
        auto *mb = reinterpret_cast<IgGtTranslatorMailbox *>(static_cast<uintptr_t>(mapRep.userAddress));
        fprintf(stderr, "[iggt-shaderd] connected to IntelGtNativeTest (mailbox=%#llx, %lluB)\n",
                mapRep.userAddress, mapRep.bytes);

        while (!gStop) {
            IgGtTranslatorWaitReply waitRep = {};
            size_t waitSz = sizeof(waitRep);
            kr = IOConnectCallStructMethod(conn, IGGT_TRANS_SEL_WAIT_JOB, nullptr, 0, &waitRep, &waitSz);
            if (kr != KERN_SUCCESS || waitSz != sizeof(waitRep) || !waitRep.jobId) {
                if (!gStop) fprintf(stderr, "[iggt-shaderd] waitJob ended kr=%#x\n", kr);
                break;
            }
            // Copy job out of shared mailbox before translating.
            IgGtTranslateJob localJob = {};
            std::memcpy(&localJob, &mb->job, sizeof(localJob));
            IgGtTranslateReply localReply = {};
            translateOne(localJob, localReply);
            std::memcpy(&mb->reply, &localReply, sizeof(localReply));
            IgGtTranslatorCompleteReq done = {waitRep.jobId, localReply.status};
            kr = IOConnectCallStructMethod(conn, IGGT_TRANS_SEL_COMPLETE_JOB, &done, sizeof(done), nullptr, nullptr);
            if (kr != KERN_SUCCESS) {
                fprintf(stderr, "[iggt-shaderd] completeJob(%u) failed kr=%#x\n", waitRep.jobId, kr);
                break;
            }
        }
        IOServiceClose(conn);
        if (!gStop) sleep(1);
    }
    fprintf(stderr, "[iggt-shaderd] exiting cleanly\n");
    return 0;
}
