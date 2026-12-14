// SPDX-License-Identifier: MIT
#ifndef NV_GA107_BOOT_FACTS_HPP
#define NV_GA107_BOOT_FACTS_HPP

#include "NVFalcon.hpp"
#include "NVGspBooterFuse.hpp"
#include "NVVbiosAcquire.hpp"

// GA107 dispatches kgspIsDebugModeEnabled_GA100 and
// kgspReadUcodeFuseVersion_GA100. Both registers come from ga100/dev_fuse.h.
static constexpr NVU32 NV_GA107_GSP_DEBUG_DISABLE_REG = 0x0082074cu;
static constexpr NVU32 NV_GA107_GSP_UCODE_FUSE_BASE = 0x008241c0u;
static constexpr NVU32 NV_GA107_GSP_UCODE_FUSE_COUNT = 16u;
// GA107 uses kbifCache64bBar0Support_GA100. PCFG mirrors NV_XVE_DBG_CYA_0
// (ga100/dev_nv_xve.h) at BAR0 + 0x88000 + 0x898.
static constexpr NVU32 NV_GA107_BAR0_WIDTH_REG = 0x00088898u;

struct NVGa107FalconCapacity {
    NVU32 raw;
    NVU32 imemBytes;
    NVU32 dmemBytes;
};

struct NVGa107BootFacts {
    NVU32 pciVendorId;
    NVU32 pciDeviceId;
    bool targetConfirmed;
    bool debugFuseReadable;
    bool useDebugFwsec;
    NVU32 debugFuseRaw;
    NVU32 bar0WidthRaw;
    NVU32 gspHwcfg2;
    NVGa107FalconCapacity gsp;
    NVGa107FalconCapacity sec2;
    NVU32 chipId0; // Exact PMC_BOOT_0 sampled during target confirmation.
    NVU32 boot42; // Exact PMC_BOOT_42 sampled during target confirmation.
};

struct NVGa107FwsecFuse {
    bool descriptorRead;
    NVU32 ucodeId;
    NVU32 registerOffset;
    NVU32 raw;
    NVU32 version;
    NVU32 signatureVersions;
    bool readable;
};

static inline bool nvGa107BootRegisterReadable(NVU32 value)
{
    return value != 0xffffffffu && (value & 0xffff0000u) != 0xbadf0000u;
}

struct NVGa107PcieCapabilities {
    bool sampled;
    NVU32 device;
    NVU32 link;
};

// PCI Express Device Capabilities bit 28 and GA100 NV_XVE_DBG_CYA_0
// BAR0_ADDR_WIDTH bit 19. Only report a flag for a readable source word.
static inline bool nvGa107FlrSupported(const NVGa107PcieCapabilities &pcie)
{
    return pcie.sampled && nvGa107BootRegisterReadable(pcie.device) &&
           (pcie.device & (1u << 28)) != 0;
}

static inline bool nvGa107Bar0Supports64Bit(const NVGa107BootFacts &facts)
{
    return facts.targetConfirmed && nvGa107BootRegisterReadable(facts.bar0WidthRaw) &&
           (facts.bar0WidthRaw & (1u << 19)) != 0;
}

// PCI Express Device Capabilities at +4 and Link Capabilities at +0x0c.
// On GA107 these correspond to NV_XVE_DEVICE_CAPABILITY and
// NV_XVE_LINK_CAPABILITIES. The caller finds the capability on the PCI nub.
static inline NVGa107PcieCapabilities nvGa107ReadPcieCapabilities(
    NVU32 offset, NVVbiosRead32Fn read32, void *context)
{
    if (!read32 || offset < 0x40u || offset > 0xf0u || (offset & 3u)) return {};
    return {true, read32(context, offset + 4u), read32(context, offset + 0xcu)};
}

static inline NVGa107FalconCapacity nvGa107FalconCapacity(NVU32 raw)
{
    if (!nvGa107BootRegisterReadable(raw)) return {raw, 0, 0};
    // nouveau nvkm_falcon_oneinit() in Linux v6.12, falcon/base.c:
    // HWCFG[8:0] is IMEM, HWCFG[17:9] is DMEM, both in 256-byte blocks.
    return {raw, nvFalconImemSizeBytes(raw), ((raw >> 9u) & 0x1ffu) * 256u};
}

// The callback must enforce the current BAR0 mapping bounds. A refusal must
// return all-ones. This observer has no write callback or reset operation.
static inline NVGa107BootFacts nvGa107ObserveBootFacts(
    NVU32 vendor, NVU32 device, NVVbiosRead32Fn read32, void *context)
{
    NVGa107BootFacts facts = {};
    if (!read32 || vendor != NV_GSP_GA107_PCI_VENDOR_ID ||
        device != NV_GSP_GA107_PCI_DEVICE_ID)
        return facts;
    facts.chipId0 = read32(context, NV_PMC_BOOT_0);
    facts.boot42 = read32(context, NV_PMC_BOOT_42);
    facts.pciVendorId = vendor;
    facts.pciDeviceId = device;
    facts.targetConfirmed = nvGspIsExactGa107Target(vendor, device, facts.chipId0, facts.boot42);
    if (!facts.targetConfirmed) return facts;

    facts.debugFuseRaw = read32(context, NV_GA107_GSP_DEBUG_DISABLE_REG);
    facts.debugFuseReadable = nvGa107BootRegisterReadable(facts.debugFuseRaw);
    facts.useDebugFwsec = facts.debugFuseReadable && (facts.debugFuseRaw & 1u) == 0;
    facts.gsp = nvGa107FalconCapacity(read32(context, nvGspFalconReg(NV_PFALCON_FALCON_HWCFG)));
    facts.gspHwcfg2 = read32(context, nvGspFalconReg(NV_PFALCON_FALCON_HWCFG2));
    facts.sec2 = nvGa107FalconCapacity(read32(context, nvSecFalconReg(NV_PFALCON_FALCON_HWCFG)));
    facts.bar0WidthRaw = read32(context, NV_GA107_BAR0_WIDTH_REG);
    return facts;
}

// The acquisition result must describe this image, with the lookup having
// used the observed debug fuse. Bounds are checked again before indexing it.
static inline NVGa107FwsecFuse nvGa107ObserveFwsecFuse(
    const NVGa107BootFacts &facts, const NVVbiosAcquireOutcome &capture,
    NVVbiosRead32Fn read32, void *context)
{
    NVGa107FwsecFuse fuse = {};
    if (!facts.targetConfirmed || !facts.debugFuseReadable || !read32 || !capture.image ||
        capture.selected >= capture.attemptCount || capture.selected >= 2u)
        return fuse;
    const NVVbiosAcquireResult &result = capture.attempts[capture.selected];
    const NVFwsecDesc &desc = result.fwsec;
    if (result.verdict != NV_VBIOS_ACQ_OK || !result.fwsecPresent ||
        desc.descVersion != NV_FWSEC_DESC_VERSION_V3 ||
        !nvFwsecAppIdWanted(desc.appId, facts.useDebugFwsec) ||
        !nvFwsecFits(capture.imageBytes, desc.descOffset, NV_FWSEC_DESC_V3_SIZE_44))
        return fuse;

    fuse.descriptorRead = true;
    fuse.ucodeId = nvFwsecRead8(capture.image, desc.descOffset + NV_FWSEC_DESC_V3_UCODE_ID_OFFSET);
    fuse.signatureVersions = nvFwsecRead16(capture.image, desc.descOffset + NV_FWSEC_DESC_V3_SIGNATURE_VERSIONS_OFFSET);
    if (fuse.ucodeId == 0 || fuse.ucodeId > NV_GA107_GSP_UCODE_FUSE_COUNT) return fuse;

    fuse.registerOffset = NV_GA107_GSP_UCODE_FUSE_BASE + 4u * (fuse.ucodeId - 1u);
    fuse.raw = read32(context, fuse.registerOffset);
    fuse.readable = nvGa107BootRegisterReadable(fuse.raw);
    if (fuse.readable) fuse.version = nvGspBooterFuseVersionFromMask(fuse.raw);
    return fuse;
}

static inline bool nvGa107FwsecSignatureVersionPresent(const NVGa107FwsecFuse &fuse)
{
    return fuse.readable && fuse.version < 16u &&
        (fuse.signatureVersions & (1u << fuse.version)) != 0;
}

#endif // NV_GA107_BOOT_FACTS_HPP
