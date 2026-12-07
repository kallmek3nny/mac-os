// SPDX-License-Identifier: MIT
// Host-side admission tests for the GA107 normal-boot input join.
// The fixture is synthetic and proves only that mismatched facts are refused
// before an FWSEC or SEC2 execution plan can be assembled.
#include "NVGa107BootInputs.hpp"

#include <cstdio>
#include <cstring>

static unsigned gChecks = 0u;
static unsigned gFailures = 0u;

static void checkBool(const char *what, bool value)
{
    ++gChecks;
    if (!value) {
        ++gFailures;
        std::printf("FAIL: %s\n", what);
    }
}

struct Fixture {
    NVGa107BootFacts facts = {};
    NVGa107FwsecFuse fuse = {};
    NVVbiosAcquireOutcome capture = {};
    NVGspWprMetaV1 metadata = {};
    NVGa107NormalBootMapping mapping = {};
    unsigned char image[128] = {};
};

static Fixture makeFixture()
{
    Fixture f;
    f.facts.targetConfirmed = true;
    f.facts.debugFuseReadable = true;
    f.facts.useDebugFwsec = false;
    f.facts.gspHwcfg2 = 1u << NV_PFALCON_FALCON_HWCFG2_RISCV_SHIFT;
    f.facts.gsp.raw = 0x00000201u;
    f.facts.gsp.imemBytes = nvFalconImemSizeBytes(f.facts.gsp.raw);
    f.facts.gsp.dmemBytes = ((f.facts.gsp.raw >> 9u) & 0x1ffu) * 256u;
    f.facts.sec2 = f.facts.gsp;

    f.fuse.descriptorRead = true;
    f.fuse.ucodeId = 9u;
    f.fuse.registerOffset = NV_GA107_GSP_UCODE_FUSE_BASE + 8u * 4u;
    f.fuse.raw = 0x4u;
    f.fuse.version = 2u;
    f.fuse.signatureVersions = 1u << 2u;
    f.fuse.readable = true;

    f.capture.attemptCount = 1u;
    f.capture.selected = 0u;
    f.capture.image = f.image;
    f.capture.imageBytes = sizeof(f.image);
    f.capture.attempts[0].verdict = NV_VBIOS_ACQ_OK;
    f.capture.attempts[0].fwsecPresent = true;
    f.capture.attempts[0].fwsec.descVersion = NV_FWSEC_DESC_VERSION_V3;
    f.capture.attempts[0].fwsec.descSize = NV_FWSEC_DESC_V3_SIZE_44;
    f.capture.attempts[0].imageBytes = sizeof(f.image);
    f.capture.attempts[0].expansionRomOffset = 0u;

    f.metadata.frtsOffset = 0x123400000ull;
    f.mapping.firmwareDmaAddress = 0x123456780000ull;
    f.mapping.firmwareDmaBytes = sizeof(f.image);
    f.mapping.wprMetaDmaBytes = 0x1000u;
    f.mapping.chipId0 = 0x177000a1u;
    f.mapping.waitTimeoutUs = 1000u;
    f.mapping.bareMetalSilicon = true;
    f.mapping.firmwareCoherentSysmem = true;
    f.mapping.firmwareGpuContiguous = true;
    f.mapping.wprMetaGpuContiguous = true;
    return f;
}

static NVGa107BootInputsVerdict build(const Fixture &f, NVGa107NormalBootInputs *out)
{
    return nvGa107BuildNormalBootInputs(&f.facts, &f.fuse, &f.capture,
                                        &f.metadata, &f.mapping, out);
}

static void testAcceptedJoin(const Fixture &f)
{
    NVGa107NormalBootInputs out = {};
    checkBool("complete facts and capture are admitted",
              build(f, &out) == NV_GA107_BOOT_INPUTS_OK);
    checkBool("admission publishes a valid output",
              out.valid);
    checkBool("FWSEC input uses the selected image and expansion offset",
              out.fwsec.vbios == f.image && out.fwsec.vbiosBytes == sizeof(f.image) &&
              out.fwsec.expansionRomOffset == 0u && out.fwsec.ucodeFuseVersion == 2u);
    checkBool("FWSEC runtime uses observed GSP capacities",
              out.fwsecRuntime.imemCapacityBytes == f.facts.gsp.imemBytes &&
              out.fwsecRuntime.dmemCapacityBytes == f.facts.gsp.dmemBytes &&
              out.fwsecRuntime.imageDmaAddress == f.mapping.firmwareDmaAddress);
    checkBool("SEC2 runtime uses observed SEC2 capacities",
              out.sec2Runtime.imemCapacityBytes == f.facts.sec2.imemBytes &&
              out.sec2Runtime.dmemCapacityBytes == f.facts.sec2.dmemBytes &&
              out.sec2Runtime.wprMetaDmaBytes == f.mapping.wprMetaDmaBytes);
    checkBool("both runtimes carry the same target identity",
              out.fwsecRuntime.chipId0 == f.mapping.chipId0 &&
              out.sec2Runtime.chipId0 == f.mapping.chipId0);
}

static void testFactRefusals(const Fixture &base)
{
    struct Case {
        const char *name;
        void (*mutate)(Fixture &);
        NVGa107BootInputsVerdict verdict;
    };
    const Case cases[] = {
        {"target not confirmed", [](Fixture &f) { f.facts.targetConfirmed = false; },
         NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS},
        {"RISC-V capability missing", [](Fixture &f) { f.facts.gspHwcfg2 = 0; },
         NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS},
        {"GSP IMEM capacity missing", [](Fixture &f) { f.facts.gsp.imemBytes = 0; },
         NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS},
        {"fuse read missing", [](Fixture &f) { f.fuse.readable = false; },
         NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS},
        {"fuse signature version absent", [](Fixture &f) { f.fuse.signatureVersions = 0; },
         NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS},
        {"capture verdict refused", [](Fixture &f) { f.capture.attempts[0].verdict = NV_VBIOS_ACQ_ERR_NO_FWSEC; },
         NV_GA107_BOOT_INPUTS_ERR_VBIOS},
        {"capture selected image missing", [](Fixture &f) { f.capture.image = nullptr; },
         NV_GA107_BOOT_INPUTS_ERR_VBIOS},
        {"selected image length must match assembled image", [](Fixture &f) {
            f.capture.attempts[0].imageBytes--;
        }, NV_GA107_BOOT_INPUTS_ERR_VBIOS},
        {"selected descriptor must be V3", [](Fixture &f) {
            f.capture.attempts[0].fwsec.descVersion = NV_FWSEC_DESC_VERSION_V2;
        }, NV_GA107_BOOT_INPUTS_ERR_VBIOS},
        {"firmware mapping is not coherent", [](Fixture &f) { f.mapping.firmwareCoherentSysmem = false; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"firmware address is not block aligned", [](Fixture &f) { ++f.mapping.firmwareDmaAddress; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"WPR mapping is not page aligned", [](Fixture &f) { ++f.mapping.wprMetaDmaBytes; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"wrong chip identity", [](Fixture &f) { f.mapping.chipId0 = 0x176000a1u; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
    };

    for (const Case &c : cases) {
        Fixture f = base;
        c.mutate(f);
        NVGa107NormalBootInputs out;
        std::memset(&out, 0xa5, sizeof(out));
        unsigned char before[sizeof(out)];
        std::memcpy(before, &out, sizeof(out));
        checkBool(c.name, build(f, &out) == c.verdict &&
                  std::memcmp(before, &out, sizeof(out)) == 0);
    }
}

static void testJoinsAndNames(const Fixture &base)
{
    NVGa107NormalBootInputs out = {};
    Fixture f = base;
    f.capture.attempts[0].expansionRomOffset = 0x40u;
    checkBool("nonzero expansion offset is retained",
              build(f, &out) == NV_GA107_BOOT_INPUTS_OK &&
              out.fwsec.expansionRomOffset == 0x40u);

    f = base;
    f.capture.selected = 1u;
    std::memset(&out, 0, sizeof(out));
    checkBool("selected attempt must be within the attempt count",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_VBIOS);

    f = base;
    f.capture.attempts[0].expansionRomOffset = NV_VBIOS_NONE;
    checkBool("missing expansion-ROM offset is refused",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_VBIOS);

    f = base;
    f.capture.attempts[0].fwsec.descOffset = sizeof(f.image) - 2u;
    checkBool("descriptor outside assembled image is refused",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_VBIOS);

    f = base;
    f.mapping.firmwareDmaBytes = sizeof(f.image) - 1u;
    checkBool("DMA extent must cover the selected image",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_MAPPING);

    checkBool("all public admission verdicts have names",
              std::strcmp(nvGa107BootInputsVerdictName(NV_GA107_BOOT_INPUTS_OK), "ok") == 0 &&
              std::strcmp(nvGa107BootInputsVerdictName(NV_GA107_BOOT_INPUTS_ERR_ALIAS), "output-alias") == 0);
    checkBool("null arguments are refused",
              nvGa107BuildNormalBootInputs(nullptr, &base.fuse, &base.capture,
                  &base.metadata, &base.mapping, &out) == NV_GA107_BOOT_INPUTS_ERR_INPUT &&
              nvGa107BuildNormalBootInputs(&base.facts, &base.fuse, &base.capture,
                  &base.metadata, &base.mapping, nullptr) == NV_GA107_BOOT_INPUTS_ERR_INPUT);
}

int main()
{
    const Fixture f = makeFixture();
    testAcceptedJoin(f);
    testFactRefusals(f);
    testJoinsAndNames(f);
    std::printf("\n%d checks, %d failures\n", static_cast<int>(gChecks), static_cast<int>(gFailures));
    return gFailures ? 1 : 0;
}
