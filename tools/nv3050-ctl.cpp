// SPDX-License-Identifier: MIT
// nv3050-ctl: macOS userspace diagnostic & smoke-test CLI for the GA107
// (RTX 3050 Mobile) IOUserClient ABI (phase0-kext/NVGa107UserClientTransport.hpp).
//
// Build on macOS:
//   clang++ -std=c++17 -O2 -Wall -Wextra -Werror -Iphase0-kext tools/nv3050-ctl.cpp -framework IOKit -framework CoreFoundation -o nv3050-ctl
//
// Build & offline ABI self-test on Windows / Linux:
//   g++ -static -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -Iphase0-kext tools/nv3050-ctl.cpp -o nv3050-ctl && ./nv3050-ctl --self-test

#include "nv3050-client.hpp"

#include <cstddef>
#include <cstdio>
#include <cstring>

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#endif

static int runOfflineAbiSelfTest()
{
    int failures = 0;
    NVGa107UcSelectorSpec spec = {};
    for (NVU32 sel = 0u; sel < NV_GA107_UC_V3_SELECTOR_COUNT; ++sel) {
        if (!nvGa107UcLookupV3Selector(sel, &spec) || spec.selector != sel) {
            std::printf("FAIL: selector %u lookup mismatch\n", sel);
            ++failures;
        }
    }
    if (nvGa107UcLookupV3Selector(NV_GA107_UC_V3_SELECTOR_COUNT, &spec)) {
        std::printf("FAIL: out-of-range selector accepted\n");
        ++failures;
    }
    if (sizeof(NVGa107UcStatusOut) != 40u ||
        sizeof(NVGa107UcRegisterBufferIn) != 16u ||
        sizeof(NVGa107UcRegisterBufferOut) != 24u ||
        sizeof(NVGa107UcUnregisterBufferIn) != 8u ||
        sizeof(NVGa107UcSimpleOut) != 8u ||
        sizeof(NVGa107UcCopyBuffersIn) != 56u ||
        sizeof(NVGa107UcInitComputeIn) != 64u ||
        sizeof(NVGa107UcDispatchComputeIn) != 40u ||
        sizeof(NVGa107UcSubmitOut) != 24u ||
        sizeof(NVGa107UcEventSummaryOut) != 312u ||
        sizeof(NVGa107UcPopPostEventOut) != 40u ||
        sizeof(NVGa107UcCapabilitiesOut) != 64u ||
        sizeof(NVGa107UcAllocVidmemIn) != 24u ||
        sizeof(NVGa107UcAllocVidmemOut) != 24u ||
        sizeof(NVGa107UcFreeVidmemIn) != 8u ||
        sizeof(NVGa107Uc3dClearIn) != 64u ||
        sizeof(NVGa107Uc3dDrawIndexedIn) != 112u ||
        sizeof(NVGa107UcOffloadIn) != 48u ||
        sizeof(NVGa107UcOffloadOut) != 32u ||
        sizeof(NVGa107UcTelemetryOut) != 40u ||
        sizeof(NVGa107UcSetPerfIn) != 32u ||
        sizeof(NVGa107UcRecoverChannelIn) != 16u ||
        sizeof(NVGa107UcRecoverChannelOut) != 72u ||
        sizeof(NVGa107Uc3dTexturedPassIn) != 224u ||
        sizeof(NVGa107DeviceDescriptor610) != 336u ||
        sizeof(NVGa107UcMetalLimitsOut) != 64u ||
        sizeof(NVGa107UcSetTsgQosIn) != 16u ||
        sizeof(NVGa107UcFlushL2In) != 16u ||
        sizeof(NVGa107UcPcieControlIn) != 16u ||
        sizeof(NVGa107UcGc6ControlIn) != 16u ||
        sizeof(NVGa107UcGc6ControlOut) != 16u ||
        sizeof(NVGa107UcExtendedAuditSummaryOut) != 160u ||
        sizeof(NVGa107UcVaspaceSparseOpIn) != 32u ||
        sizeof(NVGa107UcIommuSysmemOpIn) != 16u ||
        sizeof(NVGa107UcIommuSysmemOpOut) != 16u ||
        sizeof(NVGa107UcMetal3FrameIn) != 144u ||
        sizeof(NVGa107UcMetal3FrameOut) != 32u ||
        sizeof(NVGa107UcVramFillIn) != 32u ||
        sizeof(NVGa107UcVramFillOut) != 16u ||
        sizeof(NVGa107UcSurfaceMemCtrlIn) != 24u ||
        sizeof(NVGa107UcSurfaceMemCtrlOut) != 16u ||
        sizeof(NVGa107UcPerfIdleIn) != 32u ||
        sizeof(NVGa107UcPerfIdleOut) != 16u ||
        sizeof(NVGa107UcAdminRcWatchdogIn) != 16u ||
        sizeof(NVGa107UcAdminRcWatchdogOut) != 16u) {
        std::printf("FAIL: fixed-width ABI struct size drift\n");
        ++failures;
    }
    if (offsetof(NVGa107UcStatusOut, fbLength) != 32u ||
        offsetof(NVGa107UcCopyBuffersIn, fenceOffset) != 40u ||
        offsetof(NVGa107UcEventSummaryOut, lastXidText) != 56u ||
        offsetof(NVGa107UcCapabilitiesOut, vramUsableBytes) != 40u ||
        offsetof(NVGa107UcRecoverChannelOut, mmuFaultString) != 40u ||
        offsetof(NVGa107DeviceDescriptor610, marketingName) != 144u ||
        offsetof(NVGa107UcExtendedAuditSummaryOut, gspFirmwareVersion) != 64u ||
        offsetof(NVGa107UcMetal3FrameIn, mvpMatrixDwords) != 64u) {
        std::printf("FAIL: fixed-width ABI struct offset drift\n");
        ++failures;
    }
    if (!failures) {
        std::printf("nv3050-ctl ABI v%u self-test OK (%u selectors verified)\n",
                    NV_GA107_UC_V3_ABI_VERSION, NV_GA107_UC_V3_SELECTOR_COUNT);
    }
    return failures ? 1 : 0;
}

static void printStatus(const NVGa107UcStatusOut &st)
{
    std::printf("GA107 UserClient Status (ABI v%u)\n", st.abiVersion);
    std::printf("  coreReady=%u ceReady=%u computeReady=%u computeCtxInit=%u\n",
                (st.flags >> 0) & 1u, (st.flags >> 1) & 1u,
                (st.flags >> 2) & 1u, (st.flags >> 3) & 1u);
    std::printf("  lockdown=%u rcFaulted=%u recoveryReq=%u fatalGspEvent=%u\n",
                (st.flags >> 4) & 1u, (st.flags >> 5) & 1u,
                (st.flags >> 6) & 1u, (st.flags >> 7) & 1u);
    std::printf("  buffers: active=%u quarantined=%u\n", st.activeBuffers, st.quarantinedBuffers);
    std::printf("  completed jobs: CE=%u Compute=%u\n", st.ceCompletedJobs, st.computeCompletedJobs);
    std::printf("  VRAM fbLength=0x%llx (%llu MiB) virtualLimit=0x%llx\n",
                static_cast<unsigned long long>(st.fbLength),
                static_cast<unsigned long long>(st.fbLength / (1024ull * 1024ull)),
                static_cast<unsigned long long>(st.virtualMemLimit));
}

static void printEvents(const NVGa107UcEventSummaryOut &ev)
{
    std::printf("GA107 GSP Event Summary\n");
    std::printf("  total=%u rcTriggered=%u mmuFaults=%u osErrorLogs=%u pendingPost=%u\n",
                ev.totalEvents, ev.rcTriggeredCount, ev.mmuFaultQueuedCount,
                ev.osErrorLogCount, ev.pendingPostEvents);
    std::printf("  flags: lockdown=%u rcFaulted=%u recoveryReq=%u fatal=%u (fn=0x%x)\n",
                (ev.flags >> 0) & 1u, (ev.flags >> 1) & 1u,
                (ev.flags >> 2) & 1u, (ev.flags >> 3) & 1u, ev.fatalEventFunction);
    if (ev.rcTriggeredCount) {
        std::printf("  lastRC: engine=%u chid=%u exceptType=%u mmuFaultAddr=0x%llx\n",
                    ev.lastRcEngineType, ev.lastRcChid, ev.lastRcExceptType,
                    static_cast<unsigned long long>(ev.lastRcMmuFaultAddr));
    }
    if (ev.osErrorLogCount) {
        std::printf("  lastXid: Xid=%u chid=%u msg=\"%s\"\n",
                    ev.lastXidExceptType, ev.lastXidChid, ev.lastXidText);
    }
}

static void printCaps(const NVGa107UcCapabilitiesOut &c)
{
    std::printf("GA107 Capabilities\n");
    std::printf("  GR0=%u CE_mask=0x%x firstCE=%u SM=%u (ver=0x%04x, %u warps/SM, %u threads/warp)\n",
                c.hasGr0, c.copyEngineMask, c.firstCopyEngineIndex,
                c.smCount, c.smVersion, c.maxWarpsPerSm, c.maxThreadsPerWarp);
    std::printf("  GDDR6: ram=%u KiB bus=%u-bit L2=%u B\n",
                c.ramSizeKiB, c.busWidthBits, c.l2CacheBytes);
    std::printf("  VRAM pool: usable=%llu MiB allocated=%llu MiB quarantined=%llu MiB\n",
                static_cast<unsigned long long>(c.vramUsableBytes / (1024ull * 1024ull)),
                static_cast<unsigned long long>(c.vramAllocatedBytes / (1024ull * 1024ull)),
                static_cast<unsigned long long>(c.vramQuarantinedBytes / (1024ull * 1024ull)));
}

static void printTelemetry(const NVGa107UcTelemetryOut &t)
{
    std::printf("GA107 Telemetry\n");
    std::printf("  P-state: P%u (mask=0x%04x)\n", t.currentPstateLevel, t.currentPstateMask);
    std::printf("  Thermal: %d C (sensors=%u target=%u range=[%d..%d C] valid=%u)\n",
                t.gpuTempC, t.availableThermalSensors, t.thermalTargetType,
                t.minTempC, t.maxTempC, t.thermalRangeValid);
    std::printf("  RC: errors=%u watchdogFlags=0x%x\n", t.rcErrorCount, t.rcWatchdogFlags);
}

static void printDeviceDescriptor(const NVGa107DeviceDescriptor610 &d)
{
    std::printf("GA107 Hardware Profile (%s)\n", nvGa107ProbeVerdictName610(static_cast<NVGa107ProbeVerdict610>(d.probeVerdict)));
    std::printf("  GPU: %s (%s) SKU=%s UUID=%s registryID=0x%016llx\n",
                d.marketingName, d.shortName, d.chipSku, d.uuidString,
                static_cast<unsigned long long>(d.registryId));
    std::printf("  SM 8.6: %u GPC / %u TPC / %u SM / %u CUDA cores / %u ROP ops/clk\n",
                d.gpcCount, d.tpcCount, d.sm86Count, d.cudaCores, d.ropOpsPerClock);
    std::printf("  VRAM: %llu MiB usable (GSP carveout=%llu MiB) L2=%u LTC/%u LTS MMU=%u-bit VA\n",
                static_cast<unsigned long long>(d.totalUsableVramBytes / (1024ull * 1024ull)),
                static_cast<unsigned long long>(d.gspCarveoutBytes / (1024ull * 1024ull)),
                d.l2LtcCount, d.l2LtsCount, d.mmuVaBitCount);
    std::printf("  PCIe: Gen%u x%u (max Gen%u x%u) CE: upload=COPY%u prime=COPY%u bl=COPY%u\n",
                d.pcieCurrentGen, d.pcieCurrentWidth, d.pcieMaxGen, d.pcieMaxWidth,
                d.asyncUploadCopyIdx, d.asyncPrimeReadCopyIdx, d.blocklinearCopyIdx);
}

static void printMetalLimits(const NVGa107UcMetalLimitsOut &m)
{
    std::printf("GA107 Metal 3 / Vulkan Limits\n");
    std::printf("  workingSet=%llu MiB maxBuffer=%llu MiB threadsPerTG=%u tgMem=%u/%u B MRT=%u\n",
                static_cast<unsigned long long>(m.recommendedMaxWorkingSetSize / (1024ull * 1024ull)),
                static_cast<unsigned long long>(m.maxBufferLength / (1024ull * 1024ull)),
                m.maxThreadsPerThreadgroup, m.maxThreadgroupMemoryLength,
                m.maxThreadgroupMemoryLengthOptIn, m.maxColorAttachments);
    std::printf("  flags: headless=%u BC=%u fp32Filter=%u nonUniformTG=%u raytracing=%u fnPtrs=%u\n",
                (m.featureFlags >> 0) & 1u, (m.featureFlags >> 1) & 1u, (m.featureFlags >> 2) & 1u,
                (m.featureFlags >> 3) & 1u, (m.featureFlags >> 4) & 1u, (m.featureFlags >> 5) & 1u);
}

static void printExtendedAudit(const NVGa107UcExtendedAuditSummaryOut &a)
{
    std::printf("GA107 Extended Live Silicon Audit (ABI v%u)\n", a.abiVersion);
    std::printf("  verdict=%u stages=0x%02x liveSilicon=%u GPC=%u TPC=%u ZCULL=%u CE=%u\n",
                a.verdict, a.completedStagesMask, a.isLiveSilicon,
                a.totalGpcCount, a.totalTpcCount, a.totalZcullCount, a.copyEngineCount);
    std::printf("  GSP: fw=\"%s\" heapUtil=%u%% WPR2=%u MiB StaticBAR1=%u MiB aliquots=%u RC=%u\n",
                a.gspFirmwareVersion, a.gspHeapUtilizationPct,
                a.wpr2SizeMiB, a.staticBar1SizeMiB, a.zcullAliquotTotal, a.rcErrorCount);
    std::printf("  caps=0x%02x powerSource=%u OEM=\"%s\"\n",
                a.capabilityFlags, a.powerSource, a.oemMarketingName);
}

#ifdef __APPLE__
static io_connect_t openGa107Connection(const char *serviceName)
{
    CFMutableDictionaryRef match = IOServiceMatching(serviceName);
    if (!match) return IO_OBJECT_NULL;
    io_service_t svc = IOServiceGetMatchingService(kIOMainPortDefault, match);
    if (svc == IO_OBJECT_NULL) return IO_OBJECT_NULL;
    io_connect_t conn = IO_OBJECT_NULL;
    const kern_return_t kr = IOServiceOpen(svc, mach_task_self(), 0u, &conn);
    IOObjectRelease(svc);
    return (kr == KERN_SUCCESS) ? conn : IO_OBJECT_NULL;
}

static int runAppleCommand(const char *cmd, const char *serviceName)
{
    io_connect_t conn = openGa107Connection(serviceName);
    if (conn == IO_OBJECT_NULL) {
        std::fprintf(stderr, "nv3050-ctl: unable to open IOService '%s'\n", serviceName);
        return 2;
    }
    int rc = 0;
    if (std::strcmp(cmd, "status") == 0) {
        NVGa107UcStatusOut out = {};
        size_t outSize = sizeof(out);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_GET_STATUS, nullptr, 0u, &out, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(out)) {
            std::fprintf(stderr, "GET_STATUS failed: kr=0x%x outSize=%zu\n", kr, outSize);
            rc = 3;
        } else {
            printStatus(out);
        }
    } else if (std::strcmp(cmd, "events") == 0) {
        NVGa107UcEventSummaryOut ev = {};
        size_t outSize = sizeof(ev);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_GET_EVENT_SUMMARY, nullptr, 0u, &ev, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(ev)) {
            std::fprintf(stderr, "GET_EVENT_SUMMARY failed: kr=0x%x outSize=%zu\n", kr, outSize);
            rc = 3;
        } else {
            printEvents(ev);
        }
    } else if (std::strcmp(cmd, "caps") == 0) {
        NVGa107UcCapabilitiesOut c = {};
        size_t outSize = sizeof(c);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_GET_CAPABILITIES, nullptr, 0u, &c, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(c)) {
            std::fprintf(stderr, "GET_CAPABILITIES failed: kr=0x%x outSize=%zu\n", kr, outSize);
            rc = 3;
        } else {
            printCaps(c);
        }
    } else if (std::strcmp(cmd, "telemetry") == 0) {
        NVGa107UcTelemetryOut t = {};
        size_t outSize = sizeof(t);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_QUERY_TELEMETRY, nullptr, 0u, &t, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(t)) {
            std::fprintf(stderr, "QUERY_TELEMETRY failed: kr=0x%x outSize=%zu\n", kr, outSize);
            rc = 3;
        } else {
            printTelemetry(t);
        }
    } else if (std::strcmp(cmd, "boost-max") == 0 || std::strcmp(cmd, "boost-clear") == 0) {
        NVGa107UcSetPerfIn p = {};
        p.applyMask = NV_GA107_UC_PERF_APPLY_BOOST_BIT;
        if (std::strcmp(cmd, "boost-max") == 0) {
            p.boostCmd = NV_GA107_PERF_BOOST_CMD_TO_MAX;
            p.boostCuda = 1u;
            p.boostDurationSec = 60u;
        } else {
            p.boostCmd = NV_GA107_PERF_BOOST_CMD_CLEAR;
        }
        size_t outSize = 0u;
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_SET_PERF_STATE, &p, sizeof(p), nullptr, &outSize);
        if (kr != KERN_SUCCESS) {
            std::fprintf(stderr, "%s failed: kr=0x%x\n", cmd, kr);
            rc = 3;
        } else {
            std::printf("%s: OK\n", cmd);
        }
    } else if (std::strcmp(cmd, "recover-3d") == 0) {
        const NVGa107UcRecoverChannelIn ri = {NV_RECOVERY_ENG_GR3D, NV_GA107_RESET_REASON_DEFAULT, 0u, 0u};
        NVGa107UcRecoverChannelOut ro = {};
        size_t outSize = sizeof(ro);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_RECOVER_CHANNEL, &ri, sizeof(ri), &ro, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(ro)) {
            std::fprintf(stderr, "RECOVER_CHANNEL failed: kr=0x%x outSize=%zu\n", kr, outSize);
            rc = 3;
        } else {
            std::printf("recover-3d: evicted=%u tornDown=%u unquarantined=%u mmuFault=%u (va=0x%llx %s)\n",
                        ro.hardwareEvicted, ro.channelTornDown, ro.unquarantinedBuffers,
                        ro.mmuFaultValid, static_cast<unsigned long long>(ro.mmuFaultGpuVa),
                        ro.mmuFaultString);
        }
    } else if (std::strcmp(cmd, "smoke-copy") == 0) {
        NVGa107UcRegisterBufferIn reg = {4096ull, (NV_GSP_OS02_COH_CACHED << 2), 0u};
        NVGa107UcRegisterBufferOut slots[4] = {};
        bool ok = true;
        for (int i = 0; i < 4 && ok; ++i) {
            size_t sz = sizeof(slots[i]);
            ok = IOConnectCallStructMethod(conn, NV_GA107_UC_SEL_REGISTER_BUFFER,
                                           &reg, sizeof(reg), &slots[i], &sz) == KERN_SUCCESS &&
                 slots[i].runtimeStatus == NV_RT610_OK;
        }
        if (ok) {
            NVGa107UcCopyBuffersIn cp = {
                slots[0].slot, slots[1].slot, 0ull, 0ull, 4096u,
                slots[2].slot, 0u, slots[3].slot, 0ull, 0u, 0u
            };
            NVGa107UcSubmitOut sub = {};
            size_t sz = sizeof(sub);
            ok = IOConnectCallStructMethod(conn, NV_GA107_UC_SEL_COPY_BUFFERS,
                                           &cp, sizeof(cp), &sub, &sz) == KERN_SUCCESS &&
                 sub.runtimeStatus == NV_RT610_OK;
            std::printf("smoke-copy: ok=%d fence=%llu poisoned=%u\n",
                        ok ? 1 : 0, static_cast<unsigned long long>(sub.observedFenceValue),
                        sub.channelPoisoned);
        }
        for (int i = 3; i >= 0; --i) {
            if (slots[i].lengthBytes) {
                NVGa107UcUnregisterBufferIn u = {slots[i].slot, 0u};
                NVGa107UcSimpleOut uo = {};
                size_t sz = sizeof(uo);
                IOConnectCallStructMethod(conn, NV_GA107_UC_SEL_UNREGISTER_BUFFER,
                                          &u, sizeof(u), &uo, &sz);
            }
        }
        rc = ok ? 0 : 4;
    } else if (std::strcmp(cmd, "info") == 0) {
        NVGa107DeviceDescriptor610 d = {};
        size_t outSize = sizeof(d);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_QUERY_DEVICE_DESCRIPTOR, nullptr, 0u, &d, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(d)) {
            std::fprintf(stderr, "QUERY_DEVICE_DESCRIPTOR failed: kr=0x%x outSize=%zu\n", kr, outSize);
            rc = 3;
        } else {
            printDeviceDescriptor(d);
        }
    } else if (std::strcmp(cmd, "metal-limits") == 0) {
        NVGa107UcMetalLimitsOut m = {};
        size_t outSize = sizeof(m);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_QUERY_METAL_LIMITS, nullptr, 0u, &m, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(m)) {
            std::fprintf(stderr, "QUERY_METAL_LIMITS failed: kr=0x%x outSize=%zu\n", kr, outSize);
            rc = 3;
        } else {
            printMetalLimits(m);
        }
    } else if (std::strcmp(cmd, "flush-l2") == 0) {
        const NVGa107UcFlushL2In fl = {NV_GA107_FB_FLUSH_APERTURE_SYSMEM,
                                       NV_UC_FLUSH_ACT_WRITE_BACK | NV_UC_FLUSH_ACT_INVALIDATE | NV_UC_FLUSH_ACT_FB_FLUSH,
                                       0u, 0u};
        size_t outSize = 0u;
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_FLUSH_L2_CACHE, &fl, sizeof(fl), nullptr, &outSize);
        if (kr != KERN_SUCCESS) { std::fprintf(stderr, "flush-l2 failed: kr=0x%x\n", kr); rc = 3; }
        else std::printf("flush-l2: OK\n");
    } else if (std::strcmp(cmd, "pcie-gen4") == 0) {
        const NVGa107UcPcieControlIn pc = {NV_UC_PCIE_APPLY_ASPM_BIT | NV_UC_PCIE_APPLY_SPEED_BIT,
                                           0u, NV_GA107_PCIE_SPEED_GEN4_16000, 0u};
        size_t outSize = 0u;
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_PCIE_CONTROL, &pc, sizeof(pc), nullptr, &outSize);
        if (kr != KERN_SUCCESS) { std::fprintf(stderr, "pcie-gen4 failed: kr=0x%x\n", kr); rc = 3; }
        else std::printf("pcie-gen4 (ASPM off + Gen4): OK\n");
    } else if (std::strcmp(cmd, "gc6-enter") == 0 || std::strcmp(cmd, "gc6-exit") == 0) {
        const bool enter = (std::strcmp(cmd, "gc6-enter") == 0);
        const NVGa107UcGc6ControlIn gi = {enter ? 1u : 0u, NV_GA107_GC6_FLAVOR_OPTIMUS,
                                          enter ? NV_GA107_GC6_STEP_ALL_MASK : 0u, enter ? 0x3u : 0x1u};
        NVGa107UcGc6ControlOut go = {};
        size_t outSize = sizeof(go);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_GC6_CONTROL, &gi, sizeof(gi), &go, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(go)) {
            std::fprintf(stderr, "%s failed: kr=0x%x\n", cmd, kr); rc = 3;
        } else {
            std::printf("%s: inGc6=%u rtd3Hot=%u entries=%u exits=%u\n",
                        cmd, go.inGc6, go.lastExitWasRtd3Hot, go.entryCount, go.exitCount);
        }
    } else if (std::strcmp(cmd, "extended-audit") == 0) {
        NVGa107UcExtendedAuditSummaryOut a = {};
        size_t outSize = sizeof(a);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_QUERY_EXTENDED_AUDIT, nullptr, 0u, &a, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(a)) {
            std::fprintf(stderr, "QUERY_EXTENDED_AUDIT failed: kr=0x%x outSize=%zu\n", kr, outSize); rc = 3;
        } else {
            printExtendedAudit(a);
        }
    } else if (std::strcmp(cmd, "rc-status") == 0 || std::strcmp(cmd, "rc-clean") == 0) {
        const NVGa107UcAdminRcWatchdogIn ri = {(std::strcmp(cmd, "rc-clean") == 0) ? 1u : 0u, 0u, 0u, 0u};
        NVGa107UcAdminRcWatchdogOut ro = {};
        size_t outSize = sizeof(ro);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_ADMIN_RC_WATCHDOG, &ri, sizeof(ri), &ro, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(ro)) {
            std::fprintf(stderr, "%s failed: kr=0x%x\n", cmd, kr); rc = 3;
        } else {
            std::printf("%s: rcErrors=%u watchdogFlags=0x%x rcRecovery=%u\n",
                        cmd, ro.rcErrorCount, ro.watchdogFlags, ro.rcRecoveryEnabled);
        }
    } else if (std::strcmp(cmd, "power-source") == 0) {
        const NVGa107UcPerfIdleIn pi = {0u, 0u, 0u, 0u, 0ull, 0ull};
        NVGa107UcPerfIdleOut po = {};
        size_t outSize = sizeof(po);
        const kern_return_t kr = IOConnectCallStructMethod(
            conn, NV_GA107_UC_SEL_PERF_IDLE_CONTROL, &pi, sizeof(pi), &po, &outSize);
        if (kr != KERN_SUCCESS || outSize != sizeof(po)) {
            std::fprintf(stderr, "power-source failed: kr=0x%x\n", kr); rc = 3;
        } else {
            std::printf("power-source: %s (%u)\n", po.powerSource == 0u ? "AC" : "BATTERY", po.powerSource);
        }
    } else {
        std::fprintf(stderr, "unknown command '%s'\n", cmd);
        rc = 1;
    }
    IOServiceClose(conn);
    return rc;
}
#endif

static void usage(const char *argv0)
{
    std::printf("Usage: %s [--service <IOServiceName>] <status|info|extended-audit|metal-limits|caps|telemetry|events|power-source|rc-status|rc-clean|boost-max|boost-clear|flush-l2|pcie-gen4|gc6-enter|gc6-exit|recover-3d|smoke-copy|--self-test>\n", argv0);
}

int main(int argc, char **argv)
{
    const char *serviceName = "NV3050Probe";
    const char *cmd = nullptr;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--service") == 0 && i + 1 < argc) {
            serviceName = argv[++i];
        } else if (std::strcmp(argv[i], "--self-test") == 0 || std::strcmp(argv[i], "self-test") == 0) {
            return runOfflineAbiSelfTest();
        } else {
            cmd = argv[i];
        }
    }
    if (!cmd) {
        usage(argv[0]);
        return 1;
    }
#ifdef __APPLE__
    return runAppleCommand(cmd, serviceName);
#else
    (void)serviceName;
    (void)&printStatus;
    (void)&printEvents;
    (void)&printCaps;
    (void)&printTelemetry;
    (void)&printDeviceDescriptor;
    (void)&printMetalLimits;
    (void)&printExtendedAudit;
    std::fprintf(stderr, "nv3050-ctl: live IOKit commands require macOS (run --self-test offline)\n");
    return 2;
#endif
}
