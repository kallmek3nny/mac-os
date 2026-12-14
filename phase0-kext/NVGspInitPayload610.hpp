// SPDX-License-Identifier: MIT
// Normal, non-CC GA107 GSP-RM 610.57.04 x86_64 payloads. OpenRM's
// gsp_static_config.h defines GspSystemInfo; kernel_gsp.c:_kgspPrepareSystemInfo
// zero-initializes it. g_os_nvoc.h and registry.c define the registry wire data.
#ifndef NV_GSP_INIT_PAYLOAD_610_HPP
#define NV_GSP_INIT_PAYLOAD_610_HPP

#include "NVGspInitRpcPlan.hpp"
#include "NVGspFwsecFrts.hpp" // checked host-buffer overlap
#include "NVGa107PciIdentity.hpp"
#include "NVGa107BootFacts.hpp"

static constexpr NVU32 NV_GSP_SYSTEM_INFO_610_BYTES = 952;
static constexpr NVU32 NV_GSP_REGISTRY_610_HEADER_BYTES = 8;
static constexpr NVU32 NV_GSP_REGISTRY_610_ENTRY_BYTES = 16;

enum NVGspInitPayloadVerdict {
    NV_GSP_INIT_PAYLOAD_OK,
    NV_GSP_INIT_PAYLOAD_ARGUMENT,
    NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS,
    NV_GSP_INIT_PAYLOAD_REGISTRY_ENTRY,
    NV_GSP_INIT_PAYLOAD_SIZE,
    NV_GSP_INIT_PAYLOAD_ALIAS,
    NV_GSP_INIT_PAYLOAD_WIRE_MISMATCH
};

// This profile covers a bare-metal, muxless secondary GPU. The caller must
// establish these facts from the same PCI provider used by the boot owner.
// Optional ACPI display data, SR-IOV, shared notification surface, simulation
// and console reservations are absent in this profile. Zeroing those fields
// does not establish that a particular platform can boot with this profile.
struct NVGspSystemInfo610Facts {
    NVU32 pciId, pciSubsystem, pciClassRevision;
    NVU32 pciDomain, pciBus, pciDevice, pciFunction;
    NVGspRpcU64 bar0, bar0Bytes, bar1, bar3;
    NVGspRpcU64 maxUserVa, hostPageSize;
    NVGspRpcU64 sysTimerOffsetNs;
    NVU32 pcieLinkCapabilities;
    bool behindBridge, flrSupported, bar0Supports64Bit;
};

static inline void nvGspInitPutLe610(unsigned char *out, NVGspRpcU64 value, NVU32 bytes)
{
    for (NVU32 i = 0; i < bytes; ++i) out[i] = (unsigned char)(value >> (8u * i));
}

static inline NVGspInitPayloadVerdict nvGspBuildSystemInfo610(
    const NVGspSystemInfo610Facts &facts, unsigned char *out, NVU32 capacity)
{
    if (!out) return NV_GSP_INIT_PAYLOAD_ARGUMENT;
    if (capacity < NV_GSP_SYSTEM_INFO_610_BYTES) return NV_GSP_INIT_PAYLOAD_SIZE;
    if (!nvGa107PciIdentityEligible(facts.pciId & 0xffffu, facts.pciId >> 16,
                                     facts.pciClassRevision) ||
        !(facts.pciSubsystem & 0xffffu) || facts.pciSubsystem == 0xffffffffu ||
        facts.pciBus > 255u || facts.pciDevice > 31u || facts.pciFunction != 0u ||
        !facts.bar0 || !facts.bar1 || !facts.bar3 ||
        ((facts.bar0 | facts.bar1 | facts.bar3) & 0xfffu) ||
        facts.bar1 == facts.bar3 ||
        (facts.bar1 >= facts.bar0 && facts.bar1 - facts.bar0 < facts.bar0Bytes) ||
        (facts.bar3 >= facts.bar0 && facts.bar3 - facts.bar0 < facts.bar0Bytes) ||
        facts.bar0Bytes < 0x89000u || facts.bar0Bytes - 1ull > ~0ull - facts.bar0 ||
        !facts.maxUserVa || facts.hostPageSize != 4096u ||
        !nvGa107BootRegisterReadable(facts.pcieLinkCapabilities))
        return NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS;
    if (nvFwsecFrtsAliases(out, NV_GSP_SYSTEM_INFO_610_BYTES, &facts, sizeof(facts)))
        return NV_GSP_INIT_PAYLOAD_ALIAS;

    for (NVU32 i = 0; i < NV_GSP_SYSTEM_INFO_610_BYTES; ++i) out[i] = 0;
    // g_gpu_nvoc.h:gpuEncodeDomainBusDevice. The observed GPU is function 0.
    const NVGspRpcU64 dbd = ((NVGspRpcU64)facts.pciDomain << 32) |
        (facts.pciBus << 8) | facts.pciDevice;
    nvGspInitPutLe610(out +   0, facts.bar0, 8);
    nvGspInitPutLe610(out +   8, facts.bar1, 8);
    nvGspInitPutLe610(out +  16, facts.bar3, 8); // third memory resource, PCI BAR3
    nvGspInitPutLe610(out +  32, dbd, 8);
    nvGspInitPutLe610(out +  72, facts.maxUserVa, 8);
    // GA107 dispatches kbifGetPciConfigSpacePriMirror_GM107.
    nvGspInitPutLe610(out +  80, 0x88000, 4);
    nvGspInitPutLe610(out +  84, 0x1000, 4);
    nvGspInitPutLe610(out +  88, facts.pciId, 4);
    nvGspInitPutLe610(out +  92, facts.pciSubsystem, 4);
    nvGspInitPutLe610(out +  96, facts.pciClassRevision & 0xffu, 4);
    out[124] = facts.behindBridge;
    out[125] = facts.flrSupported;
    out[126] = facts.bar0Supports64Bit;
    nvGspInitPutLe610(out + 836, 4, 4); // OS_HYPERVISOR_UNKNOWN, no detected hypervisor
    nvGspInitPutLe610(out + 848, facts.sysTimerOffsetNs, 8);
    nvGspInitPutLe610(out + 900, facts.pcieLinkCapabilities, 4);
    nvGspInitPutLe610(out + 920, facts.hostPageSize, 8);
    return NV_GSP_INIT_PAYLOAD_OK;
}

// One provider's cold-boot observations. The owner holds the PCI provider
// while sampling the BAR extents, topology, PCIe capability and boot facts.
// Keep a missing upstream port distinct from a direct root-port connection.
struct NVGa107SystemInfo610Source {
    NVGa107BootFacts boot;
    NVGa107PcieCapabilities pcie;
    NVU32 pciId, pciSubsystem, pciClassRevision;
    NVU32 pciDomain, pciBus, pciDevice, pciFunction;
    NVGspRpcU64 bar0, bar0Bytes, bar1, bar1Bytes, bar3, bar3Bytes;
    NVGspRpcU64 maxUserVa, hostPageSize, sysTimerOffsetNs;
    bool topologyKnown, behindBridge;
};

static inline NVGspInitPayloadVerdict nvGa107BuildSystemInfo610(
    const NVGa107SystemInfo610Source &source, unsigned char *out, NVU32 capacity)
{
    if (!out) return NV_GSP_INIT_PAYLOAD_ARGUMENT;
    if (capacity < NV_GSP_SYSTEM_INFO_610_BYTES) return NV_GSP_INIT_PAYLOAD_SIZE;
    if (nvFwsecFrtsAliases(out, NV_GSP_SYSTEM_INFO_610_BYTES, &source, sizeof(source)))
        return NV_GSP_INIT_PAYLOAD_ALIAS;

    const auto &boot = source.boot;
    if (!boot.targetConfirmed ||
        !nvGspIsExactGa107Target(boot.pciVendorId, boot.pciDeviceId, boot.chipId0, boot.boot42) ||
        source.pciId != (boot.pciVendorId | (boot.pciDeviceId << 16)) ||
        !source.topologyKnown || !source.pcie.sampled ||
        !nvGa107BootRegisterReadable(source.pcie.device) ||
        !nvGa107BootRegisterReadable(boot.bar0WidthRaw))
        return NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS;

    // ga100/dev_nv_xve.h NV_XVE_DBG_CYA_0_BAR0_ADDR_WIDTH and PCI Express
    // Device Capabilities bit 28. Decode only after checking both reads.
    const bool wide = (boot.bar0WidthRaw & (1u << 19)) != 0;
    const bool flr = (source.pcie.device & (1u << 28)) != 0;
    const NVGspRpcU64 bases[] = {source.bar0, source.bar1, source.bar3};
    const NVGspRpcU64 sizes[] = {source.bar0Bytes, source.bar1Bytes, source.bar3Bytes};
    for (NVU32 i = 0; i < 3; ++i) {
        const NVGspRpcU64 limit = (i == 0 && !wide) ? 0xffffffffull : ~0ull;
        if (!bases[i] || !sizes[i] || ((bases[i] | sizes[i]) & 0xfffu) ||
            bases[i] > limit || sizes[i] - 1u > limit - bases[i])
            return NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS;
        for (NVU32 j = 0; j < i; ++j) {
            const bool overlap = bases[i] >= bases[j] ? bases[i] - bases[j] < sizes[j]
                                                      : bases[j] - bases[i] < sizes[i];
            if (overlap) return NV_GSP_INIT_PAYLOAD_SYSTEM_FACTS;
        }
    }
    const NVGspSystemInfo610Facts facts = {
        source.pciId, source.pciSubsystem, source.pciClassRevision,
        source.pciDomain, source.pciBus, source.pciDevice, source.pciFunction,
        source.bar0, source.bar0Bytes, source.bar1, source.bar3,
        source.maxUserVa, source.hostPageSize, source.sysTimerOffsetNs,
        source.pcie.link, source.behindBridge, flr, wide
    };
    return nvGspBuildSystemInfo610(facts, out, capacity);
}

enum NVGspRegistry610Type : unsigned char {
    NV_GSP_REGISTRY_610_DWORD = 1,
    NV_GSP_REGISTRY_610_BINARY = 2,
    NV_GSP_REGISTRY_610_STRING = 3
};

struct NVGspRegistry610Entry {
    const char *name;
    NVU32 nameBytes; // includes the terminating NUL
    NVGspRegistry610Type type;
    NVU32 dword;
    const unsigned char *data;
    NVU32 dataBytes; // only for binary/string, includes NUL for string
};

static inline bool nvGspRegistryString610(const char *s, NVU32 bytes)
{
    if (!bytes || s[bytes - 1u] != '\0') return false;
    for (NVU32 i = 0; i < bytes - 1u; ++i)
        if (s[i] == '\0') return false;
    return true;
}

// With out == nullptr and capacity == 0, return the required size. The owner
// supplies the registry policy. OpenRM returns NV_WARN_NOTHING_TO_DO for an
// empty table, which does not satisfy the normal boot path's NV_OK contract.
static inline NVGspInitPayloadVerdict nvGspBuildRegistry610(
    const NVGspRegistry610Entry *entries, NVU32 count, unsigned char *out,
    NVU32 capacity, NVU32 *written)
{
    if (!entries || !count || !written || (!out && capacity))
        return NV_GSP_INIT_PAYLOAD_ARGUMENT;
    if (count > (NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC - NV_GSP_REGISTRY_610_HEADER_BYTES) /
            NV_GSP_REGISTRY_610_ENTRY_BYTES)
        return NV_GSP_INIT_PAYLOAD_SIZE;

    const NVU32 entriesBytes = count * NV_GSP_REGISTRY_610_ENTRY_BYTES;
    NVU32 total = NV_GSP_REGISTRY_610_HEADER_BYTES + entriesBytes;
    if (nvFwsecFrtsAliases(written, sizeof(*written), entries, count * sizeof(*entries)))
        return NV_GSP_INIT_PAYLOAD_ALIAS;
    for (NVU32 i = 0; i < count; ++i) {
        const auto &entry = entries[i];
        if (!entry.name || entry.nameBytes < 2u) return NV_GSP_INIT_PAYLOAD_REGISTRY_ENTRY;
        const bool dword = entry.type == NV_GSP_REGISTRY_610_DWORD;
        const bool blob = entry.type == NV_GSP_REGISTRY_610_BINARY || entry.type == NV_GSP_REGISTRY_610_STRING;
        if ((!dword && !blob) || (dword && (entry.data || entry.dataBytes)) ||
            (blob && (!entry.data || !entry.dataBytes)))
            return NV_GSP_INIT_PAYLOAD_REGISTRY_ENTRY;
        if (entry.nameBytes > NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC - total ||
            entry.dataBytes > NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC - total - entry.nameBytes)
            return NV_GSP_INIT_PAYLOAD_SIZE;
        if (nvFwsecFrtsAliases(written, sizeof(*written), entry.name, entry.nameBytes) ||
            nvFwsecFrtsAliases(written, sizeof(*written), entry.data, entry.dataBytes))
            return NV_GSP_INIT_PAYLOAD_ALIAS;
        if (!nvGspRegistryString610(entry.name, entry.nameBytes) ||
            (entry.type == NV_GSP_REGISTRY_610_STRING &&
             !nvGspRegistryString610(reinterpret_cast<const char *>(entry.data), entry.dataBytes)))
            return NV_GSP_INIT_PAYLOAD_REGISTRY_ENTRY;
        total += entry.nameBytes + entry.dataBytes;
    }
    if (out && capacity < total) return NV_GSP_INIT_PAYLOAD_SIZE;
    const NVU32 outputBytes = out ? total : 0u;
    if (nvFwsecFrtsAliases(out, outputBytes, entries, count * sizeof(*entries)) ||
        nvFwsecFrtsAliases(out, outputBytes, written, sizeof(*written)))
        return NV_GSP_INIT_PAYLOAD_ALIAS;
    for (NVU32 i = 0; i < count; ++i) {
        const auto &entry = entries[i];
        if (nvFwsecFrtsAliases(out, outputBytes, entry.name, entry.nameBytes) ||
            nvFwsecFrtsAliases(out, outputBytes, entry.data, entry.dataBytes))
            return NV_GSP_INIT_PAYLOAD_ALIAS;
    }
    if (out) {
        nvGspInitPutLe610(out, total, 4);
        nvGspInitPutLe610(out + 4, count, 4);
        NVU32 cursor = NV_GSP_REGISTRY_610_HEADER_BYTES + entriesBytes;
        for (NVU32 i = 0; i < count; ++i) {
            const auto &entry = entries[i];
            unsigned char *wire = out + NV_GSP_REGISTRY_610_HEADER_BYTES + i * NV_GSP_REGISTRY_610_ENTRY_BYTES;
            nvGspInitPutLe610(wire, cursor, 4);
            nvGspInitPutLe610(wire + 4, entry.type, 4); // one-byte type and three padding bytes
            for (NVU32 j = 0; j < entry.nameBytes; ++j) out[cursor++] = (unsigned char)entry.name[j];
            const bool dword = entry.type == NV_GSP_REGISTRY_610_DWORD;
            nvGspInitPutLe610(wire + 8, dword ? entry.dword : cursor, 4);
            nvGspInitPutLe610(wire + 12, dword ? 4u : entry.dataBytes, 4);
            for (NVU32 j = 0; j < entry.dataBytes; ++j) out[cursor++] = entry.data[j];
        }
    }
    *written = total;
    return NV_GSP_INIT_PAYLOAD_OK;
}

// Validate canonical system-info and registry payloads produced by the builders.
// This checks every on-wire byte against the immutable, separately staged output.
// The owner must keep that output disjoint from the actual outgoing buffers.
struct NVGspInitPayload610Expected {
    const unsigned char *systemInfo;
    const unsigned char *registry;
    NVU32 registryBytes;
};

static inline NVGspInitPayloadVerdict nvGspValidateInitPayload610(
    const NVGspInitPayload610Expected &expected, NVU32 function,
    const unsigned char *data, NVU32 bytes)
{
    if (!data) return NV_GSP_INIT_PAYLOAD_ARGUMENT;
    const bool systemInfo = function == NV_GSP_INIT_RPC_FN_GSP_SET_SYSTEM_INFO;
    if (!systemInfo && function != NV_GSP_INIT_RPC_FN_SET_REGISTRY)
        return NV_GSP_INIT_PAYLOAD_ARGUMENT;
    const auto *reference = systemInfo ? expected.systemInfo : expected.registry;
    const NVU32 size = systemInfo ? NV_GSP_SYSTEM_INFO_610_BYTES : expected.registryBytes;
    if (!reference || size != bytes || size > NV_GSP_RPC_MAX_PARAM_BYTES_NO_CC ||
        (!systemInfo && size <= NV_GSP_REGISTRY_610_HEADER_BYTES))
        return NV_GSP_INIT_PAYLOAD_SIZE;
    if (nvFwsecFrtsAliases(reference, size, data, bytes)) return NV_GSP_INIT_PAYLOAD_ALIAS;
    for (NVU32 i = 0; i < bytes; ++i)
        if (data[i] != reference[i]) return NV_GSP_INIT_PAYLOAD_WIRE_MISMATCH;
    return NV_GSP_INIT_PAYLOAD_OK;
}

#endif // NV_GSP_INIT_PAYLOAD_610_HPP
