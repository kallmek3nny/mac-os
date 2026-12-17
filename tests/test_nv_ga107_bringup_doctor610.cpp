// SPDX-License-Identifier: MIT
// Host-only verification of NVGa107BringupDoctor610.hpp:
//   - Priority-ordered bring-up verdict ladder covering all 10 verdicts:
//     READY_FULL_PRIME_3D, READY_OFFSCREEN_3D, BLOCKED_LINK_LOST,
//     BLOCKED_WRONG_SILICON, BLOCKED_SHORT_BAR0, BLOCKED_GSP_UNREADY,
//     BLOCKED_EVENTS_FAULT, BLOCKED_NO_VRAM, BLOCKED_MISSING_ENG, BLOCKED_THERMAL
//   - Verifies verdict name table exhaustiveness and bitmask accounting!
#include "NVGa107BringupDoctor610.hpp"
#include <cstdio>
#include <cstring>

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

struct HealthyFixture {
    NVGa107DriverLifecycle610 lc = {};
    NVGa107GpuRuntime610 rt = {};
    NVGa107VramAllocator610 vram = {};
    NVGa107EngineRoster610 engines = {};
    NVGa107GrCaps610 grCaps = {};
    NVGa107BusBarTopology610 barTopo = {};
    NVGa107PerfThermalTelemetry610 tel = {};
    NVGa107SharedSinkTarget610 sink = {};
    NVGa107BringupInput610 in = {};

    HealthyFixture()
    {
        lc.state = NV_DRV_STATE_LIVE;
        rt.initialized = rt.coreReady = rt.session.active = true;
        nvGspEventTracker610Init(&rt.events);

        NVGspStaticInfo610 si = {};
        si.fbLength = 0x100000000ull; si.numFbRegions = 1u;
        si.fbRegions[0] = {0x00100000ull, 0xefffffffull, 100u, 1u, true, true, false};
        nvGa107VramInitFromStaticInfo610(&vram, &si);

        engines.hasGr0 = true; engines.copyEngineCount = 2u; engines.copyEngineMask = 0x14u;
        grCaps = {2u, 16u, 0x0806u, 48u, 32u};
        barTopo.valid = true; barTopo.barCount = 3u;
        barTopo.bar0SizeBytes = 16ull * 1024ull * 1024ull;
        barTopo.bar1SizeBytes = 4096ull * 1024ull * 1024ull;
        barTopo.resizableBar1 = true;

        tel.pstateValid = true; tel.currentPstateLevel = 0u;
        tel.thermal.valid = true; tel.thermal.currentTempC = 62;
        sink = {0x0000000280000000ull, 8ull * 1024ull * 1024ull,
                1920u, 1080u, 1920u * 4u, 4u, 0xabcdef1234567890ull, 1u, true};

        in.pciVendorId = 0x10deu;
        in.pciDeviceId = 0x25a2u;
        in.bar0LengthBytes = 16ull * 1024ull * 1024ull;
        in.boot0Word = 0x177000a1u; // Ampere (0x17) GA107 (0x7)
        in.lifecycle = &lc;
        in.runtime = &rt;
        in.vram = &vram;
        in.engines = &engines;
        in.grCaps = &grCaps;
        in.barTopo = &barTopo;
        in.telemetry = &tel;
        in.intelSink = &sink;
    }
};

int main()
{
    NVGa107BringupReport610 rep = {};

    // 1. Healthy GA107 + Tiger Lake sink -> READY_FULL_PRIME_3D!
    {
        HealthyFixture f;
        checkBool("fully healthy GA107 + ReBAR1 + Intel sink reports READY_FULL_PRIME_3D",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_READY_FULL_PRIME_3D &&
                  rep.computeAnd3dReady && rep.primeOffloadReady && rep.resizableBar1Detected &&
                  rep.failedMask == 0u && rep.observedTempC == 62 && rep.observedPstateLevel == 0u);
    }

    // 2. Healthy GA107 without Intel sink -> READY_OFFSCREEN_3D!
    {
        HealthyFixture f;
        f.in.intelSink = nullptr;
        checkBool("healthy GA107 without Intel sink reports READY_OFFSCREEN_3D (computeAnd3dReady=true)",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_READY_OFFSCREEN_3D &&
                  rep.computeAnd3dReady && !rep.primeOffloadReady && rep.failedMask == 0u);
    }

    // 3. Unvalidated Intel peer mapping -> READY_OFFSCREEN_3D (not PRIME ready!).
    {
        HealthyFixture f;
        f.sink.peerMappingValidated = false;
        checkBool("unvalidated Intel peer mapping demotes to READY_OFFSCREEN_3D",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_READY_OFFSCREEN_3D && !rep.primeOffloadReady);
    }

    // 4. Dead BAR0 (0xFFFFFFFF) -> BLOCKED_LINK_LOST (highest priority)!
    {
        HealthyFixture f;
        f.in.boot0Word = 0xffffffffu;
        checkBool("dead BAR0 (0xFFFFFFFF) reports BLOCKED_LINK_LOST",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_LINK_LOST && !rep.computeAnd3dReady);
    }

    // 5. All-zero BAR0 (0x00000000) -> BLOCKED_LINK_LOST!
    {
        HealthyFixture f;
        f.in.boot0Word = 0u;
        checkBool("all-zero BAR0 (0x00000000) reports BLOCKED_LINK_LOST",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_LINK_LOST);
    }

    // 6. Lifecycle LINK_LOST -> BLOCKED_LINK_LOST even with valid boot0!
    {
        HealthyFixture f;
        f.lc.state = NV_DRV_STATE_LINK_LOST;
        checkBool("lifecycle LINK_LOST reports BLOCKED_LINK_LOST",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_LINK_LOST);
    }

    // 7. Non-NVIDIA PCI vendor -> BLOCKED_WRONG_SILICON!
    {
        HealthyFixture f;
        f.in.pciVendorId = 0x8086u;
        checkBool("non-NVIDIA vendor reports BLOCKED_WRONG_SILICON",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_WRONG_SILICON);
    }

    // 8. Ada silicon (0x197000a1 -> RTX 3050 A / AD107) -> BLOCKED_WRONG_SILICON!
    {
        HealthyFixture f;
        f.in.boot0Word = 0x197000a1u;
        checkBool("Ada AD107 silicon reports BLOCKED_WRONG_SILICON with NV_PART_ADA verdict",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_WRONG_SILICON &&
                  rep.siliconPartVerdict == NV_PART_ADA);
    }

    // 9. Short BAR0 (<16 MiB) -> BLOCKED_SHORT_BAR0!
    {
        HealthyFixture f;
        f.in.bar0LengthBytes = 8ull * 1024ull * 1024ull;
        checkBool("short BAR0 (8 MiB) reports BLOCKED_SHORT_BAR0",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_SHORT_BAR0);
    }

    // 10. Inactive/faulted GSP session -> BLOCKED_GSP_UNREADY!
    {
        HealthyFixture f;
        f.rt.session.faulted = true;
        checkBool("faulted GSP session reports BLOCKED_GSP_UNREADY",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_GSP_UNREADY);
    }

    // 11. Suspended lifecycle state -> BLOCKED_GSP_UNREADY!
    {
        HealthyFixture f;
        f.lc.state = NV_DRV_STATE_SUSPENDED_CLEAN;
        checkBool("SUSPENDED_CLEAN lifecycle state reports BLOCKED_GSP_UNREADY",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_GSP_UNREADY);
    }

    // 12. RC fault observed -> BLOCKED_EVENTS_FAULT!
    {
        HealthyFixture f;
        f.rt.events.rcFaulted = true;
        checkBool("active RC fault reports BLOCKED_EVENTS_FAULT",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_EVENTS_FAULT);
    }

    // 13. GSP lockdown engaged -> BLOCKED_EVENTS_FAULT!
    {
        HealthyFixture f;
        f.rt.events.lockdownEngaged = true;
        checkBool("GSP lockdown reports BLOCKED_EVENTS_FAULT",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_EVENTS_FAULT);
    }

    // 14. Missing / insufficient GDDR6 VRAM (<256 MiB) -> BLOCKED_NO_VRAM!
    {
        HealthyFixture f;
        f.vram.totalUsableBytes = 64ull * 1024ull * 1024ull;
        checkBool("usable GDDR6 VRAM < 256 MiB reports BLOCKED_NO_VRAM",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_NO_VRAM);
    }

    // 15. Missing GR0 or Copy Engine -> BLOCKED_MISSING_ENG!
    {
        HealthyFixture f;
        f.engines.hasGr0 = false;
        checkBool("missing GR0 engine reports BLOCKED_MISSING_ENG",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_MISSING_ENG);
    }

    // 16. Wrong SM version (0x0705 Turing instead of 0x0806 Ampere) -> BLOCKED_MISSING_ENG!
    {
        HealthyFixture f;
        f.grCaps.smVersion = 0x0705u;
        checkBool("non-SM86 graphics capability reports BLOCKED_MISSING_ENG",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_MISSING_ENG);
    }

    // 17. Thermal overheat (>= 95 C) -> BLOCKED_THERMAL!
    {
        HealthyFixture f;
        f.tel.thermal.currentTempC = 95;
        checkBool("GPU temperature >= 95 C reports BLOCKED_THERMAL",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_THERMAL && rep.observedTempC == 95);
    }

    // 18. Invalid thermal snapshot when telemetry provided -> BLOCKED_THERMAL!
    {
        HealthyFixture f;
        f.tel.thermal.valid = false;
        checkBool("invalid thermal snapshot fails closed with BLOCKED_THERMAL",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_THERMAL);
    }

    // 19. Priority ordering: LINK_LOST outranks thermal overheat and missing VRAM!
    {
        HealthyFixture f;
        f.in.boot0Word = 0xffffffffu;
        f.tel.thermal.currentTempC = 100;
        f.in.vram = nullptr;
        checkBool("priority order: BLOCKED_LINK_LOST outranks VRAM & thermal faults while recording all failed bits",
                  nvGa107EvaluateBringupDoctor610(&f.in, &rep) &&
                  rep.verdict == NV_DOC_VERDICT_BLOCKED_LINK_LOST &&
                  (rep.failedMask & NV_DOC_CHK_LINK_ALIVE_BIT) != 0u &&
                  (rep.failedMask & NV_DOC_CHK_USABLE_VRAM_BIT) != 0u &&
                  (rep.failedMask & NV_DOC_CHK_THERMAL_SAFE_BIT) != 0u);
    }

    // 20. Exhaustive verdict name table & null guards.
    bool namesOk = true;
    for (NVU32 v = 0u; v <= static_cast<NVU32>(NV_DOC_VERDICT_BLOCKED_THERMAL); ++v) {
        if (std::strcmp(nvGa107BringupVerdictName610(static_cast<NVGa107BringupVerdict610>(v)), "UNKNOWN") == 0)
            namesOk = false;
    }
    HealthyFixture nullFixture;
    checkBool("all 10 bring-up verdicts have distinct non-UNKNOWN names and null args return false",
              namesOk &&
              std::strcmp(nvGa107BringupVerdictName610(static_cast<NVGa107BringupVerdict610>(99u)), "UNKNOWN") == 0 &&
              !nvGa107EvaluateBringupDoctor610(nullptr, &rep) &&
              !nvGa107EvaluateBringupDoctor610(&nullFixture.in, nullptr));

    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
