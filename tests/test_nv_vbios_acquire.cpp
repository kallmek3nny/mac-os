//
//  test_nv_vbios_acquire.cpp
//  Host-side tests for NVVbiosAcquire.hpp -- the bounded, callback-driven
//  reader that assembles the complete VBIOS image and says whether FWSEC is in
//  it. Builds under MSVC, GCC and Apple clang. No IOKit, no GPU, no MMIO.
//
//  THREE KINDS OF INPUT.
//
//  1. SYNTHETIC ROMs, built here. The standard one is a three-image chain:
//       image 0   0xAA55 / PCIR / code type 0x00   the base image, with BIT
//       image 1   0xAA55 / PCIR / code type 0x03   filler standing in for EFI
//       image 2   0x4E56 / NPDS / code type 0xE0   the extension image
//     Image 2 carries the falcon ucode table and a COMPLETE FWSEC descriptor,
//     signature block and ucode -- the bytes of the shared production fixture
//     (nv_fwsec_test_fixture.hpp), relocated. Three properties are built in on
//     purpose, each because getting it wrong is silent:
//       - the filler image makes the expansion-ROM offset NONZERO (0x600), so
//         a reader that forgets kernel_gsp_vbios_tu102.c:403-412 reads the
//         table from the wrong place;
//       - image 2's NPDE declares 8 blocks where its PCIR declares 2, and the
//         table sits past block 2, so a reader that trusts the PCIR length
//         stops before FWSEC;
//       - image 0's PCIR says "last image" and its NPDE says "not last", the
//         real GA107 ROM's own disagreement, so a reader that stops on the
//         PCIR bit returns one image and calls it a ROM.
//
//  2. SIMULATED SOURCES: an ACPI _ROM that answers in chunks and can run
//     short, fail, zero-fill past its end or over-answer; and a BAR0 with a
//     PROM window and a shadow-gate register, which journals every access in
//     order. On the write path ORDER is the assertion, not final contents.
//
//  3. THE REAL 65,024-byte dump, reference/ga107-firmware/vbios-ga107.rom,
//     which must report "truncated: falcon data pointer beyond image". That
//     section SKIPS with a banner and no checks when the file is absent.
//
//  Nothing here is hardware evidence. A simulated _ROM proves the reader's
//  arithmetic, not what the laptop's firmware serves.
//

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS 1
#endif

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "NVGa107BootFacts.hpp"
#include "nv_fwsec_test_fixture.hpp"

static int gChecks = 0;
static int gFailures = 0;

static void section(const char *name)
{
    std::printf("\n%s\n", name);
    for (size_t i = 0; i < std::strlen(name); ++i)
        std::printf("-");
    std::printf("\n");
}

static void checkU32(const char *label, NVU32 actual, NVU32 expected)
{
    gChecks++;
    if (actual == expected) {
        std::printf("  ok    %-58s 0x%X\n", label, (unsigned)actual);
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-58s got 0x%X, expected 0x%X\n",
                label, (unsigned)actual, (unsigned)expected);
}

static void checkBool(const char *label, bool actual, bool expected)
{
    gChecks++;
    if (actual == expected) {
        std::printf("  ok    %-58s %s\n", label, actual ? "true" : "false");
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-58s got %s, expected %s\n",
                label, actual ? "true" : "false", expected ? "true" : "false");
}

static void checkTrue(const char *label, bool actual)
{
    checkBool(label, actual, true);
}

static void checkVerdict(const char *label, NVVbiosAcquireVerdict actual,
                         NVVbiosAcquireVerdict expected)
{
    gChecks++;
    if (actual == expected) {
        std::printf("  ok    %-58s %s\n", label, nvVbiosAcquireVerdictName(actual));
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-58s got '%s', expected '%s'\n", label,
                nvVbiosAcquireVerdictName(actual), nvVbiosAcquireVerdictName(expected));
}

static void checkFwsec(const char *label, NVFwsecVerdict actual, NVFwsecVerdict expected)
{
    gChecks++;
    if (actual == expected) {
        std::printf("  ok    %-58s %s\n", label, nvFwsecVerdictName(actual));
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-58s got '%s', expected '%s'\n", label,
                nvFwsecVerdictName(actual), nvFwsecVerdictName(expected));
}

static void checkText(const char *label, const char *actual, const char *expected)
{
    gChecks++;
    if (std::strcmp(actual, expected) == 0) {
        std::printf("  ok    %-58s '%s'\n", label, actual);
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-58s got '%s', expected '%s'\n", label, actual, expected);
}

// ---------------------------------------------------------------------------
// Byte helpers.
// ---------------------------------------------------------------------------

typedef std::vector<unsigned char> Bytes;

static void put8(Bytes &b, NVU32 off, NVU32 v)
{
    b[off] = (unsigned char)(v & 0xFFu);
}

static void put16(Bytes &b, NVU32 off, NVU32 v)
{
    put8(b, off, v);
    put8(b, off + 1, v >> 8);
}

static void put32(Bytes &b, NVU32 off, NVU32 v)
{
    put16(b, off, v);
    put16(b, off + 2, v >> 16);
}

static NVU32 sizeOf(const Bytes &b)
{
    return (NVU32)b.size();
}

// ---------------------------------------------------------------------------
// The synthetic ROM. Every constant is a FILE offset unless it says otherwise.
// ---------------------------------------------------------------------------

static const NVU32 kBlock          = NV_VBIOS_IMAGE_BLOCK_BYTES;
static const NVU32 kImg0Off        = 0x0000;
static const NVU32 kImg0Blocks     = 4;                     // 0x800
static const NVU32 kImg1Off        = 0x0800;
static const NVU32 kImg1Blocks     = 3;                     // 0x600
static const NVU32 kImg2Off        = 0x0E00;
static const NVU32 kImg2PcirBlocks = 2;                     // what its PCIR claims
static const NVU32 kImg2Blocks     = 8;                     // what its NPDE says: 0x1000
static const NVU32 kRomBytes       = 0x1E00;
static const NVU32 kExpansionOff   = 0x0600;                // 0xE00 - 0x800

static const NVU32 kPcirRel0       = 0x40;
static const NVU32 kPcirRel1       = 0x1C;
static const NVU32 kPcirRel2       = 0x20;
static const NVU32 kPcirLen        = 0x18;

static const NVU32 kBitOff         = 0x0100;
static const NVU32 kBiosDataOff    = 0x0180;
static const NVU32 kFalconDataOff  = 0x0190;
static const NVU32 kTableFile      = 0x1300;                // image 2, past block 2
static const NVU32 kDescFile       = 0x1400;
static const NVU32 kBiosVersion    = 0x94074E00u;

// The shared fixture's descriptor, signatures and ucode: rom[0x200, 0xBAC).
static const NVU32 kFixDescOff     = 0x200;
static const NVU32 kFixDescEnd     = 0xBAC;
static const NVU32 kFixDescSize    = 428;
static const NVU32 kFixDmemOff     = 0x200;                 // inside the stored image
static const NVU32 kFixDmemBytes   = 0x600;

struct ImageSpec {
    NVU32 offset;
    NVU32 romSig;
    NVU32 pcirRel;
    NVU32 dataSig;
    NVU32 pcirBlocks;
    NVU32 codeType;
    bool  pcirLast;
    bool  npde;
    NVU32 npdeRev;
    NVU32 npdeLen;
    NVU32 npdeBlocks;
    bool  npdeLast;
};

static NVU32 npdeFileOffset(const ImageSpec &s, NVU32 alignBase)
{
    // kernel_gsp_vbios_tu102.c:331 rounds the ABSOLUTE source offset.
    return ((alignBase + s.offset + s.pcirRel + kPcirLen + 0xFu) & ~(NVU32)0xFu) - alignBase;
}

static void putImage(Bytes &rom, const ImageSpec &s, NVU32 alignBase)
{
    put16(rom, s.offset, s.romSig);
    put16(rom, s.offset + NV_VBIOS_ROM_PCIR_PTR_OFFSET, s.pcirRel);

    NVU32 p = s.offset + s.pcirRel;
    put32(rom, p, s.dataSig);
    put16(rom, p + 0x04, 0x10DE);
    put16(rom, p + 0x06, 0x25A2);
    put16(rom, p + NV_VBIOS_PCIR_LEN_OFFSET, kPcirLen);
    put8(rom, p + 0x0D, 0x00);
    put8(rom, p + 0x0E, 0x02);
    put8(rom, p + 0x0F, 0x03);
    put16(rom, p + NV_VBIOS_PCIR_IMAGE_LEN_OFFSET, s.pcirBlocks);
    put8(rom, p + NV_VBIOS_PCIR_CODE_TYPE_OFFSET, s.codeType);
    put8(rom, p + NV_VBIOS_PCIR_LAST_IMAGE_OFFSET, s.pcirLast ? 0x80u : 0x00u);

    if (s.npde) {
        NVU32 n = npdeFileOffset(s, alignBase);
        put32(rom, n, NV_VBIOS_NPDE_SIGNATURE);
        put16(rom, n + NV_VBIOS_NPDE_REV_OFFSET, s.npdeRev);
        put16(rom, n + NV_VBIOS_NPDE_LEN_OFFSET, s.npdeLen);
        put16(rom, n + NV_VBIOS_NPDE_SUBIMAGE_LEN_OFFSET, s.npdeBlocks);
        put8(rom, n + NV_VBIOS_NPDE_LAST_IMAGE_OFFSET, s.npdeLast ? 0x80u : 0x00u);
    }
}

static ImageSpec specImage0(void)
{
    // PCIR says LAST, NPDE says NOT last: the real ROM's shape.
    ImageSpec s = { kImg0Off, NV_VBIOS_ROM_SIGNATURE, kPcirRel0, NV_VBIOS_PCIR_SIGNATURE,
                    kImg0Blocks, NV_VBIOS_CODE_TYPE_BASE, true,
                    true, NV_VBIOS_NPDE_REV_11, 20, kImg0Blocks, false };
    return s;
}

static ImageSpec specImage1(void)
{
    ImageSpec s = { kImg1Off, NV_VBIOS_ROM_SIGNATURE, kPcirRel1, NV_VBIOS_PCIR_SIGNATURE,
                    kImg1Blocks, 0x03, false,
                    false, 0, 0, 0, false };
    return s;
}

static ImageSpec specImage2(void)
{
    // NVIDIA's alternate signatures; NPDE length exceeds the PCIR length.
    ImageSpec s = { kImg2Off, NV_VBIOS_ROM_SIGNATURE_NV, kPcirRel2, NV_VBIOS_PCIR_SIGNATURE_NPDS,
                    kImg2PcirBlocks, NV_VBIOS_CODE_TYPE_EXT, false,
                    true, NV_VBIOS_NPDE_REV_11, 20, kImg2Blocks, true };
    return s;
}

static void putBit(Bytes &rom)
{
    // BIT header, 12 bytes, token size 6, two tokens.
    put16(rom, kBitOff + NV_FWSEC_BIT_HDR_ID_OFFSET, NV_FWSEC_BIT_HEADER_ID);
    put32(rom, kBitOff + NV_FWSEC_BIT_HDR_SIGNATURE_OFFSET, NV_FWSEC_BIT_HEADER_SIGNATURE);
    put16(rom, kBitOff + NV_FWSEC_BIT_HDR_BCD_VERSION_OFFSET, 0x0100);
    put8(rom, kBitOff + NV_FWSEC_BIT_HDR_HEADER_SIZE_OFFSET, NV_FWSEC_BIT_HDR_PACKED_SIZE);
    put8(rom, kBitOff + NV_FWSEC_BIT_HDR_TOKEN_SIZE_OFFSET, NV_FWSEC_BIT_TOKEN_SIZE_6);
    put8(rom, kBitOff + NV_FWSEC_BIT_HDR_TOKEN_ENTRIES_OFFSET, 2);
    put8(rom, kBitOff + NV_FWSEC_BIT_HDR_CHECKSUM_OFFSET, 0);
    NVU32 sum = 0;
    for (NVU32 j = 0; j < NV_FWSEC_BIT_HDR_PACKED_SIZE; ++j)
        sum += rom[kBitOff + j];
    put8(rom, kBitOff + NV_FWSEC_BIT_HDR_CHECKSUM_OFFSET, 0x100u - (sum & 0xFFu));

    NVU32 t0 = kBitOff + NV_FWSEC_BIT_HDR_PACKED_SIZE;
    put8(rom, t0 + 0, NV_FWSEC_BIT_TOKEN_BIOSDATA);
    put8(rom, t0 + 1, NV_FWSEC_BIOSDATA_VERSION_2);
    put16(rom, t0 + 2, 8);
    put16(rom, t0 + 4, kBiosDataOff);
    NVU32 t1 = t0 + NV_FWSEC_BIT_TOKEN_SIZE_6;
    put8(rom, t1 + 0, NV_FWSEC_BIT_TOKEN_FALCON_DATA);
    put8(rom, t1 + 1, NV_FWSEC_FALCON_DATA_VERSION_2);
    put16(rom, t1 + 2, NV_FWSEC_FALCON_DATA_V2_SIZE_4);
    put16(rom, t1 + 4, kFalconDataOff);                      // DataPtr: a FILE offset

    put32(rom, kBiosDataOff, kBiosVersion);
    put8(rom, kBiosDataOff + 4, 0x4B);

    // FalconUcodeTablePtr: EXPANSION-ROM-relative.
    put32(rom, kFalconDataOff, kTableFile - kExpansionOff);
}

static void putFalconTable(Bytes &rom)
{
    put8(rom, kTableFile + NV_FWSEC_TABLE_HDR_VERSION_OFFSET, NV_FWSEC_TABLE_HDR_V1_VERSION);
    put8(rom, kTableFile + NV_FWSEC_TABLE_HDR_HEADER_SIZE_OFFSET, NV_FWSEC_TABLE_HDR_V1_SIZE_6);
    put8(rom, kTableFile + NV_FWSEC_TABLE_HDR_ENTRY_SIZE_OFFSET, NV_FWSEC_TABLE_ENTRY_V1_SIZE_6);
    put8(rom, kTableFile + NV_FWSEC_TABLE_HDR_ENTRY_COUNT_OFFSET, 2);
    put8(rom, kTableFile + NV_FWSEC_TABLE_HDR_DESC_VERSION_OFFSET, NV_FWSEC_DESC_VERSION_V3);
    put8(rom, kTableFile + NV_FWSEC_TABLE_HDR_DESC_SIZE_OFFSET, NV_FWSEC_DESC_V3_SIZE_44);

    NVU32 e0 = kTableFile + NV_FWSEC_TABLE_HDR_V1_SIZE_6;
    put8(rom, e0 + NV_FWSEC_TABLE_ENTRY_APP_ID_OFFSET, 0x01);          // not FWSEC
    put8(rom, e0 + NV_FWSEC_TABLE_ENTRY_TARGET_ID_OFFSET, 0x07);
    put32(rom, e0 + NV_FWSEC_TABLE_ENTRY_DESC_PTR_OFFSET, 0x00000000);
    NVU32 e1 = e0 + NV_FWSEC_TABLE_ENTRY_V1_SIZE_6;
    put8(rom, e1 + NV_FWSEC_TABLE_ENTRY_APP_ID_OFFSET, NV_FWSEC_APPID_FWSEC_PROD);
    put8(rom, e1 + NV_FWSEC_TABLE_ENTRY_TARGET_ID_OFFSET, 0x07);
    put32(rom, e1 + NV_FWSEC_TABLE_ENTRY_DESC_PTR_OFFSET, kDescFile - kExpansionOff);
}

// The production fixture, built once. Its two own checks count here too.
static fwsec_test::Fixture gFix;
static bool gFixBuilt = false;

static void fixtureCheck(const char *label, bool ok)
{
    checkBool(label, ok, true);
}

static const fwsec_test::Fixture &fixture(void)
{
    if (!gFixBuilt) {
        gFix = fwsec_test::make(fixtureCheck);
        gFixBuilt = true;
    }
    return gFix;
}

//
// The standard three-image ROM. `alignBase` is where the ROM will sit inside
// its source (nonzero only behind an IFR header), because the NPDE position
// depends on it.
//
static Bytes buildRom(NVU32 alignBase)
{
    Bytes rom(kRomBytes, 0x00);
    // A recognisable fill so a byte fetched from the wrong place cannot pass
    // for the right one by both being zero.
    for (NVU32 i = 0; i < kRomBytes; ++i)
        rom[i] = (unsigned char)((i * 7u + 3u) & 0xFFu);
    // The NPDE probe windows of image 1 must not accidentally hold "NPDE".
    for (NVU32 i = kImg1Off; i < kImg1Off + 0x80; ++i)
        rom[i] = 0x00;

    putImage(rom, specImage0(), alignBase);
    putImage(rom, specImage1(), alignBase);
    putImage(rom, specImage2(), alignBase);
    putBit(rom);
    putFalconTable(rom);

    const fwsec_test::Fixture &f = fixture();
    for (NVU32 i = kFixDescOff; i < kFixDescEnd; ++i)
        rom[kDescFile + (i - kFixDescOff)] = f.rom[i];
    return rom;
}

// A fourth image after the extension image, so a source can end AFTER FWSEC.
static const NVU32 kImg3Off    = 0x1E00;
static const NVU32 kImg3Blocks = 2;
static const NVU32 kRom4Bytes  = 0x2200;

static Bytes buildRomFourImages(void)
{
    Bytes rom = buildRom(0);
    rom.resize(kRom4Bytes, 0x00);
    ImageSpec two = specImage2();
    two.npdeLast = false;
    putImage(rom, two, 0);
    ImageSpec three = { kImg3Off, NV_VBIOS_ROM_SIGNATURE_NV2, 0x1C, NV_VBIOS_PCIR_SIGNATURE_RGIS,
                        kImg3Blocks, 0x70, true, false, 0, 0, 0, false };
    putImage(rom, three, 0);
    return rom;
}

// ---------------------------------------------------------------------------
// Simulated ACPI _ROM.
// ---------------------------------------------------------------------------

struct AcpiCall {
    NVU32 offset;
    NVU32 length;
};

struct AcpiDevice {
    Bytes rom;
    bool  zeroFillPastEnd;    // answer every offset with a full buffer
    int   failAtCall;         // 0-based call index that returns false; -1 never
    int   overrunAtCall;      // call index that claims length + 1
    int   emptyAtCall;        // call index that returns an empty buffer
    std::vector<AcpiCall> calls;

    AcpiDevice() : zeroFillPastEnd(false), failAtCall(-1), overrunAtCall(-1),
                   emptyAtCall(-1) {}
};

static bool acpiRomCallback(void *ctx, NVU32 offset, NVU32 length,
                            unsigned char *dst, NVU32 *returnedBytes)
{
    AcpiDevice *d = (AcpiDevice *)ctx;
    int index = (int)d->calls.size();
    AcpiCall c = { offset, length };
    d->calls.push_back(c);

    if (index == d->failAtCall) {
        return false;
    }
    if (index == d->emptyAtCall) {
        *returnedBytes = 0;
        return true;
    }

    NVU32 have = (offset < sizeOf(d->rom)) ? sizeOf(d->rom) - offset : 0;
    NVU32 n = (have < length) ? have : length;
    for (NVU32 i = 0; i < n; ++i)
        dst[i] = d->rom[offset + i];
    if (d->zeroFillPastEnd) {
        for (NVU32 i = n; i < length; ++i)
            dst[i] = 0x00;
        n = length;
    }
    *returnedBytes = (index == d->overrunAtCall) ? length + 1 : n;
    return true;
}

// ---------------------------------------------------------------------------
// Simulated BAR0: a PROM window and one shadow-gate register.
// ---------------------------------------------------------------------------

static const NVU32 kGateReg      = 0x00088050;   // a test address, nothing more
static const NVU32 kGateMask     = 0x00000001;
static const NVU32 kGateOriginal = 0x00C0FFE1;   // gate bit set, other bits busy

struct BarEvent {
    bool  write;
    NVU32 offset;
    NVU32 value;
};

struct BarDevice {
    Bytes prom;               // contents of NV_PROM from offset 0; 0xFF beyond
    NVU32 gateValue;
    bool  gateUnreadable;     // the gate register answers all-ones
    bool  hideWhenShadowed;   // PROM answers all-ones while the gate bit is set
    int   ignoreWriteIndex;   // 0-based write that silently does not land; -1 none
    bool  promAllOnes;
    bool  promAllZero;
    NVU32 strayReads;
    NVU32 strayWrites;
    std::vector<BarEvent> journal;

    BarDevice() : gateValue(kGateOriginal), gateUnreadable(false),
                  hideWhenShadowed(false), ignoreWriteIndex(-1),
                  promAllOnes(false), promAllZero(false),
                  strayReads(0), strayWrites(0) {}

    NVU32 writeCount(void) const
    {
        NVU32 n = 0;
        for (size_t i = 0; i < journal.size(); ++i)
            if (journal[i].write) ++n;
        return n;
    }

    NVU32 readCount(void) const
    {
        return (NVU32)journal.size() - writeCount();
    }

    NVU32 promReadCount(void) const
    {
        NVU32 n = 0;
        for (size_t i = 0; i < journal.size(); ++i)
            if (!journal[i].write && journal[i].offset >= NV_VBIOS_PROM_DATA_BASE &&
                journal[i].offset < NV_VBIOS_PROM_DATA_BASE + NV_VBIOS_MAX_BYTES)
                ++n;
        return n;
    }

    // Index of the n-th write in the journal, or -1.
    int writeIndex(NVU32 nth) const
    {
        NVU32 seen = 0;
        for (size_t i = 0; i < journal.size(); ++i) {
            if (!journal[i].write) continue;
            if (seen == nth) return (int)i;
            ++seen;
        }
        return -1;
    }

    int firstPromRead(void) const
    {
        for (size_t i = 0; i < journal.size(); ++i)
            if (!journal[i].write && journal[i].offset >= NV_VBIOS_PROM_DATA_BASE)
                return (int)i;
        return -1;
    }

    int lastPromRead(void) const
    {
        int last = -1;
        for (size_t i = 0; i < journal.size(); ++i)
            if (!journal[i].write && journal[i].offset >= NV_VBIOS_PROM_DATA_BASE)
                last = (int)i;
        return last;
    }
};

static NVU32 barRead32(void *ctx, NVU32 offset)
{
    BarDevice *d = (BarDevice *)ctx;
    NVU32 value = 0xFFFFFFFFu;
    if (offset == kGateReg) {
        value = d->gateUnreadable ? 0xFFFFFFFFu : d->gateValue;
    } else if (offset >= NV_VBIOS_PROM_DATA_BASE &&
               offset < NV_VBIOS_PROM_DATA_BASE + NV_VBIOS_MAX_BYTES &&
               (offset & 3u) == 0) {
        NVU32 at = offset - NV_VBIOS_PROM_DATA_BASE;
        if (d->promAllZero) {
            value = 0;
        } else if (d->promAllOnes ||
                   (d->hideWhenShadowed && (d->gateValue & kGateMask) != 0)) {
            value = 0xFFFFFFFFu;
        } else {
            value = 0;
            for (NVU32 i = 0; i < 4; ++i) {
                NVU32 byte = (at + i < sizeOf(d->prom)) ? d->prom[at + i] : 0xFFu;
                value |= byte << (i * 8);
            }
        }
    } else {
        d->strayReads++;
    }
    BarEvent e = { false, offset, value };
    d->journal.push_back(e);
    return value;
}

static void barWrite32(void *ctx, NVU32 offset, NVU32 value)
{
    BarDevice *d = (BarDevice *)ctx;
    int index = (int)d->writeCount();
    BarEvent e = { true, offset, value };
    d->journal.push_back(e);
    if (offset != kGateReg) {
        d->strayWrites++;
        return;
    }
    if (index != d->ignoreWriteIndex) {
        d->gateValue = value;
    }
}

static NVVbiosAcquireIo acpiIo(AcpiDevice *d)
{
    NVVbiosAcquireIo io;
    io.acpiRom     = acpiRomCallback;
    io.read32      = nullptr;
    io.write32     = nullptr;
    io.ctx         = d;
    io.allowWrites = false;
    return io;
}

static NVVbiosAcquireIo barIo(BarDevice *d, bool allowWrites)
{
    NVVbiosAcquireIo io;
    io.acpiRom     = nullptr;
    io.read32      = barRead32;
    io.write32     = barWrite32;
    io.ctx         = d;
    io.allowWrites = allowWrites;
    return io;
}

static NVVbiosAcquirePolicy promPolicy(NVVbiosPromMode mode)
{
    NVVbiosAcquirePolicy p = nvVbiosAcquireDefaultPolicy();
    p.tryAcpiRom = false;
    p.promMode   = mode;
    if (mode == NV_VBIOS_PROM_MODE_SHADOW_GATE) {
        p.shadowGateRegister = kGateReg;
        p.shadowGateMask     = kGateMask;
    }
    return p;
}

static bool sameBytes(const unsigned char *a, const Bytes &b, NVU32 n)
{
    if (n > sizeOf(b)) return false;
    return std::memcmp(a, b.data(), n) == 0;
}

static const NVU32 kBufBytes = 0x4000;
static unsigned char gBufA[kBufBytes];
static unsigned char gBufB[kBufBytes];

static void poison(unsigned char *buf)
{
    std::memset(buf, 0xA5, kBufBytes);
}

// ---------------------------------------------------------------------------

static void testNames(void)
{
    section("names -- every verdict and source below its limit is named, distinctly");

    const char *unnamed = nvVbiosAcquireVerdictName(NV_VBIOS_ACQ_VERDICT_LIMIT);
    for (int v = 0; v < (int)NV_VBIOS_ACQ_VERDICT_LIMIT; ++v) {
        char label[64];
        std::snprintf(label, sizeof(label), "verdict %d is named", v);
        checkTrue(label, std::strcmp(nvVbiosAcquireVerdictName((NVVbiosAcquireVerdict)v),
                                     unnamed) != 0);
    }
    bool distinct = true;
    for (int a = 0; a < (int)NV_VBIOS_ACQ_VERDICT_LIMIT; ++a)
        for (int b = a + 1; b < (int)NV_VBIOS_ACQ_VERDICT_LIMIT; ++b)
            if (std::strcmp(nvVbiosAcquireVerdictName((NVVbiosAcquireVerdict)a),
                            nvVbiosAcquireVerdictName((NVVbiosAcquireVerdict)b)) == 0)
                distinct = false;
    checkTrue("no two verdicts share a name", distinct);
    checkU32("NV_VBIOS_ACQ_OK is 0", (NVU32)NV_VBIOS_ACQ_OK, 0);

    // The one string an operator is told to look for.
    checkText("the truncation verdict's text",
              nvVbiosAcquireVerdictName(NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA),
              "truncated: falcon data pointer beyond image");

    const char *unnamedSource = nvVbiosSourceName(NV_VBIOS_SOURCE_LIMIT);
    for (int s = 0; s < (int)NV_VBIOS_SOURCE_LIMIT; ++s) {
        char label[64];
        std::snprintf(label, sizeof(label), "source %d is named", s);
        checkTrue(label, std::strcmp(nvVbiosSourceName((NVVbiosSource)s), unnamedSource) != 0);
    }
}

static void testHelpers(void)
{
    section("helpers -- signature sets, expansion offset, hashes, default policy");

    checkBool("ROM signature 0xAA55", nvVbiosRomSignatureValid(0xAA55), true);
    checkBool("ROM signature 0x4E56 'VN'", nvVbiosRomSignatureValid(0x4E56), true);
    checkBool("ROM signature 0xBB77", nvVbiosRomSignatureValid(0xBB77), true);
    checkBool("ROM signature 0x55AA (byte-swapped) refused", nvVbiosRomSignatureValid(0x55AA), false);
    checkBool("ROM signature 0x0000 refused", nvVbiosRomSignatureValid(0x0000), false);
    checkBool("ROM signature 0xFFFF refused", nvVbiosRomSignatureValid(0xFFFF), false);

    checkBool("data signature PCIR", nvVbiosPcirSignatureValid(0x52494350u), true);
    checkBool("data signature NPDS", nvVbiosPcirSignatureValid(0x5344504Eu), true);
    checkBool("data signature RGIS", nvVbiosPcirSignatureValid(0x53494752u), true);
    checkBool("data signature NPDE is NOT a data structure",
              nvVbiosPcirSignatureValid(NV_VBIOS_NPDE_SIGNATURE), false);

    NVU32 off = 0x12345678u;
    checkBool("ext 0xE00, base 0x800", nvVbiosExpansionRomOffset(0xE00, 0x800, &off), true);
    checkU32("  offset is the gap", off, 0x600);
    checkBool("ext directly after base", nvVbiosExpansionRomOffset(0x800, 0x800, &off), true);
    checkU32("  offset 0", off, 0);
    off = 0x12345678u;
    checkBool("no extension image", nvVbiosExpansionRomOffset(0, 0x800, &off), true);
    checkU32("  offset 0", off, 0);
    off = 0x12345678u;
    checkBool("no base image", nvVbiosExpansionRomOffset(0xE00, 0, &off), true);
    checkU32("  offset 0", off, 0);
    off = 0x12345678u;
    checkBool("ext below the base image's end is refused",
              nvVbiosExpansionRomOffset(0x200, 0x800, &off), false);
    checkU32("  *out left unchanged", off, 0x12345678u);

    // FNV-1a 32 known answers.
    const unsigned char a[1] = { 'a' };
    const unsigned char foobar[6] = { 'f', 'o', 'o', 'b', 'a', 'r' };
    checkU32("FNV-1a of nothing is the offset basis", nvVbiosFnv1a32(a, 0), 0x811C9DC5u);
    checkU32("FNV-1a of 'a'", nvVbiosFnv1a32(a, 1), 0xE40C292Cu);
    checkU32("FNV-1a of 'foobar'", nvVbiosFnv1a32(foobar, 6), 0xBF9CF968u);
    checkU32("byte sum of 'foobar' mod 256", nvVbiosByteSum8(foobar, 6),
             (NVU32)(('f' + 'o' + 'o' + 'b' + 'a' + 'r') & 0xFF));

    NVVbiosAcquirePolicy p = nvVbiosAcquireDefaultPolicy();
    checkBool("default policy tries ACPI", p.tryAcpiRom, true);
    checkU32("default policy leaves PROM alone", (NVU32)p.promMode, (NVU32)NV_VBIOS_PROM_MODE_NONE);
    checkU32("default policy names no gate register", p.shadowGateRegister, NV_VBIOS_NONE);
    checkU32("default policy names no gate mask", p.shadowGateMask, 0);
    checkU32("default ceiling is OpenRM's 1 MB", p.maxBytes, 0x100000);
    checkU32("default image bound", p.maxImages, NV_VBIOS_MAX_IMAGES_POLICY);

    checkU32("the two gate candidates differ",
             (NVU32)(NV_VBIOS_SHADOW_GATE_REG_PCFG_0x50_UNVERIFIED !=
                     NV_VBIOS_SHADOW_GATE_REG_PBUS_NV_20_UNVERIFIED), 1);
}

static void checkStandardResult(const NVVbiosAcquireResult &r)
{
    checkU32("  imageBytes", r.imageBytes, kRomBytes);
    checkU32("  chainBytes", r.chainBytes, kRomBytes);
    checkBool("  chainComplete", r.chainComplete, true);
    checkU32("  imageCount", r.imageCount, 3);
    checkU32("  failOffset reads NONE", r.failOffset, NV_VBIOS_NONE);
    checkBool("  PCIR/NPDE last-image disagreement recorded", r.lastImageDisagree, true);
    checkU32("  baseRomBytes", r.baseRomBytes, kImg0Blocks * kBlock);
    checkU32("  extRomOffset", r.extRomOffset, kImg2Off);
    checkU32("  expansionRomOffset", r.expansionRomOffset, kExpansionOff);
    checkBool("  fwsecLookupRan", r.fwsecLookupRan, true);
    checkFwsec("  fwsecVerdict", r.fwsecVerdict, NV_FWSEC_OK);
    checkBool("  fwsecPresent", r.fwsecPresent, true);
    checkU32("  fwsec.bitOffset", r.fwsec.bitOffset, kBitOff);
    checkU32("  fwsec.tablePtr as stored", r.fwsec.tablePtr, kTableFile - kExpansionOff);
    checkU32("  fwsec.tableOffset read", r.fwsec.tableOffset, kTableFile);
    checkU32("  fwsec.entryIndex", r.fwsec.entryIndex, 1);
    checkU32("  fwsec.appId", r.fwsec.appId, NV_FWSEC_APPID_FWSEC_PROD);
    checkU32("  fwsec.descOffset read", r.fwsec.descOffset, kDescFile);
    checkU32("  fwsec.descVersion", r.fwsec.descVersion, NV_FWSEC_DESC_VERSION_V3);
    checkU32("  fwsec.descSize", r.fwsec.descSize, kFixDescSize);
    checkU32("  requiredBytes is the table header's end", r.requiredBytes,
             kTableFile + NV_FWSEC_TABLE_HDR_V1_SIZE_6);
}

static void testValidateImage(void)
{
    section("a held image -- the walk and the judgement with no source involved");

    Bytes rom = buildRom(0);
    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    NVVbiosAcquireResult r;

    checkVerdict("standard three-image ROM",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r), NV_VBIOS_ACQ_OK);
    checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_OK);
    checkU32("  source", (NVU32)r.source, (NVU32)NV_VBIOS_SOURCE_MEMORY);
    checkStandardResult(r);
    checkU32("  fnv1a32 matches an independent pass", r.fnv1a32,
             nvVbiosFnv1a32(rom.data(), kRomBytes));
    checkU32("  byteSum8 matches an independent pass", r.byteSum8,
             nvVbiosByteSum8(rom.data(), kRomBytes));
    checkU32("  no _ROM call", r.acpiCalls, 0);
    checkU32("  no register read", r.regReads, 0);
    checkU32("  no register write", r.regWrites, 0);

    // The stated length is not trusted in either direction.
    Bytes padded = rom;
    padded.resize(kRomBytes + 0x900, 0xEE);
    checkVerdict("same ROM with 0x900 trailing bytes",
                 nvVbiosValidateImage(padded.data(), sizeOf(padded), &policy, &r), NV_VBIOS_ACQ_OK);
    checkU32("  imageBytes is the chain's, not the buffer's", r.imageBytes, kRomBytes);
    checkU32("  hash covers the image only", r.fnv1a32, nvVbiosFnv1a32(rom.data(), kRomBytes));

    // The acquired image drives the PRODUCTION FWSEC-FRTS builder to the same
    // private DMEM the shared fixture gets from its own ROM.
    const fwsec_test::Fixture &f = fixture();
    NVFwsecFrtsInput in = { rom.data(), r.imageBytes, r.expansionRomOffset, false, 0, &f.meta };
    unsigned char dmem[kFixDmemBytes];
    std::memset(dmem, 0xCC, sizeof(dmem));
    NVFwsecFrtsPlan plan = {};
    checkU32("nvFwsecFrtsBuildDmem over the assembled image",
             (NVU32)nvFwsecFrtsBuildDmem(&in, dmem, (NVU32)sizeof(dmem), &plan),
             (NVU32)NV_FWSEC_FRTS_OK);
    checkU32("  its descriptor is the one the reader reported",
             plan.descriptor.descOffset, r.fwsec.descOffset);
    checkTrue("  DMEM bytes equal the shared fixture's prepared DMEM",
              std::memcmp(dmem, f.image.data() + kFixDmemOff, kFixDmemBytes) == 0);

    // Forgetting the expansion-ROM offset is silent in the lookup itself.
    NVFwsecDesc d;
    checkFwsec("nvFwsecLookup with offset 0 on this ROM does NOT find FWSEC",
               nvFwsecLookup(rom.data(), kRomBytes, 0, false, &d), NV_FWSEC_ERR_TABLE_VERSION);

    // A debug-fused lookup wants FWSEC_DBG, which this ROM does not carry.
    NVVbiosAcquirePolicy dbg = policy;
    dbg.useDebugFwsec = true;
    checkVerdict("debug-fused lookup on a production-only ROM",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &dbg, &r), NV_VBIOS_ACQ_ERR_NO_FWSEC);
    checkVerdict("  chainVerdict is still OK", r.chainVerdict, NV_VBIOS_ACQ_OK);
    checkFwsec("  fwsecVerdict says why", r.fwsecVerdict, NV_FWSEC_ERR_NO_FWSEC_ENTRY);
    checkBool("  fwsecPresent", r.fwsecPresent, false);
    checkU32("  imageBytes still the whole chain", r.imageBytes, kRomBytes);

    // Descriptor inside, ucode running off the end.
    Bytes fat = rom;
    put32(fat, kDescFile + 4, 0x00010000u);     // V3 StoredSize: 64 KiB
    checkVerdict("FWSEC StoredSize larger than the image",
                 nvVbiosValidateImage(fat.data(), sizeOf(fat), &policy, &r),
                 NV_VBIOS_ACQ_ERR_FWSEC_IMAGE_OUTSIDE);
    checkFwsec("  the descriptor itself was located", r.fwsecVerdict, NV_FWSEC_OK);
    checkBool("  fwsecPresent", r.fwsecPresent, false);

    // Null and empty arguments.
    checkVerdict("null result",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, nullptr),
                 NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
    checkVerdict("null image",
                 nvVbiosValidateImage(nullptr, sizeOf(rom), &policy, &r), NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
    checkVerdict("null policy",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), nullptr, &r), NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
    checkVerdict("zero-length image",
                 nvVbiosValidateImage(rom.data(), 0, &policy, &r), NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
    checkU32("  imageBytes", r.imageBytes, 0);
    checkBool("  fwsecLookupRan", r.fwsecLookupRan, false);
    checkU32("  expansionRomOffset reads NONE, not 0", r.expansionRomOffset, NV_VBIOS_NONE);
}

static void testChainRefusals(void)
{
    section("chain refusals -- one mutation of the good ROM each");

    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    NVVbiosAcquireResult r;
    Bytes rom;

    rom = buildRom(0);
    put16(rom, kImg0Off, 0x55AA);
    checkVerdict("image 0 without 0xAA55",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
    checkU32("  failOffset", r.failOffset, kImg0Off);
    checkU32("  imageCount", r.imageCount, 0);
    checkU32("  imageBytes", r.imageBytes, 0);
    checkBool("  fwsecLookupRan", r.fwsecLookupRan, false);
    checkU32("  chainBytes reads NONE", r.chainBytes, NV_VBIOS_NONE);

    // A later image without a signature: the complete part is still judged,
    // and its BIT pointer names bytes past it.
    rom = buildRom(0);
    put16(rom, kImg1Off, 0x0000);
    checkVerdict("image 1 without a ROM signature",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
    checkVerdict("  chainVerdict keeps the cause", r.chainVerdict, NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
    checkU32("  failOffset", r.failOffset, kImg1Off);
    checkU32("  imageBytes is image 0 only", r.imageBytes, kImg0Blocks * kBlock);
    checkU32("  imageCount", r.imageCount, 1);
    checkBool("  chainComplete", r.chainComplete, false);
    checkFwsec("  fwsecVerdict", r.fwsecVerdict, NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkBool("  fwsecPresent", r.fwsecPresent, false);

    rom = buildRom(0);
    put32(rom, kImg0Off + kPcirRel0, 0x52494351u);
    checkVerdict("image 0 data structure signature 'QCIR'",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_PCIR_SIGNATURE);
    checkU32("  failOffset is the PCIR", r.failOffset, kImg0Off + kPcirRel0);

    // PCIR pointer past the end of the source.
    rom = buildRom(0);
    put16(rom, kImg0Off + NV_VBIOS_ROM_PCIR_PTR_OFFSET, 0xFFF0);
    checkVerdict("PCIR pointer 0xFFF0 in a 0x1E00-byte source",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE);
    checkU32("  failOffset", r.failOffset, 0xFFF0);
    checkU32("  imageCount", r.imageCount, 0);

    // PCIR pointer inside the source but outside the image it describes:
    // image 1 is 0x600 bytes and its pointer names image 2's PCIR.
    rom = buildRom(0);
    put16(rom, kImg1Off + NV_VBIOS_ROM_PCIR_PTR_OFFSET, (kImg2Off + kPcirRel2) - kImg1Off);
    put16(rom, kImg2Off + kPcirRel2 + NV_VBIOS_PCIR_IMAGE_LEN_OFFSET, kImg1Blocks);
    put32(rom, npdeFileOffset(specImage2(), 0), 0x00000000u);   // so that length stands
    checkVerdict("PCIR pointer past its own image's length",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE);
    checkU32("  failOffset", r.failOffset, kImg2Off + kPcirRel2);

    // Last readable byte of the PCIR exactly on the image end is inside.
    {
        Bytes tiny(kBlock, 0x00);
        ImageSpec s = { 0, NV_VBIOS_ROM_SIGNATURE, kBlock - NV_VBIOS_PCIR_READ_BYTES,
                        NV_VBIOS_PCIR_SIGNATURE, 1, NV_VBIOS_CODE_TYPE_BASE, true,
                        false, 0, 0, 0, false };
        putImage(tiny, s, 0);
        checkVerdict("PCIR ending on its image's last byte: chain accepted",
                     nvVbiosValidateImage(tiny.data(), sizeOf(tiny), &policy, &r),
                     NV_VBIOS_ACQ_ERR_NO_FWSEC);
        checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_OK);
        checkU32("  imageBytes", r.imageBytes, kBlock);
        checkFwsec("  no BIT header in a blank image", r.fwsecVerdict, NV_FWSEC_ERR_NO_BIT_HEADER);
    }

    rom = buildRom(0);
    put16(rom, kImg1Off + kPcirRel1 + NV_VBIOS_PCIR_IMAGE_LEN_OFFSET, 0);
    checkVerdict("image 1 declares zero blocks",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_IMAGE_LENGTH_ZERO);
    checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_IMAGE_LENGTH_ZERO);
    checkU32("  failOffset", r.failOffset, kImg1Off);
    checkU32("  imageBytes is image 0 only", r.imageBytes, kImg0Blocks * kBlock);
    // A malformed chain is not "a missing next image": the refusal stands
    // even though the lookup, run for the record, found the table off-image.
    checkFwsec("  fwsecVerdict is on record all the same", r.fwsecVerdict,
               NV_FWSEC_ERR_TABLE_OUTSIDE);

    // And with FWSEC inside the complete part it stands just the same.
    rom = buildRomFourImages();
    put16(rom, kImg3Off + 0x1C + NV_VBIOS_PCIR_IMAGE_LEN_OFFSET, 0);
    checkVerdict("image 3 declares zero blocks, FWSEC already complete",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_IMAGE_LENGTH_ZERO);
    checkFwsec("  the lookup still ran and succeeded", r.fwsecVerdict, NV_FWSEC_OK);
    checkBool("  but fwsecPresent stays false on an incomplete chain", r.fwsecPresent, false);
    checkU32("  imageBytes is the three complete images", r.imageBytes, kRomBytes);

    // Image bound.
    rom = buildRom(0);
    NVVbiosAcquirePolicy two = policy;
    two.maxImages = 2;
    checkVerdict("three images against a bound of 2",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &two, &r),
                 NV_VBIOS_ACQ_ERR_TOO_MANY_IMAGES);
    checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_TOO_MANY_IMAGES);
    checkU32("  failOffset is the image it would not enter", r.failOffset, kImg2Off);
    checkU32("  imageBytes", r.imageBytes, kImg2Off);
    checkU32("  imageCount", r.imageCount, 2);
    NVVbiosAcquirePolicy three = policy;
    three.maxImages = 3;
    checkVerdict("three images against a bound of 3",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &three, &r), NV_VBIOS_ACQ_OK);

    // A chain that never ends: every image says "not last".
    {
        const NVU32 count = NV_VBIOS_MAX_IMAGES_POLICY + 4;
        Bytes endless(count * kBlock, 0x00);
        for (NVU32 i = 0; i < count; ++i) {
            ImageSpec s = { i * kBlock, NV_VBIOS_ROM_SIGNATURE, 0x1C, NV_VBIOS_PCIR_SIGNATURE,
                            1, 0x03, false, false, 0, 0, 0, false };
            putImage(endless, s, 0);
        }
        checkVerdict("twenty images, none marked last",
                     nvVbiosValidateImage(endless.data(), sizeOf(endless), &policy, &r),
                     NV_VBIOS_ACQ_ERR_TOO_MANY_IMAGES);
        checkU32("  stopped at the policy bound", r.imageCount, NV_VBIOS_MAX_IMAGES_POLICY);
        checkU32("  failOffset", r.failOffset, NV_VBIOS_MAX_IMAGES_POLICY * kBlock);
    }

    // Extension image below the end of the base image.
    {
        Bytes odd(6 * kBlock, 0x00);
        ImageSpec a = { 0, NV_VBIOS_ROM_SIGNATURE, 0x1C, NV_VBIOS_PCIR_SIGNATURE,
                        1, 0x03, false, false, 0, 0, 0, false };
        ImageSpec b = { kBlock, NV_VBIOS_ROM_SIGNATURE_NV, 0x1C, NV_VBIOS_PCIR_SIGNATURE_NPDS,
                        1, NV_VBIOS_CODE_TYPE_EXT, false, false, 0, 0, 0, false };
        ImageSpec c = { 2 * kBlock, NV_VBIOS_ROM_SIGNATURE, 0x1C, NV_VBIOS_PCIR_SIGNATURE,
                        4, NV_VBIOS_CODE_TYPE_BASE, true, false, 0, 0, 0, false };
        putImage(odd, a, 0);
        putImage(odd, b, 0);
        putImage(odd, c, 0);
        checkVerdict("extension at 0x200 with a 0x800-byte base image",
                     nvVbiosValidateImage(odd.data(), sizeOf(odd), &policy, &r),
                     NV_VBIOS_ACQ_ERR_CHAIN_LAYOUT);
        checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_OK);
        checkBool("  fwsecLookupRan", r.fwsecLookupRan, false);
        checkU32("  expansionRomOffset reads NONE", r.expansionRomOffset, NV_VBIOS_NONE);
    }
}

static void testNpde(void)
{
    section("NPDE -- which of the two length and last-image claims is believed");

    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    NVVbiosAcquireResult r;
    Bytes rom;

    // Revision 1.0 is accepted exactly as 1.1 is.
    rom = buildRom(0);
    {
        ImageSpec s = specImage2();
        s.npdeRev = NV_VBIOS_NPDE_REV_10;
        putImage(rom, s, 0);
    }
    checkVerdict("image 2 NPDE revision 1.0",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r), NV_VBIOS_ACQ_OK);
    checkU32("  imageBytes", r.imageBytes, kRomBytes);

    // An unknown revision is ignored and the PCIR fields stand: 2 blocks,
    // not last -- so the walk lands inside image 2 looking for an image 3.
    rom = buildRom(0);
    {
        ImageSpec s = specImage2();
        s.npdeRev = 0x0200;
        putImage(rom, s, 0);
    }
    checkVerdict("image 2 NPDE revision 2.0 is not believed",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
    checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
    checkU32("  failOffset is where the PCIR length points", r.failOffset,
             kImg2Off + kImg2PcirBlocks * kBlock);
    checkU32("  imageBytes follows the PCIR length", r.imageBytes,
             kImg2Off + kImg2PcirBlocks * kBlock);

    // No NPDE on image 0: its PCIR says last, so the chain is one image and
    // "complete" -- and the BIT pointer still leaves it.
    rom = buildRom(0);
    {
        ImageSpec s = specImage0();
        put32(rom, npdeFileOffset(s, 0), 0x00000000u);
    }
    checkVerdict("image 0 with no NPDE: PCIR says last",
                 nvVbiosValidateImage(rom.data(), sizeOf(rom), &policy, &r),
                 NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
    checkVerdict("  chainVerdict is OK: complete by its own account", r.chainVerdict, NV_VBIOS_ACQ_OK);
    checkBool("  chainComplete", r.chainComplete, true);
    checkU32("  chainBytes", r.chainBytes, kImg0Blocks * kBlock);
    checkBool("  no disagreement without an NPDE", r.lastImageDisagree, false);
    checkU32("  requiredBytes exceeds the image", (NVU32)(r.requiredBytes > r.imageBytes), 1);

    // NPDE too short to carry a last-image byte, sub-image shorter than the
    // PCIR image: OpenRM forces "not last" (kernel_gsp_vbios_tu102.c:360-363).
    {
        Bytes pair(4 * kBlock, 0x00);
        ImageSpec a = { 0, NV_VBIOS_ROM_SIGNATURE, 0x1C, NV_VBIOS_PCIR_SIGNATURE,
                        3, NV_VBIOS_CODE_TYPE_BASE, true,
                        true, NV_VBIOS_NPDE_REV_11, 10, 2, true };
        ImageSpec b = { 2 * kBlock, NV_VBIOS_ROM_SIGNATURE, 0x1C, NV_VBIOS_PCIR_SIGNATURE,
                        2, 0x03, true, false, 0, 0, 0, false };
        putImage(pair, a, 0);
        putImage(pair, b, 0);
        checkVerdict("NPDE length 10, sub-image 2 < PCIR 3",
                     nvVbiosValidateImage(pair.data(), sizeOf(pair), &policy, &r),
                     NV_VBIOS_ACQ_ERR_NO_FWSEC);
        checkU32("  both images walked", r.imageCount, 2);
        checkU32("  image 0 took the NPDE's two blocks", r.imageBytes, 4 * kBlock);
        checkBool("  forced not-last disagrees with the PCIR bit", r.lastImageDisagree, true);

        // Same NPDE, length 11: now its last-image byte IS read, and it says last.
        put16(pair, npdeFileOffset(a, 0) + NV_VBIOS_NPDE_LEN_OFFSET, 11);
        checkVerdict("NPDE length 11: its last-image byte is believed",
                     nvVbiosValidateImage(pair.data(), sizeOf(pair), &policy, &r),
                     NV_VBIOS_ACQ_ERR_NO_FWSEC);
        checkU32("  one image", r.imageCount, 1);
        checkU32("  of two blocks", r.imageBytes, 2 * kBlock);
        checkBool("  agrees with the PCIR bit", r.lastImageDisagree, false);
    }
}

static void testAcpi(void)
{
    section("ACPI _ROM -- lazy chunked fetch, and every way the source can misbehave");

    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    NVVbiosAcquireResult r;

    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        NVVbiosAcquireIo io = acpiIo(&dev);
        poison(gBufA);
        checkVerdict("standard ROM through _ROM",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  source", (NVU32)r.source, (NVU32)NV_VBIOS_SOURCE_ACPI_ROM);
        checkStandardResult(r);
        checkTrue("  buffer holds the ROM byte for byte", sameBytes(gBufA, dev.rom, kRomBytes));
        checkU32("  two _ROM calls for 0x1E00 bytes", (NVU32)dev.calls.size(), 2);
        checkU32("  acpiCalls agrees with the device", r.acpiCalls, (NVU32)dev.calls.size());
        checkU32("  call 0 offset", dev.calls[0].offset, 0);
        checkU32("  call 0 length", dev.calls[0].length, NV_VBIOS_ACPI_ROM_CHUNK_BYTES);
        checkU32("  call 1 offset", dev.calls[1].offset, 0x1000);
        checkU32("  call 1 length", dev.calls[1].length, NV_VBIOS_ACPI_ROM_CHUNK_BYTES);
        checkU32("  fetchedBytes", r.fetchedBytes, kRomBytes);
        checkU32("  byte past the image untouched", gBufA[kRomBytes], 0xA5);
        checkU32("  zero register reads", r.regReads, 0);
        checkU32("  zero register writes", r.regWrites, 0);
    }

    // A firmware that answers every offset with a full buffer of zeros must
    // not be read to the ceiling: only the chain decides how far to go.
    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        dev.zeroFillPastEnd = true;
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("_ROM that zero-fills past its end",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  still exactly two calls", (NVU32)dev.calls.size(), 2);
        checkU32("  imageBytes is the chain's", r.imageBytes, kRomBytes);
        checkU32("  fetchedBytes is two whole chunks", r.fetchedBytes, 0x2000);
    }

    // The ceiling, on both sides of the exact fit.
    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        NVVbiosAcquireIo io = acpiIo(&dev);
        NVVbiosAcquirePolicy tight = policy;
        tight.maxBytes = kRomBytes;
        checkVerdict("ceiling exactly the image size",
                     nvVbiosAcquireFromAcpiRom(&io, &tight, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  second call asked only for what was left", dev.calls[1].length,
                 kRomBytes - 0x1000);

        dev.calls.clear();
        tight.maxBytes = kRomBytes - 1;
        checkVerdict("ceiling one byte under the image size",
                     nvVbiosAcquireFromAcpiRom(&io, &tight, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_CEILING);
        checkU32("  failOffset is the image that does not fit", r.failOffset, kImg2Off);
        checkU32("  imageBytes is the two images that did", r.imageBytes, kImg2Off);
        checkBool("  chainComplete", r.chainComplete, false);
        checkU32("  nothing fetched past the ceiling",
                 (NVU32)(r.fetchedBytes <= tight.maxBytes), 1);

        dev.calls.clear();
        checkVerdict("buffer capacity under the image size",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, 0x1000, &r),
                     NV_VBIOS_ACQ_ERR_CEILING);
        checkU32("  one call, of the capacity", dev.calls[0].length, 0x1000);
        checkU32("  and no second", (NVU32)dev.calls.size(), 1);
    }

    // Short read mid-chain, before FWSEC: the falcon pointer is the evidence.
    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        dev.rom.resize(0x1700);
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("source ends inside the extension image",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkU32("  failOffset", r.failOffset, kImg2Off);
        checkU32("  imageBytes stops at the last COMPLETE image", r.imageBytes, kImg2Off);
        checkU32("  fetchedBytes is what arrived", r.fetchedBytes, 0x1700);
        checkU32("  imageCount includes the image whose header decoded", r.imageCount, 3);
        checkU32("  expansionRomOffset still computed from the headers", r.expansionRomOffset,
                 kExpansionOff);
        checkFwsec("  fwsecVerdict", r.fwsecVerdict, NV_FWSEC_ERR_TABLE_OUTSIDE);
        checkBool("  fwsecPresent", r.fwsecPresent, false);
        checkU32("  no call after the short one", (NVU32)dev.calls.size(), 2);
    }

    // Short read mid-chain, AFTER FWSEC: not truncated-falcon, still not OK.
    {
        AcpiDevice dev;
        dev.rom = buildRomFourImages();
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("four-image ROM, complete",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  imageBytes", r.imageBytes, kRom4Bytes);
        checkU32("  imageCount", r.imageCount, 4);

        dev.calls.clear();
        dev.rom.resize(kImg3Off + 0x100);
        checkVerdict("same ROM, source ends inside image 3",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkU32("  failOffset", r.failOffset, kImg3Off);
        checkU32("  imageBytes", r.imageBytes, kRomBytes);
        checkFwsec("  FWSEC was located in the complete part", r.fwsecVerdict, NV_FWSEC_OK);
        checkBool("  fwsecPresent is false: the ROM is incomplete", r.fwsecPresent, false);

        dev.calls.clear();
        dev.rom.resize(kImg3Off + 8);
        checkVerdict("source ends inside image 3's header",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkU32("  imageCount excludes the header that did not arrive", r.imageCount, 3);
    }

    // The source ends inside image 0, before its NPDE.
    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        dev.rom.resize(0x5A);
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("source ends between image 0's PCIR and its NPDE",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkU32("  imageBytes", r.imageBytes, 0);
        checkBool("  fwsecLookupRan", r.fwsecLookupRan, false);

        dev.calls.clear();
        dev.rom.resize(0x30);
        checkVerdict("source ends before image 0's PCIR",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE);

        dev.calls.clear();
        dev.rom.resize(0x10);
        checkVerdict("source ends inside image 0's header",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkU32("  failOffset", r.failOffset, 0);
    }

    // _ROM returning MORE than asked.
    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        dev.overrunAtCall = 0;
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("_ROM answers the first call with length + 1",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_OVERRUN);
        checkU32("  nothing accepted", r.fetchedBytes, 0);
        checkU32("  imageBytes", r.imageBytes, 0);
        checkU32("  no further call", (NVU32)dev.calls.size(), 1);

        dev.calls.clear();
        dev.overrunAtCall = 1;
        checkVerdict("_ROM over-answers the second call",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_OVERRUN);
        checkU32("  only the first chunk accepted", r.fetchedBytes, 0x1000);
        checkU32("  imageBytes is the images that completed inside it", r.imageBytes, kImg2Off);
        checkU32("  no further call", (NVU32)dev.calls.size(), 2);
        checkVerdict("  an overrun is never refined into 'truncated'", r.chainVerdict,
                     NV_VBIOS_ACQ_ERR_SOURCE_OVERRUN);
    }

    // Outright failure, an empty first answer, and a failure mid-stream.
    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        dev.failAtCall = 0;
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("_ROM evaluation fails on the first call",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_UNAVAILABLE);
        checkU32("  exactly one call", (NVU32)dev.calls.size(), 1);

        dev.calls.clear();
        dev.failAtCall = -1;
        dev.emptyAtCall = 0;
        checkVerdict("_ROM answers the first call with an empty buffer",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_UNAVAILABLE);
        checkU32("  exactly one call", (NVU32)dev.calls.size(), 1);

        dev.calls.clear();
        dev.emptyAtCall = -1;
        dev.failAtCall = 1;
        checkVerdict("_ROM evaluation fails on the second call",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkU32("  fetchedBytes is the first chunk", r.fetchedBytes, 0x1000);
        checkU32("  no retry", (NVU32)dev.calls.size(), 2);
    }

    // Source ruled out: zero calls.
    {
        AcpiDevice dev;
        dev.rom = buildRom(0);
        NVVbiosAcquireIo io = acpiIo(&dev);
        NVVbiosAcquirePolicy off = policy;
        off.tryAcpiRom = false;
        checkVerdict("policy does not ask for ACPI",
                     nvVbiosAcquireFromAcpiRom(&io, &off, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_DISABLED);
        checkU32("  zero calls", (NVU32)dev.calls.size(), 0);

        io.acpiRom = nullptr;
        checkVerdict("no _ROM callback",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_DISABLED);

        io = acpiIo(&dev);
        checkVerdict("null io",
                     nvVbiosAcquireFromAcpiRom(nullptr, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkVerdict("null buffer",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, nullptr, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkVerdict("zero capacity",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, 0, &r),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkVerdict("null result",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gBufA, kBufBytes, nullptr),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        NVVbiosAcquirePolicy zero = policy;
        zero.maxBytes = 0;
        checkVerdict("zero ceiling",
                     nvVbiosAcquireFromAcpiRom(&io, &zero, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkU32("  zero calls across all five", (NVU32)dev.calls.size(), 0);
    }
}

static void checkNoStrayAccess(const BarDevice &dev)
{
    checkU32("  no read outside PROM and the gate register", dev.strayReads, 0);
    checkU32("  no write outside the gate register", dev.strayWrites, 0);
}

static void testPromReadOnly(void)
{
    section("PROM read-only -- the OpenRM path: aligned word reads, zero writes");

    NVVbiosAcquirePolicy policy = promPolicy(NV_VBIOS_PROM_MODE_READ_ONLY);
    NVVbiosAcquireResult r;

    {
        BarDevice dev;
        dev.prom = buildRom(0);
        NVVbiosAcquireIo io = barIo(&dev, false);
        poison(gBufA);
        checkVerdict("standard ROM at PROM offset 0",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  source", (NVU32)r.source, (NVU32)NV_VBIOS_SOURCE_PROM);
        checkStandardResult(r);
        checkTrue("  buffer holds the ROM byte for byte", sameBytes(gBufA, dev.prom, kRomBytes));
        checkU32("  promImageOffset", r.promImageOffset, 0);
        checkU32("  ifrVersion reads NONE", r.ifrVersion, NV_VBIOS_NONE);
        checkU32("  reads: one probe + one per image word", dev.readCount(), 1 + kRomBytes / 4);
        checkU32("  regReads agrees with the device", r.regReads, dev.readCount());
        checkU32("  ZERO writes reached the device", dev.writeCount(), 0);
        checkU32("  regWrites", r.regWrites, 0);
        checkBool("  gate never read", r.gateWasRead, false);
        checkNoStrayAccess(dev);
        checkU32("  first read is NV_PROM_DATA(0)", dev.journal[0].offset, 0x00300000);
        checkU32("  last read is the image's last word", dev.journal.back().offset,
                 0x00300000 + kRomBytes - 4);
        checkU32("  byte past the image untouched", gBufA[kRomBytes], 0xA5);
    }

    // Writes are impossible in this mode whatever the caller allows.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        NVVbiosAcquireIo io = barIo(&dev, true);
        checkVerdict("read-only mode with writes allowed",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  still zero writes", dev.writeCount(), 0);
    }

    // IFR version 1, image offset 16-aligned.
    {
        const NVU32 at = 0x400;
        BarDevice dev;
        dev.prom.assign(at, 0x00);
        Bytes rom = buildRom(at);
        dev.prom.insert(dev.prom.end(), rom.begin(), rom.end());
        put32(dev.prom, 0x00, NV_VBIOS_IFR_SIGNATURE);
        put32(dev.prom, 0x04, (0x01u << 8) | (0x30u << 16));
        put32(dev.prom, 0x34, at);
        NVVbiosAcquireIo io = barIo(&dev, false);
        checkVerdict("IFR v1 header, ROM at 0x400",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  promImageOffset", r.promImageOffset, at);
        checkU32("  ifrVersion", r.ifrVersion, 1);
        checkU32("  imageBytes", r.imageBytes, kRomBytes);
        checkTrue("  buffer starts at the ROM, not at the IFR", sameBytes(gBufA, rom, kRomBytes));
        checkU32("  reads: three IFR words, the pointer, the image", dev.readCount(),
                 4 + kRomBytes / 4);
        checkNoStrayAccess(dev);
    }

    // IFR version 2, image offset 4-aligned but NOT 16-aligned, pointer read
    // UNALIGNED: the NPDE rounding is on the absolute PROM offset.
    {
        const NVU32 at = 0x404;
        BarDevice dev;
        dev.prom.assign(at, 0x00);
        Bytes rom = buildRom(at);
        dev.prom.insert(dev.prom.end(), rom.begin(), rom.end());
        put32(dev.prom, 0x00, NV_VBIOS_IFR_SIGNATURE);
        put32(dev.prom, 0x04, (0x02u << 8) | (0x31u << 16));
        put32(dev.prom, 0x35, at);
        NVVbiosAcquireIo io = barIo(&dev, false);
        checkVerdict("IFR v2 header, ROM at 0x404, pointer at 0x35",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  promImageOffset", r.promImageOffset, at);
        checkU32("  ifrVersion", r.ifrVersion, 2);
        checkU32("  imageCount", r.imageCount, 3);
        checkTrue("  buffer holds the ROM", sameBytes(gBufA, rom, kRomBytes));
        checkU32("  reads: three IFR words, TWO for the unaligned pointer, the image",
                 dev.readCount(), 5 + kRomBytes / 4);
        NVVbiosAcquireResult held = {};
        checkVerdict("held ROM reproduces the same walk at the original PROM offset",
                     nvVbiosValidateImageAtOffset(gBufA, r.imageBytes, &policy, r.promImageOffset, &held),
                     NV_VBIOS_ACQ_OK);
        checkTrue("  same bytes, image count, expansion rebase and descriptor",
                  held.fnv1a32 == r.fnv1a32 && held.imageCount == r.imageCount &&
                  held.expansionRomOffset == r.expansionRomOffset && held.fwsec.descOffset == r.fwsec.descOffset);
        checkTrue("  losing the PROM offset loses the valid chain",
                  nvVbiosValidateImage(gBufA, r.imageBytes, &policy, &held) != NV_VBIOS_ACQ_OK);

        // The same ROM bytes built for alignment base 0 put image 0's NPDE
        // somewhere else, so behind this IFR it is not found: one image.
        Bytes wrong = buildRom(0);
        for (NVU32 i = 0; i < kRomBytes; ++i)
            dev.prom[at + i] = wrong[i];
        dev.journal.clear();
        checkVerdict("ROM built for base 0 behind the 0x404 IFR",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkU32("  image 0's NPDE was not where the rounding looks", r.imageCount, 1);
        checkVerdict("  so the PCIR's 'last' stood", r.chainVerdict, NV_VBIOS_ACQ_OK);
    }

    // IFR version 3: flash status offset, ROM directory, image pointer.
    {
        const NVU32 at = 0x2000;
        BarDevice dev;
        dev.prom.assign(at, 0x00);
        Bytes rom = buildRom(at);
        dev.prom.insert(dev.prom.end(), rom.begin(), rom.end());
        put32(dev.prom, 0x00, NV_VBIOS_IFR_SIGNATURE);
        put32(dev.prom, 0x04, (0x03u << 8));
        put32(dev.prom, 0x08, 0x00000080u);          // TOTAL_DATA_SIZE
        put32(dev.prom, 0x80, 0x00000100u);          // flash status offset
        put32(dev.prom, 0x1100, NV_VBIOS_ROM_DIRECTORY_SIGNATURE);
        put32(dev.prom, 0x1108, at);
        NVVbiosAcquireIo io = barIo(&dev, false);
        checkVerdict("IFR v3 header, ROM directory, ROM at 0x2000",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  promImageOffset", r.promImageOffset, at);
        checkU32("  ifrVersion", r.ifrVersion, 3);
        checkTrue("  buffer holds the ROM", sameBytes(gBufA, rom, kRomBytes));

        put32(dev.prom, 0x1100, 0x44524653u);
        checkVerdict("IFR v3 without the RFRD directory signature",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_IFR_INVALID);
        checkU32("  imageBytes", r.imageBytes, 0);
        checkU32("  promImageOffset reads NONE", r.promImageOffset, NV_VBIOS_NONE);

        put32(dev.prom, 0x1100, NV_VBIOS_ROM_DIRECTORY_SIGNATURE);
        put32(dev.prom, 0x1108, at + 2);
        checkVerdict("IFR v3 naming an image offset that is not 4-aligned",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_IFR_INVALID);

        put32(dev.prom, 0x1108, 0x00100000u);
        checkVerdict("IFR v3 naming an image offset at the end of the window",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_IFR_INVALID);

        put32(dev.prom, 0x1108, 0x00000008u);
        checkVerdict("IFR v3 naming an image offset inside its own header",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_IFR_INVALID);

        put32(dev.prom, 0x04, (0x04u << 8));
        checkVerdict("IFR version 4",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_IFR_VERSION);
        checkU32("  the version it saw is reported", r.ifrVersion, 4);

        put32(dev.prom, 0x04, (0x03u << 8));
        put32(dev.prom, 0x80, 0x000FFFFEu);
        checkVerdict("IFR v3 whose directory lies past the 1 MB window",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_IFR_INVALID);
        checkNoStrayAccess(dev);
    }

    // Dead reads and a PROM that is neither a ROM nor an IFR.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.promAllOnes = true;
        NVVbiosAcquireIo io = barIo(&dev, false);
        checkVerdict("PROM answers all-ones",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_PROM_DEAD_READ);
        checkU32("  exactly one read: it stopped at once", dev.readCount(), 1);
        checkU32("  imageBytes", r.imageBytes, 0);

        dev.journal.clear();
        dev.promAllOnes = false;
        dev.promAllZero = true;
        checkVerdict("PROM answers all-zeroes",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_PROM_DEAD_READ);
        checkU32("  exactly one read", dev.readCount(), 1);

        dev.journal.clear();
        dev.promAllZero = false;
        put16(dev.prom, 0, 0x1234);
        checkVerdict("PROM word 0 is neither a ROM signature nor NVGI",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
        checkU32("  exactly one read", dev.readCount(), 1);
    }

    // A chain that claims more than the 1 MB window is refused BEFORE the
    // megabyte is read.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        ImageSpec s = specImage0();
        s.npdeBlocks = 0x0900;                       // 0x120000 bytes
        putImage(dev.prom, s, 0);
        NVVbiosAcquireIo io = barIo(&dev, false);
        NVVbiosAcquirePolicy wide = policy;
        wide.maxBytes = 0x00400000;
        static unsigned char big[0x2000];
        checkVerdict("image 0 claims 0x120000 bytes through PROM",
                     nvVbiosAcquireFromProm(&io, &wide, big, (NVU32)sizeof(big), &r),
                     NV_VBIOS_ACQ_ERR_CEILING);
        checkU32("  only the headers were read", (NVU32)(dev.readCount() < 64), 1);
        checkU32("  imageBytes", r.imageBytes, 0);
    }

    // Source ruled out.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        NVVbiosAcquireIo io = barIo(&dev, false);
        NVVbiosAcquirePolicy none = promPolicy(NV_VBIOS_PROM_MODE_NONE);
        checkVerdict("policy does not ask for PROM",
                     nvVbiosAcquireFromProm(&io, &none, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_DISABLED);
        io.read32 = nullptr;
        checkVerdict("no read callback",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_SOURCE_DISABLED);
        io = barIo(&dev, false);
        checkVerdict("capacity under one word",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, 3, &r),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkVerdict("null result",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, nullptr),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkU32("  zero accesses across all four", (NVU32)dev.journal.size(), 0);
    }
}

//
// The gate invariant, asserted the same way after every scenario: a clear
// that was issued is followed by a restore of the original word, and nothing
// else is ever written.
//
static void checkGatePairing(const BarDevice &dev, const NVVbiosAcquireResult &r,
                             NVU32 expectedWrites)
{
    checkU32("  writes that reached the device", dev.writeCount(), expectedWrites);
    checkU32("  regWrites agrees", r.regWrites, expectedWrites);
    checkBool("  never exactly one write", dev.writeCount() == 1, false);
    if (dev.writeCount() == 2) {
        const BarEvent &clear = dev.journal[(size_t)dev.writeIndex(0)];
        const BarEvent &restore = dev.journal[(size_t)dev.writeIndex(1)];
        checkU32("  write 0 targets the gate register", clear.offset, kGateReg);
        checkU32("  write 0 clears ONLY the gate bit", clear.value, kGateOriginal & ~kGateMask);
        checkU32("  write 1 targets the gate register", restore.offset, kGateReg);
        checkU32("  write 1 restores the ORIGINAL word", restore.value, kGateOriginal);
        checkBool("  gateClearIssued", r.gateClearIssued, true);
        checkBool("  gateRestoreIssued", r.gateRestoreIssued, true);
    } else {
        checkBool("  gateClearIssued", r.gateClearIssued, false);
        checkBool("  gateRestoreIssued", r.gateRestoreIssued, false);
    }
    checkNoStrayAccess(dev);
}

static void testPromShadowGate(void)
{
    section("PROM shadow gate -- refusal, order, and the restore that always follows");

    NVVbiosAcquirePolicy policy = promPolicy(NV_VBIOS_PROM_MODE_SHADOW_GATE);
    NVVbiosAcquireResult r;

    // The model: PROM is invisible while the gate bit is set.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.hideWhenShadowed = true;
        NVVbiosAcquireIo io = barIo(&dev, false);
        NVVbiosAcquirePolicy ro = promPolicy(NV_VBIOS_PROM_MODE_READ_ONLY);
        checkVerdict("shadowed PROM, read-only mode",
                     nvVbiosAcquireFromProm(&io, &ro, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_PROM_DEAD_READ);
        checkU32("  zero writes", dev.writeCount(), 0);
    }

    // Writes not allowed: refusal, ZERO writes, zero PROM reads.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.hideWhenShadowed = true;
        NVVbiosAcquireIo io = barIo(&dev, false);
        checkVerdict("gate needs a write, allowWrites is false",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_WRITE_NOT_ALLOWED);
        checkText("  the refusal's text",
                  nvVbiosAcquireVerdictName(r.verdict),
                  "refused: PROM shadow gate write not allowed");
        checkGatePairing(dev, r, 0);
        checkU32("  exactly one read: the gate register", dev.readCount(), 1);
        checkU32("  that read was the gate register", dev.journal[0].offset, kGateReg);
        checkU32("  zero PROM reads", dev.promReadCount(), 0);
        checkBool("  writeWasRefused", r.writeWasRefused, true);
        checkU32("  the write it would have issued: register", r.refusedWriteRegister, kGateReg);
        checkU32("  the write it would have issued: value", r.refusedWriteValue,
                 kGateOriginal & ~kGateMask);
        checkBool("  gateWasRead", r.gateWasRead, true);
        checkU32("  gateOriginal", r.gateOriginal, kGateOriginal);
        checkU32("  the register still holds its original word", dev.gateValue, kGateOriginal);
        checkU32("  imageBytes", r.imageBytes, 0);
    }

    // Writes "allowed" but no write route exists at all.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        NVVbiosAcquireIo io = barIo(&dev, true);
        io.write32 = nullptr;
        checkVerdict("allowWrites true, write callback null",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_WRITE_NOT_ALLOWED);
        checkGatePairing(dev, r, 0);
        checkBool("  writeWasRefused", r.writeWasRefused, true);
        checkU32("  zero PROM reads", dev.promReadCount(), 0);
    }

    // Allowed: clear, read, restore -- in that order.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.hideWhenShadowed = true;
        NVVbiosAcquireIo io = barIo(&dev, true);
        poison(gBufA);
        checkVerdict("gate needs a write, writes allowed",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkStandardResult(r);
        checkTrue("  buffer holds the ROM", sameBytes(gBufA, dev.prom, kRomBytes));
        checkGatePairing(dev, r, 2);
        checkTrue("  the clear precedes the first PROM read",
                  dev.writeIndex(0) < dev.firstPromRead());
        checkTrue("  the restore follows the last PROM read",
                  dev.writeIndex(1) > dev.lastPromRead());
        checkU32("  journal[0] is the gate read", dev.journal[0].offset, kGateReg);
        checkBool("  journal[1] is the clear", dev.journal[1].write, true);
        checkU32("  journal[2] is the read-back", dev.journal[2].offset, kGateReg);
        checkBool("  the last access is the restore read-back",
                  !dev.journal.back().write && dev.journal.back().offset == kGateReg, true);
        checkBool("  gateRestoreObserved", r.gateRestoreObserved, true);
        checkU32("  the register ends holding its original word", dev.gateValue, kGateOriginal);
        checkBool("  writeWasRefused", r.writeWasRefused, false);
        checkU32("  refusedWriteRegister reads NONE", r.refusedWriteRegister, NV_VBIOS_NONE);
        checkU32("  reads: 3 gate + 1 probe + image words", dev.readCount(), 3 + 1 + kRomBytes / 4);
    }

    // Gate already open: no write is needed, so none is issued.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.gateValue = kGateOriginal & ~kGateMask;
        dev.hideWhenShadowed = true;
        NVVbiosAcquireIo io = barIo(&dev, false);
        checkVerdict("gate bit already clear, writes NOT allowed",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r), NV_VBIOS_ACQ_OK);
        checkU32("  zero writes", dev.writeCount(), 0);
        checkBool("  writeWasRefused", r.writeWasRefused, false);
        checkBool("  gateWasRead", r.gateWasRead, true);
        checkU32("  gateOriginal", r.gateOriginal, kGateOriginal & ~kGateMask);
        checkNoStrayAccess(dev);
    }

    // Gate register unreadable: nothing is written over a word nobody read.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.gateUnreadable = true;
        NVVbiosAcquireIo io = barIo(&dev, true);
        checkVerdict("gate register reads all-ones",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_GATE_UNREADABLE);
        checkGatePairing(dev, r, 0);
        checkBool("  gateWasRead", r.gateWasRead, false);
        checkU32("  gateOriginal reads NONE", r.gateOriginal, NV_VBIOS_NONE);
        checkU32("  zero PROM reads", dev.promReadCount(), 0);
    }

    // The clear does not land: PROM is not read, and the restore is STILL sent.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.ignoreWriteIndex = 0;
        NVVbiosAcquireIo io = barIo(&dev, true);
        checkVerdict("the clear is issued but does not read back",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_GATE_NOT_OBSERVED);
        checkGatePairing(dev, r, 2);
        checkU32("  zero PROM reads", dev.promReadCount(), 0);
        checkBool("  gateRestoreObserved", r.gateRestoreObserved, true);
        checkU32("  imageBytes", r.imageBytes, 0);
    }

    // RESTORE AFTER FAILURE. Every way the read between the two writes can
    // go wrong must still end with the original word written back.
    {
        struct Case {
            const char *label;
            NVVbiosAcquireVerdict verdict;
            int kind;
        };
        const Case cases[] = {
            { "after the gate opens, PROM holds no ROM", NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE, 0 },
            { "after the gate opens, PROM is still dead", NV_VBIOS_ACQ_ERR_PROM_DEAD_READ, 1 },
            { "after the gate opens, PCIR signature is bad", NV_VBIOS_ACQ_ERR_PCIR_SIGNATURE, 2 },
            { "after the gate opens, IFR version is unknown", NV_VBIOS_ACQ_ERR_IFR_VERSION, 3 },
            { "after the gate opens, the chain passes the ceiling", NV_VBIOS_ACQ_ERR_CEILING, 4 },
            { "after the gate opens, image 1 is erased flash",
              NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA, 5 },
            { "after the gate opens, image 2 is erased flash",
              NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE, 7 },
            { "after the gate opens, FWSEC is absent", NV_VBIOS_ACQ_ERR_NO_FWSEC, 6 },
        };
        for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
            BarDevice dev;
            dev.prom = buildRom(0);
            dev.hideWhenShadowed = true;
            NVVbiosAcquirePolicy p = policy;
            switch (cases[i].kind) {
            case 0: put16(dev.prom, 0, 0x1234); break;
            case 1: dev.promAllOnes = true; break;
            case 2: put32(dev.prom, kPcirRel0, 0x11111111u); break;
            case 3: put32(dev.prom, 0, NV_VBIOS_IFR_SIGNATURE);
                    put32(dev.prom, 4, 0x09u << 8); break;
            case 4: p.maxBytes = 0x1000; break;
            case 5: dev.prom.resize(kImg0Blocks * kBlock); break;
            case 7: dev.prom.resize(kImg2Off); break;
            default: put8(dev.prom, kTableFile + NV_FWSEC_TABLE_HDR_ENTRY_COUNT_OFFSET, 1); break;
            }
            NVVbiosAcquireIo io = barIo(&dev, true);
            checkVerdict(cases[i].label,
                         nvVbiosAcquireFromProm(&io, &p, gBufA, kBufBytes, &r), cases[i].verdict);
            checkGatePairing(dev, r, 2);
            checkBool("  gateRestoreObserved", r.gateRestoreObserved, true);
            checkU32("  the register ends holding its original word", dev.gateValue, kGateOriginal);
            checkTrue("  the restore is the last write in the journal",
                      dev.writeIndex(1) > dev.lastPromRead());
        }
    }

    // The restore does not land: reported above everything, including success.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        dev.hideWhenShadowed = true;
        dev.ignoreWriteIndex = 1;
        NVVbiosAcquireIo io = barIo(&dev, true);
        checkVerdict("image read perfectly, restore does not read back",
                     nvVbiosAcquireFromProm(&io, &policy, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_GATE_RESTORE_FAILED);
        checkGatePairing(dev, r, 2);
        checkBool("  gateRestoreObserved", r.gateRestoreObserved, false);
        checkVerdict("  chainVerdict still says the read succeeded", r.chainVerdict, NV_VBIOS_ACQ_OK);
        checkU32("  imageBytes kept for diagnosis", r.imageBytes, kRomBytes);
        checkU32("  and ranks as nothing usable", nvVbiosAcquireRank(&r), 0);
    }

    // Policy without a usable register or mask: nothing is touched.
    {
        BarDevice dev;
        dev.prom = buildRom(0);
        NVVbiosAcquireIo io = barIo(&dev, true);
        NVVbiosAcquirePolicy bad = policy;
        bad.shadowGateRegister = NV_VBIOS_NONE;
        checkVerdict("shadow-gate mode with no register supplied",
                     nvVbiosAcquireFromProm(&io, &bad, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_GATE_POLICY);
        bad = policy;
        bad.shadowGateMask = 0;
        checkVerdict("shadow-gate mode with a zero mask",
                     nvVbiosAcquireFromProm(&io, &bad, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_GATE_POLICY);
        bad = policy;
        bad.shadowGateRegister = kGateReg + 2;
        checkVerdict("shadow-gate mode with an unaligned register",
                     nvVbiosAcquireFromProm(&io, &bad, gBufA, kBufBytes, &r),
                     NV_VBIOS_ACQ_ERR_GATE_POLICY);
        checkU32("  zero accesses across all three", (NVU32)dev.journal.size(), 0);
    }
}

static void testChooser(void)
{
    section("nvVbiosAcquire -- ACPI first, PROM only when needed, best result kept");

    NVVbiosAcquireOutcome out;

    // ACPI succeeds: PROM is never touched even though the policy allows it.
    {
        struct Both { AcpiDevice acpi; BarDevice bar; } both;
        both.acpi.rom = buildRom(0);
        both.bar.prom = buildRom(0);
        NVVbiosAcquireIo io;
        io.acpiRom = acpiRomCallback;
        io.read32 = nullptr;
        io.write32 = nullptr;
        io.ctx = &both.acpi;
        io.allowWrites = false;
        NVVbiosAcquirePolicy p = nvVbiosAcquireDefaultPolicy();
        checkVerdict("ACPI only, complete",
                     nvVbiosAcquire(&io, &p, gBufA, gBufB, kBufBytes, &out), NV_VBIOS_ACQ_OK);
        checkU32("  one attempt", out.attemptCount, 1);
        checkU32("  selected", out.selected, 0);
        checkTrue("  image is the first buffer", out.image == gBufA);
        checkU32("  imageBytes", out.imageBytes, kRomBytes);
    }

    // One context serves both callbacks below.
    struct Combined {
        AcpiDevice acpi;
        BarDevice bar;
    };
    struct Glue {
        static bool rom(void *ctx, NVU32 offset, NVU32 length, unsigned char *dst, NVU32 *got)
        {
            return acpiRomCallback(&((Combined *)ctx)->acpi, offset, length, dst, got);
        }
        static NVU32 read(void *ctx, NVU32 offset)
        {
            return barRead32(&((Combined *)ctx)->bar, offset);
        }
        static void store(void *ctx, NVU32 offset, NVU32 value)
        {
            barWrite32(&((Combined *)ctx)->bar, offset, value);
        }
    };

    NVVbiosAcquirePolicy both = nvVbiosAcquireDefaultPolicy();
    both.promMode = NV_VBIOS_PROM_MODE_READ_ONLY;

    {
        Combined c;
        c.acpi.rom = buildRom(0);
        c.bar.prom = buildRom(0);
        NVVbiosAcquireIo io = { Glue::rom, Glue::read, Glue::store, &c, false };
        checkVerdict("ACPI complete, PROM permitted",
                     nvVbiosAcquire(&io, &both, gBufA, gBufB, kBufBytes, &out), NV_VBIOS_ACQ_OK);
        checkU32("  one attempt: PROM was not needed", out.attemptCount, 1);
        checkU32("  ZERO BAR0 accesses", (NVU32)c.bar.journal.size(), 0);
        checkU32("  attempt 0 source", (NVU32)out.attempts[0].source, (NVU32)NV_VBIOS_SOURCE_ACPI_ROM);
    }

    // ACPI serves only the base image (the laptop's likely shape); PROM has it all.
    {
        Combined c;
        c.acpi.rom = buildRom(0);
        c.acpi.rom.resize(kImg0Blocks * kBlock);
        c.bar.prom = buildRom(0);
        NVVbiosAcquireIo io = { Glue::rom, Glue::read, Glue::store, &c, false };
        poison(gBufA);
        poison(gBufB);
        checkVerdict("ACPI truncated to the base image, PROM complete",
                     nvVbiosAcquire(&io, &both, gBufA, gBufB, kBufBytes, &out), NV_VBIOS_ACQ_OK);
        checkU32("  two attempts", out.attemptCount, 2);
        checkVerdict("  attempt 0 (ACPI)", out.attempts[0].verdict,
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkVerdict("  attempt 1 (PROM)", out.attempts[1].verdict, NV_VBIOS_ACQ_OK);
        checkU32("  selected is PROM", out.selected, 1);
        checkTrue("  image is the SECOND buffer", out.image == gBufB);
        checkU32("  imageBytes", out.imageBytes, kRomBytes);
        checkTrue("  second buffer holds the full ROM", sameBytes(gBufB, c.bar.prom, kRomBytes));
        checkTrue("  first buffer still holds ACPI's bytes",
                  sameBytes(gBufA, c.acpi.rom, kImg0Blocks * kBlock));
        checkU32("  zero writes", c.bar.writeCount(), 0);
    }

    // ACPI truncated, PROM dead: the truncated image is still the result,
    // and the failed PROM attempt did not overwrite it.
    {
        Combined c;
        c.acpi.rom = buildRom(0);
        c.acpi.rom.resize(kImg0Blocks * kBlock);
        c.bar.prom = buildRom(0);
        c.bar.promAllOnes = true;
        NVVbiosAcquireIo io = { Glue::rom, Glue::read, Glue::store, &c, false };
        poison(gBufA);
        poison(gBufB);
        checkVerdict("ACPI truncated, PROM dead",
                     nvVbiosAcquire(&io, &both, gBufA, gBufB, kBufBytes, &out),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkU32("  two attempts", out.attemptCount, 2);
        checkU32("  selected is ACPI", out.selected, 0);
        checkTrue("  image is the first buffer", out.image == gBufA);
        checkU32("  imageBytes", out.imageBytes, kImg0Blocks * kBlock);
        checkTrue("  its bytes survived the PROM attempt",
                  sameBytes(gBufA, c.acpi.rom, kImg0Blocks * kBlock));
        checkVerdict("  attempt 1 (PROM) is on record", out.attempts[1].verdict,
                     NV_VBIOS_ACQ_ERR_PROM_DEAD_READ);
    }

    // ACPI truncated, PROM truncated further: more complete bytes wins a tie.
    {
        Combined c;
        c.acpi.rom = buildRom(0);
        c.acpi.rom.resize(kImg2Off);                 // two complete images
        c.bar.prom = buildRom(0);
        c.bar.prom.resize(kImg0Blocks * kBlock);     // one, then erased flash
        c.bar.prom[0x700] ^= 0xFFu;                  // and not the same bytes as ACPI's
        NVVbiosAcquireIo io = { Glue::rom, Glue::read, Glue::store, &c, false };
        poison(gBufA);
        poison(gBufB);
        //
        // With the extension image never reached the expansion-ROM offset is
        // unknown (0 is assumed), so the BIT pointer lands INSIDE the filler
        // image and the lookup reads garbage there. That must stay a chain
        // refusal: "pointer beyond image" would be a claim nobody measured.
        //
        checkVerdict("both truncated, ACPI has more",
                     nvVbiosAcquire(&io, &both, gBufA, gBufB, kBufBytes, &out),
                     NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkU32("  selected is ACPI", out.selected, 0);
        checkTrue("  image is the first buffer", out.image == gBufA);
        checkU32("  imageBytes", out.imageBytes, kImg2Off);
        checkFwsec("  ACPI's lookup read the filler image", out.attempts[0].fwsecVerdict,
                   NV_FWSEC_ERR_TABLE_VERSION);
        checkU32("  ACPI's expansionRomOffset is the assumed 0", out.attempts[0].expansionRomOffset, 0);
        checkU32("  PROM got one image", out.attempts[1].imageBytes, kImg0Blocks * kBlock);
        checkVerdict("  PROM's own verdict", out.attempts[1].verdict,
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        // The losing attempt DID fetch 0x800 different bytes. They must have
        // gone to the other buffer, not over the winner.
        checkTrue("  the winner's bytes survived a losing attempt that wrote",
                  sameBytes(gBufA, c.acpi.rom, kImg2Off));
        checkTrue("  the loser's bytes are in the second buffer",
                  sameBytes(gBufB, c.bar.prom, kImg0Blocks * kBlock));

        c.acpi.calls.clear();
        c.bar.journal.clear();
        c.acpi.rom.resize(kImg0Blocks * kBlock);
        c.bar.prom = buildRom(0);
        c.bar.prom.resize(kImg2Off);
        checkVerdict("both truncated, PROM has more",
                     nvVbiosAcquire(&io, &both, gBufA, gBufB, kBufBytes, &out),
                     NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
        checkU32("  selected is PROM", out.selected, 1);
        checkTrue("  image is the second buffer", out.image == gBufB);
        checkU32("  imageBytes", out.imageBytes, kImg2Off);
    }

    // Nothing usable from either.
    {
        Combined c;
        c.acpi.failAtCall = 0;
        c.bar.promAllOnes = true;
        NVVbiosAcquireIo io = { Glue::rom, Glue::read, Glue::store, &c, false };
        checkVerdict("ACPI unavailable, PROM dead",
                     nvVbiosAcquire(&io, &both, gBufA, gBufB, kBufBytes, &out),
                     NV_VBIOS_ACQ_ERR_PROM_DEAD_READ);
        checkU32("  two attempts", out.attemptCount, 2);
        checkU32("  nothing selected", out.selected, NV_VBIOS_NONE);
        checkTrue("  image is null", out.image == nullptr);
        checkU32("  imageBytes", out.imageBytes, 0);
        checkVerdict("  attempt 0 (ACPI) is on record", out.attempts[0].verdict,
                     NV_VBIOS_ACQ_ERR_SOURCE_UNAVAILABLE);
    }

    // ACPI truncated, PROM not asked for: BAR0 untouched.
    {
        Combined c;
        c.acpi.rom = buildRom(0);
        c.acpi.rom.resize(kImg0Blocks * kBlock);
        c.bar.prom = buildRom(0);
        NVVbiosAcquireIo io = { Glue::rom, Glue::read, Glue::store, &c, true };
        NVVbiosAcquirePolicy acpiOnly = nvVbiosAcquireDefaultPolicy();
        checkVerdict("ACPI truncated, PROM not in the policy",
                     nvVbiosAcquire(&io, &acpiOnly, gBufA, gBufB, kBufBytes, &out),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkU32("  one attempt", out.attemptCount, 1);
        checkU32("  ZERO BAR0 accesses", (NVU32)c.bar.journal.size(), 0);
    }

    // No source at all, and bad arguments.
    {
        Combined c;
        NVVbiosAcquireIo io = { nullptr, nullptr, nullptr, &c, false };
        checkVerdict("no callbacks",
                     nvVbiosAcquire(&io, &both, gBufA, gBufB, kBufBytes, &out),
                     NV_VBIOS_ACQ_ERR_SOURCE_DISABLED);
        checkU32("  zero attempts", out.attemptCount, 0);
        NVVbiosAcquireIo ok = { Glue::rom, Glue::read, Glue::store, &c, false };
        checkVerdict("the two buffers are the same buffer",
                     nvVbiosAcquire(&ok, &both, gBufA, gBufA, kBufBytes, &out),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkVerdict("the two buffers overlap",
                     nvVbiosAcquire(&ok, &both, gBufA, gBufA + 0x100, kBufBytes - 0x100, &out),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkVerdict("null outcome",
                     nvVbiosAcquire(&ok, &both, gBufA, gBufB, kBufBytes, nullptr),
                     NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        NVVbiosAcquireOutcome aliased = {};
        aliased.attemptCount = 97;
        checkVerdict("output overlaps a writable capture buffer",
                     nvVbiosAcquire(&ok, &both, reinterpret_cast<unsigned char *>(&aliased),
                         gBufB, sizeof(aliased), &aliased), NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkU32("  aliased output still holds its prior count", aliased.attemptCount, 97);
        checkVerdict("writable capture buffer overlaps its callback table",
                     nvVbiosAcquire(&ok, &both, reinterpret_cast<unsigned char *>(&ok),
                         gBufB, sizeof(ok), &aliased), NV_VBIOS_ACQ_ERR_BAD_ARGUMENT);
        checkU32("  zero source calls on bad arguments",
                 (NVU32)(c.acpi.calls.size() + c.bar.journal.size()), 0);
    }

    // The ranking itself.
    {
        NVVbiosAcquireResult a;
        NVVbiosAcquireResult b;
        nvVbiosAcquireResultClear(&a);
        nvVbiosAcquireResultClear(&b);
        checkU32("rank of a cleared result", nvVbiosAcquireRank(&a), 0);
        checkU32("rank of null", nvVbiosAcquireRank(nullptr), 0);
        a.imageBytes = 0x800;
        a.verdict = NV_VBIOS_ACQ_OK;
        checkU32("rank of OK", nvVbiosAcquireRank(&a), 2);
        a.verdict = NV_VBIOS_ACQ_ERR_NO_FWSEC;
        checkU32("rank of NO_FWSEC", nvVbiosAcquireRank(&a), 1);
        a.verdict = NV_VBIOS_ACQ_ERR_FWSEC_IMAGE_OUTSIDE;
        checkU32("rank of FWSEC_IMAGE_OUTSIDE", nvVbiosAcquireRank(&a), 1);
        a.verdict = NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA;
        checkU32("rank of TRUNCATED_FALCON_DATA", nvVbiosAcquireRank(&a), 1);
        a.verdict = NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ;
        checkU32("rank of CHAIN_SHORT_READ with bytes", nvVbiosAcquireRank(&a), 1);
        a.verdict = NV_VBIOS_ACQ_ERR_GATE_RESTORE_FAILED;
        checkU32("rank of GATE_RESTORE_FAILED with bytes", nvVbiosAcquireRank(&a), 0);
        a.verdict = NV_VBIOS_ACQ_OK;
        a.imageBytes = 0;
        checkU32("rank of OK with no bytes", nvVbiosAcquireRank(&a), 0);

        a.imageBytes = 0x800;
        a.verdict = NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA;
        b.imageBytes = 0x800;
        b.verdict = NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA;
        checkBool("equal rank, equal bytes: the incumbent stays",
                  nvVbiosAcquireBetter(&a, &b), false);
        a.imageBytes = 0x801;
        checkBool("equal rank, more bytes: the candidate wins",
                  nvVbiosAcquireBetter(&a, &b), true);
        b.verdict = NV_VBIOS_ACQ_OK;
        checkBool("lower rank never wins on bytes", nvVbiosAcquireBetter(&a, &b), false);
    }
}

// ---------------------------------------------------------------------------
// THE FILE-DRIVEN SECTION.
//
// SKIPS -- banner, zero checks, no failure -- when the dump is absent. The
// path comes from NV_FIRMWARE_DIR, injected by CMake relative to the SOURCE
// directory, for the same reason as in test_nv_gsp_fwsec_vbios.cpp.
// ---------------------------------------------------------------------------

#ifndef NV_FIRMWARE_DIR
#define NV_FIRMWARE_DIR ""
#endif

static NVU32 loadFile(const char *name, unsigned char *out, NVU32 cap)
{
    char path[512];
    std::snprintf(path, sizeof(path), "%s/%s", NV_FIRMWARE_DIR, name);

    std::FILE *f = std::fopen(path, "rb");
    if (f == nullptr) {
        return 0;
    }

    size_t got = std::fread(out, 1, (size_t)cap, f);
    std::fclose(f);
    return (NVU32)got;
}

// Larger than the 65,024-byte dump, so a full buffer means a wrong file.
static unsigned char gRealRom[65536];
static unsigned char gRealBufA[0x20000];
static unsigned char gRealBufB[0x20000];

static void checkRealDumpResult(const NVVbiosAcquireResult &r)
{
    checkText("  the verdict's text",
              nvVbiosAcquireVerdictName(r.verdict),
              "truncated: falcon data pointer beyond image");
    checkBool("  NOT success", r.verdict == NV_VBIOS_ACQ_OK, false);
    checkU32("  imageBytes is the one complete image", r.imageBytes, NV_FWSEC_GA107_DUMP_FILE_SIZE);
    checkU32("  imageCount", r.imageCount, 1);
    checkBool("  chainComplete", r.chainComplete, false);
    checkBool("  PCIR says last, NPDE says not: recorded", r.lastImageDisagree, true);
    checkU32("  baseRomBytes", r.baseRomBytes, NV_FWSEC_GA107_DUMP_FILE_SIZE);
    checkU32("  extRomOffset: no extension image was reached", r.extRomOffset, 0);
    checkU32("  expansionRomOffset", r.expansionRomOffset, 0);
    checkFwsec("  fwsecVerdict", r.fwsecVerdict, NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkU32("  fwsec.bitOffset", r.fwsec.bitOffset, NV_FWSEC_GA107_BIT_OFFSET);
    checkU32("  fwsec.tablePtr", r.fwsec.tablePtr, NV_FWSEC_GA107_FALCON_TABLE_PTR);
    checkU32("  requiredBytes (a LOWER bound: offset 0 assumed)", r.requiredBytes,
             NV_FWSEC_GA107_FALCON_TABLE_PTR + NV_FWSEC_TABLE_HDR_V1_SIZE_6);
    checkBool("  fwsecPresent", r.fwsecPresent, false);
}

static void testRealVbios(void)
{
    section("the REAL 65,024-byte GA107 dump -- must read as truncated, never as success");

    NVU32 len = loadFile("vbios-ga107.rom", gRealRom, (NVU32)sizeof(gRealRom));
    if (len == 0) {
        std::printf("  SKIPPED -- reference/ga107-firmware/vbios-ga107.rom is not in"
                    " this checkout.\n");
        std::printf("  The synthetic sections above still ran. This section"
                    " adds NO checks.\n");
        return;
    }
    checkU32("dump length", len, NV_FWSEC_GA107_DUMP_FILE_SIZE);

    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    NVVbiosAcquireResult r;

    // As a held file.
    checkVerdict("held image",
                 nvVbiosValidateImage(gRealRom, len, &policy, &r),
                 NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
    checkVerdict("  chainVerdict: the NPDE promises a second image the file lacks",
                 r.chainVerdict, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
    checkU32("  failOffset is the end of the file", r.failOffset, NV_FWSEC_GA107_DUMP_FILE_SIZE);
    checkRealDumpResult(r);

    // Through a _ROM that serves exactly these bytes and then runs short.
    {
        AcpiDevice dev;
        dev.rom.assign(gRealRom, gRealRom + len);
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("through _ROM, source ends at 65,024",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gRealBufA,
                                               (NVU32)sizeof(gRealBufA), &r),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        checkRealDumpResult(r);
        checkU32("  16 calls: 15 full chunks and one short", (NVU32)dev.calls.size(), 16);
        checkTrue("  buffer holds the dump byte for byte",
                  std::memcmp(gRealBufA, gRealRom, len) == 0);
    }

    // Through a _ROM that zero-fills: the missing image reads as "no signature".
    {
        AcpiDevice dev;
        dev.rom.assign(gRealRom, gRealRom + len);
        dev.zeroFillPastEnd = true;
        NVVbiosAcquireIo io = acpiIo(&dev);
        checkVerdict("through _ROM that zero-fills past 65,024",
                     nvVbiosAcquireFromAcpiRom(&io, &policy, gRealBufA,
                                               (NVU32)sizeof(gRealBufA), &r),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
        checkRealDumpResult(r);
        checkU32("  still 16 calls: nothing asked past the next header",
                 (NVU32)dev.calls.size(), 16);
    }

    // Through PROM with erased flash behind it.
    {
        BarDevice dev;
        dev.prom.assign(gRealRom, gRealRom + len);
        NVVbiosAcquireIo io = barIo(&dev, false);
        NVVbiosAcquirePolicy p = promPolicy(NV_VBIOS_PROM_MODE_READ_ONLY);
        checkVerdict("through PROM, erased flash after 65,024",
                     nvVbiosAcquireFromProm(&io, &p, gRealBufA, (NVU32)sizeof(gRealBufA), &r),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkVerdict("  chainVerdict", r.chainVerdict, NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
        checkRealDumpResult(r);
        checkU32("  zero writes", dev.writeCount(), 0);
        checkNoStrayAccess(dev);
    }

    // The chooser over the same two truncated sources keeps one of them and
    // still does not call it success.
    {
        struct Combined { AcpiDevice acpi; BarDevice bar; } c;
        struct Glue {
            static bool rom(void *ctx, NVU32 offset, NVU32 length, unsigned char *dst, NVU32 *got)
            {
                return acpiRomCallback(&((Combined *)ctx)->acpi, offset, length, dst, got);
            }
            static NVU32 read(void *ctx, NVU32 offset)
            {
                return barRead32(&((Combined *)ctx)->bar, offset);
            }
        };
        c.acpi.rom.assign(gRealRom, gRealRom + len);
        c.bar.prom.assign(gRealRom, gRealRom + len);
        NVVbiosAcquireIo io = { Glue::rom, Glue::read, nullptr, &c, false };
        NVVbiosAcquirePolicy p = nvVbiosAcquireDefaultPolicy();
        p.promMode = NV_VBIOS_PROM_MODE_READ_ONLY;
        NVVbiosAcquireOutcome out;
        checkVerdict("chooser over ACPI and PROM, both the 65,024-byte dump",
                     nvVbiosAcquire(&io, &p, gRealBufA, gRealBufB, (NVU32)sizeof(gRealBufA), &out),
                     NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA);
        checkU32("  two attempts", out.attemptCount, 2);
        checkU32("  the earlier source keeps the tie", out.selected, 0);
        checkU32("  imageBytes", out.imageBytes, NV_FWSEC_GA107_DUMP_FILE_SIZE);
    }
}

// ---------------------------------------------------------------------------
// AN OPERATOR-SUPPLIED IMAGE. Not a test: it adds ZERO checks, set or unset.
//
// tools/parse-vbios.py stops at the PCIR last-image bit and applies no
// expansion-ROM offset, so on a FULL dump it cannot say whether FWSEC is
// present. This runs the production judgement, nvVbiosValidateImage(), over a
// file named by the NV_VBIOS_EXTRA_IMAGE environment variable and PRINTS what
// it finds -- for a dump taken some other way (Windows, nvflash, or the image
// saved out of the IORegistry). The ROM signature must be at offset 0.
// ---------------------------------------------------------------------------

static unsigned char gOperatorImage[0x400000];

static void reportOperatorImage(void)
{
    const char *path = std::getenv("NV_VBIOS_EXTRA_IMAGE");
    if (path == nullptr || path[0] == '\0') {
        return;
    }
    section("operator-supplied image (NV_VBIOS_EXTRA_IMAGE) -- REPORTED, not checked");

    std::FILE *f = std::fopen(path, "rb");
    if (f == nullptr) {
        std::printf("  info  cannot open '%s'\n", path);
        return;
    }
    NVU32 len = (NVU32)std::fread(gOperatorImage, 1, sizeof(gOperatorImage), f);
    std::fclose(f);

    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    NVVbiosAcquireResult r;
    NVVbiosAcquireVerdict v = nvVbiosValidateImage(gOperatorImage, len, &policy, &r);
    std::printf("  info  file                 %s\n", path);
    std::printf("  info  bytes read           %u%s\n", (unsigned)len,
                len == (NVU32)sizeof(gOperatorImage) ? " (buffer full: file may be longer)" : "");
    std::printf("  info  verdict              %s\n", nvVbiosAcquireVerdictName(v));
    std::printf("  info  chain verdict        %s\n", nvVbiosAcquireVerdictName(r.chainVerdict));
    std::printf("  info  images / image bytes %u / %u (0x%X)\n", (unsigned)r.imageCount,
                (unsigned)r.imageBytes, (unsigned)r.imageBytes);
    if (r.failOffset != NV_VBIOS_NONE)
        std::printf("  info  refusal at offset    0x%X\n", (unsigned)r.failOffset);
    if (r.expansionRomOffset != NV_VBIOS_NONE)
        std::printf("  info  expansionRomOffset   0x%X (base 0x%X, extension at 0x%X)\n",
                    (unsigned)r.expansionRomOffset, (unsigned)r.baseRomBytes,
                    (unsigned)r.extRomOffset);
    if (r.fwsecLookupRan) {
        std::printf("  info  FWSEC lookup         %s\n", nvFwsecVerdictName(r.fwsecVerdict));
        if (r.fwsec.tablePtr != NV_FWSEC_NONE)
            std::printf("  info  falcon table pointer 0x%X\n", (unsigned)r.fwsec.tablePtr);
        if (r.requiredBytes != NV_VBIOS_NONE)
            std::printf("  info  table header ends at 0x%X\n", (unsigned)r.requiredBytes);
    }
    if (r.fwsecPresent)
        std::printf("  info  FWSEC descriptor     V%u, %u bytes, at 0x%X, app id 0x%02X\n",
                    (unsigned)r.fwsec.descVersion, (unsigned)r.fwsec.descSize,
                    (unsigned)r.fwsec.descOffset, (unsigned)r.fwsec.appId);
    std::printf("  info  FWSEC present        %s\n", r.fwsecPresent ? "YES" : "no");
    if (r.imageBytes)
        std::printf("  info  FNV-1a 32 of image   0x%08X\n", (unsigned)r.fnv1a32);
}

struct BootFactDevice {
    NVU32 boot42 = 0x177a1000;
    NVU32 debug = 1;
    NVU32 gspHwcfg = (32u << 9) | 64u;
    NVU32 sec2Hwcfg = (128u << 9) | 96u;
    NVU32 fuse = 3;
    std::vector<NVU32> reads;

    static NVU32 read(void *ctx, NVU32 reg)
    {
        auto &device = *static_cast<BootFactDevice *>(ctx);
        device.reads.push_back(reg);
        switch (reg) {
        case 0x000000: return 0xb77000a1;
        case 0x000a00: return device.boot42;
        case 0x82074c: return device.debug;
        case 0x110108: return device.gspHwcfg;
        case 0x1100f4: return 0x47f7;
        case 0x840108: return device.sec2Hwcfg;
        case 0x088898: return 0x0116ffff;
        case 0x7c: return 0x112c8de1;
        case 0x84: return 0x00454d04;
        case 0x8241c0: case 0x8241e0: case 0x8241fc: return device.fuse;
        default: return 0xffffffffu;
        }
    }
};

static void testGa107BootFacts()
{
    section("GA107 boot facts and FWSEC signature version");
    BootFactDevice device;
    auto facts = nvGa107ObserveBootFacts(0x10de, 0x25a5, &BootFactDevice::read, &device);
    checkBool("wrong PCI ID prevents all reads", !facts.targetConfirmed && device.reads.empty(), true);
    device.boot42 = 0xffffffffu;
    facts = nvGa107ObserveBootFacts(0x10de, 0x25a2, &BootFactDevice::read, &device);
    checkBool("dead silicon identity permits only BOOT reads",
              !facts.targetConfirmed && device.reads == std::vector<NVU32>{0, 0xa00}, true);

    device.boot42 = 0x177a1000;
    device.reads.clear();
    facts = nvGa107ObserveBootFacts(0x10de, 0x25a2, &BootFactDevice::read, &device);
    checkTrue("GA107 identity and exact register sequence",
              facts.targetConfirmed && device.reads ==
               std::vector<NVU32>{0, 0xa00, 0x82074c, 0x110108, 0x1100f4, 0x840108, 0x088898});
    checkTrue("trace debug-disable value selects production", facts.debugFuseReadable && !facts.useDebugFwsec);
    checkU32("GSP IMEM bytes", facts.gsp.imemBytes, 0x4000);
    checkU32("GSP DMEM bytes", facts.gsp.dmemBytes, 0x2000);
    checkU32("SEC2 IMEM bytes", facts.sec2.imemBytes, 0x6000);
    checkU32("SEC2 DMEM bytes", facts.sec2.dmemBytes, 0x8000);
    checkTrue("trace HWCFG2 confirms RISC-V capability", nvFalconIsRiscvCapable(facts.gspHwcfg2));
    checkU32("BAR0 address width comes from the NVIDIA capability register", facts.bar0WidthRaw, 0x0116ffff);

    device.reads.clear();
    for (const NVU32 invalid : {0u, 0x3cu, 0x79u, 0xf4u, 0xffffffffu}) {
        const auto pcie = nvGa107ReadPcieCapabilities(invalid, &BootFactDevice::read, &device);
        checkTrue("invalid PCIe capability offset prevents reads", !pcie.sampled && device.reads.empty());
    }
    const auto pcie = nvGa107ReadPcieCapabilities(0x78, &BootFactDevice::read, &device);
    checkTrue("PCIe device and link capability offsets match OpenRM",
              pcie.sampled && device.reads == std::vector<NVU32>{0x7c, 0x84});
    checkU32("PCIe device capabilities are carried verbatim", pcie.device, 0x112c8de1);
    checkU32("PCIe link capabilities are carried verbatim", pcie.link, 0x00454d04);
    checkTrue("PCIe FLR and BAR0 width are independent",
              nvGa107FlrSupported(pcie) && !nvGa107Bar0Supports64Bit(facts));
    auto width = facts;
    width.bar0WidthRaw = 0x80000u;
    checkTrue("64-bit BAR0 survives a valid width read", nvGa107Bar0Supports64Bit(width));
    width.targetConfirmed = false;
    checkTrue("unconfirmed width is unavailable", !nvGa107Bar0Supports64Bit(width));
    checkTrue("an unsampled capability cannot advertise FLR",
              !nvGa107FlrSupported({false, 0x10000000u, 0}));
    for (NVU32 invalid : {0xffffffffu, 0xbadf0000u}) {
        width = facts;
        width.bar0WidthRaw = invalid;
        checkTrue("refused reads cannot advertise PCIe features",
                  !nvGa107FlrSupported({true, invalid, 0}) && !nvGa107Bar0Supports64Bit(width));
    }
    device.reads.clear();
    const auto lastPcie = nvGa107ReadPcieCapabilities(0xf0, &BootFactDevice::read, &device);
    checkTrue("last legal PCIe capability read stays inside conventional config space",
              lastPcie.sampled && device.reads == std::vector<NVU32>{0xf4, 0xfc});

    AcpiDevice acpi;
    acpi.rom = buildRom(0);
    put16(acpi.rom, kDescFile + 40, 0x0005);
    NVVbiosAcquireIo io = acpiIo(&acpi);
    NVVbiosAcquirePolicy policy = nvVbiosAcquireDefaultPolicy();
    Bytes first(kRomBytes), second(kRomBytes);
    NVVbiosAcquireOutcome capture = {};
    for (const NVU32 id : {1u, 9u, 16u, 0u, 17u}) {
        put8(acpi.rom, kDescFile + 38, id);
        checkVerdict("capture synthetic FWSEC V3", nvVbiosAcquire(&io, &policy,
            first.data(), second.data(), kRomBytes, &capture), NV_VBIOS_ACQ_OK);
        device.reads.clear();
        const auto fuse = nvGa107ObserveFwsecFuse(facts, capture, &BootFactDevice::read, &device);
        checkU32("fuse slot comes from descriptor", fuse.ucodeId, id);
        if (id >= 1 && id <= 16) {
            const NVU32 expected = id == 1 ? 0x8241c0 : id == 9 ? 0x8241e0 : 0x8241fc;
            checkTrue("exactly one correct GSP fuse read", device.reads == std::vector<NVU32>{expected});
            checkU32("trace mask 3 means fuse version 2", fuse.version, 2);
            checkTrue("sparse signature version 2 present", nvGa107FwsecSignatureVersionPresent(fuse));
        } else {
            checkTrue("out-of-range ucode ID performs no fuse read", device.reads.empty() && !fuse.readable);
        }
    }

    put8(acpi.rom, kDescFile + 38, 9);
    checkVerdict("restore trace ucode ID", nvVbiosAcquire(&io, &policy,
        first.data(), second.data(), kRomBytes, &capture), NV_VBIOS_ACQ_OK);
    for (const NVU32 raw : {0u, 1u, 0x80000000u, 0xffffffffu, 0xbadf1234u}) {
        device.fuse = raw;
        const auto fuse = nvGa107ObserveFwsecFuse(facts, capture, &BootFactDevice::read, &device);
        checkBool("only non-sentinel fuses decode", fuse.readable,
                  raw != 0xffffffffu && raw != 0xbadf1234u);
        checkBool("version zero is valid; missing or out-of-range versions fail",
                  nvGa107FwsecSignatureVersionPresent(fuse), raw == 0);
    }
    auto rejected = capture;
    rejected.imageBytes = kDescFile + 38;
    device.reads.clear();
    checkTrue("out-of-bounds descriptor performs no fuse read",
              !nvGa107ObserveFwsecFuse(facts, rejected, &BootFactDevice::read, &device).descriptorRead &&
              device.reads.empty());
    rejected = capture;
    rejected.attempts[rejected.selected].fwsec.descVersion = 2;
    checkTrue("V2 descriptor performs no fuse read",
              !nvGa107ObserveFwsecFuse(facts, rejected, &BootFactDevice::read, &device).descriptorRead &&
              device.reads.empty());
    device.debug = 0;
    device.gspHwcfg = 0xbadf0020u;
    device.sec2Hwcfg = 0xffffffffu;
    facts = nvGa107ObserveBootFacts(0x10de, 0x25a2, &BootFactDevice::read, &device);
    checkTrue("zero debug-disable value selects debug", facts.debugFuseReadable && facts.useDebugFwsec);
    checkTrue("unreadable HWCFG yields no capacities", !facts.gsp.imemBytes && !facts.gsp.dmemBytes &&
              !facts.sec2.imemBytes && !facts.sec2.dmemBytes);
    device.reads.clear();
    checkTrue("production descriptor cannot supply debug fuse slot",
              !nvGa107ObserveFwsecFuse(facts, capture, &BootFactDevice::read, &device).descriptorRead &&
              device.reads.empty());
    const NVU32 appOffset = kTableFile + 12;
    put8(acpi.rom, appOffset, NV_FWSEC_APPID_FWSEC_DBG);
    policy.useDebugFwsec = facts.useDebugFwsec;
    device.fuse = 3;
    checkVerdict("measured debug mode selects a debug FWSEC descriptor",
                 nvVbiosAcquire(&io, &policy, first.data(), second.data(), kRomBytes, &capture),
                 NV_VBIOS_ACQ_OK);
    checkTrue("debug-selected descriptor supplies the fuse slot",
              nvGa107ObserveFwsecFuse(facts, capture, &BootFactDevice::read, &device).readable &&
              device.reads == std::vector<NVU32>{0x8241e0});
    device.debug = 0xffffffffu;
    facts = nvGa107ObserveBootFacts(0x10de, 0x25a2, &BootFactDevice::read, &device);
    device.reads.clear();
    checkTrue("unreadable debug fuse blocks FWSEC version observation",
              !nvGa107ObserveFwsecFuse(facts, capture, &BootFactDevice::read, &device).descriptorRead &&
              device.reads.empty());
}

int main(void)
{
    std::printf("NVVbiosAcquire.hpp -- bounded full-VBIOS acquisition (ACPI _ROM / PROM)\n");
    testNames();
    testHelpers();
    testValidateImage();
    testChainRefusals();
    testNpde();
    testAcpi();
    testPromReadOnly();
    testPromShadowGate();
    testChooser();
    testGa107BootFacts();
    testRealVbios();
    reportOperatorImage();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
