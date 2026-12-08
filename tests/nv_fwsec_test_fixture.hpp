// SPDX-License-Identifier: MIT
// Shared synthetic V3 fixture: pattern bytes model the format, not trusted
// firmware. Both users call the real parser, command builder and execution plan.
#ifndef NV_FWSEC_TEST_FIXTURE_HPP
#define NV_FWSEC_TEST_FIXTURE_HPP
#include "NVGspFwsecFrtsExec.hpp"
#include "NVVbiosAcquire.hpp"
#include "NVGspBooterFuse.hpp"
#include <algorithm>
#include <vector>

namespace fwsec_test {
struct Fixture {
    std::vector<unsigned char> rom;
    std::vector<unsigned char> image;
    NVGspWprMetaV1 meta = {};
    NVFwsecFrtsExecPlan plan = {};
};
static inline void put16(unsigned char *p, NVU32 at, NVU32 value)
{
    p[at] = static_cast<unsigned char>(value & 255u);
    p[at + 1] = static_cast<unsigned char>((value >> 8) & 255u);
}
static inline void put32(unsigned char *p, NVU32 at, NVU32 value)
{
    put16(p, at, value & 65535u); put16(p, at + 2, value >> 16);
}

// Convert the rebase fixture below into a single checksummed PCI ROM
// without moving the FWSEC bytes or invalidating the prepared DMA image.
static inline void makeBaseRom(std::vector<unsigned char> &rom)
{
    const NVU32 pcir = 0x40;
    const NVU32 bytes = static_cast<NVU32>(rom.size());
    const NVU32 blocks = bytes / NV_VBIOS_IMAGE_BLOCK_BYTES;
    std::fill_n(rom.begin(), 0x80, static_cast<unsigned char>(0));
    put16(rom.data(), 0, NV_VBIOS_ROM_SIGNATURE);
    rom[2] = static_cast<unsigned char>(blocks);
    put16(rom.data(), NV_VBIOS_ROM_PCIR_PTR_OFFSET, pcir);
    put32(rom.data(), pcir, NV_VBIOS_PCIR_SIGNATURE);
    put16(rom.data(), pcir + 4, NV_GSP_GA107_PCI_VENDOR_ID);
    put16(rom.data(), pcir + 6, NV_GSP_GA107_PCI_DEVICE_ID);
    put16(rom.data(), pcir + NV_VBIOS_PCIR_LEN_OFFSET, 0x18);
    put16(rom.data(), pcir + NV_VBIOS_PCIR_IMAGE_LEN_OFFSET, blocks);
    rom[pcir + NV_VBIOS_PCIR_CODE_TYPE_OFFSET] = NV_VBIOS_CODE_TYPE_BASE;
    rom[pcir + NV_VBIOS_PCIR_LAST_IMAGE_OFFSET] = NV_VBIOS_LAST_IMAGE_BIT;
    put32(rom.data(), 0xb0, 0x100);
    put32(rom.data(), 0x106 + NV_FWSEC_TABLE_ENTRY_DESC_PTR_OFFSET, 0x200);
    rom.back() -= static_cast<unsigned char>(nvVbiosByteSum8(rom.data(), bytes));
}
template <typename Check> static Fixture make(Check check)
{
    Fixture f;
    f.rom.assign(0x1000, 0x5a);
    auto *b = f.rom.data();
    // kernel_gsp_fwsec.c:43-123,170-189. BIT data is file-relative;
    // table/descriptor pointers use expansion-ROM base 0x40.
    put16(b, 0x80, 0xb8ff); put32(b, 0x82, 0x00544942); put16(b, 0x86, 0x0100);
    b[0x88] = 12; b[0x89] = 6; b[0x8a] = 1; b[0x8b] = 0;
    unsigned sum = 0;
    for (unsigned i = 0x80; i < 0x8c; ++i) sum += b[i];
    b[0x8b] = static_cast<unsigned char>((0u - sum) & 255u);
    b[0x8c] = 0x70; b[0x8d] = 2; put16(b, 0x8e, 4); put16(b, 0x90, 0xb0);
    put32(b, 0xb0, 0xc0);
    b[0x100] = 1; b[0x101] = 6; b[0x102] = 6; b[0x103] = 1; b[0x104] = 3; b[0x105] = 44;
    b[0x106] = 0x85; b[0x107] = 7; put32(b, 0x108, 0x1c0);
    auto *d = b + 0x200;
    put32(d, 0, (428u << 16) | 0x301);
    put32(d, 4, 0x800); put32(d, 8, 0x300); put32(d, 12, 0x20);
    put32(d, 16, 0x200); put32(d, 20, 0x200); put32(d, 24, 0x10000);
    put32(d, 28, 0); put32(d, 32, 0x600);
    put16(d, 36, 0x1357); d[38] = 9; d[39] = 1; put16(d, 40, 1); put16(d, 42, 0);
    auto *data = b + 0x3ac + 0x200;
    data[0x20] = 1; data[0x21] = 4; data[0x22] = 8; data[0x23] = 2;
    put32(data, 0x24, 4); put32(data, 0x28, 0x80); put32(data, 0x2c, 0); put32(data, 0x30, 0);
    put16(data, 0x84, 3); put16(data, 0x86, 64); put32(data, 0x88, 0x180); put32(data, 0x8c, 48);
    f.meta.magic = NV_GSP_WPR_META_MAGIC; f.meta.revision = NV_GSP_WPR_META_REVISION;
    f.meta.frtsOffset = 0x123400000ull; f.meta.frtsSize = 0x100000;
    f.meta.gspFwWprStart = 0x20000; f.meta.gspFwWprEnd = 0x123500000ull; f.meta.fbSize = 0x124000000ull;
    NVFwsecFrtsInput in = {b, static_cast<NVU32>(f.rom.size()), 0x40, false, 0, &f.meta};
    NVFwsecFrtsPlan prepared = {};
    f.image.assign(b + 0x3ac, b + 0xbac);
    check("production FWSEC command preparation", nvFwsecFrtsBuildDmem(&in, f.image.data() + 0x200, 0x600, &prepared) == NV_FWSEC_FRTS_OK);
    NVFwsecFrtsExecInput runtime = {};
    runtime.normalBoot = runtime.bareMetalSilicon = runtime.gspClient = runtime.riscvEnabledBeforePrepare = true;
    runtime.coherentSysmem = runtime.contiguousGpuMapping = true;
    runtime.chipId0 = 0x177000a1; runtime.imageDmaAddress = 0x123456780000ull; runtime.imageDmaBytes = 0x800;
    runtime.imemCapacityBytes = runtime.dmemCapacityBytes = 0x10000; runtime.waitTimeoutUs = 1000;
    check("production FWSEC indexed plan", nvFwsecFrtsPlanExecution(&in, f.image.data(),
        static_cast<NVU32>(f.image.size()), &runtime, &f.plan) == NV_FWSEC_EXEC_OK);
    return f;
}
} // namespace fwsec_test
#endif
