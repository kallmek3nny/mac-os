//
//  test_nv_gsp_fwsec_vbios.cpp
//  Host-side tests for NVGspFwsecVbios.hpp -- the BIT header and falcon ucode
//  table walk that locates the FWSEC descriptor in a VBIOS image.
//
//  Card t-7c8233 (NV-GSP-FWSEC-PARSE). Builds under MSVC, GCC and Apple clang.
//  No IOKit, no GPU, no MMIO.
//
//  TWO SECTIONS, as in test_riscv_ucode.cpp. Everything before testRealVbios()
//  is SYNTHETIC: a 1 KiB ROM built in memory, with the table and descriptor
//  pointers on the expansion-ROM base and the BIT token DataPtrs on the file
//  base, so every verdict is reached without reference/ga107-firmware/.
//  testRealVbios() opens reference/ga107-firmware/vbios-ga107.rom and SKIPS
//  with a banner and no checks when it is absent.
//
//  The real dump is the 64 KiB PCI ROM BAR window, so the verdict expected
//  against it is NV_FWSEC_ERR_TABLE_OUTSIDE. That holds only if token 0x70
//  carries DataVersion 2, which tools/parse-vbios.py never checked -- so this
//  file MEASURES that field instead of assuming it.
//

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS 1
#endif

#include <cstdio>
#include <cstring>

#include "../phase0-kext/NVGspFwsecVbios.hpp"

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
        std::printf("  ok    %-50s 0x%X\n", label, (unsigned)actual);
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-50s got 0x%X, expected 0x%X\n",
                label, (unsigned)actual, (unsigned)expected);
}

static void checkBool(const char *label, bool actual, bool expected)
{
    gChecks++;
    if (actual == expected) {
        std::printf("  ok    %-50s %s\n", label, actual ? "true" : "false");
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-50s got %s, expected %s\n",
                label, actual ? "true" : "false", expected ? "true" : "false");
}

static void checkVerdict(const char *label, NVFwsecVerdict actual, NVFwsecVerdict expected)
{
    gChecks++;
    if (actual == expected) {
        std::printf("  ok    %-50s %s\n", label, nvFwsecVerdictName(actual));
        return;
    }
    gFailures++;
    std::printf("  FAIL  %-50s got '%s', expected '%s'\n", label,
                nvFwsecVerdictName(actual), nvFwsecVerdictName(expected));
}

// ---------------------------------------------------------------------------
// The synthetic ROM. Every constant below is a FILE offset. The image stores
// the table and descriptor pointers as (file offset - rom), where rom is the
// expansion ROM's start in the buffer, and the BIT token DataPtrs as-is.
// ---------------------------------------------------------------------------

static const NVU32 kImgSize        = 0x400;
static const NVU32 kBitOff         = 0x100;
static const NVU32 kTokenBase      = kBitOff + NV_FWSEC_BIT_HDR_PACKED_SIZE;
static const NVU32 kBiosDataOff    = 0x180;
static const NVU32 kFalconDataOff  = 0x190;
static const NVU32 kFalconData2Off = 0x1A0;
static const NVU32 kTableFile      = 0x200;
static const NVU32 kDescProdFile   = 0x240;   // V3, 44 bytes
static const NVU32 kDescDbgFile    = 0x280;   // V2, 60 bytes
static const NVU32 kUnwantedFile   = 0x300;
static const NVU32 kAppIdOther     = 0x01;    // an application ID FWSEC never wants
static const NVU32 kBiosVersion    = 0x94071300u;
static const NVU32 kBiosOem        = 0x42u;

static unsigned char gImg[kImgSize];

static void put8(unsigned char *b, NVU32 off, NVU32 v)
{
    b[off] = (unsigned char)(v & 0xFFu);
}

static void put16(unsigned char *b, NVU32 off, NVU32 v)
{
    put8(b, off, v);
    put8(b, off + 1, v >> 8);
}

static void put32(unsigned char *b, NVU32 off, NVU32 v)
{
    put16(b, off, v);
    put16(b, off + 2, v >> 16);
}

static NVU32 vDesc(NVU32 version, NVU32 size)
{
    return NV_FWSEC_VDESC_FLAGS_VERSION_AVAILABLE |
           (version << NV_FWSEC_VDESC_VERSION_SHIFT) |
           (size << NV_FWSEC_VDESC_SIZE_SHIFT);
}

static void putBitHeader(unsigned char *b, NVU32 off, NVU32 headerSize,
                         NVU32 tokenSize, NVU32 entries)
{
    put16(b, off + NV_FWSEC_BIT_HDR_ID_OFFSET, NV_FWSEC_BIT_HEADER_ID);
    put32(b, off + NV_FWSEC_BIT_HDR_SIGNATURE_OFFSET, NV_FWSEC_BIT_HEADER_SIGNATURE);
    put16(b, off + NV_FWSEC_BIT_HDR_BCD_VERSION_OFFSET, 0x0100);
    put8(b, off + NV_FWSEC_BIT_HDR_HEADER_SIZE_OFFSET, headerSize);
    put8(b, off + NV_FWSEC_BIT_HDR_TOKEN_SIZE_OFFSET, tokenSize);
    put8(b, off + NV_FWSEC_BIT_HDR_TOKEN_ENTRIES_OFFSET, entries);
}

// Make the HeaderSize bytes at `off` sum to 0 mod 256.
static void fixBitChecksum(unsigned char *b, NVU32 off)
{
    NVU32 headerSize = b[off + NV_FWSEC_BIT_HDR_HEADER_SIZE_OFFSET];
    put8(b, off + NV_FWSEC_BIT_HDR_CHECKSUM_OFFSET, 0);
    NVU32 sum = 0;
    for (NVU32 j = 0; j < headerSize; ++j)
        sum += b[off + j];
    put8(b, off + NV_FWSEC_BIT_HDR_CHECKSUM_OFFSET, 0x100u - (sum & 0xFFu));
}

static NVU32 tokenAt(NVU32 tokenSize, NVU32 index)
{
    return kTokenBase + index * tokenSize;
}

static void putToken(unsigned char *b, NVU32 tokenSize, NVU32 index,
                     NVU32 id, NVU32 version, NVU32 size, NVU32 ptr)
{
    NVU32 off = tokenAt(tokenSize, index);
    put8(b, off + NV_FWSEC_BIT_TOKEN_ID_OFFSET, id);
    put8(b, off + NV_FWSEC_BIT_TOKEN_DATA_VERSION_OFFSET, version);
    put16(b, off + NV_FWSEC_BIT_TOKEN_DATA_SIZE_OFFSET, size);
    if (tokenSize >= NV_FWSEC_BIT_TOKEN_SIZE_8)
        put32(b, off + NV_FWSEC_BIT_TOKEN_DATA_PTR_OFFSET, ptr);
    else
        put16(b, off + NV_FWSEC_BIT_TOKEN_DATA_PTR_OFFSET, ptr);
}

static NVU32 entryAt(NVU32 index)
{
    return kTableFile + NV_FWSEC_TABLE_HDR_V1_SIZE_6 +
           index * NV_FWSEC_TABLE_ENTRY_V1_SIZE_6;
}

static void putEntry(unsigned char *b, NVU32 index, NVU32 appId, NVU32 descPtr)
{
    NVU32 off = entryAt(index);
    put8(b, off + NV_FWSEC_TABLE_ENTRY_APP_ID_OFFSET, appId);
    put8(b, off + NV_FWSEC_TABLE_ENTRY_TARGET_ID_OFFSET, 0x07);
    put32(b, off + NV_FWSEC_TABLE_ENTRY_DESC_PTR_OFFSET, descPtr);
}

//
// Two BIT tokens (BIOSDATA v2, FALCON_DATA v2) and a three-entry table:
// FWSEC_DBG -> V2 descriptor, FWSEC_PROD -> V3 descriptor, then an entry no
// FWSEC lookup wants.
//
static void buildImage(NVU32 rom, NVU32 tokenSize)
{
    std::memset(gImg, 0, sizeof(gImg));

    putBitHeader(gImg, kBitOff, NV_FWSEC_BIT_HDR_PACKED_SIZE, tokenSize, 2);
    fixBitChecksum(gImg, kBitOff);
    putToken(gImg, tokenSize, 0, NV_FWSEC_BIT_TOKEN_BIOSDATA,
             NV_FWSEC_BIOSDATA_VERSION_2, 8, kBiosDataOff);
    putToken(gImg, tokenSize, 1, NV_FWSEC_BIT_TOKEN_FALCON_DATA,
             NV_FWSEC_FALCON_DATA_VERSION_2, NV_FWSEC_FALCON_DATA_V2_SIZE_4,
             kFalconDataOff);

    put32(gImg, kBiosDataOff, kBiosVersion);
    put8(gImg, kBiosDataOff + 4, kBiosOem);

    put32(gImg, kFalconDataOff, kTableFile - rom);

    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_VERSION_OFFSET, NV_FWSEC_TABLE_HDR_V1_VERSION);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_HEADER_SIZE_OFFSET, NV_FWSEC_TABLE_HDR_V1_SIZE_6);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_ENTRY_SIZE_OFFSET, NV_FWSEC_TABLE_ENTRY_V1_SIZE_6);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_ENTRY_COUNT_OFFSET, 3);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_DESC_VERSION_OFFSET, NV_FWSEC_DESC_VERSION_V3);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_DESC_SIZE_OFFSET, NV_FWSEC_DESC_V3_SIZE_44);

    putEntry(gImg, 0, NV_FWSEC_APPID_FWSEC_DBG,  kDescDbgFile - rom);
    putEntry(gImg, 1, NV_FWSEC_APPID_FWSEC_PROD, kDescProdFile - rom);
    putEntry(gImg, 2, kAppIdOther,               kUnwantedFile - rom);

    put32(gImg, kDescDbgFile,  vDesc(NV_FWSEC_DESC_VERSION_V2, NV_FWSEC_DESC_V2_SIZE_60));
    put32(gImg, kDescProdFile, vDesc(NV_FWSEC_DESC_VERSION_V3, NV_FWSEC_DESC_V3_SIZE_44));
}

static NVFwsecVerdict lookup(NVU32 len, NVU32 rom, bool dbg, NVFwsecDesc *d)
{
    return nvFwsecLookup(gImg, len, rom, dbg, d);
}

// ---------------------------------------------------------------------------

static void testVerdictNames(void)
{
    section("nvFwsecVerdictName -- every verdict below the limit has a name");

    const char *unnamed = nvFwsecVerdictName(NV_FWSEC_VERDICT_LIMIT);
    for (int v = 0; v < (int)NV_FWSEC_VERDICT_LIMIT; ++v) {
        char label[64];
        std::snprintf(label, sizeof(label), "verdict %d is named", v);
        checkBool(label, std::strcmp(nvFwsecVerdictName((NVFwsecVerdict)v), unnamed) != 0, true);
    }
    checkU32("NV_FWSEC_OK is 0", (NVU32)NV_FWSEC_OK, 0);

    // The walk returns the highest-ranked refusal, so this order is behaviour.
    checkBool("TOKEN_OUTSIDE outranks NO_FALCON_TOKEN",
              NV_FWSEC_ERR_TOKEN_OUTSIDE > NV_FWSEC_ERR_NO_FALCON_TOKEN, true);
    checkBool("TABLE_OUTSIDE outranks TABLE_NULL",
              NV_FWSEC_ERR_TABLE_OUTSIDE > NV_FWSEC_ERR_TABLE_NULL, true);
    checkBool("ENTRY_OUTSIDE outranks NO_FWSEC_ENTRY",
              NV_FWSEC_ERR_ENTRY_OUTSIDE > NV_FWSEC_ERR_NO_FWSEC_ENTRY, true);
}

static void testBounds(void)
{
    section("nvFwsecFits / nvFwsecAdd -- overflow-safe bounds");

    checkBool("16-byte image: 0 bytes at 16 fit", nvFwsecFits(16, 16, 0), true);
    checkBool("16-byte image: 1 byte at 16 does not", nvFwsecFits(16, 16, 1), false);
    checkBool("16-byte image: 4 bytes at 12 fit", nvFwsecFits(16, 12, 4), true);
    checkBool("16-byte image: 4 bytes at 13 do not", nvFwsecFits(16, 13, 4), false);
    checkBool("offset past the end does not fit", nvFwsecFits(16, 17, 0), false);
    checkBool("off + size past 2^32 does not fit",
              nvFwsecFits(0xFFFFFFFFu, 0xFFFFFFF0u, 0x20u), false);

    NVU32 sum = 0x12345678u;
    checkBool("add that wraps 2^32 is refused", nvFwsecAdd(0xFFFFFFF0u, 0x10u, &sum), false);
    checkU32("  *out left unchanged", sum, 0x12345678u);
    checkBool("add to exactly 0xFFFFFFFF succeeds", nvFwsecAdd(0xFFFFFFF0u, 0x0Fu, &sum), true);
    checkU32("  sum", sum, 0xFFFFFFFFu);

    checkU32("desc packed size V2/60", nvFwsecDescPackedSize(2, 60), 60);
    checkU32("desc packed size V2/100 reads 60", nvFwsecDescPackedSize(2, 100), 60);
    checkU32("desc packed size V2/59 is skipped", nvFwsecDescPackedSize(2, 59), 0);
    checkU32("desc packed size V3/44", nvFwsecDescPackedSize(3, 44), 44);
    checkU32("desc packed size V3/60 reads 44", nvFwsecDescPackedSize(3, 60), 44);
    checkU32("desc packed size V3/43 is skipped", nvFwsecDescPackedSize(3, 43), 0);
    checkU32("desc packed size V4/64 is skipped", nvFwsecDescPackedSize(4, 64), 0);
}

static void testBitHeader(void)
{
    section("BIT header -- ID, signature, checksum, and the two refusals");

    NVFwsecDesc d;
    NVU32 off = NV_FWSEC_NONE;

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    checkBool("synthetic image has a BIT header",
              nvFwsecFindBitHeader(gImg, kImgSize, &off), true);
    checkU32("  found where it was built", off, kBitOff);
    checkU32("  TokenSize", nvFwsecBitTokenSize(gImg, kBitOff), NV_FWSEC_BIT_TOKEN_SIZE_6);
    checkU32("  TokenEntries", nvFwsecBitTokenEntries(gImg, kBitOff), 2);

    NVU32 sumOff = kBitOff + NV_FWSEC_BIT_HDR_CHECKSUM_OFFSET;
    put8(gImg, sumOff, gImg[sumOff] ^ 0x01u);
    checkBool("checksum off by one -> not a header",
              nvFwsecBitHeaderAt(gImg, kImgSize, kBitOff), false);
    checkVerdict("lookup over it", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_NO_BIT_HEADER);
    checkU32("  bitOffset reads NONE, not 0", d.bitOffset, NV_FWSEC_NONE);
    checkU32("  tablePtr reads NONE", d.tablePtr, NV_FWSEC_NONE);

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    put32(gImg, kBitOff + NV_FWSEC_BIT_HDR_SIGNATURE_OFFSET, 0x00544943u);   // 'CIT'
    fixBitChecksum(gImg, kBitOff);
    checkBool("signature 'CIT' -> not a header",
              nvFwsecBitHeaderAt(gImg, kImgSize, kBitOff), false);

    // OpenRM sums zero bytes, calls that a valid checksum, and reads tokens
    // from inside the header it just accepted.
    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    put8(gImg, kBitOff + NV_FWSEC_BIT_HDR_HEADER_SIZE_OFFSET, 0);
    checkBool("HeaderSize 0 refused (OpenRM accepts it)",
              nvFwsecBitHeaderAt(gImg, kImgSize, kBitOff), false);

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    checkBool("header cut off by the image end -> refused",
              nvFwsecBitHeaderAt(gImg, kBitOff + NV_FWSEC_BIT_HDR_PACKED_SIZE - 1, kBitOff),
              false);
    checkVerdict("lookup over that image, out null",
                 lookup(kBitOff + NV_FWSEC_BIT_HDR_PACKED_SIZE - 1, 0, false, nullptr),
                 NV_FWSEC_ERR_NO_BIT_HEADER);
    checkVerdict("lookup with a null buffer",
                 nvFwsecLookup(nullptr, kImgSize, 0, false, &d), NV_FWSEC_ERR_NO_BIT_HEADER);
    checkVerdict("lookup over a 0-byte image",
                 lookup(0, 0, false, &d), NV_FWSEC_ERR_NO_BIT_HEADER);

    // A candidate whose checksum span runs off the image is SKIPPED. OpenRM
    // aborts the scan there and would lose the intact header behind it.
    unsigned char small[64];
    std::memset(small, 0, sizeof(small));
    putBitHeader(small, 0x00, 200, NV_FWSEC_BIT_TOKEN_SIZE_6, 0);
    putBitHeader(small, 0x20, NV_FWSEC_BIT_HDR_PACKED_SIZE, NV_FWSEC_BIT_TOKEN_SIZE_6, 0);
    fixBitChecksum(small, 0x20);
    off = NV_FWSEC_NONE;
    checkBool("stray header with an off-image span is skipped",
              nvFwsecFindBitHeader(small, (NVU32)sizeof(small), &off), true);
    checkU32("  the scan reached the intact header", off, 0x20);
}

static void testTokens(void)
{
    section("BIT tokens -- 6- and 8-byte layouts, and TokenSize below 6");

    NVFwsecDesc d;
    const NVU32 sizes[2] = { NV_FWSEC_BIT_TOKEN_SIZE_6, NV_FWSEC_BIT_TOKEN_SIZE_8 };
    for (int s = 0; s < 2; ++s) {
        const NVU32 ts = sizes[s];
        char label[64];
        buildImage(0, ts);

        NVFwsecBitToken tok;
        tok.tokenId = tok.dataVersion = tok.dataSize = tok.dataPtr = NV_FWSEC_NONE;
        std::snprintf(label, sizeof(label), "TokenSize %u: token 1 decodes", (unsigned)ts);
        checkBool(label, nvFwsecBitTokenRead(gImg, kImgSize, kBitOff, 1, &tok), true);
        checkU32("  TokenId", tok.tokenId, NV_FWSEC_BIT_TOKEN_FALCON_DATA);
        checkU32("  DataVersion", tok.dataVersion, NV_FWSEC_FALCON_DATA_VERSION_2);
        checkU32("  DataSize", tok.dataSize, NV_FWSEC_FALCON_DATA_V2_SIZE_4);
        checkU32("  DataPtr", tok.dataPtr, kFalconDataOff);
        checkBool("  index == TokenEntries is refused",
                  nvFwsecBitTokenRead(gImg, kImgSize, kBitOff, 2, &tok), false);
        std::snprintf(label, sizeof(label), "TokenSize %u: lookup", (unsigned)ts);
        checkVerdict(label, lookup(kImgSize, 0, false, nullptr), NV_FWSEC_OK);
    }

    // Only the 8-byte layout carries a 32-bit DataPtr; a u16 read sees 0x0190.
    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_8);
    putToken(gImg, NV_FWSEC_BIT_TOKEN_SIZE_8, 1, NV_FWSEC_BIT_TOKEN_FALCON_DATA,
             NV_FWSEC_FALCON_DATA_VERSION_2, NV_FWSEC_FALCON_DATA_V2_SIZE_4,
             0x00010000u + kFalconDataOff);
    NVFwsecBitToken wide;
    wide.tokenId = wide.dataVersion = wide.dataSize = wide.dataPtr = NV_FWSEC_NONE;
    checkBool("TokenSize 8: wide token decodes",
              nvFwsecBitTokenRead(gImg, kImgSize, kBitOff, 1, &wide), true);
    checkU32("  DataPtr read as u32", wide.dataPtr, 0x00010000u + kFalconDataOff);
    checkVerdict("  so its payload is past the 1 KiB image",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_FALCON_DATA_OUTSIDE);

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    put8(gImg, kBitOff + NV_FWSEC_BIT_HDR_TOKEN_SIZE_OFFSET, 5);
    fixBitChecksum(gImg, kBitOff);
    NVFwsecBitToken tok5;
    checkBool("TokenSize 5: token read refused",
              nvFwsecBitTokenRead(gImg, kImgSize, kBitOff, 0, &tok5), false);
    checkVerdict("TokenSize 5: lookup", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_BIT_TOKEN_SIZE);
    checkU32("  bitOffset still reported", d.bitOffset, kBitOff);
    checkU32("  tokenIndex reads NONE", d.tokenIndex, NV_FWSEC_NONE);
}

static void testBiosVersion(void)
{
    section("BIOSDATA -- the VBIOS version captured on the way past");

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    NVU32 ver = NV_FWSEC_NONE;
    NVU32 oem = NV_FWSEC_NONE;
    checkBool("BIOSDATA v2 token found",
              nvFwsecBiosVersion(gImg, kImgSize, kBitOff, &ver, &oem), true);
    checkU32("  Version", ver, kBiosVersion);
    checkU32("  OemVersion", oem, kBiosOem);

    putToken(gImg, NV_FWSEC_BIT_TOKEN_SIZE_6, 0, NV_FWSEC_BIT_TOKEN_BIOSDATA,
             NV_FWSEC_BIOSDATA_VERSION_2, NV_FWSEC_BIOSDATA_BINVER_SIZE_5, kBiosDataOff);
    checkBool("DataSize 5 refused (OpenRM's > 5, strictly)",
              nvFwsecBiosVersion(gImg, kImgSize, kBitOff, &ver, &oem), false);
}

static void testLookupOk(void)
{
    section("nvFwsecLookup -- production and debug FWSEC from one table");

    NVFwsecDesc d;
    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);

    checkVerdict("production-fused part", lookup(kImgSize, 0, false, &d), NV_FWSEC_OK);
    checkU32("  bitOffset", d.bitOffset, kBitOff);
    checkU32("  tokenIndex", d.tokenIndex, 1);
    checkU32("  falconDataOffset", d.falconDataOffset, kFalconDataOff);
    checkU32("  tablePtr", d.tablePtr, kTableFile);
    checkU32("  tableOffset", d.tableOffset, kTableFile);
    checkU32("  entryIndex: FWSEC_PROD is entry 1", d.entryIndex, 1);
    checkU32("  appId", d.appId, NV_FWSEC_APPID_FWSEC_PROD);
    checkU32("  descPtr", d.descPtr, kDescProdFile);
    checkU32("  descOffset", d.descOffset, kDescProdFile);
    checkU32("  descVersion", d.descVersion, NV_FWSEC_DESC_VERSION_V3);
    checkU32("  descSize", d.descSize, NV_FWSEC_DESC_V3_SIZE_44);

    checkVerdict("debug-fused part", lookup(kImgSize, 0, true, &d), NV_FWSEC_OK);
    checkU32("  entryIndex: FWSEC_DBG is entry 0", d.entryIndex, 0);
    checkU32("  appId", d.appId, NV_FWSEC_APPID_FWSEC_DBG);
    checkU32("  descOffset", d.descOffset, kDescDbgFile);
    checkU32("  descVersion", d.descVersion, NV_FWSEC_DESC_VERSION_V2);
    checkU32("  descSize", d.descSize, NV_FWSEC_DESC_V2_SIZE_60);

    checkVerdict("verdict-only query (out null)", lookup(kImgSize, 0, false, nullptr), NV_FWSEC_OK);

    // A V3 descriptor ending exactly on the last byte is inside the image.
    putEntry(gImg, 1, NV_FWSEC_APPID_FWSEC_PROD, kImgSize - NV_FWSEC_DESC_V3_SIZE_44);
    put32(gImg, kImgSize - NV_FWSEC_DESC_V3_SIZE_44,
          vDesc(NV_FWSEC_DESC_VERSION_V3, NV_FWSEC_DESC_V3_SIZE_44));
    checkVerdict("V3 descriptor ending on the last byte", lookup(kImgSize, 0, false, &d), NV_FWSEC_OK);
    checkU32("  descOffset", d.descOffset, kImgSize - NV_FWSEC_DESC_V3_SIZE_44);

    section("application IDs -- FIRMWARE_SEC_LIC in either mode, else DBG xor PROD");
    checkBool("FIRMWARE_SEC_LIC, production", nvFwsecAppIdWanted(NV_FWSEC_APPID_FIRMWARE_SEC_LIC, false), true);
    checkBool("FIRMWARE_SEC_LIC, debug", nvFwsecAppIdWanted(NV_FWSEC_APPID_FIRMWARE_SEC_LIC, true), true);
    checkBool("FWSEC_PROD, production", nvFwsecAppIdWanted(NV_FWSEC_APPID_FWSEC_PROD, false), true);
    checkBool("FWSEC_PROD, debug", nvFwsecAppIdWanted(NV_FWSEC_APPID_FWSEC_PROD, true), false);
    checkBool("FWSEC_DBG, production", nvFwsecAppIdWanted(NV_FWSEC_APPID_FWSEC_DBG, false), false);
    checkBool("FWSEC_DBG, debug", nvFwsecAppIdWanted(NV_FWSEC_APPID_FWSEC_DBG, true), true);
    checkBool("other ID, production", nvFwsecAppIdWanted(kAppIdOther, false), false);
    checkBool("other ID, debug", nvFwsecAppIdWanted(kAppIdOther, true), false);

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    putEntry(gImg, 0, NV_FWSEC_APPID_FIRMWARE_SEC_LIC, kDescDbgFile);
    checkVerdict("FIRMWARE_SEC_LIC ahead of FWSEC_PROD", lookup(kImgSize, 0, false, &d), NV_FWSEC_OK);
    checkU32("  the first wanted entry wins", d.entryIndex, 0);
    checkU32("  appId", d.appId, NV_FWSEC_APPID_FIRMWARE_SEC_LIC);
}

static void testRebase(void)
{
    section("two bases -- table and DescPtr are expansion-ROM-relative, DataPtr is not");

    NVFwsecDesc d;
    const NVU32 rom = 0x40;
    buildImage(rom, NV_FWSEC_BIT_TOKEN_SIZE_6);

    checkVerdict("expansion ROM at file offset 0x40", lookup(kImgSize, rom, false, &d), NV_FWSEC_OK);
    checkU32("  falconDataOffset = DataPtr, NOT rebased", d.falconDataOffset, kFalconDataOff);
    checkU32("  tablePtr as stored", d.tablePtr, kTableFile - rom);
    checkU32("  tableOffset = rom + tablePtr", d.tableOffset, kTableFile);
    checkU32("  descPtr as stored", d.descPtr, kDescProdFile - rom);
    checkU32("  descOffset = rom + descPtr", d.descOffset, kDescProdFile);

    // Forgetting the base reads plausible bytes from the wrong place; here
    // they happen to be zeros, so the table header fails its version test.
    checkVerdict("same image, rebase forgotten", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_VERSION);
    checkU32("  table read from the wrong offset", d.tableOffset, kTableFile - rom);
}

static void testRefusals(void)
{
    section("refusals -- one mutation of the good image each");

    NVFwsecDesc d;
    const NVU32 ts = NV_FWSEC_BIT_TOKEN_SIZE_6;

    buildImage(0, ts);
    put8(gImg, tokenAt(ts, 1) + NV_FWSEC_BIT_TOKEN_ID_OFFSET, 0x71);
    checkVerdict("no token 0x70", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_NO_FALCON_TOKEN);
    checkU32("  bitOffset still reported", d.bitOffset, kBitOff);
    checkU32("  tokenIndex reads NONE", d.tokenIndex, NV_FWSEC_NONE);

    buildImage(0, ts);
    put8(gImg, tokenAt(ts, 1) + NV_FWSEC_BIT_TOKEN_DATA_VERSION_OFFSET, 1);
    checkVerdict("token 0x70 with DataVersion 1", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_NO_FALCON_TOKEN);

    buildImage(0, ts);
    put16(gImg, tokenAt(ts, 1) + NV_FWSEC_BIT_TOKEN_DATA_SIZE_OFFSET, 3);
    checkVerdict("token 0x70 with DataSize 3", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_NO_FALCON_TOKEN);

    buildImage(0, ts);
    checkVerdict("token 1 cut off by the image end",
                 lookup(tokenAt(ts, 1) + ts - 1, 0, false, &d), NV_FWSEC_ERR_TOKEN_OUTSIDE);
    checkU32("  tokenIndex", d.tokenIndex, 1);
    checkU32("  falconDataOffset reads NONE", d.falconDataOffset, NV_FWSEC_NONE);

    buildImage(0, ts);
    putToken(gImg, ts, 1, NV_FWSEC_BIT_TOKEN_FALCON_DATA, NV_FWSEC_FALCON_DATA_VERSION_2,
             NV_FWSEC_FALCON_DATA_V2_SIZE_4, kImgSize - 3);
    checkVerdict("FALCON_DATA payload across the image end",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_FALCON_DATA_OUTSIDE);
    checkU32("  tokenIndex", d.tokenIndex, 1);
    checkU32("  falconDataOffset reads NONE", d.falconDataOffset, NV_FWSEC_NONE);

    buildImage(0, ts);
    put32(gImg, kFalconDataOff, 0);
    checkVerdict("FalconUcodeTablePtr 0", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_NULL);
    checkU32("  falconDataOffset", d.falconDataOffset, kFalconDataOff);
    checkU32("  tablePtr", d.tablePtr, 0);
    checkU32("  tableOffset reads NONE", d.tableOffset, NV_FWSEC_NONE);

    buildImage(0, ts);
    put32(gImg, kFalconDataOff, kImgSize - 5);
    checkVerdict("table header across the image end", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkU32("  tableOffset", d.tableOffset, kImgSize - 5);
    checkU32("  entryIndex reads NONE", d.entryIndex, NV_FWSEC_NONE);

    // The GA107 dump's shape: the pointer names a table far past the end.
    buildImage(0, ts);
    put32(gImg, kFalconDataOff, NV_FWSEC_GA107_FALCON_TABLE_PTR);
    checkVerdict("table pointer 0x077F77 into a 1 KiB image",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkU32("  tablePtr", d.tablePtr, NV_FWSEC_GA107_FALCON_TABLE_PTR);
    checkU32("  tableOffset", d.tableOffset, NV_FWSEC_GA107_FALCON_TABLE_PTR);

    buildImage(0, ts);
    put32(gImg, kFalconDataOff, 0xFFFFFFF8u);
    checkVerdict("rom + tablePtr wraps 2^32", lookup(kImgSize, 0x10, false, &d), NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkU32("  tablePtr as stored", d.tablePtr, 0xFFFFFFF8u);
    checkU32("  tableOffset reads NONE", d.tableOffset, NV_FWSEC_NONE);

    buildImage(0, ts);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_VERSION_OFFSET, 2);
    checkVerdict("table header version 2", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_VERSION);

    buildImage(0, ts);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_HEADER_SIZE_OFFSET, 5);
    checkVerdict("table HeaderSize 5", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_VERSION);

    buildImage(0, ts);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_ENTRY_SIZE_OFFSET, 5);
    checkVerdict("table EntrySize 5", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_VERSION);

    buildImage(0, ts);
    put8(gImg, kTableFile + NV_FWSEC_TABLE_HDR_ENTRY_COUNT_OFFSET, 0);
    checkVerdict("EntryCount 0", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_NO_FWSEC_ENTRY);
    checkU32("  tableOffset", d.tableOffset, kTableFile);
    checkU32("  entryIndex reads NONE", d.entryIndex, NV_FWSEC_NONE);

    buildImage(0, ts);
    putEntry(gImg, 1, kAppIdOther, kDescProdFile);
    checkVerdict("production part, only a FWSEC_DBG entry",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_NO_FWSEC_ENTRY);
    checkU32("  entryIndex reads NONE", d.entryIndex, NV_FWSEC_NONE);
    checkU32("  appId reads NONE", d.appId, NV_FWSEC_NONE);

    buildImage(0, ts);
    putEntry(gImg, 1, NV_FWSEC_APPID_FWSEC_PROD, kImgSize - 2);
    checkVerdict("vDesc word across the image end",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_DESC_HDR_OUTSIDE);
    checkU32("  entryIndex", d.entryIndex, 1);
    checkU32("  appId", d.appId, NV_FWSEC_APPID_FWSEC_PROD);
    checkU32("  descOffset", d.descOffset, kImgSize - 2);
    checkU32("  descVersion reads NONE", d.descVersion, NV_FWSEC_NONE);

    buildImage(0x20, ts);
    putEntry(gImg, 1, NV_FWSEC_APPID_FWSEC_PROD, 0xFFFFFFF0u);
    checkVerdict("rom + DescPtr wraps 2^32",
                 lookup(kImgSize, 0x20, false, &d), NV_FWSEC_ERR_DESC_HDR_OUTSIDE);
    checkU32("  descPtr as stored", d.descPtr, 0xFFFFFFF0u);
    checkU32("  descOffset reads NONE", d.descOffset, NV_FWSEC_NONE);

    buildImage(0, ts);
    put32(gImg, kDescProdFile,
          vDesc(NV_FWSEC_DESC_VERSION_V3, NV_FWSEC_DESC_V3_SIZE_44) &
          ~(NVU32)NV_FWSEC_VDESC_FLAGS_VERSION_AVAILABLE);
    checkVerdict("vDesc FLAGS_VERSION clear",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_DESC_VERSION_MISSING);
    checkU32("  descOffset", d.descOffset, kDescProdFile);
    checkU32("  descVersion reads NONE", d.descVersion, NV_FWSEC_NONE);

    buildImage(0, ts);
    put32(gImg, kDescProdFile, vDesc(NV_FWSEC_DESC_VERSION_V3, 43));
    checkVerdict("V3 descriptor declaring 43 bytes",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_DESC_VERSION);
    checkU32("  descVersion", d.descVersion, NV_FWSEC_DESC_VERSION_V3);
    checkU32("  descSize", d.descSize, 43);

    buildImage(0, ts);
    put32(gImg, kDescProdFile, vDesc(NV_FWSEC_DESC_VERSION_V2, 59));
    checkVerdict("V2 descriptor declaring 59 bytes",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_DESC_VERSION);

    buildImage(0, ts);
    put32(gImg, kDescProdFile, vDesc(4, 64));
    checkVerdict("descriptor version 4", lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_DESC_VERSION);
    checkU32("  descVersion", d.descVersion, 4);

    buildImage(0, ts);
    putEntry(gImg, 1, NV_FWSEC_APPID_FWSEC_PROD, kImgSize - 0x20);
    put32(gImg, kImgSize - 0x20, vDesc(NV_FWSEC_DESC_VERSION_V3, NV_FWSEC_DESC_V3_SIZE_44));
    checkVerdict("V3 descriptor body across the image end",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_DESC_OUTSIDE);
    checkU32("  descOffset", d.descOffset, kImgSize - 0x20);
    checkU32("  descVersion", d.descVersion, NV_FWSEC_DESC_VERSION_V3);
    checkU32("  descSize", d.descSize, NV_FWSEC_DESC_V3_SIZE_44);
}

// Third BIT token: a second FALCON_DATA v2 whose payload holds tablePtr.
static void addSecondFalconToken(NVU32 tablePtr)
{
    put8(gImg, kBitOff + NV_FWSEC_BIT_HDR_TOKEN_ENTRIES_OFFSET, 3);
    fixBitChecksum(gImg, kBitOff);
    putToken(gImg, NV_FWSEC_BIT_TOKEN_SIZE_6, 2, NV_FWSEC_BIT_TOKEN_FALCON_DATA,
             NV_FWSEC_FALCON_DATA_VERSION_2, NV_FWSEC_FALCON_DATA_V2_SIZE_4,
             kFalconData2Off);
    put32(gImg, kFalconData2Off, tablePtr);
}

static void testRanking(void)
{
    section("ranking -- skip bad candidates, report the one that got furthest");

    NVFwsecDesc d;

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    put32(gImg, kFalconDataOff, 0);
    addSecondFalconToken(kTableFile);
    checkVerdict("null table, then a good FALCON_DATA token",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_OK);
    checkU32("  tokenIndex is the second 0x70 token", d.tokenIndex, 2);
    checkU32("  falconDataOffset", d.falconDataOffset, kFalconData2Off);

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    put32(gImg, kFalconDataOff, 0);
    addSecondFalconToken(NV_FWSEC_GA107_FALCON_TABLE_PTR);
    checkVerdict("null table, then an off-image table",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkU32("  tokenIndex", d.tokenIndex, 2);

    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    put32(gImg, kFalconDataOff, NV_FWSEC_GA107_FALCON_TABLE_PTR);
    addSecondFalconToken(0);
    checkVerdict("off-image table, then a null table",
                 lookup(kImgSize, 0, false, &d), NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkU32("  tokenIndex", d.tokenIndex, 1);
    checkU32("  tablePtr", d.tablePtr, NV_FWSEC_GA107_FALCON_TABLE_PTR);

    // Entries are contiguous: once one runs off the end so do the rest, and
    // the wanted one may be among them. That must not read as 'no FWSEC'.
    buildImage(0, NV_FWSEC_BIT_TOKEN_SIZE_6);
    putEntry(gImg, 1, kAppIdOther, kDescProdFile);
    putEntry(gImg, 2, NV_FWSEC_APPID_FWSEC_PROD, kDescProdFile);
    checkVerdict("FWSEC_PROD in entry 2, full image", lookup(kImgSize, 0, false, &d), NV_FWSEC_OK);
    checkU32("  entryIndex", d.entryIndex, 2);
    checkVerdict("same table, image cut inside entry 2",
                 lookup(entryAt(2) + 3, 0, false, &d), NV_FWSEC_ERR_ENTRY_OUTSIDE);
    checkU32("  entryIndex", d.entryIndex, 2);
    checkU32("  appId reads NONE -- never read", d.appId, NV_FWSEC_NONE);
}

// ---------------------------------------------------------------------------
// THE FILE-DRIVEN SECTION.
//
// SKIPS -- banner, zero checks, no failure -- when the dump is absent. The
// path comes from NV_FIRMWARE_DIR, injected by CMake relative to the SOURCE
// directory, for the same reason as in test_riscv_ucode.cpp: a cwd-relative
// path would SKIP rather than fail when ctest runs from elsewhere.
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
static unsigned char gRom[65536];

static void testRealVbios(void)
{
    section("the REAL GA107 VBIOS dump, parsed from disk");

    NVU32 len = loadFile("vbios-ga107.rom", gRom, (NVU32)sizeof(gRom));
    if (len == 0) {
        std::printf("  SKIPPED -- reference/ga107-firmware/vbios-ga107.rom is not in"
                    " this checkout.\n");
        std::printf("  The synthetic sections above still ran. This section"
                    " adds NO checks.\n");
        return;
    }

    checkU32("dump length (64 KiB ROM BAR window)", len, NV_FWSEC_GA107_DUMP_FILE_SIZE);
    checkU32("byte 0 is 0x55: expansion ROM at offset 0", gRom[0], 0x55);
    checkU32("byte 1 is 0xAA", gRom[1], 0xAA);

    NVU32 bitOff = NV_FWSEC_NONE;
    bool found = nvFwsecFindBitHeader(gRom, len, &bitOff);
    checkBool("BIT header found", found, true);
    if (!found) {
        return;
    }
    checkU32("  BIT header offset", bitOff, NV_FWSEC_GA107_BIT_OFFSET);
    checkU32("  TokenSize", nvFwsecBitTokenSize(gRom, bitOff), NV_FWSEC_GA107_BIT_TOKEN_SIZE);
    checkU32("  TokenEntries", nvFwsecBitTokenEntries(gRom, bitOff), NV_FWSEC_GA107_BIT_TOKEN_ENTRIES);

    NVU32 entries = nvFwsecBitTokenEntries(gRom, bitOff);
    NVU32 readable = 0;
    NVU32 falconCount = 0;
    NVU32 falconIndex = NV_FWSEC_NONE;
    NVFwsecBitToken falcon;
    falcon.tokenId = falcon.dataVersion = falcon.dataSize = falcon.dataPtr = NV_FWSEC_NONE;
    for (NVU32 i = 0; i < entries; ++i) {
        NVFwsecBitToken tok;
        if (!nvFwsecBitTokenRead(gRom, len, bitOff, i, &tok)) {
            continue;
        }
        ++readable;
        if (tok.tokenId == NV_FWSEC_BIT_TOKEN_FALCON_DATA) {
            if (falconCount == 0) {
                falconIndex = i;
                falcon = tok;
            }
            ++falconCount;
        }
    }
    checkU32("every BIT token entry is readable", readable, entries);
    checkBool("a token 0x70 is present", falconCount > 0, true);
    if (falconCount == 0) {
        return;
    }
    std::printf("  info  token 0x70: index %u (%u such tokens), DataVersion %u,"
                " DataSize %u, DataPtr 0x%X\n",
                (unsigned)falconIndex, (unsigned)falconCount, (unsigned)falcon.dataVersion,
                (unsigned)falcon.dataSize, (unsigned)falcon.dataPtr);

    // THE measurement the header asks for: parse-vbios.py never read it.
    checkU32("token 0x70 DataVersion is 2 (MEASURED)", falcon.dataVersion,
             NV_FWSEC_FALCON_DATA_VERSION_2);
    checkBool("token 0x70 DataSize >= 4", falcon.dataSize >= NV_FWSEC_FALCON_DATA_V2_SIZE_4, true);
    bool payloadInside = nvFwsecFits(len, falcon.dataPtr, NV_FWSEC_FALCON_DATA_V2_SIZE_4);
    checkBool("its 4-byte payload is inside the dump", payloadInside, true);
    if (!payloadInside) {
        return;
    }
    NVU32 tablePtr = nvFwsecRead32(gRom, falcon.dataPtr);
    checkU32("FalconUcodeTablePtr", tablePtr, NV_FWSEC_GA107_FALCON_TABLE_PTR);
    checkU32("table header ends 426,365 B past the dump",
             tablePtr + NV_FWSEC_TABLE_HDR_V1_SIZE_6 - len, 426365u);

    NVFwsecDesc d;
    checkVerdict("nvFwsecLookup on the dump, production",
                 nvFwsecLookup(gRom, len, NV_FWSEC_GA107_EXPANSION_ROM_OFFSET, false, &d),
                 NV_FWSEC_ERR_TABLE_OUTSIDE);
    checkU32("  bitOffset", d.bitOffset, NV_FWSEC_GA107_BIT_OFFSET);
    checkU32("  tokenIndex is the 0x70 token", d.tokenIndex, falconIndex);
    checkU32("  falconDataOffset is its DataPtr", d.falconDataOffset, falcon.dataPtr);
    checkU32("  tablePtr", d.tablePtr, NV_FWSEC_GA107_FALCON_TABLE_PTR);
    checkU32("  tableOffset (expansion ROM at 0)", d.tableOffset, NV_FWSEC_GA107_FALCON_TABLE_PTR);
    checkU32("  entryIndex reads NONE -- no entry reached", d.entryIndex, NV_FWSEC_NONE);
    checkU32("  descOffset reads NONE", d.descOffset, NV_FWSEC_NONE);
    checkVerdict("debug-fused lookup hits the same wall",
                 nvFwsecLookup(gRom, len, NV_FWSEC_GA107_EXPANSION_ROM_OFFSET, true, nullptr),
                 NV_FWSEC_ERR_TABLE_OUTSIDE);

    NVU32 ver = NV_FWSEC_NONE;
    NVU32 oem = NV_FWSEC_NONE;
    if (nvFwsecBiosVersion(gRom, len, bitOff, &ver, &oem)) {
        std::printf("  info  BIOSDATA Version 0x%08X OemVersion 0x%02X (printed, not pinned)\n",
                    (unsigned)ver, (unsigned)oem);
    } else {
        std::printf("  info  no BIOSDATA v1/v2 token with DataSize > 5 (printed, not pinned)\n");
    }
}

int main(void)
{
    std::printf("NVGspFwsecVbios.hpp -- BIT / falcon ucode table walk (FWSEC lookup)\n");
    testVerdictNames();
    testBounds();
    testBitHeader();
    testTokens();
    testBiosVersion();
    testLookupOk();
    testRebase();
    testRefusals();
    testRanking();
    testRealVbios();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
