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
        U32 texWriteMask = 0u, texReadMask = 0u;
        ok = translateGen11BinaryToGen12(plan, out, &err, &texWriteMask, &texReadMask);
        if (ok) {
            reply.reserved |= IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID |
                              ((texWriteMask & 0xFFu) << IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT) |
                              ((texReadMask & 0xFFu) << IGGT_TRANS_REPLY_COMP_TEX_READ_SHIFT);
        }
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
        if (isVs) {
            if (job.curbeDwords >= 8u) {
                opts.vsBuf1Va  = job.curbe[0];
                opts.vsBuf2Va  = job.curbe[1];
                opts.vsBuf3Va  = job.curbe[2];
                opts.vsBuf1Bti = job.curbe[4];
                opts.vsBuf2Bti = job.curbe[5];
                opts.vsBuf3Bti = job.curbe[6];
            }
        } else {
            opts.psBuf0Va        = (job.curbeDwords >= 1u) ? job.curbe[0] : 0u;
            opts.psBuf1Va        = (job.curbeDwords >= 2u) ? job.curbe[1] : 0u;
            if (job.curbeDwords >= 16u) {
                opts.psBuf2Va  = job.curbe[2];
                opts.psBuf3Va  = job.curbe[3];
                opts.psBuf0Bti = job.curbe[8] ? job.curbe[8] : 0x10u;
                opts.psBuf1Bti = job.curbe[9] ? job.curbe[9] : 0x11u;
                opts.psBuf2Bti = job.curbe[10];
                opts.psBuf3Bti = job.curbe[11];
                for (U32 ei = 0u; ei < 4u; ++ei) {
                    opts.psBufExtraVa[ei]  = job.curbe[4u + ei];
                    opts.psBufExtraBti[ei] = job.curbe[12u + ei];
                }
            } else if (job.curbeDwords >= 8u) {
                opts.psBuf2Va  = job.curbe[2];
                opts.psBuf3Va  = job.curbe[3];
                opts.psBuf0Bti = job.curbe[4] ? job.curbe[4] : 0x10u;
                opts.psBuf1Bti = job.curbe[5] ? job.curbe[5] : 0x11u;
                opts.psBuf2Bti = job.curbe[6];
                opts.psBuf3Bti = job.curbe[7];
            } else {
                opts.psBuf0Bti = (job.curbeDwords >= 3u && job.curbe[2]) ? job.curbe[2] : 0x10u;
                opts.psBuf1Bti = (job.curbeDwords >= 4u && job.curbe[3]) ? job.curbe[3] : 0x11u;
            }
        }
        ok = translateGen11RenderBinaryToGen12(job.gen11, job.gen11Bytes,
                                               isVs, opts, out, &err, &hasRtRead);
        if (ok && !isVs && hasRtRead) reply.reserved |= IGGT_TRANS_REPLY_FLAG_RT_READ;
    } else {
        err = "unknown stage";
    }
    if (!ok || out.size() < 16u || out.size() > IGGT_TRANS_MAX_SHADER_BYTES || (out.size() & 15u)) {
        if (job.stage == 1u) {
            fprintf(stderr, "[iggt-shaderd] job %u stage=1 failed (%uB, vsBuf=%#x@%u,%#x@%u,%#x@%u,%#x@%u, cdw=%u): %s\n",
                    job.jobId, job.gen11Bytes,
                    job.vsBufBaseVa, job.vsBufBti,
                    (job.curbeDwords >= 8u) ? job.curbe[0] : 0u, (job.curbeDwords >= 8u) ? job.curbe[4] : 0u,
                    (job.curbeDwords >= 8u) ? job.curbe[1] : 0u, (job.curbeDwords >= 8u) ? job.curbe[5] : 0u,
                    (job.curbeDwords >= 8u) ? job.curbe[2] : 0u, (job.curbeDwords >= 8u) ? job.curbe[6] : 0u,
                    job.curbeDwords, err.c_str());
        } else {
            const U32 bOff = (job.curbeDwords >= 16u) ? 8u : 4u;
            const U32 b0 = (job.curbeDwords >= 8u) ? (job.curbe[bOff + 0u] ? job.curbe[bOff + 0u] : 0x10u) : ((job.curbeDwords >= 3u && job.curbe[2]) ? job.curbe[2] : 0x10u);
            const U32 b1 = (job.curbeDwords >= 8u) ? (job.curbe[bOff + 1u] ? job.curbe[bOff + 1u] : 0x11u) : ((job.curbeDwords >= 4u && job.curbe[3]) ? job.curbe[3] : 0x11u);
            const U32 b2 = (job.curbeDwords >= 8u) ? job.curbe[bOff + 2u] : 0u;
            const U32 b3 = (job.curbeDwords >= 8u) ? job.curbe[bOff + 3u] : 0u;
            fprintf(stderr, "[iggt-shaderd] job %u stage=%u failed (%uB, texBti=%#x, vsBti=%u, psBuf=%#x@%u,%#x@%u,%#x@%u,%#x@%u,%#x@%u,%#x@%u): %s\n",
                    job.jobId, job.stage, job.gen11Bytes, job.psTexBti, job.vsBufBti,
                    (job.curbeDwords >= 1u) ? job.curbe[0] : 0u, b0,
                    (job.curbeDwords >= 2u) ? job.curbe[1] : 0u, b1,
                    (job.curbeDwords >= 8u) ? job.curbe[2] : 0u, b2,
                    (job.curbeDwords >= 8u) ? job.curbe[3] : 0u, b3,
                    (job.curbeDwords >= 16u) ? job.curbe[4] : 0u, (job.curbeDwords >= 16u) ? job.curbe[12] : 0u,
                    (job.curbeDwords >= 16u) ? job.curbe[5] : 0u, (job.curbeDwords >= 16u) ? job.curbe[13] : 0u,
                    err.c_str());
        }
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
            if (kr == kIOReturnBadArgument) {
                fprintf(stderr, "[iggt-shaderd] completeJob(%u) stale/aborted by client (continuing without disconnect)\n", waitRep.jobId);
                continue;
            }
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
