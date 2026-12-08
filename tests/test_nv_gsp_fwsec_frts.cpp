// SPDX-License-Identifier: MIT
// Synthetic format fixtures, not firmware or evidence of a GPU boot.
// Source shorthand F/V/T is defined in NVGspFwsecFrts.hpp. The fixture lays out
// the real packed BIT descriptors (V:148-189), mapped application interface
// (F:64-99), and signature array (V:980-994), independently of builder offsets.

#include <cstddef>
#include <cstdio>
#include <cstring>
#include <vector>

#include "../phase0-kext/NVGspFwsecFrts.hpp"
#include "../phase0-kext/NVGspFwsecFrtsExec.hpp"

static int gChecks = 0;
static int gFailures = 0;

static void checkBool(const char *label, bool value)
{
    ++gChecks;
    if (!value) {
        ++gFailures;
        std::printf("FAIL: %s\n", label);
    }
}

static void checkValue(const char *label, NVGspWprU64 got, NVGspWprU64 expected)
{
    ++gChecks;
    if (got != expected) {
        ++gFailures;
        std::printf("FAIL: %s: got 0x%llx, expected 0x%llx\n", label, got, expected);
    }
}

static void checkVerdict(const char *label, NVFwsecFrtsVerdict got, NVFwsecFrtsVerdict expected)
{
    ++gChecks;
    if (got != expected) {
        ++gFailures;
        std::printf("FAIL: %s: got %s, expected %s\n", label,
                    nvFwsecFrtsVerdictName(got), nvFwsecFrtsVerdictName(expected));
    }
}

static void checkBytes(const char *label, const void *got, const void *expected, size_t bytes)
{
    ++gChecks;
    const unsigned char *a = static_cast<const unsigned char *>(got);
    const unsigned char *b = static_cast<const unsigned char *>(expected);
    for (size_t i = 0; i < bytes; ++i) {
        if (a[i] == b[i]) continue;
        ++gFailures;
        std::printf("FAIL: %s at byte %zu: %02x != %02x\n", label, i, a[i], b[i]);
        return;
    }
}

static void put16(unsigned char *p, NVU32 off, NVU32 value)
{
    p[off] = static_cast<unsigned char>(value & 255u);
    p[off + 1] = static_cast<unsigned char>((value >> 8) & 255u);
}

static void put32(unsigned char *p, NVU32 off, NVU32 value)
{
    put16(p, off, value & 65535u);
    put16(p, off + 2, value >> 16);
}

// F:104-131 on the x64 ABI. These structs are an independent layout witness;
// the production builder never casts a byte buffer to one of them.
struct ReadVbiosAbi {
    unsigned int version, size;
    unsigned long long gfwImageOffset;
    unsigned int gfwImageSize, flags;
};
struct FrtsRegionAbi {
    unsigned int version, size, offset4K, size4K, media;
};
struct FrtsCommandAbi {
    ReadVbiosAbi read;
    FrtsRegionAbi region;
};
struct MapperAbi {
    unsigned int signature;
    unsigned short version, size;
    unsigned int cmdInOffset, cmdInSize, cmdOutOffset, cmdOutSize;
    unsigned int imageOffset, imageSize, printfHeader, timestamp, ucodeSignature;
    unsigned int initCmd, feature, mask0, mask1, multiTarget;
};

// F:311-331 for the explicitly synthetic byte offset 0x123400000 (> 4 GiB).
// The final four zeros are our deterministic-padding policy, not an upstream
// field. Each multibyte value here is a literal independent of the encoder.
static const unsigned char kGoldenCommand[48] = {
    0x01,0x00,0x00,0x00, 0x18,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00, 0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00, 0x02,0x00,0x00,0x00,
    0x01,0x00,0x00,0x00, 0x14,0x00,0x00,0x00,
    0x00,0x34,0x12,0x00, 0x00,0x01,0x00,0x00,
    0x02,0x00,0x00,0x00, 0x00,0x00,0x00,0x00
};

static NVGspWprMetaV1 metadata(NVGspWprU64 offset = 0x123400000ull)
{
    NVGspWprMetaV1 m = {};
    m.magic = NV_GSP_WPR_META_MAGIC;
    m.revision = NV_GSP_WPR_META_REVISION;
    m.frtsOffset = offset;
    m.frtsSize = 0x100000;
    m.gspFwWprStart = 0x20000;
    m.gspFwWprEnd = offset + 0x100000;
    m.fbSize = m.gspFwWprEnd + 0x200000;
    return m;
}

struct Fixture {
    std::vector<unsigned char> rom;
    NVGspWprMetaV1 meta = metadata();
    NVU32 desc = 0x200;
    NVU32 image = 0;
    NVU32 data = 0;
    NVU32 dataBytes = 0;
    NVU32 load = 0;
    NVU32 fuse = 2;

    NVFwsecFrtsInput input() const
    {
        return {rom.data(), static_cast<NVU32>(rom.size()), 0x40, false, fuse, &meta};
    }
    unsigned char *dmem(NVU32 logical)
    {
        return rom.data() + data + logical - load;
    }
};

static void makeBit(Fixture &f, NVU32 version, NVU32 descBytes)
{
    // BIT token DataPtr is FILE-relative. Table/descriptor pointers are
    // expansion-ROM-relative, with a nonzero 0x40 container prefix.
    unsigned char *b = f.rom.data();
    put16(b, 0x80, 0xb8ff);
    put32(b, 0x82, 0x00544942);
    put16(b, 0x86, 0x0100);
    b[0x88] = 12; b[0x89] = 6; b[0x8a] = 1; b[0x8b] = 0;
    NVU32 sum = 0;
    for (NVU32 i = 0x80; i < 0x8c; ++i) sum += b[i];
    b[0x8b] = static_cast<unsigned char>((0u - sum) & 255u);
    b[0x8c] = 0x70; b[0x8d] = 2;
    put16(b, 0x8e, 4); put16(b, 0x90, 0xb0);
    put32(b, 0xb0, 0x100 - 0x40);
    b[0x100] = 1; b[0x101] = 6; b[0x102] = 6; b[0x103] = 1;
    b[0x104] = static_cast<unsigned char>(version); b[0x105] = 0;
    b[0x106] = 0x85; b[0x107] = 7;
    put32(b, 0x108, f.desc - 0x40);
    put32(b, f.desc, (descBytes << 16) | (version << 8) | 1);
}

static void makeInterface(Fixture &f)
{
    for (NVU32 i = 0; i < f.dataBytes; ++i)
        f.rom[f.data + i] = static_cast<unsigned char>((i * 29 + 0x7b) & 255u);
    unsigned char *h = f.dmem(0x20);
    h[0] = 1; h[1] = 4; h[2] = 8; h[3] = 2;
    put32(h, 4, 4); put32(h, 8, 0x80);
    put32(h, 12, 0x11223344); put32(h, 16, 0);
    unsigned char *m = f.dmem(0x80);
    put32(m, 0, 0xdec0de01); // opaque, no magic asserted by F
    put16(m, 4, 3); put16(m, 6, 64);
    put32(m, 8, 0x180); put32(m, 12, 0x60);
    put32(m, 16, 0xffffffff); put32(m, 20, 0xffffffff); // unused command OUT
    put32(m, 24, 0xffffffff); put32(m, 28, 0xffffffff); // unused image buffer
    put32(m, 44, 0x87654321);
    put32(m, 52, 0); put32(m, 56, 0); // masks not interpreted by F
}

static Fixture v3()
{
    Fixture f;
    f.rom.assign(0x1000, 0xa5);
    const NVU32 descriptorBytes = 44 + 3 * 384;
    makeBit(f, 3, descriptorBytes);
    unsigned char *d = f.rom.data() + f.desc;
    put32(d, 4, 0x700); put32(d, 8, 0x300); put32(d, 12, 0x20);
    put32(d, 16, 0); put32(d, 20, 0x100); put32(d, 24, 0x10000);
    put32(d, 28, 0); put32(d, 32, 0x600);
    put16(d, 36, 0x1234); d[38] = 7; d[39] = 3;
    put16(d, 40, 0x25); put16(d, 42, 0); // sparse versions 0, 2, 5
    for (NVU32 rank = 0; rank < 3; ++rank)
        for (NVU32 i = 0; i < 384; ++i)
            d[44 + rank * 384 + i] = static_cast<unsigned char>((rank * 71 + i * 13 + 0x23) & 255u);
    f.image = f.desc + descriptorBytes;
    f.data = f.image + 0x100;
    f.dataBytes = 0x600;
    makeInterface(f);
    return f;
}

static Fixture v2(NVU32 load = 0)
{
    Fixture f;
    f.rom.assign(0x1000, 0xa5);
    // Declared stride is deliberately longer than the packed V2 descriptor.
    makeBit(f, 2, 76);
    unsigned char *d = f.rom.data() + f.desc;
    for (NVU32 off = 4; off < 60; off += 4) put32(d, off, 0);
    put32(d, 4, 0x780); put32(d, 8, 0x780); put32(d, 12, 0x30);
    put32(d, 16, 0x20); put32(d, 24, 0x100);
    put32(d, 28, 0x10000); put32(d, 32, 0x10000); put32(d, 36, 0x80);
    put32(d, 40, 0x180); put32(d, 44, load); put32(d, 48, 0x600 - load);
    f.image = f.desc + 76;
    f.data = f.image + 0x180; // NOT image + IMEMLoadSize in V2
    f.dataBytes = 0x600 - load;
    f.load = load;
    f.fuse = 0xffffffff; // no fuse/signature operation on the loader branch
    makeInterface(f);
    return f;
}

static void checkRefusal(const char *label, const Fixture &f, NVFwsecFrtsVerdict expected)
{
    NVFwsecFrtsInput in = f.input();
    NVFwsecFrtsPlan out;
    std::memset(&out, 0x97, sizeof(out));
    unsigned char before[sizeof(out)];
    std::memcpy(before, &out, sizeof(out));
    const std::vector<unsigned char> source = f.rom;
    unsigned char metaBefore[sizeof(f.meta)];
    std::memcpy(metaBefore, &f.meta, sizeof(f.meta));
    std::vector<unsigned char> dest(0x1000, 0x6d), destBefore = dest;

    checkVerdict(label, nvFwsecFrtsPlan(&in, &out), expected);
    checkBytes("refused plan untouched", &out, before, sizeof(out));
    checkVerdict(label, nvFwsecFrtsBuildDmem(&in, dest.data(), static_cast<NVU32>(dest.size()), &out), expected);
    checkBytes("refused builder plan untouched", &out, before, sizeof(out));
    checkBytes("refused DMEM entirely untouched", dest.data(), destBefore.data(), dest.size());
    checkBytes("refused source untouched", f.rom.data(), source.data(), source.size());
    checkBytes("refused WPR metadata untouched", &f.meta, metaBefore, sizeof(f.meta));
}

static void testAbiAndGolden()
{
    checkValue("READ_VBIOS ABI size", sizeof(ReadVbiosAbi), 24);
    checkValue("READ_VBIOS ABI address", offsetof(ReadVbiosAbi, gfwImageOffset), 8);
    checkValue("READ_VBIOS ABI flags", offsetof(ReadVbiosAbi, flags), 20);
    checkValue("FRTS region ABI size", sizeof(FrtsRegionAbi), 20);
    checkValue("command ABI size incl tail padding", sizeof(FrtsCommandAbi), 48);
    checkValue("command region begins after read descriptor", offsetof(FrtsCommandAbi, region), 24);
    checkValue("mapper ABI size", sizeof(MapperAbi), 64);
    checkValue("mapper cmd_in offset field", offsetof(MapperAbi, cmdInOffset), 8);
    checkValue("mapper init_cmd field", offsetof(MapperAbi, initCmd), 44);
    FrtsCommandAbi native;
    std::memset(&native, 0, sizeof(native)); // explicit padding policy
    native.read.version = 1; native.read.size = sizeof(ReadVbiosAbi); native.read.flags = 2;
    native.region.version = 1; native.region.size = sizeof(FrtsRegionAbi);
    native.region.offset4K = 0x123400; native.region.size4K = 0x100; native.region.media = 2;
    checkBytes("literal golden agrees with independently laid out source ABI", &native, kGoldenCommand, 48);

    Fixture f = v3();
    NVFwsecFrtsInput in = f.input();
    const std::vector<unsigned char> source = f.rom;
    NVFwsecFrtsPlan p = {};
    std::vector<unsigned char> dest(0x620, 0x6d), expected = dest;
    // Canary prefix, untouched extra capacity, preserved unrelated DMEM bytes.
    std::memcpy(expected.data() + 8, f.rom.data() + f.data, 0x600);
    std::memcpy(expected.data() + 8 + 0x180, kGoldenCommand, 48);
    put32(expected.data() + 8, 0xac, 0x15);
    std::memcpy(expected.data() + 8 + 0x300, f.rom.data() + f.desc + 44 + 384, 384);
    checkVerdict("V3 build", nvFwsecFrtsBuildDmem(&in, dest.data() + 8, 0x618, &p), NV_FWSEC_FRTS_OK);
    checkBytes("all golden DMEM bytes and canaries", dest.data(), expected.data(), dest.size());
    checkBytes("all 48 command bytes", p.command, kGoldenCommand, 48);
    checkBytes("successful source remains immutable", f.rom.data(), source.data(), source.size());
    checkValue("nonzero expansion base applied exactly once", p.descriptor.descOffset, 0x200);
    checkValue("V3 signature-inclusive descriptor stride", p.dmemSourceOffset, 0x7ac);
    checkValue("V3 direct DMEM slice", p.dmemLoadOffset, 0);
    checkValue("V3 DMEM length", p.mappedDmemBytes, 0x600);
    checkValue("command destination from mapper", p.commandOffset, 0x180);
    checkValue("init cmd destination", p.initCommandOffset, 0xac);
    checkValue("sparse fuse bit 2 has signature rank 1", p.signatureSourceOffset, 0x3ac);
    checkValue("RSA3K signature bytes", p.signatureBytes, 384);
    NVFwsecFrtsPlan repeat = {};
    checkVerdict("repeat is deterministic", nvFwsecFrtsPlan(&in, &repeat), NV_FWSEC_FRTS_OK);
    checkBytes("plan and build use identical preparation", &repeat, &p, sizeof(p));
}

static void testV2Mapping()
{
    struct Mapping { NVU32 base, bytes; };
    const Mapping cases[] = {{0, 0x600}, {0, 0x5f0}, {16, 0x5f0}};
    for (const Mapping &mapping : cases) {
        const NVU32 base = mapping.base;
        Fixture f = v2(base);
        f.dataBytes = mapping.bytes;
        put32(f.rom.data(), f.desc + 48, f.dataBytes);
        NVFwsecFrtsInput in = f.input();
        NVFwsecFrtsPlan p = {};
        std::vector<unsigned char> dest(0x610, 0x6d), expected = dest;
        std::memset(expected.data(), 0, 0x600);
        std::memcpy(expected.data() + base, f.rom.data() + f.data, f.dataBytes);
        std::memcpy(expected.data() + 0x180, kGoldenCommand, 48);
        put32(expected.data(), 0xac, 0x15);
        checkVerdict("V2 loader build", nvFwsecFrtsBuildDmem(&in, dest.data(), 0x610, &p), NV_FWSEC_FRTS_OK);
        checkBytes("V2 mapping incl zero prefix and allocation padding", dest.data(), expected.data(), dest.size());
        checkValue("V2 uses declared descriptor stride and explicit DMEMOffset", p.dmemSourceOffset, 0x3cc);
        checkValue("V2 DMEMPhysBase preserved", p.dmemLoadOffset, base);
        checkValue("V2 allocation rounded independently of DMEMLoadSize", p.mappedDmemBytes, 0x600);
        checkValue("V2 has no HS signature patch", p.signatureBytes, 0);
        checkBytes("V2 same command ABI", p.command, kGoldenCommand, 48);
    }
}

static void testImageBounds()
{
    struct Change { const char *name; NVU32 off, value; NVFwsecFrtsVerdict result; };
    const Change v3Changes[] = {
        {"unsupported descriptor v4", 0, (1196u << 16) | 0x401, NV_FWSEC_FRTS_ERR_VBIOS},
        {"descriptor version unavailable", 0, (1196u << 16) | 0x300, NV_FWSEC_FRTS_ERR_VBIOS},
        {"descriptor stride outside ROM", 0, (65535u << 16) | 0x301, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"zero stored image", 4, 0, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"stored-size round-up overflow", 4, 0xffffffff, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"code consumes entire image", 20, 0x700, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"code outside image", 20, 0xffffffff, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"zero DMEM", 32, 0, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"DMEM exceeds remaining image by one", 32, 0x601, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"DMEM addition would wrap", 32, 0xffffffff, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"signature destination exceeds DMEM by one", 8, 0x481, NV_FWSEC_FRTS_ERR_SIGNATURE_RANGE},
        {"signature destination wraps", 8, 0xffffffff, NV_FWSEC_FRTS_ERR_SIGNATURE_RANGE},
        {"signature array absent", 0, (44u << 16) | 0x301, NV_FWSEC_FRTS_ERR_SIGNATURE_RANGE},
        {"selected signature one byte short", 0, (811u << 16) | 0x301, NV_FWSEC_FRTS_ERR_SIGNATURE_RANGE}
    };
    for (const Change &c : v3Changes) {
        Fixture f = v3(); put32(f.rom.data(), f.desc + c.off, c.value);
        checkRefusal(c.name, f, c.result);
    }
    Fixture truncated = v3(); put32(truncated.rom.data(), truncated.desc + 4, 0x6ff);
    truncated.rom.resize(truncated.image + 0x700 - 1);
    checkRefusal("last aligned image byte missing", truncated, NV_FWSEC_FRTS_ERR_IMAGE_RANGE);
    Fixture onlyPacked = v3(); onlyPacked.rom.resize(onlyPacked.desc + 44);
    checkRefusal("lookup success is not image containment", onlyPacked, NV_FWSEC_FRTS_ERR_IMAGE_RANGE);
    Fixture missingTable = v3(); put32(missingTable.rom.data(), 0xb0, 0x077f77);
    NVFwsecDesc lookup = {};
    NVFwsecFrtsInput absent = missingTable.input();
    checkValue("truncated-dump-shaped pointer gives TABLE_OUTSIDE",
               nvFwsecLookup(absent.vbios, absent.vbiosBytes, absent.expansionRomOffset, false, &lookup),
               NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkRefusal("off-file falcon table cannot supply FWSEC", missingTable, NV_FWSEC_FRTS_ERR_VBIOS);

    const Change v2Changes[] = {
        {"V2 code round-up overflow", 24, 0xffffffff, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"V2 code physical base beyond allocation", 20, 1, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"V2 DMEM source addition overflow", 40, 0xffffffff, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"V2 DMEM source at EOF", 40, 0xdb4, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"V2 DMEM physical base beyond allocation", 44, 1, NV_FWSEC_FRTS_ERR_IMAGE_RANGE},
        {"V2 data round-up overflow", 48, 0xffffffff, NV_FWSEC_FRTS_ERR_IMAGE_RANGE}
    };
    for (const Change &c : v2Changes) {
        Fixture f = v2(); put32(f.rom.data(), f.desc + c.off, c.value);
        checkRefusal(c.name, f, c.result);
    }
}

static void testInterfaceRefusals()
{
    struct Change { const char *name; NVU32 off, bytes, value; NVFwsecFrtsVerdict result; };
    const Change changes[] = {
        {"interface version", 0x20, 1, 2, NV_FWSEC_FRTS_ERR_INTERFACE_VERSION},
        {"interface header stride", 0x21, 1, 5, NV_FWSEC_FRTS_ERR_INTERFACE_VERSION},
        {"interface entry stride", 0x22, 1, 9, NV_FWSEC_FRTS_ERR_INTERFACE_VERSION},
        {"no entries", 0x23, 1, 0, NV_FWSEC_FRTS_ERR_INTERFACE_ENTRIES},
        {"one entry is refused by RM", 0x23, 1, 1, NV_FWSEC_FRTS_ERR_INTERFACE_ENTRIES},
        {"all declared entries must fit", 0x23, 1, 255, NV_FWSEC_FRTS_ERR_INTERFACE_RANGE},
        {"mapper ID absent", 0x24, 4, 9, NV_FWSEC_FRTS_ERR_MAPPER_MISSING},
        {"mapper at EOF", 0x28, 4, 0x600, NV_FWSEC_FRTS_ERR_MAPPER_RANGE},
        {"mapper short by one", 0x28, 4, 0x5c1, NV_FWSEC_FRTS_ERR_MAPPER_RANGE},
        {"mapper offset overflow", 0x28, 4, 0xffffffff, NV_FWSEC_FRTS_ERR_MAPPER_RANGE},
        {"mapper version", 0x84, 2, 4, NV_FWSEC_FRTS_ERR_MAPPER_VERSION},
        {"mapper declared size short", 0x86, 2, 63, NV_FWSEC_FRTS_ERR_MAPPER_VERSION},
        {"mapper declared extent outside DMEM", 0x86, 2, 65535, NV_FWSEC_FRTS_ERR_MAPPER_RANGE},
        {"command capacity zero", 0x8c, 4, 0, NV_FWSEC_FRTS_ERR_COMMAND_SIZE},
        {"command capacity short by one incl ABI padding", 0x8c, 4, 47, NV_FWSEC_FRTS_ERR_COMMAND_SIZE},
        {"command destination at EOF", 0x88, 4, 0x600, NV_FWSEC_FRTS_ERR_COMMAND_RANGE},
        {"command destination overflow", 0x88, 4, 0xfffffff0, NV_FWSEC_FRTS_ERR_COMMAND_RANGE},
        {"command capacity overflow", 0x8c, 4, 0xffffffff, NV_FWSEC_FRTS_ERR_COMMAND_RANGE},
        {"command aliases interface table", 0x88, 4, 0x20, NV_FWSEC_FRTS_ERR_PATCH_OVERLAP},
        {"command aliases mapper", 0x88, 4, 0x90, NV_FWSEC_FRTS_ERR_PATCH_OVERLAP}
    };
    for (const Change &c : changes) {
        Fixture f = v3();
        if (c.bytes == 1) *f.dmem(c.off) = static_cast<unsigned char>(c.value);
        else if (c.bytes == 2) put16(f.dmem(c.off), 0, c.value);
        else put32(f.dmem(c.off), 0, c.value);
        checkRefusal(c.name, f, c.result);
    }
    for (NVU32 off : {0x5fdu, 0xffffffffu}) {
        Fixture f = v3(); put32(f.rom.data(), f.desc + 12, off);
        checkRefusal("interface header truncated/overflow", f, NV_FWSEC_FRTS_ERR_INTERFACE_RANGE);
    }
    for (NVU32 off : {0x20u, 0x80u, 0x180u}) {
        Fixture f = v3(); put32(f.rom.data(), f.desc + 8, off);
        checkRefusal("signature aliases a command/control span", f, NV_FWSEC_FRTS_ERR_PATCH_OVERLAP);
    }
    Fixture capacity = v3(); put32(capacity.dmem(0x88), 0, 0x5d0);
    checkRefusal("write fits but advertised capacity does not", capacity, NV_FWSEC_FRTS_ERR_COMMAND_RANGE);
    Fixture overlap = v3();
    std::memmove(overlap.dmem(0x2c), overlap.dmem(0x80), 64);
    put32(overlap.dmem(0x28), 0, 0x2c);
    checkRefusal("mapper aliases interface entries", overlap, NV_FWSEC_FRTS_ERR_PATCH_OVERLAP);
    Fixture shortTable = v3();
    std::memcpy(shortTable.dmem(0x5f4), shortTable.dmem(0x20), 12);
    put32(shortTable.rom.data(), shortTable.desc + 12, 0x5f4);
    checkRefusal("last interface entry truncated after valid mapper", shortTable, NV_FWSEC_FRTS_ERR_INTERFACE_RANGE);
}

static void testBoundarySuccessesAndSelection()
{
    for (NVU32 fuse : {0u, 2u, 5u, 15u}) {
        Fixture f = v3(); f.fuse = fuse;
        if (fuse == 15) put16(f.rom.data(), f.desc + 40, 0x8000);
        NVFwsecFrtsInput in = f.input(); NVFwsecFrtsPlan p = {};
        checkVerdict("supported sparse fuse version", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
        const NVU32 rank = fuse == 2 ? 1 : (fuse == 5 ? 2 : 0);
        checkValue("signature rank, not fuse bit number", p.signatureSourceOffset, f.desc + 44 + rank * 384);
    }
    for (NVU32 fuse : {1u, 16u, 31u, 32u, 0xffffffffu}) {
        Fixture f = v3(); f.fuse = fuse;
        checkRefusal("unsupported/unsafe fuse shift", f, NV_FWSEC_FRTS_ERR_FUSE_VERSION);
    }
    Fixture mask = v3(); put16(mask.rom.data(), mask.desc + 40, 0);
    checkRefusal("empty VBIOS version mask", mask, NV_FWSEC_FRTS_ERR_FUSE_VERSION);
    Fixture countIgnored = v3(); countIgnored.rom[countIgnored.desc + 39] = 0;
    NVFwsecFrtsInput in = countIgnored.input(); NVFwsecFrtsPlan p = {};
    checkVerdict("source selection uses mask and bytes, not SignatureCount", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);

    Fixture f = v3();
    put32(f.dmem(0x30), 0, 0xffffffff); // non-mapper final entry offset is irrelevant
    in = f.input();
    checkVerdict("command bound does not use last entry's offset", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    put32(f.dmem(0x88), 0, 0x5d0); put32(f.dmem(0x8c), 0, 48);
    checkVerdict("command exactly at DMEM end", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    put32(f.dmem(0x88), 0, 0x5d1);
    checkRefusal("command end one byte outside", f, NV_FWSEC_FRTS_ERR_COMMAND_RANGE);

    f = v3(); std::memcpy(f.dmem(0x5c0), f.dmem(0x80), 64);
    put32(f.dmem(0x28), 0, 0x5c0); in = f.input();
    checkVerdict("mapper exactly at DMEM end", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    checkValue("relocated mapper init offset", p.initCommandOffset, 0x5ec);
    f = v3(); put32(f.rom.data(), f.desc + 8, 0x480); in = f.input();
    checkVerdict("signature exactly at DMEM end", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    f = v3(); put16(f.dmem(0x86), 0, 80); in = f.input();
    checkVerdict("v3 mapper with bounded extension", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    f = v3(); put32(f.rom.data(), f.desc + 4, 0x6ff); in = f.input();
    checkVerdict("V3 copies the source-backed 256-byte rounded extent", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    put32(f.rom.data(), f.desc + 28, 0x80);
    checkVerdict("V3 DMEMPhysBase is not a mapped-image offset", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    checkValue("only V2 mapping adds a zero prefix", p.dmemLoadOffset, 0);

    // F:195-231 walks all entries and retains the last matching mapper.
    f = v3(); std::memcpy(f.dmem(0x100), f.dmem(0x80), 64);
    put32(f.dmem(0x108), 0, 0x200);
    put32(f.dmem(0x2c), 0, 4); put32(f.dmem(0x30), 0, 0x100); in = f.input();
    checkVerdict("duplicate mappers follow source last-wins rule", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    checkValue("last mapper selected", p.mapperOffset, 0x100);
    checkValue("last mapper command selected", p.commandOffset, 0x200);
    put32(f.dmem(0x28), 0, 0xffffffff);
    checkRefusal("earlier mapper must fit even if a later one is good", f, NV_FWSEC_FRTS_ERR_MAPPER_RANGE);

    // No arbitrary word-alignment restriction on byte-parsed ROM/DMEM data.
    f = v3(); std::memmove(f.dmem(0x21), f.dmem(0x20), 20);
    put32(f.rom.data(), f.desc + 12, 0x21); in = f.input();
    checkVerdict("unaligned interface bytes are read safely", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    f = v3(); std::memcpy(f.dmem(0x100), f.dmem(0x20), 20);
    put32(f.rom.data(), f.desc + 12, 0x100); put32(f.dmem(0x88), 0, 0); in = f.input();
    checkVerdict("zero DMEM command offset is legal when disjoint", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    checkValue("zero offset not treated as missing", p.commandOffset, 0);
}

static void testMetadata()
{
    Fixture f = v3();
    f.meta.magic ^= 1; checkRefusal("metadata magic", f, NV_FWSEC_FRTS_ERR_METADATA);
    f.meta = metadata(); f.meta.revision = 2; checkRefusal("metadata revision", f, NV_FWSEC_FRTS_ERR_METADATA);
    for (NVGspWprU64 size : {0ull, 0x200000ull}) {
        f.meta = metadata(); f.meta.frtsSize = size;
        checkRefusal("normal GA107 FRTS is exactly 1MiB", f, NV_FWSEC_FRTS_ERR_FRTS_SIZE);
    }
    for (NVGspWprU64 off : {0ull, 0x123400001ull, 0x100000000000ull, 0xfffffffffffff000ull}) {
        f.meta = metadata(); f.meta.frtsOffset = off;
        checkRefusal("zero/misaligned/lossy offset refused", f, NV_FWSEC_FRTS_ERR_FRTS_OFFSET);
    }
    f.meta = metadata(); f.meta.fbSize = 0;
    checkRefusal("framebuffer absent", f, NV_FWSEC_FRTS_ERR_FRTS_RANGE);
    f.meta = metadata(); f.meta.fbSize = f.meta.frtsOffset - 1;
    checkRefusal("offset outside framebuffer", f, NV_FWSEC_FRTS_ERR_FRTS_RANGE);
    f.meta = metadata(); f.meta.fbSize = f.meta.gspFwWprEnd - 1;
    checkRefusal("FRTS end one byte outside framebuffer", f, NV_FWSEC_FRTS_ERR_FRTS_RANGE);
    f.meta = metadata(); f.meta.gspFwWprEnd -= 0x20000;
    checkRefusal("metadata FRTS/end relation", f, NV_FWSEC_FRTS_ERR_FRTS_RANGE);
    f.meta = metadata(0x123401000ull);
    checkRefusal("4K aligned but not WPR aligned", f, NV_FWSEC_FRTS_ERR_FRTS_RANGE);
    f.meta = metadata(); f.meta.gspFwWprEnd = 0;
    checkRefusal("metadata end subtraction cannot wrap", f, NV_FWSEC_FRTS_ERR_FRTS_RANGE);
    for (NVGspWprU64 start : {0ull, 0x123400000ull, 0x20001ull}) {
        f.meta = metadata(); f.meta.gspFwWprStart = start;
        checkRefusal("invalid containing WPR interval", f, NV_FWSEC_FRTS_ERR_FRTS_RANGE);
    }
    NVFwsecFrtsInput in = f.input(); NVFwsecFrtsPlan p = {};
    f.meta = metadata(0x40000); f.meta.fbSize = f.meta.gspFwWprEnd;
    checkVerdict("128K offset need not be 1MiB aligned; exact FB end", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    checkValue("4K units at low boundary", nvFwsecRead32(p.command, 32), 0x40);
    f.meta = metadata(0xffffffe0000ull);
    checkVerdict("highest 128K-aligned encodable start (synthetic)", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    checkValue("no narrowing of high page bits", nvFwsecRead32(p.command, 32), 0xffffffe0);

    // Join with the existing source-backed planner, without a second FB layout
    // implementation or any pretend physical address for a firmware allocation.
    NVGspGa107WprInput wi = {};
    wi.fbSize = 0x100000000ull; wi.vgaWorkspaceOffset = 0xffe00000ull;
    wi.bootloaderSize = 0x4000; wi.radix3ElfSize = 0x400000;
    NVGspGa107WprPlan wp = {};
    checkValue("GA107 WPR planner", nvGspPlanGa107ColdBootWpr(&wi, &wp), NV_GSP_GA107_WPR_POLICY_OK);
    f.meta = metadata(wp.layout.frtsOffset);
    f.meta.gspFwWprStart = wp.layout.gspFwWprStart;
    f.meta.gspFwWprEnd = wp.layout.gspFwWprEnd; f.meta.fbSize = wi.fbSize;
    checkVerdict("WPR plan feeds FRTS command", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    checkValue("T:819-820 placement reaches wire in 4K units", nvFwsecRead32(p.command, 32), 0xffd00);
}

static void testOutputContract()
{
    Fixture f = v3(); NVFwsecFrtsInput in = f.input();
    NVFwsecFrtsPlan p;
    std::memset(&p, 0x97, sizeof(p));
    unsigned char before[sizeof(p)]; std::memcpy(before, &p, sizeof(p));
    std::vector<unsigned char> dest(0x620, 0x6d), destBefore = dest;
    checkVerdict("null input", nvFwsecFrtsPlan(nullptr, &p), NV_FWSEC_FRTS_ERR_INPUT);
    checkBytes("null input preserves output", &p, before, sizeof(p));
    checkVerdict("null plan output", nvFwsecFrtsPlan(&in, nullptr), NV_FWSEC_FRTS_ERR_OUTPUT);
    in.vbios = nullptr;
    checkVerdict("null ROM", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_ERR_INPUT);
    in = f.input(); in.wprMeta = nullptr;
    checkVerdict("null metadata", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_ERR_INPUT);
    in = f.input();
    checkVerdict("null destination", nvFwsecFrtsBuildDmem(&in, nullptr, 0x600, &p), NV_FWSEC_FRTS_ERR_OUTPUT);
    checkVerdict("null builder plan", nvFwsecFrtsBuildDmem(&in, dest.data(), 0x600, nullptr), NV_FWSEC_FRTS_ERR_OUTPUT);
    checkVerdict("private DMEM short by one", nvFwsecFrtsBuildDmem(&in, dest.data(), 0x5ff, &p), NV_FWSEC_FRTS_ERR_DESTINATION_SIZE);
    checkBytes("argument/capacity refusals preserve plan", &p, before, sizeof(p));
    checkBytes("argument/capacity refusals preserve DMEM", dest.data(), destBefore.data(), dest.size());
    const std::vector<unsigned char> original = f.rom;
    checkVerdict("source/destination overlap", nvFwsecFrtsBuildDmem(&in, f.rom.data() + f.data, 0x600, &p), NV_FWSEC_FRTS_ERR_ALIAS);
    checkBytes("aliased source untouched", f.rom.data(), original.data(), f.rom.size());
    checkBytes("alias refusal preserves plan", &p, before, sizeof(p));
    checkVerdict("plan inside source", nvFwsecFrtsPlan(&in, reinterpret_cast<NVFwsecFrtsPlan *>(f.rom.data())), NV_FWSEC_FRTS_ERR_ALIAS);
    checkBytes("plan/source overlap never writes ROM", f.rom.data(), original.data(), f.rom.size());
    checkVerdict("both outputs overlap", nvFwsecFrtsBuildDmem(&in, dest.data(), 0x600,
                 reinterpret_cast<NVFwsecFrtsPlan *>(dest.data() + 16)), NV_FWSEC_FRTS_ERR_ALIAS);
    checkBytes("overlapping outputs untouched", dest.data(), destBefore.data(), dest.size());
    checkVerdict("DMEM would overwrite metadata", nvFwsecFrtsBuildDmem(&in,
                 reinterpret_cast<unsigned char *>(&f.meta), 0x600, &p), NV_FWSEC_FRTS_ERR_ALIAS);
    unsigned char metaBefore[sizeof(f.meta)]; std::memcpy(metaBefore, &f.meta, sizeof(f.meta));
    checkVerdict("plan would overwrite metadata", nvFwsecFrtsPlan(&in,
                 reinterpret_cast<NVFwsecFrtsPlan *>(&f.meta)), NV_FWSEC_FRTS_ERR_ALIAS);
    checkBytes("aliased metadata untouched", &f.meta, metaBefore, sizeof(f.meta));
    checkVerdict("plan would overwrite input", nvFwsecFrtsPlan(&in,
                 reinterpret_cast<NVFwsecFrtsPlan *>(&in)), NV_FWSEC_FRTS_ERR_ALIAS);
    checkBool("address wrap is refused without dereferencing it", nvFwsecFrtsAliases(
              reinterpret_cast<void *>(~(NVFwsecFrtsPtr)0 - 4), 8, dest.data(), 1));

    checkVerdict("plan before source change", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    std::memcpy(before, &p, sizeof(p));
    put32(f.dmem(0x8c), 0, 47);
    checkVerdict("builder reparses after plan becomes stale", nvFwsecFrtsBuildDmem(&in, dest.data(), 0x600, &p), NV_FWSEC_FRTS_ERR_COMMAND_SIZE);
    checkBytes("stale plan not partially replaced", &p, before, sizeof(p));
    checkBytes("stale plan never authorizes a write", dest.data(), destBefore.data(), dest.size());

    // Exact adjacency is not overlap. The additional bytes are outside the
    // input span even though their storage belongs to the same vector.
    f = v3(); const NVU32 romBytes = static_cast<NVU32>(f.rom.size());
    f.rom.resize(romBytes + 0x600, 0x6d); in = f.input(); in.vbiosBytes = romBytes;
    checkVerdict("adjacent destination is legal", nvFwsecFrtsBuildDmem(&in, f.rom.data() + romBytes, 0x600, &p), NV_FWSEC_FRTS_OK);
    checkBytes("adjacent write preserves the whole ROM span", f.rom.data(), original.data(), romBytes);
}

static void testVerdictNames()
{
    for (int i = 0; i < NV_FWSEC_FRTS_VERDICT_LIMIT; ++i)
        checkBool("every verdict has a name", std::strcmp(nvFwsecFrtsVerdictName(static_cast<NVFwsecFrtsVerdict>(i)), "unknown") != 0);
    checkBool("out-of-range verdict has no success name", std::strcmp(nvFwsecFrtsVerdictName(NV_FWSEC_FRTS_VERDICT_LIMIT), "unknown") == 0);
}

// Row 9 uses the SAME source-backed BIT/V3 fixture and command builder as row
// 7 above. This is synthetic format data, not an authenticated FWSEC program.
static Fixture execFixture()
{
    Fixture f = v3();
    std::memmove(f.rom.data() + f.data + 0x100, f.rom.data() + f.data, f.dataBytes);
    f.data += 0x100;
    put32(f.rom.data(), f.desc + 4, 0x800);
    put32(f.rom.data(), f.desc + 16, 0x200); // nonzero IMEM PA, distinct from VA
    put32(f.rom.data(), f.desc + 20, 0x200); // two IMEM blocks
    return f;
}

static std::vector<unsigned char> preparedExecImage(const Fixture &f)
{
    const auto in = f.input(); NVFwsecFrtsPlan p = {};
    checkVerdict("execution fixture preparation", nvFwsecFrtsPlan(&in, &p), NV_FWSEC_FRTS_OK);
    const NVU32 base = p.descriptor.descOffset + p.descriptor.descSize;
    const NVU32 size = static_cast<NVU32>(nvGspWprAlignUp(nvFwsecRead32(f.rom.data(), f.desc + 4), 256));
    std::vector<unsigned char> image(f.rom.begin() + base, f.rom.begin() + base + size);
    checkVerdict("execution image uses production DMEM builder",
        nvFwsecFrtsBuildDmem(&in, image.data() + p.dmemSourceOffset - base, p.dmemBytes, &p), NV_FWSEC_FRTS_OK);
    return image;
}

static NVFwsecFrtsExecInput execRuntime(NVU32 imageBytes)
{
    NVFwsecFrtsExecInput r = {};
    r.normalBoot = r.bareMetalSilicon = r.gspClient = r.riscvEnabledBeforePrepare = true;
    r.coherentSysmem = r.contiguousGpuMapping = true;
    r.chipId0 = 0x177000a1;
    r.imageDmaAddress = 0x123456780000ull;
    r.imageDmaBytes = imageBytes;
    r.imemCapacityBytes = r.dmemCapacityBytes = 0x10000;
    r.waitTimeoutUs = 50000;
    return r;
}

static void testPrivateV3ImageBuilder()
{
    auto f = execFixture();
    put32(f.rom.data(), f.desc + 4, 0x801);
    const auto in = f.input();
    const auto expected = preparedExecImage(f);
    const auto originalRom = f.rom;
    const NVU32 imageBytes = nvFwsecFrtsV3ImageBytes(&in);
    checkValue("V3 allocation includes rounded ROM padding", imageBytes, 0x900);
    std::vector<unsigned char> privateImage(expected.size() + 16, 0x6d);
    const auto untouched = privateImage;
    checkValue("short private mapping refuses before writing",
               nvFwsecFrtsBuildV3Image(&in, privateImage.data(), imageBytes - 1), NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE);
    checkBool("short mapping leaves the entire destination intact", privateImage == untouched);
    checkValue("private image cannot overwrite the captured ROM",
               nvFwsecFrtsBuildV3Image(&in, f.rom.data(), imageBytes), NV_FWSEC_EXEC_ERR_ALIAS);
    checkBool("alias refusal preserves the ROM", f.rom == originalRom);
    checkValue("production builder fills a caller-owned mapping",
               nvFwsecFrtsBuildV3Image(&in, privateImage.data(), static_cast<NVU32>(privateImage.size())), NV_FWSEC_EXEC_OK);
    checkBytes("full image agrees with the original ROM copy and DMEM builder",
               privateImage.data(), expected.data(), expected.size());
    checkBytes("extra mapping capacity stays untouched", privateImage.data() + expected.size(),
               untouched.data() + expected.size(), untouched.size() - expected.size());
    NVFwsecFrtsExecPlan plan = {};
    const auto runtime = execRuntime(imageBytes);
    checkValue("built bytes pass production execution planning",
               nvFwsecFrtsPlanExecution(&in, privateImage.data(), imageBytes, &runtime, &plan), NV_FWSEC_EXEC_OK);

    const auto legacy = v2();
    const auto legacyInput = legacy.input();
    const auto beforeRefusal = privateImage;
    checkValue("V2 is refused by the V3 image sizer", nvFwsecFrtsV3ImageBytes(&legacyInput), 0);
    checkValue("V2 cannot be materialized as V3",
               nvFwsecFrtsBuildV3Image(&legacyInput, privateImage.data(), imageBytes), NV_FWSEC_EXEC_ERR_V2_LOADER);
    checkBool("V2 refusal preserves the destination", privateImage == beforeRefusal);
}

static NVFwsecFrtsExecFacts execFacts()
{
    return {true, 0x400, true, 0x111, true, 0x40};
}

static NVFwsecFrtsExecStep execStep(NVFwsecFrtsExecName name, NVFwsecFrtsExecKind kind,
    NVU32 reg, NVU32 value = 0, NVU32 mask = 0, NVU32 timeout = 0)
{
    return {name, kind, reg, value, mask, timeout, 0, 0, false};
}

static bool sameExecStep(const NVFwsecFrtsExecStep &a, const NVFwsecFrtsExecStep &b)
{
    return a.name == b.name && a.kind == b.kind && a.reg == b.reg && a.value == b.value &&
        a.mask == b.mask && a.timeoutUs == b.timeoutUs && a.region == b.region &&
        a.block == b.block && a.timeoutNonfatal == b.timeoutNonfatal;
}

static std::vector<NVFwsecFrtsExecStep> execGolden()
{
    std::vector<NVFwsecFrtsExecStep> g;
    g.push_back(execStep(NV_FWSEC_STEP_RESET_READY, NV_FWSEC_OP_POLL_EQUAL, 0x1100f4, 0x80000000, 0x80000000, 150));
    g.back().timeoutNonfatal = true;
    g.push_back(execStep(NV_FWSEC_STEP_RESET_ASSERT, NV_FWSEC_OP_RMW, 0x1103c0, 1, 1));
    for (unsigned i = 0; i < 10; ++i) g.push_back(execStep(NV_FWSEC_STEP_ASSERT_PROPAGATION, NV_FWSEC_OP_READ, 0x1103c0));
    g.push_back(execStep(NV_FWSEC_STEP_RESET_RELEASE, NV_FWSEC_OP_RMW, 0x1103c0, 0, 1));
    for (unsigned i = 0; i < 10; ++i) g.push_back(execStep(NV_FWSEC_STEP_RELEASE_PROPAGATION, NV_FWSEC_OP_READ, 0x1103c0));
    g.push_back(execStep(NV_FWSEC_STEP_SCRUB, NV_FWSEC_OP_POLL_EQUAL, 0x1100f4, 0, 0x1000, 50000));
    g.push_back(execStep(NV_FWSEC_STEP_CAPTURE_HWCFG2, NV_FWSEC_OP_READ, 0x1100f4));
    g.push_back(execStep(NV_FWSEC_STEP_CAPTURE_BCR, NV_FWSEC_OP_READ, 0x111668));
    g.push_back(execStep(NV_FWSEC_STEP_SELECT_FALCON, NV_FWSEC_OP_WRITE, 0x111668, 0));
    g.push_back(execStep(NV_FWSEC_STEP_CORE_VALID, NV_FWSEC_OP_POLL_EQUAL, 0x111668, 1, 1, 50000));
    g.push_back(execStep(NV_FWSEC_STEP_SEED_RM, NV_FWSEC_OP_WRITE, 0x110084, 0x177000a1));
    g.push_back(execStep(NV_FWSEC_STEP_ALLOW_NO_CONTEXT, NV_FWSEC_OP_RMW, 0x110624, 0x80, 0x80));
    g.push_back(execStep(NV_FWSEC_STEP_RESET_DMACTL, NV_FWSEC_OP_WRITE, 0x11010c));
    g.push_back(execStep(NV_FWSEC_STEP_TRANSCFG, NV_FWSEC_OP_RMW, 0x110600, 5, 7));
    for (unsigned region = 1; region <= 2; ++region) {
        const auto first = g.size();
        g.push_back(execStep(NV_FWSEC_STEP_DMA_BASE_SPACE, NV_FWSEC_OP_POLL_EQUAL, 0x110118, 0, 1, 50000));
        // FWSEC codeOffset=0, VA=0x10000: IMEM base must subtract VA. The
        // Booter convention (base unchanged, VA==codeOffset) would be wrong.
        g.push_back(execStep(NV_FWSEC_STEP_DMA_BASE_LOW, NV_FWSEC_OP_WRITE, 0x110110, region == 1 ? 0x34567700 : 0x34567802));
        g.push_back(execStep(NV_FWSEC_STEP_DMA_BASE_HIGH, NV_FWSEC_OP_WRITE, 0x110128, 0x12));
        for (auto i = first; i < g.size(); ++i) { g[i].region = region; g[i].block = ~0u; }
        for (unsigned b = 0; b < (region == 1 ? 2u : 6u); ++b) {
            const auto begin = g.size();
            g.push_back(execStep(NV_FWSEC_STEP_DMA_QUEUE_SPACE, NV_FWSEC_OP_POLL_EQUAL, 0x110118, 0, 1, 50000));
            g.push_back(execStep(NV_FWSEC_STEP_DMA_DESTINATION, NV_FWSEC_OP_WRITE, 0x110114, b * 256 + (region == 1 ? 0x200 : 0)));
            g.push_back(execStep(NV_FWSEC_STEP_DMA_SOURCE_OFFSET, NV_FWSEC_OP_WRITE, 0x11011c, b * 256 + (region == 1 ? 0x10000 : 0)));
            g.push_back(execStep(NV_FWSEC_STEP_DMA_LAUNCH, NV_FWSEC_OP_WRITE, 0x110118, region == 1 ? 0x614 : 0x600));
            for (auto i = begin; i < g.size(); ++i) { g[i].region = region; g[i].block = b; }
        }
        g.push_back(execStep(NV_FWSEC_STEP_DMA_IDLE, NV_FWSEC_OP_POLL_EQUAL, 0x110118, 2, 2, 50000));
        g.back().region = region; g.back().block = ~0u;
    }
    g.push_back(execStep(NV_FWSEC_STEP_PKC, NV_FWSEC_OP_WRITE, 0x111210, 0x300));
    g.push_back(execStep(NV_FWSEC_STEP_ENGINE_ID, NV_FWSEC_OP_WRITE, 0x11119c, 0x1234));
    g.push_back(execStep(NV_FWSEC_STEP_UCODE_ID, NV_FWSEC_OP_WRITE, 0x111198, 7));
    g.push_back(execStep(NV_FWSEC_STEP_RSA3K, NV_FWSEC_OP_WRITE, 0x111180, 1));
    g.push_back(execStep(NV_FWSEC_STEP_BOOTVEC, NV_FWSEC_OP_WRITE, 0x110104, 0x10000));
    g.push_back(execStep(NV_FWSEC_STEP_CAPTURE_CPUCTL, NV_FWSEC_OP_READ, 0x110100));
    g.push_back(execStep(NV_FWSEC_STEP_START, NV_FWSEC_OP_WRITE, 0x110130, 2));
    g.push_back(execStep(NV_FWSEC_STEP_HALT, NV_FWSEC_OP_POLL_EQUAL, 0x110100, 0x10, 0x10, 50000));
    g.push_back(execStep(NV_FWSEC_STEP_FRTS_ERROR, NV_FWSEC_OP_READ_EQUAL, 0x1438, 0, 0xffff0000));
    g.push_back(execStep(NV_FWSEC_STEP_WPR_HIGH, NV_FWSEC_OP_READ_NONZERO, 0x1fa828, 0, 0xfffffff0));
    g.push_back(execStep(NV_FWSEC_STEP_WPR_LOW, NV_FWSEC_OP_READ_EQUAL, 0x1fa824, 0x01234000, 0xfffffff0));
    return g;
}

static NVFwsecFrtsExecPlan acceptedExecution(const Fixture &f, const std::vector<unsigned char> &image,
                                             const NVFwsecFrtsExecInput &runtime)
{
    NVFwsecFrtsExecPlan p = {}; const auto in = f.input();
    checkValue("FWSEC execution plan accepted", nvFwsecFrtsPlanExecution(&in, image.data(),
        static_cast<NVU32>(image.size()), &runtime, &p), NV_FWSEC_EXEC_OK);
    return p;
}

static void checkExecutionRefusal(const Fixture &f, const std::vector<unsigned char> &image,
                                 const NVFwsecFrtsExecInput &runtime, NVFwsecFrtsExecVerdict expected)
{
    NVFwsecFrtsExecPlan out; std::memset(&out, 0xa5, sizeof(out));
    unsigned char before[sizeof(out)]; std::memcpy(before, &out, sizeof(out));
    const auto romBefore = f.rom; const auto imageBefore = image; const auto in = f.input();
    checkValue("exact execution refusal", nvFwsecFrtsPlanExecution(&in, image.data(),
        static_cast<NVU32>(image.size()), &runtime, &out), expected);
    checkBytes("execution refusal leaves output untouched", &out, before, sizeof(out));
    checkBool("execution refusal preserves source and prepared image", f.rom == romBefore && image == imageBefore);
}

static void testExecutionTrace()
{
    const auto f = execFixture(); const auto image = preparedExecImage(f);
    const auto runtime = execRuntime(static_cast<NVU32>(image.size()));
    const auto p = acceptedExecution(f, image, runtime); const auto facts = execFacts();
    const auto golden = execGolden();
    checkValue("exact row-9 trace length", p.stepCount, 83);
    checkValue("golden row-9 trace covers entire sequence", golden.size(), p.stepCount);
    unsigned idleCount = 0, launchCount = 0, scrubCount = 0;
    bool noMailboxes = true, writesOnlyGsp = true;
    for (NVU32 i = 0; i < golden.size(); ++i) {
        NVFwsecFrtsExecStep s = {};
        const auto v = nvFwsecFrtsExecutionStep(&p, i, &facts, &s);
        if (v != NV_FWSEC_EXEC_OK || !sameExecStep(s, golden[i]))
            std::printf("  row-9 step %u: %s, name=%u reg=%x value=%x\n", i, nvFwsecFrtsExecVerdictName(v),
                static_cast<unsigned>(s.name), s.reg, s.value);
        checkBool("ordered row-9 step matches source", v == NV_FWSEC_EXEC_OK && sameExecStep(s, golden[i]));
        if (s.name == NV_FWSEC_STEP_DMA_IDLE) ++idleCount;
        if (s.name == NV_FWSEC_STEP_DMA_LAUNCH) ++launchCount;
        if (s.name == NV_FWSEC_STEP_SCRUB) ++scrubCount;
        noMailboxes &= s.reg != 0x110040 && s.reg != 0x110044 && !nvIsInSecAperture(s.reg);
        if (s.kind == NV_FWSEC_OP_WRITE || s.kind == NV_FWSEC_OP_RMW) writesOnlyGsp &= nvIsInGspAperture(s.reg);
    }
    checkValue("source waits for IDLE per region, not per block", idleCount, 2);
    checkValue("all IMEM then DMEM blocks represented", launchCount, 8);
    checkValue("no inherited Nova second scrub", scrubCount, 1);
    checkBool("FWSEC passes null mailbox pointers and never addresses SEC2", noMailboxes);
    checkBool("outside-aperture result registers are read-only", writesOnlyGsp);
    checkValue("descriptor-specific engine mask, not Booter engine 1", p.engineIdMask, 0x1234);
    checkValue("descriptor-specific ucode id, not Booter ucode 3", p.ucodeId, 7);
}

static void testExecutionRefusals()
{
    const auto good = execFixture(); const auto image = preparedExecImage(good);
    const auto runtime = execRuntime(static_cast<NVU32>(image.size()));
    auto loader = v2(); const auto loaderInput = loader.input(); NVFwsecFrtsPlan prepared = {};
    checkVerdict("V2 is still supported for command preparation", nvFwsecFrtsPlan(&loaderInput, &prepared), NV_FWSEC_FRTS_OK);
    checkExecutionRefusal(loader, image, runtime, NV_FWSEC_EXEC_ERR_V2_LOADER);
    for (unsigned which = 0; which < 7; ++which) {
        auto r = runtime;
        if (which == 0) r.normalBoot = false;
        if (which == 1) r.bareMetalSilicon = false;
        if (which == 2) r.gspClient = false;
        if (which == 3) r.fullChipReset = true;
        if (which == 4) r.riscvEnabledBeforePrepare = false;
        if (which == 5) r.waitTimeoutUs = 0;
        if (which == 6) r.chipId0 = 0x176000a1;
        checkExecutionRefusal(good, image, r, NV_FWSEC_EXEC_ERR_ENVIRONMENT);
    }
    for (unsigned which = 0; which < 7; ++which) {
        auto r = runtime;
        if (which == 0) r.imageDmaAddress = 0;
        if (which == 1) ++r.imageDmaAddress;
        if (which == 2) r.imageDmaAddress = 0x2000000000000ull;
        if (which == 3) r.imageDmaBytes = ~0ull;
        if (which == 4) r.imageDmaAddress = 0x1000; // subtraction by VA would underflow
        if (which == 5) r.contiguousGpuMapping = false;
        if (which == 6) --r.imageDmaBytes;
        checkExecutionRefusal(good, image, r, NV_FWSEC_EXEC_ERR_DMA);
    }
    auto f = good; put32(f.rom.data(), f.desc + 24, 0x10001);
    checkExecutionRefusal(f, image, runtime, NV_FWSEC_EXEC_ERR_LAYOUT);
    f = good; put32(f.rom.data(), f.desc + 24, 0xffffff00);
    checkExecutionRefusal(f, image, runtime, NV_FWSEC_EXEC_ERR_LAYOUT);
    f = good; put32(f.rom.data(), f.desc + 28, 0x100);
    checkExecutionRefusal(f, image, runtime, NV_FWSEC_EXEC_ERR_DMEM_BASE);
    f = good; put32(f.rom.data(), f.desc + 32, 0x5ff);
    checkExecutionRefusal(f, image, runtime, NV_FWSEC_EXEC_ERR_LAYOUT);
    auto r = runtime; r.imemCapacityBytes = 0x3ff;
    checkExecutionRefusal(good, image, r, NV_FWSEC_EXEC_ERR_CAPACITY);
    r = runtime; r.dmemCapacityBytes = 0x5ff;
    checkExecutionRefusal(good, image, r, NV_FWSEC_EXEC_ERR_CAPACITY);
    r = runtime; r.imemCapacityBytes = 0x1000001;
    checkExecutionRefusal(good, image, r, NV_FWSEC_EXEC_ERR_CAPACITY);
    f = good; f.meta = metadata(0x10000000000ull);
    checkExecutionRefusal(f, image, runtime, NV_FWSEC_EXEC_ERR_WPR_OFFSET);
    f.meta = metadata(0x10000000000ull - NV_GSP_GA107_FRTS_BYTES);
    checkBool("FRTS can end exactly at the WPR2 address limit",
              acceptedExecution(f, preparedExecImage(f), runtime).valid);
    f.meta = metadata(f.meta.frtsOffset + NV_GSP_WPR_ALIGNMENT_BYTES);
    checkExecutionRefusal(f, preparedExecImage(f), runtime, NV_FWSEC_EXEC_ERR_WPR_OFFSET);
    f = good; put32(f.rom.data(), 0xb0, 0x77f77);
    checkExecutionRefusal(f, image, runtime, NV_FWSEC_EXEC_ERR_PREPARATION);
    for (NVU32 offset : {0u, 0x201u, 0x380u, 0x500u}) {
        auto bad = image; bad[offset] ^= 1; // code, ordinary data, command, signature
        checkExecutionRefusal(good, bad, runtime, NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE);
    }
    auto shortImage = image; shortImage.pop_back();
    checkExecutionRefusal(good, shortImage, runtime, NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE);
    auto longImage = image; longImage.push_back(0);
    checkExecutionRefusal(good, longImage, runtime, NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE);

    // Only DMEM is patched. Trailing rounded image bytes must still match ROM.
    f = good; put32(f.rom.data(), f.desc + 4, 0x801);
    auto padded = preparedExecImage(f); r = execRuntime(static_cast<NVU32>(padded.size()));
    checkBool("rounded V3 full image accepted", acceptedExecution(f, padded, r).valid);
    padded.back() ^= 1;
    checkExecutionRefusal(f, padded, r, NV_FWSEC_EXEC_ERR_PRIVATE_IMAGE);
}

static void testExecutionBoundariesAndFacts()
{
    auto f = execFixture(); const auto image = preparedExecImage(f);
    auto r = execRuntime(static_cast<NVU32>(image.size()));
    r.imageDmaAddress = 0x10000;
    auto p = acceptedExecution(f, image, r); auto facts = execFacts(); NVFwsecFrtsExecStep s = {};
    checkValue("derived IMEM DMA base zero is valid", nvFwsecFrtsExecutionStep(&p, 33, &facts, &s), NV_FWSEC_EXEC_OK);
    checkValue("zero base is not confused with zero image address", s.value, 0);
    r.imageDmaAddress = 0x2000000000000ull - image.size();
    p = acceptedExecution(f, image, r);
    checkValue("49-bit last image byte legal", nvFwsecFrtsExecutionStep(&p, 34, &facts, &s), NV_FWSEC_EXEC_OK);
    checkValue("all BASE1 bits retained", s.value, 0x1ff);
    ++r.imageDmaBytes;
    checkExecutionRefusal(f, image, r, NV_FWSEC_EXEC_ERR_DMA);
    r = execRuntime(static_cast<NVU32>(image.size()));
    put32(f.rom.data(), f.desc + 24, 0xfffffe00);
    checkBool("last 32-bit virtual code byte legal", acceptedExecution(f, image, r).valid);
    f = execFixture(); p = acceptedExecution(f, image, r);

    NVFwsecFrtsExecStep sentinel; std::memset(&sentinel, 0xa5, sizeof(sentinel));
    unsigned char before[sizeof(sentinel)]; std::memcpy(before, &sentinel, sizeof(sentinel));
    checkValue("late facts absent refused", nvFwsecFrtsExecutionStep(&p, 25, nullptr, &sentinel), NV_FWSEC_EXEC_ERR_FACTS);
    checkBytes("late-fact refusal atomic", &sentinel, before, sizeof(sentinel));
    checkValue("index at end refused", nvFwsecFrtsExecutionStep(&p, p.stepCount, &facts, &sentinel), NV_FWSEC_EXEC_ERR_INDEX);
    checkBytes("index refusal atomic", &sentinel, before, sizeof(sentinel));
    facts.hwcfg2 = 0;
    for (NVU32 index : {25u, 26u, 27u}) {
        checkValue("RISC-V disabled late branch", nvFwsecFrtsExecutionStep(&p, index, &facts, &s), NV_FWSEC_EXEC_OK);
        checkBool("late disabled core skips BCR access", s.kind == NV_FWSEC_OP_SKIP && s.reg == 0);
    }
    facts = execFacts(); facts.bcr = 1;
    checkValue("already Falcon branch", nvFwsecFrtsExecutionStep(&p, 26, &facts, &s), NV_FWSEC_EXEC_OK);
    checkBool("already Falcon never emits 0x111", s.kind == NV_FWSEC_OP_SKIP);
    facts = execFacts(); facts.cpuctl = 0;
    checkValue("alias disabled branch", nvFwsecFrtsExecutionStep(&p, p.stepCount - 5, &facts, &s), NV_FWSEC_EXEC_OK);
    checkBool("non-alias start uses GSP CPUCTL", s.reg == 0x110100 && s.value == 2);
    facts.cpuctl = 0xffffffff;
    checkValue("unreadable CPUCTL refused", nvFwsecFrtsExecutionStep(&p, p.stepCount - 5, &facts, &sentinel), NV_FWSEC_EXEC_ERR_FACTS);
    checkBytes("unreadable branch leaves output untouched", &sentinel, before, sizeof(sentinel));
    ++p.stepCount;
    checkValue("cached plan count tampering refused", nvFwsecFrtsExecutionStep(&p, 0, &facts, &sentinel), NV_FWSEC_EXEC_ERR_LAYOUT);
    checkBytes("tampered plan refusal atomic", &sentinel, before, sizeof(sentinel));
    --p.stepCount;
    const auto input = f.input(); NVFwsecFrtsExecPlan output = {};
    checkValue("execution null input", nvFwsecFrtsPlanExecution(nullptr, image.data(),
        static_cast<NVU32>(image.size()), &r, &output), NV_FWSEC_EXEC_ERR_INPUT);
    checkValue("execution null output", nvFwsecFrtsPlanExecution(&input, image.data(),
        static_cast<NVU32>(image.size()), &r, nullptr), NV_FWSEC_EXEC_ERR_OUTPUT);
    checkValue("execution null candidate", nvFwsecFrtsPlanExecution(&input, nullptr,
        static_cast<NVU32>(image.size()), &r, &output), NV_FWSEC_EXEC_ERR_INPUT);
    auto aliased = image;
    checkValue("execution output may not alias candidate", nvFwsecFrtsPlanExecution(&input,
        aliased.data(), static_cast<NVU32>(aliased.size()), &r,
        reinterpret_cast<NVFwsecFrtsExecPlan *>(aliased.data())), NV_FWSEC_EXEC_ERR_ALIAS);
    checkBool("aliased candidate untouched", aliased == image);
    checkValue("ROM is not private executable storage", nvFwsecFrtsPlanExecution(&input,
        f.rom.data() + f.image, static_cast<NVU32>(image.size()), &r, &output), NV_FWSEC_EXEC_ERR_ALIAS);
    unsigned char planBefore[sizeof(p)]; std::memcpy(planBefore, &p, sizeof(p));
    checkValue("step output may not alias plan", nvFwsecFrtsExecutionStep(&p, 0, &facts,
        reinterpret_cast<NVFwsecFrtsExecStep *>(&p)), NV_FWSEC_EXEC_ERR_ALIAS);
    checkBytes("aliased execution plan untouched", &p, planBefore, sizeof(p));
    p.frtsOffset += 0x20000;
    checkValue("cached observation target must match programmed command", nvFwsecFrtsExecutionStep(&p, 0, &facts,
        &sentinel), NV_FWSEC_EXEC_ERR_WPR_OFFSET);
    checkBytes("target mismatch refusal atomic", &sentinel, before, sizeof(sentinel));
    p.frtsOffset -= 0x20000;
    p.imageFileOffset += 0x100;
    checkValue("cached source coordinates must remain consistent", nvFwsecFrtsExecutionStep(&p, 0, &facts,
        &sentinel), NV_FWSEC_EXEC_ERR_LAYOUT);
    checkBytes("source coordinate refusal atomic", &sentinel, before, sizeof(sentinel));
}

static void testExecutionCompletion()
{
    const auto f = execFixture(); const auto image = preparedExecImage(f);
    const auto p = acceptedExecution(f, image, execRuntime(static_cast<NVU32>(image.size())));
    const NVFwsecFrtsResultRead good[] = {{NV_FWSEC_STEP_FRTS_ERROR, 0xffff},
        {NV_FWSEC_STEP_WPR_HIGH, 0x10}, {NV_FWSEC_STEP_WPR_LOW, 0x0123400f}};
    checkValue("source completion predicates, reserved bits ignored", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_HALTED_IN_BUDGET, true, good, 3), NV_FWSEC_COMPLETION_OK);
    checkValue("failed halt does not inspect success-looking result registers", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_FAILED, true, good, 3), NV_FWSEC_COMPLETION_HS_FAILED);
    checkValue("unobserved halt cannot become completion", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_PENDING, true, good, 3), NV_FWSEC_COMPLETION_PENDING);
    checkValue("missing DMA retirement cannot become completion", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_HALTED_IN_BUDGET, false, good, 3), NV_FWSEC_COMPLETION_BAD_EVIDENCE);
    for (NVU32 count = 0; count < 3; ++count)
        checkValue("partial result prefix pending", nvFwsecFrtsObserveCompletion(&p,
            NV_FWSEC_HS_HALTED_IN_BUDGET, true, good, count), NV_FWSEC_COMPLETION_PENDING);
    NVFwsecFrtsResultRead reads[3]; std::memcpy(reads, good, sizeof(reads));
    reads[0].value = 0x10000;
    checkValue("FRTS error is upper half, not mailbox0", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_HALTED_IN_BUDGET, true, reads, 1), NV_FWSEC_COMPLETION_FRTS_ERROR);
    std::memcpy(reads, good, sizeof(reads)); reads[1].value = 0xf;
    checkValue("WPR HI reserved bits alone do not establish WPR", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_HALTED_IN_BUDGET, true, reads, 2), NV_FWSEC_COMPLETION_WPR_ABSENT);
    std::memcpy(reads, good, sizeof(reads)); reads[2].value = 0x01234010;
    checkValue("WPR LO must match target 4K page", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_HALTED_IN_BUDGET, true, reads, 3), NV_FWSEC_COMPLETION_WPR_MISMATCH);
    for (unsigned i = 0; i < 3; ++i) {
        std::memcpy(reads, good, sizeof(reads)); reads[i].value = 0xffffffff;
        checkValue("unreadable result fails closed", nvFwsecFrtsObserveCompletion(&p,
            NV_FWSEC_HS_HALTED_IN_BUDGET, true, reads, 3), NV_FWSEC_COMPLETION_UNREADABLE);
    }
    std::memcpy(reads, good, sizeof(reads)); reads[1].name = NV_FWSEC_STEP_WPR_LOW;
    checkValue("result reads must retain source order", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_HALTED_IN_BUDGET, true, reads, 3), NV_FWSEC_COMPLETION_BAD_EVIDENCE);
    checkValue("missing result buffer refused", nvFwsecFrtsObserveCompletion(&p,
        NV_FWSEC_HS_HALTED_IN_BUDGET, true, nullptr, 3), NV_FWSEC_COMPLETION_BAD_EVIDENCE);
    for (int v = 0; v < NV_FWSEC_EXEC_VERDICT_LIMIT; ++v)
        checkBool("execution refusal has a name", std::strcmp(nvFwsecFrtsExecVerdictName(static_cast<NVFwsecFrtsExecVerdict>(v)), "unknown") != 0);
}

int main()
{
    testAbiAndGolden();
    testV2Mapping();
    testImageBounds();
    testInterfaceRefusals();
    testBoundarySuccessesAndSelection();
    testMetadata();
    testOutputContract();
    testVerdictNames();
    testExecutionTrace();
    testPrivateV3ImageBuilder();
    testExecutionRefusals();
    testExecutionBoundariesAndFacts();
    testExecutionCompletion();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
