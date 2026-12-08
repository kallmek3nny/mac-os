// SPDX-License-Identifier: MIT
// Host-side admission tests for the GA107 normal-boot input join.
// The fixture is synthetic and proves only that mismatched facts are refused
// before an FWSEC or SEC2 execution plan can be assembled.
#include "NVGa107BootInputs.hpp"
#include "nv_fwsec_test_fixture.hpp"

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
};

static Fixture makeFixture(const fwsec_test::Fixture &firmware)
{
    Fixture f;
    f.facts.pciVendorId = NV_GSP_GA107_PCI_VENDOR_ID;
    f.facts.pciDeviceId = NV_GSP_GA107_PCI_DEVICE_ID;
    f.facts.targetConfirmed = true;
    f.facts.chipId0 = 0x177000a1u;
    f.facts.boot42 = 0x177010a1u;
    f.facts.debugFuseReadable = true;
    f.facts.debugFuseRaw = 1u;
    f.facts.useDebugFwsec = false;
    f.facts.gspHwcfg2 = 1u << NV_PFALCON_FALCON_HWCFG2_RISCV_SHIFT;
    f.facts.gsp.raw = 0x00000201u;
    f.facts.gsp.imemBytes = nvFalconImemSizeBytes(f.facts.gsp.raw);
    f.facts.gsp.dmemBytes = ((f.facts.gsp.raw >> 9u) & 0x1ffu) * 256u;
    f.facts.sec2 = f.facts.gsp;

    f.fuse.descriptorRead = true;
    f.fuse.ucodeId = 9u;
    f.fuse.registerOffset = NV_GA107_GSP_UCODE_FUSE_BASE + 8u * 4u;
    f.fuse.raw = 0u;
    f.fuse.version = 0u;
    f.fuse.signatureVersions = 1u;
    f.fuse.readable = true;

    f.capture.attemptCount = 1u;
    f.capture.selected = 0u;
    f.capture.image = firmware.rom.data();
    f.capture.imageBytes = static_cast<NVU32>(firmware.rom.size());
    const auto policy = nvVbiosAcquireDefaultPolicy();
    checkBool("admission fixture has a complete PCI ROM and FWSEC",
              nvVbiosValidateImage(f.capture.image, f.capture.imageBytes, &policy,
                                   &f.capture.attempts[0]) == NV_VBIOS_ACQ_OK);

    f.metadata.frtsOffset = 0x123400000ull;
    f.mapping.fwsecDmaAddress = 0x123456780000ull;
    f.mapping.fwsecDmaBytes = firmware.image.size();
    f.mapping.booterDmaAddress = 0x223456780000ull;
    f.mapping.booterDmaBytes = 0x1000u;
    f.mapping.wprMetaDmaAddress = 0x234560000ull;
    f.mapping.wprMetaDmaBytes = 0x1000u;
    f.mapping.chipId0 = 0x177000a1u;
    f.mapping.waitTimeoutUs = 1000u;
    f.mapping.bareMetalSilicon = true;
    f.mapping.fwsecCoherentSysmem = true;
    f.mapping.fwsecGpuContiguous = true;
    f.mapping.booterCoherentSysmem = true;
    f.mapping.booterGpuContiguous = true;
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
              out.fwsec.vbios == f.capture.image && out.fwsec.vbiosBytes == f.capture.imageBytes &&
               out.fwsec.expansionRomOffset == 0 && out.fwsec.ucodeFuseVersion == 0u);
    checkBool("FWSEC runtime uses observed GSP capacities",
              out.fwsecRuntime.imemCapacityBytes == f.facts.gsp.imemBytes &&
              out.fwsecRuntime.dmemCapacityBytes == f.facts.gsp.dmemBytes &&
               out.fwsecRuntime.imageDmaAddress == f.mapping.fwsecDmaAddress);
    checkBool("SEC2 runtime uses observed SEC2 capacities",
               out.sec2Runtime.imemCapacityBytes == f.facts.sec2.imemBytes &&
               out.sec2Runtime.dmemCapacityBytes == f.facts.sec2.dmemBytes &&
               out.sec2Runtime.firmwareDmaAddress == f.mapping.booterDmaAddress &&
               out.sec2Runtime.wprMetaDmaBytes == f.mapping.wprMetaDmaBytes);
    checkBool("FWSEC and Booter use separate mapped private images",
              out.fwsecRuntime.imageDmaAddress == f.mapping.fwsecDmaAddress &&
              out.sec2Runtime.firmwareDmaAddress == f.mapping.booterDmaAddress &&
              out.fwsecRuntime.imageDmaAddress != out.sec2Runtime.firmwareDmaAddress);
    checkBool("admission preserves the WPR metadata IOVA",
              out.wprMetaDmaAddress == f.mapping.wprMetaDmaAddress);
    checkBool("FWSEC mapping properties come from their own declaration",
              out.fwsecRuntime.coherentSysmem && out.fwsecRuntime.contiguousGpuMapping);
    checkBool("Booter mapping properties come from their own declaration",
              out.sec2Runtime.firmwareCoherentSysmem &&
              out.sec2Runtime.firmwareGpuContiguous);
    checkBool("WPR mapping property is retained by SEC2",
              out.sec2Runtime.wprMetaGpuContiguous);
    checkBool("admitted GPU spans are pairwise disjoint",
              !nvGspBootPrefixSpansOverlap(
                  {out.fwsecRuntime.imageDmaAddress, out.fwsecRuntime.imageDmaBytes},
                  {out.sec2Runtime.firmwareDmaAddress, out.sec2Runtime.firmwareDmaBytes}) &&
              !nvGspBootPrefixSpansOverlap(
                  {out.fwsecRuntime.imageDmaAddress, out.fwsecRuntime.imageDmaBytes},
                  {out.wprMetaDmaAddress, out.sec2Runtime.wprMetaDmaBytes}) &&
              !nvGspBootPrefixSpansOverlap(
                  {out.sec2Runtime.firmwareDmaAddress, out.sec2Runtime.firmwareDmaBytes},
                  {out.wprMetaDmaAddress, out.sec2Runtime.wprMetaDmaBytes}));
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
        {"private FWSEC mapping one byte short", [](Fixture &f) { --f.mapping.fwsecDmaBytes; }, NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"different BOOT_0 revision on the same target architecture", [](Fixture &f) { f.mapping.chipId0 ^= 1u; }, NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"debug-mode fuse unavailable", [](Fixture &f) { f.facts.debugFuseReadable = false; }, NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS},
        {"debug-mode selection disagrees with raw fuse", [](Fixture &f) { f.facts.debugFuseRaw = 0; }, NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS},
        {"decoded SEC2 capacity disagrees with HWCFG", [](Fixture &f) { f.facts.sec2.dmemBytes += 256; }, NV_GA107_BOOT_INPUTS_ERR_BOOT_FACTS},
        {"version disagrees with raw fuse", [](Fixture &f) { f.fuse.raw = 4; }, NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS},
        {"fuse from another ucode slot", [](Fixture &f) { ++f.fuse.ucodeId; f.fuse.registerOffset += 4; }, NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS},
        {"wrong signature version set", [](Fixture &f) { f.fuse.signatureVersions |= 2u; }, NV_GA107_BOOT_INPUTS_ERR_FWSEC_FACTS},
        {"stale FWSEC descriptor coordinates", [](Fixture &f) { ++f.capture.attempts[0].fwsec.descOffset; }, NV_GA107_BOOT_INPUTS_ERR_VBIOS},
        {"chain traversal incomplete", [](Fixture &f) { f.capture.attempts[0].chainComplete = false; }, NV_GA107_BOOT_INPUTS_ERR_VBIOS},
        {"target not confirmed", [](Fixture &f) { f.facts.targetConfirmed = false; },
         NV_GA107_BOOT_INPUTS_ERR_TARGET},
        {"cached target flag cannot override a dead BOOT_42", [](Fixture &f) { f.facts.boot42 = ~0u; },
         NV_GA107_BOOT_INPUTS_ERR_TARGET},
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
        {"FWSEC mapping is not coherent", [](Fixture &f) { f.mapping.fwsecCoherentSysmem = false; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"Booter mapping is not coherent", [](Fixture &f) { f.mapping.booterCoherentSysmem = false; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"FWSEC address is not block aligned", [](Fixture &f) { ++f.mapping.fwsecDmaAddress; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"Booter address is not block aligned", [](Fixture &f) { ++f.mapping.booterDmaAddress; },
         NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"private image mappings overlap", [](Fixture &f) {
             f.mapping.booterDmaAddress = f.mapping.fwsecDmaAddress;
         }, NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"WPR metadata overlaps the Booter mapping", [](Fixture &f) {
             f.mapping.wprMetaDmaAddress = f.mapping.booterDmaAddress;
         }, NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"Booter DMA range exceeds the SEC2 address limit", [](Fixture &f) {
             f.mapping.booterDmaAddress = nvGspBooterSec2DmaLimit() & ~0xffull;
             f.mapping.booterDmaBytes = 0x200u;
         }, NV_GA107_BOOT_INPUTS_ERR_MAPPING},
        {"WPR metadata DMA address is not page aligned", [](Fixture &f) {
             ++f.mapping.wprMetaDmaAddress;
         }, NV_GA107_BOOT_INPUTS_ERR_MAPPING},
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
    checkBool("cached expansion offset must match the held ROM",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_VBIOS);

    f = base;
    std::vector<unsigned char> changedRom(f.capture.image, f.capture.image + f.capture.imageBytes);
    f.capture.image = changedRom.data();
    changedRom[0] ^= 1u;
    f.capture.attempts[0].fnv1a32 = nvVbiosFnv1a32(changedRom.data(), f.capture.imageBytes);
    checkBool("cached success cannot admit bytes with a broken PCI ROM header",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_VBIOS && !out.valid);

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
    f.capture.attempts[0].fwsec.descOffset = f.capture.imageBytes - 2u;
    checkBool("descriptor outside assembled image is refused",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_VBIOS);

    f = base;
    f.mapping.fwsecDmaBytes = ~0ull;
    checkBool("FWSEC mapping range overflow is refused",
              build(f, &out) == NV_GA107_BOOT_INPUTS_ERR_MAPPING);

    checkBool("all public admission verdicts have names",
              std::strcmp(nvGa107BootInputsVerdictName(NV_GA107_BOOT_INPUTS_OK), "ok") == 0 &&
              std::strcmp(nvGa107BootInputsVerdictName(NV_GA107_BOOT_INPUTS_ERR_ALIAS), "output-alias") == 0);
    checkBool("null arguments are refused",
              nvGa107BuildNormalBootInputs(nullptr, &base.fuse, &base.capture,
                  &base.metadata, &base.mapping, &out) == NV_GA107_BOOT_INPUTS_ERR_INPUT &&
              nvGa107BuildNormalBootInputs(&base.facts, &base.fuse, &base.capture,
                  &base.metadata, &base.mapping, nullptr) == NV_GA107_BOOT_INPUTS_ERR_INPUT);

    NVGa107NormalBootInputs aliasedOutput = {};
    std::memset(&aliasedOutput, 0xa5, sizeof(aliasedOutput));
    unsigned char before[sizeof(aliasedOutput)];
    std::memcpy(before, &aliasedOutput, sizeof(aliasedOutput));
    Fixture alias = base;
    alias.capture.image = reinterpret_cast<const unsigned char *>(&aliasedOutput);
    checkBool("output cannot overwrite the captured VBIOS image",
              build(alias, &aliasedOutput) == NV_GA107_BOOT_INPUTS_ERR_ALIAS &&
              std::memcmp(before, &aliasedOutput, sizeof(aliasedOutput)) == 0);
}

int main()
{
    auto firmware = fwsec_test::make(checkBool);
    fwsec_test::makeBaseRom(firmware.rom);
    const Fixture f = makeFixture(firmware);
    testAcceptedJoin(f);
    testFactRefusals(f);
    testJoinsAndNames(f);
    std::printf("\n%d checks, %d failures\n", static_cast<int>(gChecks), static_cast<int>(gFailures));
    return gFailures ? 1 : 0;
}
