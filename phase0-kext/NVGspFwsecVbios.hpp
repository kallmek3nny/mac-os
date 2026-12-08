//
//  NVGspFwsecVbios.hpp
//  BIT header and falcon ucode table walk over a VBIOS image -- the lookup
//  half of kgspParseFwsecUcodeFromVbiosImg().
//
//  Phase 4, card t-7c8233 (NV-GSP-FWSEC-PARSE, row 1 of 3050-gsp-boot-gap.md).
//  Like NVRiscvUcode.hpp this is DELIBERATELY DEPENDENCY-FREE: no includes
//  beyond NVDecode.hpp, every type a plain builtin, so tests/ compiles the
//  identical file under MSVC and runs it. Nothing here touches hardware -- it
//  is byte-offset arithmetic over a ROM image the caller already holds. No MMIO.
//
//  Transcribed from NVIDIA/open-gpu-kernel-modules (SPDX: MIT),
//  src/nvidia/src/kernel/gpu/gsp/kernel_gsp_fwsec.c:
//    :43-204    BIT and falcon ucode layouts and their pack formats
//    :404-455   s_vbiosFindBitHeader
//    :467-693   s_vbiosParseFwsecUcodeDescFromBit
//    :1110-1158 kgspParseFwsecUcodeFromVbiosImg_IMPL, the caller of both
//
//  NOT here: s_vbiosFillFlcnUcodeFromDescV2/V3, which copy the ucode image out
//  of the ROM. The only VBIOS this project holds is truncated (see the observed
//  values below), so that half is BLOCKED on a full VBIOS dump and would be
//  untestable against real data if written now.
//

#ifndef NVGspFwsecVbios_hpp
#define NVGspFwsecVbios_hpp

#include "NVDecode.hpp"

//
// ===========================================================================
// FOUR POINTERS, TWO BASES, AND MIXING THEM UP IS SILENT
// ===========================================================================
//
// Every pointer in this walk is read out of the ROM, and they do not share a
// base:
//
//   BIT header           found by scanning; a FILE offset
//   BIT token DataPtr    a FILE offset -- OpenRM uses it as-is (:542, :564)
//   FalconUcodeTablePtr  relative to the PCI EXPANSION ROM (:575-576)
//   entry DescPtr        relative to the PCI EXPANSION ROM (:629, :671)
//
// expansionRomOffset is the first extension image's offset minus the first
// base image's length when both exist, and zero otherwise. The caller passes
// ROM bytes starting at the first PCI image. See nvVbiosExpansionRomOffset()
// and OpenRM's kernel_gsp_vbios_tu102.c:403-412. Apply the offset only to the
// Falcon table and descriptor pointers. BIT token DataPtr is a file offset.
//
// Hence NVFwsecDesc reports each rebased pointer twice: as stored, and as the
// file offset this parser actually read.
// ===========================================================================
//

// ---------------------------------------------------------------------------
// BIT header -- BIT_HEADER_V1_00, :43-58. Packed, little-endian, 12 bytes.
// ---------------------------------------------------------------------------

#define NV_FWSEC_BIT_HEADER_ID                   0xB8FF
#define NV_FWSEC_BIT_HEADER_SIGNATURE            0x00544942   // 'BIT' then NUL

#define NV_FWSEC_BIT_HDR_ID_OFFSET               0x00   // u16
#define NV_FWSEC_BIT_HDR_SIGNATURE_OFFSET        0x02   // u32
#define NV_FWSEC_BIT_HDR_BCD_VERSION_OFFSET      0x06   // u16
#define NV_FWSEC_BIT_HDR_HEADER_SIZE_OFFSET      0x08   // u8, BIT_HEADER_SIZE_OFFSET
#define NV_FWSEC_BIT_HDR_TOKEN_SIZE_OFFSET       0x09   // u8
#define NV_FWSEC_BIT_HDR_TOKEN_ENTRIES_OFFSET    0x0A   // u8
#define NV_FWSEC_BIT_HDR_CHECKSUM_OFFSET         0x0B   // u8
#define NV_FWSEC_BIT_HDR_PACKED_SIZE             12     // '1w1d1w4b'

// ---------------------------------------------------------------------------
// BIT token -- BIT_TOKEN_V1_00, :60-73. The entry STRIDE is the header's
// TokenSize; the packed layout read from each entry depends on it:
//   TokenSize >= 8   '2b1w1d'   DataPtr is a u32
//   TokenSize >= 6   '2b2w'     DataPtr is a u16
//   TokenSize <  6   refused    (:503-509)
// ---------------------------------------------------------------------------

#define NV_FWSEC_BIT_TOKEN_SIZE_6                6
#define NV_FWSEC_BIT_TOKEN_SIZE_8                8

#define NV_FWSEC_BIT_TOKEN_ID_OFFSET             0x00   // u8
#define NV_FWSEC_BIT_TOKEN_DATA_VERSION_OFFSET   0x01   // u8
#define NV_FWSEC_BIT_TOKEN_DATA_SIZE_OFFSET      0x02   // u16
#define NV_FWSEC_BIT_TOKEN_DATA_PTR_OFFSET       0x04   // u16 or u32, see above

#define NV_FWSEC_BIT_TOKEN_BIOSDATA              0x42   // 'B'
#define NV_FWSEC_BIT_TOKEN_FALCON_DATA           0x70   // 'p'

// BIT_DATA_BIOSDATA_BINVER, :77-88: u32 Version, u8 OemVersion.
#define NV_FWSEC_BIOSDATA_VERSION_1              1
#define NV_FWSEC_BIOSDATA_VERSION_2              2
#define NV_FWSEC_BIOSDATA_BINVER_SIZE_5          5

// BIT_DATA_FALCON_DATA_V2, :90-98: u32 FalconUcodeTablePtr.
#define NV_FWSEC_FALCON_DATA_VERSION_2           2
#define NV_FWSEC_FALCON_DATA_V2_SIZE_4           4

// ---------------------------------------------------------------------------
// Falcon ucode table -- FALCON_UCODE_TABLE_HDR_V1 ('6b', :100-112) followed
// by EntryCount entries of FALCON_UCODE_TABLE_ENTRY_V1 ('2b1d', :114-123).
// The header's HeaderSize and EntrySize are the strides; 6 is the minimum
// for both (:586-592).
// ---------------------------------------------------------------------------

#define NV_FWSEC_TABLE_HDR_V1_VERSION            1
#define NV_FWSEC_TABLE_HDR_V1_SIZE_6             6
#define NV_FWSEC_TABLE_HDR_VERSION_OFFSET        0x00
#define NV_FWSEC_TABLE_HDR_HEADER_SIZE_OFFSET    0x01
#define NV_FWSEC_TABLE_HDR_ENTRY_SIZE_OFFSET     0x02
#define NV_FWSEC_TABLE_HDR_ENTRY_COUNT_OFFSET    0x03
#define NV_FWSEC_TABLE_HDR_DESC_VERSION_OFFSET   0x04
#define NV_FWSEC_TABLE_HDR_DESC_SIZE_OFFSET      0x05

#define NV_FWSEC_TABLE_ENTRY_V1_SIZE_6           6
#define NV_FWSEC_TABLE_ENTRY_APP_ID_OFFSET       0x00   // u8
#define NV_FWSEC_TABLE_ENTRY_TARGET_ID_OFFSET    0x01   // u8
#define NV_FWSEC_TABLE_ENTRY_DESC_PTR_OFFSET     0x02   // u32, unaligned

#define NV_FWSEC_APPID_FIRMWARE_SEC_LIC          0x05
#define NV_FWSEC_APPID_FWSEC_DBG                 0x45
#define NV_FWSEC_APPID_FWSEC_PROD                0x85

// ---------------------------------------------------------------------------
// FALCON_UCODE_DESC_HEADER.vDesc, :129-146. One u32 at the entry's DescPtr:
//   bit 0       FLAGS_VERSION: 1 = the VERSION field below is meaningful
//   bits 15:8   VERSION        2 or 3 for FWSEC (:639)
//   bits 31:16  SIZE           the descriptor's declared byte size
// The descriptor body is read with the V2 '15d' (60 B) or the V3 '9d1w2b2w'
// (44 B) format, and only when SIZE is at least that large (:653-669).
// ---------------------------------------------------------------------------

#define NV_FWSEC_VDESC_FLAGS_VERSION_AVAILABLE   0x00000001
#define NV_FWSEC_VDESC_VERSION_SHIFT             8
#define NV_FWSEC_VDESC_VERSION_MASK              0x000000FF
#define NV_FWSEC_VDESC_SIZE_SHIFT                16
#define NV_FWSEC_VDESC_SIZE_MASK                 0x0000FFFF

#define NV_FWSEC_DESC_VERSION_V2                 2
#define NV_FWSEC_DESC_VERSION_V3                 3
#define NV_FWSEC_DESC_V2_SIZE_60                 60
#define NV_FWSEC_DESC_V3_SIZE_44                 44
#define NV_FWSEC_DESC_V3_UCODE_ID_OFFSET         38
#define NV_FWSEC_DESC_V3_SIGNATURE_VERSIONS_OFFSET 40

// ---------------------------------------------------------------------------
// Observed values -- reference/ga107-firmware/vbios-ga107.rom, measured by
// tools/parse-vbios.py and recorded in reference/ga107-firmware/README.md.
//
// The dump is the 64 KiB PCI ROM BAR window, not the flash. Its BIT header is
// valid and every BIT token pointer lands inside it EXCEPT the one that
// matters: FALCON_DATA names a table at 0x077F77, 426,365 bytes past the end.
// Against this file the expected verdict is therefore
// NV_FWSEC_ERR_TABLE_OUTSIDE -- not OK, and not 'no FWSEC' -- PROVIDED token
// 0x70 carries DataVersion 2. parse-vbios.py reads the pointer without
// checking that version, so the host test has to measure it rather than
// assume it. A full VBIOS dump (nvflash, a vendor image for board
// 725M47360010, or the SPI flash) is what moves the verdict.
// ---------------------------------------------------------------------------

#define NV_FWSEC_GA107_DUMP_FILE_SIZE            65024
#define NV_FWSEC_GA107_EXPANSION_ROM_OFFSET      0x00000000   // 55 AA at 0, no NVGI
#define NV_FWSEC_GA107_BIT_OFFSET                0x000001B0
#define NV_FWSEC_GA107_BIT_TOKEN_SIZE            6
#define NV_FWSEC_GA107_BIT_TOKEN_ENTRIES         17
#define NV_FWSEC_GA107_FALCON_TABLE_PTR          0x00077F77

//
// A field the walk never reached reads NONE rather than 0. 0 is a legal ROM
// offset -- it is where the 55 AA header lives -- so a zero-initialised output
// would hand a caller a plausible pointer for a stage that never ran.
//
#define NV_FWSEC_NONE                            0xFFFFFFFFu

// ---------------------------------------------------------------------------
// Accessors. Every read is bounds-checked against a caller-supplied length
// BEFORE it happens: the ROM arrives from a source the kext does not control.
// The raw readers below do no checking of their own and are only called
// after nvFwsecFits() has said yes. Byte-by-byte, never a cast: none of these
// fields is aligned.
// ---------------------------------------------------------------------------

static inline bool nvFwsecFits(NVU32 len, NVU32 off, NVU32 size)
{
    // Overflow-safe: never computes off + size.
    return off <= len && size <= (len - off);
}

static inline bool nvFwsecAdd(NVU32 a, NVU32 b, NVU32 *out)
{
    if (b > 0xFFFFFFFFu - a) {
        return false;
    }
    *out = a + b;
    return true;
}

static inline NVU32 nvFwsecRead8(const unsigned char *buf, NVU32 off)
{
    return (NVU32)buf[off];
}

static inline NVU32 nvFwsecRead16(const unsigned char *buf, NVU32 off)
{
    return (NVU32)buf[off] | ((NVU32)buf[off + 1] << 8);
}

static inline NVU32 nvFwsecRead32(const unsigned char *buf, NVU32 off)
{
    return (NVU32)buf[off]
         | ((NVU32)buf[off + 1] << 8)
         | ((NVU32)buf[off + 2] << 16)
         | ((NVU32)buf[off + 3] << 24);
}

// ---------------------------------------------------------------------------
// BIT header -- s_vbiosFindBitHeader, :404-455.
// ---------------------------------------------------------------------------

//
// Is there a valid BIT header at `off`? ID, signature, and a checksum over
// HeaderSize bytes that sums to 0 mod 256.
//
// Two deliberate departures from OpenRM, both in the refusing direction:
//   - HeaderSize below the 12 packed bytes is refused. OpenRM would sum zero
//     bytes, call that a valid checksum, and then read tokens starting inside
//     the header it had just accepted.
//   - A candidate whose checksum span runs off the image is SKIPPED and the
//     scan continues. OpenRM aborts the whole scan there (:439, :450); a
//     truncated dump must not lose a later, intact header to an earlier
//     stray match.
//
static inline bool nvFwsecBitHeaderAt(const unsigned char *buf, NVU32 len, NVU32 off)
{
    if (!buf || !nvFwsecFits(len, off, NV_FWSEC_BIT_HDR_PACKED_SIZE)) {
        return false;
    }
    if (nvFwsecRead16(buf, off + NV_FWSEC_BIT_HDR_ID_OFFSET) != NV_FWSEC_BIT_HEADER_ID) {
        return false;
    }
    if (nvFwsecRead32(buf, off + NV_FWSEC_BIT_HDR_SIGNATURE_OFFSET) !=
        NV_FWSEC_BIT_HEADER_SIGNATURE) {
        return false;
    }

    NVU32 headerSize = nvFwsecRead8(buf, off + NV_FWSEC_BIT_HDR_HEADER_SIZE_OFFSET);
    if (headerSize < NV_FWSEC_BIT_HDR_PACKED_SIZE || !nvFwsecFits(len, off, headerSize)) {
        return false;
    }

    NVU32 sum = 0;
    for (NVU32 j = 0; j < headerSize; ++j) {
        sum += nvFwsecRead8(buf, off + j);
    }
    return (sum & 0xFFu) == 0;
}

//
// First valid BIT header in the image, scanning up from offset 0 as OpenRM
// does. The six-byte ID + signature plus the checksum is specific enough that
// a linear scan is safe.
//
static inline bool nvFwsecFindBitHeader(const unsigned char *buf, NVU32 len, NVU32 *outOff)
{
    if (!buf || len < NV_FWSEC_BIT_HDR_PACKED_SIZE) {
        return false;
    }
    for (NVU32 off = 0; off <= len - NV_FWSEC_BIT_HDR_PACKED_SIZE; ++off) {
        if (nvFwsecBitHeaderAt(buf, len, off)) {
            if (outOff) {
                *outOff = off;
            }
            return true;
        }
    }
    return false;
}

//
// Header fields. Unchecked: call only once nvFwsecBitHeaderAt(bitOff) is true.
//
static inline NVU32 nvFwsecBitHeaderSize(const unsigned char *buf, NVU32 bitOff)
{
    return nvFwsecRead8(buf, bitOff + NV_FWSEC_BIT_HDR_HEADER_SIZE_OFFSET);
}

static inline NVU32 nvFwsecBitTokenSize(const unsigned char *buf, NVU32 bitOff)
{
    return nvFwsecRead8(buf, bitOff + NV_FWSEC_BIT_HDR_TOKEN_SIZE_OFFSET);
}

static inline NVU32 nvFwsecBitTokenEntries(const unsigned char *buf, NVU32 bitOff)
{
    return nvFwsecRead8(buf, bitOff + NV_FWSEC_BIT_HDR_TOKEN_ENTRIES_OFFSET);
}

// ---------------------------------------------------------------------------
// BIT tokens.
// ---------------------------------------------------------------------------

typedef struct {
    NVU32 tokenId;
    NVU32 dataVersion;
    NVU32 dataSize;
    NVU32 dataPtr;      // FILE offset of the token's data -- never rebased
} NVFwsecBitToken;

//
// Decode BIT token `index`. False if the BIT header at bitOff is not valid,
// its TokenSize is below 6, index is past TokenEntries, or the entry runs off
// the image. index < 256 and TokenSize < 256, so index * TokenSize cannot
// overflow; the adds onto bitOff are still checked.
//
static inline bool nvFwsecBitTokenRead(const unsigned char *buf,
                                       NVU32 len,
                                       NVU32 bitOff,
                                       NVU32 index,
                                       NVFwsecBitToken *out)
{
    if (!nvFwsecBitHeaderAt(buf, len, bitOff)) {
        return false;
    }
    if (index >= nvFwsecBitTokenEntries(buf, bitOff)) {
        return false;
    }

    NVU32 headerSize = nvFwsecBitHeaderSize(buf, bitOff);
    NVU32 tokenSize  = nvFwsecBitTokenSize(buf, bitOff);

    NVU32 packed;
    if (tokenSize >= NV_FWSEC_BIT_TOKEN_SIZE_8) {
        packed = NV_FWSEC_BIT_TOKEN_SIZE_8;
    } else if (tokenSize >= NV_FWSEC_BIT_TOKEN_SIZE_6) {
        packed = NV_FWSEC_BIT_TOKEN_SIZE_6;
    } else {
        return false;
    }

    NVU32 entryOff;
    if (!nvFwsecAdd(bitOff, headerSize, &entryOff) ||
        !nvFwsecAdd(entryOff, index * tokenSize, &entryOff) ||
        !nvFwsecFits(len, entryOff, packed)) {
        return false;
    }

    if (out) {
        out->tokenId     = nvFwsecRead8(buf, entryOff + NV_FWSEC_BIT_TOKEN_ID_OFFSET);
        out->dataVersion = nvFwsecRead8(buf, entryOff + NV_FWSEC_BIT_TOKEN_DATA_VERSION_OFFSET);
        out->dataSize    = nvFwsecRead16(buf, entryOff + NV_FWSEC_BIT_TOKEN_DATA_SIZE_OFFSET);
        out->dataPtr     = (packed == NV_FWSEC_BIT_TOKEN_SIZE_8)
                         ? nvFwsecRead32(buf, entryOff + NV_FWSEC_BIT_TOKEN_DATA_PTR_OFFSET)
                         : nvFwsecRead16(buf, entryOff + NV_FWSEC_BIT_TOKEN_DATA_PTR_OFFSET);
    }
    return true;
}

//
// VBIOS version from the BIOSDATA token, which :533-552 captures on the way
// past: Version (u32) and OemVersion (u8). OpenRM combines them as
// (Version << 8) | OemVersion in a u64; this header has no 64-bit type to
// lean on, so the two halves are returned separately.
//
// The size test is OpenRM's DataSize > 5, strictly, kept as written. OpenRM
// lets a later matching token overwrite an earlier one; this returns the
// first. A ROM with two BIOSDATA tokens is not one this project has seen.
//
static inline bool nvFwsecBiosVersion(const unsigned char *buf,
                                      NVU32 len,
                                      NVU32 bitOff,
                                      NVU32 *outVersion,
                                      NVU32 *outOem)
{
    if (!nvFwsecBitHeaderAt(buf, len, bitOff)) {
        return false;
    }
    NVU32 entries = nvFwsecBitTokenEntries(buf, bitOff);
    for (NVU32 i = 0; i < entries; ++i) {
        NVFwsecBitToken tok;
        if (!nvFwsecBitTokenRead(buf, len, bitOff, i, &tok)) {
            continue;
        }
        if (tok.tokenId != NV_FWSEC_BIT_TOKEN_BIOSDATA ||
            (tok.dataVersion != NV_FWSEC_BIOSDATA_VERSION_1 &&
             tok.dataVersion != NV_FWSEC_BIOSDATA_VERSION_2) ||
            tok.dataSize <= NV_FWSEC_BIOSDATA_BINVER_SIZE_5 ||
            !nvFwsecFits(len, tok.dataPtr, NV_FWSEC_BIOSDATA_BINVER_SIZE_5)) {
            continue;
        }
        if (outVersion) {
            *outVersion = nvFwsecRead32(buf, tok.dataPtr);
        }
        if (outOem) {
            *outOem = nvFwsecRead8(buf, tok.dataPtr + 4);
        }
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// The walk -- s_vbiosParseFwsecUcodeDescFromBit, :467-693.
//
// WHY A VERDICT, AND WHY ITS ORDER MATTERS
//
// OpenRM returns NV_ERR_INVALID_DATA for every way this can fail, and skips
// (continue) past each bad token and entry rather than stopping. Keeping the
// skip semantics is required -- a ROM OpenRM accepts must be accepted here --
// but one error code for a dozen causes is the bare-bool problem
// NVRiscvUcode.hpp already paid for: the GA107 dump fails because it is
// TRUNCATED, and that has to read differently from a ROM with no FWSEC.
//
// So each candidate token and entry gets its own refusal, and the walk
// returns the HIGHEST-ranked one. The enum is ordered by how far a candidate
// got, with one exception per array level: a token or entry that runs off the
// image outranks 'none matched', because the arrays are contiguous -- once
// one entry is past the end every later one is too, and the wanted one may be
// among them. 'Not found in what was readable' is not 'not present'.
//
// Spelled as an enum rather than #defines for the same reason as
// NVRiscvUcodeVerdict: these are this driver's bookkeeping, not hardware.
// ---------------------------------------------------------------------------

typedef enum {
    NV_FWSEC_OK = 0,

    NV_FWSEC_ERR_NO_BIT_HEADER,        // no ID + signature with a valid checksum
    NV_FWSEC_ERR_BIT_TOKEN_SIZE,       // BIT TokenSize below 6 (:503-509)
    NV_FWSEC_ERR_NO_FALCON_TOKEN,      // no token 0x70 with version 2, size >= 4
    NV_FWSEC_ERR_TOKEN_OUTSIDE,        // a BIT token entry runs off the image
    NV_FWSEC_ERR_FALCON_DATA_OUTSIDE,  // token 0x70's 4-byte payload is off-image
    NV_FWSEC_ERR_TABLE_NULL,           // FalconUcodeTablePtr is 0
    NV_FWSEC_ERR_TABLE_OUTSIDE,        // table header off-image: the GA107 dump
    NV_FWSEC_ERR_TABLE_VERSION,        // version != 1, or a stride below 6
    NV_FWSEC_ERR_NO_FWSEC_ENTRY,       // no entry with a wanted application ID
    NV_FWSEC_ERR_ENTRY_OUTSIDE,        // a table entry runs off the image
    NV_FWSEC_ERR_DESC_HDR_OUTSIDE,     // the FWSEC entry's vDesc word is off-image
    NV_FWSEC_ERR_DESC_VERSION_MISSING, // vDesc FLAGS_VERSION is 0 (:640-646)
    NV_FWSEC_ERR_DESC_VERSION,         // not V2 with size >= 60 or V3 with >= 44
    NV_FWSEC_ERR_DESC_OUTSIDE,         // descriptor body runs off the image

    NV_FWSEC_VERDICT_LIMIT
} NVFwsecVerdict;

//
// Every verdict below the limit must have a name; the test loop bounds on
// NV_FWSEC_VERDICT_LIMIT so a code added with no arm here reddens on the
// commit that adds it.
//
static inline const char *nvFwsecVerdictName(NVFwsecVerdict v)
{
    switch (v) {
    case NV_FWSEC_OK:                       return "FWSEC descriptor located";
    case NV_FWSEC_ERR_NO_BIT_HEADER:        return "no valid BIT header";
    case NV_FWSEC_ERR_BIT_TOKEN_SIZE:       return "BIT token size below 6";
    case NV_FWSEC_ERR_NO_FALCON_TOKEN:      return "no BIT FALCON_DATA v2 token";
    case NV_FWSEC_ERR_TOKEN_OUTSIDE:        return "BIT token outside image";
    case NV_FWSEC_ERR_FALCON_DATA_OUTSIDE:  return "FALCON_DATA payload outside image";
    case NV_FWSEC_ERR_TABLE_NULL:           return "falcon ucode table pointer is null";
    case NV_FWSEC_ERR_TABLE_OUTSIDE:        return "falcon ucode table outside image";
    case NV_FWSEC_ERR_TABLE_VERSION:        return "falcon ucode table header not V1";
    case NV_FWSEC_ERR_NO_FWSEC_ENTRY:       return "no FWSEC entry in falcon ucode table";
    case NV_FWSEC_ERR_ENTRY_OUTSIDE:        return "falcon ucode table entry outside image";
    case NV_FWSEC_ERR_DESC_HDR_OUTSIDE:     return "FWSEC descriptor header outside image";
    case NV_FWSEC_ERR_DESC_VERSION_MISSING: return "FWSEC descriptor version unavailable";
    case NV_FWSEC_ERR_DESC_VERSION:         return "FWSEC descriptor not V2/60 or V3/44";
    case NV_FWSEC_ERR_DESC_OUTSIDE:         return "FWSEC descriptor body outside image";
    default:                                return "unrecognised FWSEC verdict";
    }
}

//
// How far the walk got. On OK every field is set. On a refusal the fields
// describe the candidate that produced the returned verdict, and any stage it
// never reached reads NV_FWSEC_NONE -- so the GA107 dump should report
// bitOffset 0x1B0 and tablePtr 0x077F77 alongside TABLE_OUTSIDE, the same
// evidence README.md records by hand.
//
typedef struct {
    NVU32 bitOffset;         // file offset of the BIT header
    NVU32 tokenIndex;        // BIT token that carried FALCON_DATA
    NVU32 falconDataOffset;  // file offset of its 4-byte payload (token DataPtr)
    NVU32 tablePtr;          // FalconUcodeTablePtr as stored: expansion-ROM-relative
    NVU32 tableOffset;       // file offset read: expansionRomOffset + tablePtr
    NVU32 entryIndex;        // table entry chosen
    NVU32 appId;             // its ApplicationID
    NVU32 descPtr;           // its DescPtr as stored: expansion-ROM-relative
    NVU32 descOffset;        // file offset read: expansionRomOffset + descPtr
    NVU32 descVersion;       // vDesc VERSION: 2 or 3 on OK
    NVU32 descSize;          // vDesc SIZE: the descriptor's declared byte size
} NVFwsecDesc;

static inline void nvFwsecDescClear(NVFwsecDesc *d)
{
    d->bitOffset        = NV_FWSEC_NONE;
    d->tokenIndex       = NV_FWSEC_NONE;
    d->falconDataOffset = NV_FWSEC_NONE;
    d->tablePtr         = NV_FWSEC_NONE;
    d->tableOffset      = NV_FWSEC_NONE;
    d->entryIndex       = NV_FWSEC_NONE;
    d->appId            = NV_FWSEC_NONE;
    d->descPtr          = NV_FWSEC_NONE;
    d->descOffset       = NV_FWSEC_NONE;
    d->descVersion      = NV_FWSEC_NONE;
    d->descSize         = NV_FWSEC_NONE;
}

//
// :619-625, inverted from a skip test into a want test. FIRMWARE_SEC_LIC is
// taken in either mode; otherwise the debug or the production FWSEC ID, never
// both. Which one is wanted is the caller's call (OpenRM asks
// kgspIsDebugModeEnabled_HAL, :1139) -- this header reads no fuses.
//
static inline bool nvFwsecAppIdWanted(NVU32 appId, bool useDebugFwsec)
{
    if (appId == NV_FWSEC_APPID_FIRMWARE_SEC_LIC) {
        return true;
    }
    return useDebugFwsec ? (appId == NV_FWSEC_APPID_FWSEC_DBG)
                         : (appId == NV_FWSEC_APPID_FWSEC_PROD);
}

//
// Bytes OpenRM reads for a descriptor of this version and declared size, or 0
// when it would skip the entry (:653-669).
//
static inline NVU32 nvFwsecDescPackedSize(NVU32 version, NVU32 size)
{
    if (version == NV_FWSEC_DESC_VERSION_V2 && size >= NV_FWSEC_DESC_V2_SIZE_60) {
        return NV_FWSEC_DESC_V2_SIZE_60;
    }
    if (version == NV_FWSEC_DESC_VERSION_V3 && size >= NV_FWSEC_DESC_V3_SIZE_44) {
        return NV_FWSEC_DESC_V3_SIZE_44;
    }
    return 0;
}

//
// One table entry at file offset entryOff (:595-687). Fills the entry fields
// of *d as far as it gets.
//
static inline NVFwsecVerdict nvFwsecTryEntry(const unsigned char *buf,
                                             NVU32 len,
                                             NVU32 expansionRomOffset,
                                             bool useDebugFwsec,
                                             NVU32 entryOff,
                                             NVFwsecDesc *d)
{
    if (!nvFwsecFits(len, entryOff, NV_FWSEC_TABLE_ENTRY_V1_SIZE_6)) {
        return NV_FWSEC_ERR_ENTRY_OUTSIDE;
    }
    d->appId   = nvFwsecRead8(buf, entryOff + NV_FWSEC_TABLE_ENTRY_APP_ID_OFFSET);
    d->descPtr = nvFwsecRead32(buf, entryOff + NV_FWSEC_TABLE_ENTRY_DESC_PTR_OFFSET);
    if (!nvFwsecAppIdWanted(d->appId, useDebugFwsec)) {
        return NV_FWSEC_ERR_NO_FWSEC_ENTRY;
    }

    NVU32 descOff;
    if (!nvFwsecAdd(expansionRomOffset, d->descPtr, &descOff)) {
        return NV_FWSEC_ERR_DESC_HDR_OUTSIDE;
    }
    d->descOffset = descOff;
    if (!nvFwsecFits(len, descOff, 4)) {
        return NV_FWSEC_ERR_DESC_HDR_OUTSIDE;
    }

    NVU32 vDesc = nvFwsecRead32(buf, descOff);
    if ((vDesc & NV_FWSEC_VDESC_FLAGS_VERSION_AVAILABLE) == 0) {
        return NV_FWSEC_ERR_DESC_VERSION_MISSING;
    }
    d->descVersion = (vDesc >> NV_FWSEC_VDESC_VERSION_SHIFT) & NV_FWSEC_VDESC_VERSION_MASK;
    d->descSize    = (vDesc >> NV_FWSEC_VDESC_SIZE_SHIFT) & NV_FWSEC_VDESC_SIZE_MASK;

    NVU32 packed = nvFwsecDescPackedSize(d->descVersion, d->descSize);
    if (packed == 0) {
        return NV_FWSEC_ERR_DESC_VERSION;
    }
    if (!nvFwsecFits(len, descOff, packed)) {
        return NV_FWSEC_ERR_DESC_OUTSIDE;
    }
    return NV_FWSEC_OK;
}

//
// One FALCON_DATA token's table (:562-688). Fills the token and table fields
// of *d, then the entry fields of the best entry.
//
static inline NVFwsecVerdict nvFwsecTryTable(const unsigned char *buf,
                                             NVU32 len,
                                             NVU32 expansionRomOffset,
                                             bool useDebugFwsec,
                                             const NVFwsecBitToken *tok,
                                             NVFwsecDesc *d)
{
    if (!nvFwsecFits(len, tok->dataPtr, NV_FWSEC_FALCON_DATA_V2_SIZE_4)) {
        return NV_FWSEC_ERR_FALCON_DATA_OUTSIDE;
    }
    d->falconDataOffset = tok->dataPtr;
    d->tablePtr = nvFwsecRead32(buf, tok->dataPtr);
    if (d->tablePtr == 0) {
        return NV_FWSEC_ERR_TABLE_NULL;
    }

    NVU32 tableOff;
    if (!nvFwsecAdd(expansionRomOffset, d->tablePtr, &tableOff)) {
        return NV_FWSEC_ERR_TABLE_OUTSIDE;
    }
    d->tableOffset = tableOff;
    if (!nvFwsecFits(len, tableOff, NV_FWSEC_TABLE_HDR_V1_SIZE_6)) {
        return NV_FWSEC_ERR_TABLE_OUTSIDE;
    }

    NVU32 version    = nvFwsecRead8(buf, tableOff + NV_FWSEC_TABLE_HDR_VERSION_OFFSET);
    NVU32 headerSize = nvFwsecRead8(buf, tableOff + NV_FWSEC_TABLE_HDR_HEADER_SIZE_OFFSET);
    NVU32 entrySize  = nvFwsecRead8(buf, tableOff + NV_FWSEC_TABLE_HDR_ENTRY_SIZE_OFFSET);
    NVU32 entryCount = nvFwsecRead8(buf, tableOff + NV_FWSEC_TABLE_HDR_ENTRY_COUNT_OFFSET);
    if (version != NV_FWSEC_TABLE_HDR_V1_VERSION ||
        headerSize < NV_FWSEC_TABLE_HDR_V1_SIZE_6 ||
        entrySize < NV_FWSEC_TABLE_ENTRY_V1_SIZE_6) {
        return NV_FWSEC_ERR_TABLE_VERSION;
    }

    //
    // NO_FWSEC_ENTRY is the floor, and it leaves the entry fields NONE: when
    // no entry was wanted there is no entry to report. headerSize, entrySize
    // and e are all below 256, so e * entrySize cannot overflow.
    //
    NVFwsecVerdict best = NV_FWSEC_ERR_NO_FWSEC_ENTRY;
    NVFwsecDesc bestDesc = *d;
    for (NVU32 e = 0; e < entryCount; ++e) {
        NVFwsecDesc c = *d;
        c.entryIndex = e;

        NVU32 entryOff;
        NVFwsecVerdict v;
        if (!nvFwsecAdd(tableOff, headerSize, &entryOff) ||
            !nvFwsecAdd(entryOff, e * entrySize, &entryOff)) {
            v = NV_FWSEC_ERR_ENTRY_OUTSIDE;
        } else {
            v = nvFwsecTryEntry(buf, len, expansionRomOffset, useDebugFwsec,
                                entryOff, &c);
        }

        if (v == NV_FWSEC_OK) {
            *d = c;
            return NV_FWSEC_OK;
        }
        if (v > best) {
            best = v;
            bestDesc = c;
        }
    }
    *d = bestDesc;
    return best;
}

//
// The FWSEC lookup: kgspParseFwsecUcodeFromVbiosImg_IMPL :1132-1146 minus
// the OBJGPU plumbing. Find the BIT header, then walk its tokens for
// FALCON_DATA v2, that table for a FWSEC entry, and that entry's descriptor.
//
// OK means a V2 or V3 descriptor of the declared size lies wholly inside the
// image at out->descOffset. It does NOT mean the ucode the descriptor names
// is inside the image -- that is the Fill step, which is not in this file.
// Like NVRiscvUcode.hpp, nothing here verifies signatures: a descriptor
// found here is well-placed, not trusted.
//
//   buf, len            the ROM image and its length
//   expansionRomOffset  where the PCI expansion ROM starts in buf (see top)
//   useDebugFwsec       true on a debug-fused part; the caller decides
//   out                 may be null for a verdict-only query
//
static inline NVFwsecVerdict nvFwsecLookup(const unsigned char *buf,
                                           NVU32 len,
                                           NVU32 expansionRomOffset,
                                           bool useDebugFwsec,
                                           NVFwsecDesc *out)
{
    NVFwsecDesc best;
    nvFwsecDescClear(&best);

    NVU32 bitOff = 0;
    if (!nvFwsecFindBitHeader(buf, len, &bitOff)) {
        if (out) {
            *out = best;
        }
        return NV_FWSEC_ERR_NO_BIT_HEADER;
    }
    best.bitOffset = bitOff;

    if (nvFwsecBitTokenSize(buf, bitOff) < NV_FWSEC_BIT_TOKEN_SIZE_6) {
        if (out) {
            *out = best;
        }
        return NV_FWSEC_ERR_BIT_TOKEN_SIZE;
    }

    NVFwsecVerdict bestVerdict = NV_FWSEC_ERR_NO_FALCON_TOKEN;
    NVU32 entries = nvFwsecBitTokenEntries(buf, bitOff);
    for (NVU32 t = 0; t < entries; ++t) {
        NVFwsecDesc c;
        nvFwsecDescClear(&c);
        c.bitOffset  = bitOff;
        c.tokenIndex = t;

        NVFwsecBitToken tok;
        NVFwsecVerdict v;
        if (!nvFwsecBitTokenRead(buf, len, bitOff, t, &tok)) {
            v = NV_FWSEC_ERR_TOKEN_OUTSIDE;
        } else if (tok.tokenId != NV_FWSEC_BIT_TOKEN_FALCON_DATA ||
                   tok.dataVersion != NV_FWSEC_FALCON_DATA_VERSION_2 ||
                   tok.dataSize < NV_FWSEC_FALCON_DATA_V2_SIZE_4) {
            continue;   // :554-560 -- not a candidate at all
        } else {
            v = nvFwsecTryTable(buf, len, expansionRomOffset, useDebugFwsec,
                                &tok, &c);
        }

        if (v == NV_FWSEC_OK) {
            if (out) {
                *out = c;
            }
            return NV_FWSEC_OK;
        }
        if (v > bestVerdict) {
            bestVerdict = v;
            best = c;
        }
    }

    if (out) {
        *out = best;
    }
    return bestVerdict;
}

#endif /* NVGspFwsecVbios_hpp */
