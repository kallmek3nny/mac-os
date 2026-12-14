// SPDX-License-Identifier: MIT
// Offline counterpart of NVVbiosCaptureService. Read the exact published bytes
// on stdin, reusing the driver's ROM walk and FWSEC descriptor checks.
#include <charconv>
#include <cstdio>
#include <cstring>
#include <vector>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
#include "NVGa107BootFacts.hpp"

static int refuse(const char *message)
{
    std::fprintf(stderr, "%s\n", message);
    return 1;
}

int main(int argc, char **argv)
{
    NVU32 words[5] = {};
    if (argc != 6)
        return refuse("Usage: ga107-vbios-check promOffset boot0 boot42 debugFuse fwsecFuse < image.rom");
    for (int i = 0; i < 5; ++i) {
        const char *arg = argv[i+1];
        const char *end = arg + std::strlen(arg);
        const auto parsed = std::from_chars(arg, end, words[i]);
        if (parsed.ec != std::errc() || parsed.ptr != end)
            return refuse("Expected unsigned decimal capture fields");
    }
    const auto [offset, boot0, boot42, debug, fuse] = words;
    if (!nvGspIsExactGa107Target(NV_GSP_GA107_PCI_VENDOR_ID, NV_GSP_GA107_PCI_DEVICE_ID,
                                 boot0, boot42))
        return refuse("BOOT registers do not confirm GA107");
    if (!nvGa107BootRegisterReadable(debug) || !nvGa107BootRegisterReadable(fuse))
        return refuse("Unreadable FWSEC fuse");
#ifdef _WIN32
    if (_setmode(_fileno(stdin), _O_BINARY) == -1) return refuse("Cannot open binary stdin");
#endif
    std::vector<unsigned char> rom(NV_VBIOS_MAX_BYTES + 1u);
    const auto bytes = std::fread(rom.data(), 1, rom.size(), stdin);
    if (std::ferror(stdin) || !bytes || bytes > NV_VBIOS_MAX_BYTES)
        return refuse("Invalid VBIOS length or read failure");
    const auto size = static_cast<NVU32>(bytes);
    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    policy.useDebugFwsec = (debug & 1u) == 0;
    NVVbiosAcquireResult result = {};
    const auto status = nvVbiosValidateImageAtOffset(rom.data(), size, &policy, offset, &result);
    if (status != NV_VBIOS_ACQ_OK) return refuse(nvVbiosAcquireVerdictName(status));
    if (result.chainBytes != size || result.imageBytes != size)
        return refuse("Unexpected bytes after the last ROM image");
    const auto pcir = nvFwsecRead16(rom.data(), NV_VBIOS_ROM_PCIR_PTR_OFFSET);
    if (!nvFwsecFits(result.baseRomBytes, pcir, NV_VBIOS_PCIR_READ_BYTES) ||
        nvFwsecRead16(rom.data(), pcir + 4) != NV_GSP_GA107_PCI_VENDOR_ID ||
        nvFwsecRead16(rom.data(), pcir + 6) != NV_GSP_GA107_PCI_DEVICE_ID)
        return refuse("Base ROM does not identify the GA107M PCI device");

    const auto &desc = result.fwsec;
    if (desc.descVersion != NV_FWSEC_DESC_VERSION_V3)
        return refuse("Normal GA107 boot requires a V3 FWSEC descriptor");
    const NVU32 id = nvFwsecRead8(rom.data(), desc.descOffset + NV_FWSEC_DESC_V3_UCODE_ID_OFFSET);
    if (!id || id > NV_GA107_GSP_UCODE_FUSE_COUNT) return refuse("Invalid FWSEC ucode ID");
    const NVU32 versions = nvFwsecRead16(rom.data(), desc.descOffset + NV_FWSEC_DESC_V3_SIGNATURE_VERSIONS_OFFSET);
    const NVU32 version = nvGspBooterFuseVersionFromMask(fuse);
    const NVFwsecFrtsInput input = {rom.data(), size, result.expansionRomOffset,
                                    policy.useDebugFwsec, version, nullptr};
    NVFwsecFrtsPlan plan = {};
    plan.descriptor = desc;
    auto verdict = nvFwsecFrtsLocateDmem(input, plan);
    if (verdict == NV_FWSEC_FRTS_OK) verdict = nvFwsecFrtsLocateCommand(input, plan);
    if (verdict != NV_FWSEC_FRTS_OK) return refuse(nvFwsecFrtsVerdictName(verdict));
    std::printf("{\"ImageFnv1a32\":%u,\"ImageByteSum8\":%u,\"ImageCount\":%u,"
                "\"ExpansionRomOffset\":%u,\"FwsecDescOffset\":%u,\"FwsecDescVersion\":%u,"
                "\"FwsecDescSize\":%u,\"FwsecAppId\":%u,\"FwsecUcodeId\":%u,"
                "\"FwsecSignatureVersions\":%u,\"FwsecFuseRegister\":%u,\"FwsecFuseVersion\":%u}\n",
                result.fnv1a32, result.byteSum8, result.imageCount, result.expansionRomOffset,
                desc.descOffset, desc.descVersion, desc.descSize, desc.appId, id, versions,
                NV_GA107_GSP_UCODE_FUSE_BASE + 4u * (id - 1u), version);
    return 0;
}
