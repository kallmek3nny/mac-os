// SPDX-License-Identifier: MIT
// Pure, bounded section extraction and release checks for NVIDIA GSP ELF containers.
#ifndef NV_GSP_FW_CONTAINER_HPP
#define NV_GSP_FW_CONTAINER_HPP

using NVGspFwU8  = unsigned char;
using NVGspFwU16 = unsigned short;
using NVGspFwU32 = unsigned int;
using NVGspFwU64 = unsigned long long;

#define NV_GSP_FW_ELFCLASS32                  1u
#define NV_GSP_FW_ELFCLASS64                  2u
#define NV_GSP_FW_ELFDATA2LSB                 1u
#define NV_GSP_FW_EV_CURRENT                  1u
#define NV_GSP_FW_SHT_PROGBITS                1u
#define NV_GSP_FW_SHT_STRTAB                  3u
#define NV_GSP_FW_ELF32_EHDR_BYTES            52u
#define NV_GSP_FW_ELF64_EHDR_BYTES            64u
#define NV_GSP_FW_ELF32_SHDR_BYTES            40u
#define NV_GSP_FW_ELF64_SHDR_BYTES            64u
#define NV_GSP_FW_IMAGE_NAME                  ".fwimage"
#define NV_GSP_FW_VERSION_NAME                ".fwversion"
#define NV_GSP_FW_GA10X_SIGNATURE_NAME         ".fwsignature_ga10x"
#define NV_GSP_FW_SECTION_NAME_MAX_BYTES      64u // local selector-span policy
#define NV_GSP_FW_VERSION_STORAGE_BYTES       64u // kernel_gsp.c:5747-5751, exclusive size bound

#define NV_GSP_FW_CONTAINER_NOT_ATTEMPTED     0u
#define NV_GSP_FW_CONTAINER_OK                1u
#define NV_GSP_FW_CONTAINER_NULL_BLOB         2u
#define NV_GSP_FW_CONTAINER_NULL_OUTPUT       3u
#define NV_GSP_FW_CONTAINER_SHORT             4u
#define NV_GSP_FW_CONTAINER_BAD_MAGIC         5u
#define NV_GSP_FW_CONTAINER_BAD_CLASS         6u
#define NV_GSP_FW_CONTAINER_BAD_ENDIAN        7u
#define NV_GSP_FW_CONTAINER_BAD_VERSION       8u
#define NV_GSP_FW_CONTAINER_BAD_EHSIZE        9u
#define NV_GSP_FW_CONTAINER_BAD_SHENTSIZE     10u
#define NV_GSP_FW_CONTAINER_BAD_SECTION_TABLE 11u
#define NV_GSP_FW_CONTAINER_BAD_SHSTRNDX      12u
#define NV_GSP_FW_CONTAINER_BAD_STRTAB        13u
#define NV_GSP_FW_CONTAINER_BAD_NAME          14u
#define NV_GSP_FW_CONTAINER_NOT_FOUND         15u
#define NV_GSP_FW_CONTAINER_DUPLICATE         16u
#define NV_GSP_FW_CONTAINER_BAD_IMAGE_TYPE    17u
#define NV_GSP_FW_CONTAINER_EMPTY_IMAGE       18u
#define NV_GSP_FW_CONTAINER_IMAGE_OUTSIDE     19u
#define NV_GSP_FW_CONTAINER_LIMIT             20u

struct NVGspFwImageSection {
    NVGspFwU8 elfClass;
    NVGspFwU32 sectionIndex;
    NVGspFwU64 fileOffset;
    NVGspFwU64 fileBytes;
};

using NVGspFwSection = NVGspFwImageSection;

static inline bool nvGspFwContainerSucceeded(NVGspFwU32 verdict)
{
    return verdict == NV_GSP_FW_CONTAINER_OK;
}

static inline const char *nvGspFwContainerVerdictName(NVGspFwU32 verdict)
{
    switch (verdict) {
        case NV_GSP_FW_CONTAINER_NOT_ATTEMPTED:     return "not-attempted";
        case NV_GSP_FW_CONTAINER_OK:                return "ok";
        case NV_GSP_FW_CONTAINER_NULL_BLOB:         return "null-blob";
        case NV_GSP_FW_CONTAINER_NULL_OUTPUT:       return "null-output";
        case NV_GSP_FW_CONTAINER_SHORT:             return "short";
        case NV_GSP_FW_CONTAINER_BAD_MAGIC:         return "bad-magic";
        case NV_GSP_FW_CONTAINER_BAD_CLASS:         return "bad-class";
        case NV_GSP_FW_CONTAINER_BAD_ENDIAN:        return "bad-endian";
        case NV_GSP_FW_CONTAINER_BAD_VERSION:       return "bad-version";
        case NV_GSP_FW_CONTAINER_BAD_EHSIZE:        return "bad-ehsize";
        case NV_GSP_FW_CONTAINER_BAD_SHENTSIZE:     return "bad-shentsize";
        case NV_GSP_FW_CONTAINER_BAD_SECTION_TABLE: return "bad-section-table";
        case NV_GSP_FW_CONTAINER_BAD_SHSTRNDX:      return "bad-shstrndx";
        case NV_GSP_FW_CONTAINER_BAD_STRTAB:        return "bad-strtab";
        case NV_GSP_FW_CONTAINER_BAD_NAME:          return "bad-name";
        case NV_GSP_FW_CONTAINER_NOT_FOUND:         return "not-found";
        case NV_GSP_FW_CONTAINER_DUPLICATE:         return "duplicate";
        case NV_GSP_FW_CONTAINER_BAD_IMAGE_TYPE:    return "bad-image-type";
        case NV_GSP_FW_CONTAINER_EMPTY_IMAGE:       return "empty-image";
        case NV_GSP_FW_CONTAINER_IMAGE_OUTSIDE:     return "image-outside";
        default:                                    return "unknown";
    }
}

static inline NVGspFwU16 nvGspFwRead16(const NVGspFwU8 *p)
{
    return (NVGspFwU16)((NVGspFwU16)p[0] | ((NVGspFwU16)p[1] << 8));
}
static inline NVGspFwU32 nvGspFwRead32(const NVGspFwU8 *p)
{
    return (NVGspFwU32)p[0] |
           ((NVGspFwU32)p[1] << 8) |
           ((NVGspFwU32)p[2] << 16) |
           ((NVGspFwU32)p[3] << 24);
}
static inline NVGspFwU64 nvGspFwRead64(const NVGspFwU8 *p)
{
    return (NVGspFwU64)nvGspFwRead32(p) |
           ((NVGspFwU64)nvGspFwRead32(p + 4) << 32);
}

static inline bool nvGspFwRangeFits(NVGspFwU64 blobBytes,
                                    NVGspFwU64 offset,
                                    NVGspFwU64 bytes)
{
    return offset <= blobBytes && bytes <= (blobBytes - offset);
}

static inline bool nvGspFwMulFits(NVGspFwU64 a, NVGspFwU64 b, NVGspFwU64 *out)
{
    if (!out) return false;
    if (a != 0ull && b > ~0ull / a) return false;
    *out = a * b;
    return true;
}

static inline bool nvGspFwNameIsExact(const NVGspFwU8 *strtab,
                                      NVGspFwU64 strtabBytes,
                                      NVGspFwU32 nameOffset,
                                      const char *wanted,
                                      bool *wellFormed)
{
    if (wellFormed) *wellFormed = false;
    if (!strtab || !wanted || (NVGspFwU64)nameOffset >= strtabBytes) return false;

    NVGspFwU64 i = (NVGspFwU64)nameOffset;
    NVGspFwU64 w = 0ull;
    while (i < strtabBytes) {
        const NVGspFwU8 c = strtab[i++];
        const NVGspFwU8 q = (NVGspFwU8)wanted[w];
        if (c == 0u) {
            if (wellFormed) *wellFormed = true;
            return q == 0u;
        }
        if (q == 0u || c != q) {
            // Still prove this string is terminated inside the string table.
            while (i < strtabBytes) {
                if (strtab[i++] == 0u) {
                    if (wellFormed) *wellFormed = true;
                    return false;
                }
            }
            return false;
        }
        ++w;
    }
    return false;
}

// Mirror the section lookup open RM performs through LibosElfFindSectionByName,
// but validate every table/string/data span before returning a caller-visible
// result. Both ELF32 and ELF64 are accepted because NVIDIA's libelf supports
// both and the GSP callsite does not assert one class. Only little-endian
// current-version containers are accepted on this GA107/macOS path.
static inline NVGspFwU32 nvGspFindFwSection(const NVGspFwU8 *blob,
                                            NVGspFwU64 blobBytes,
                                            const char *wantedName,
                                            NVGspFwU32 wantedNameBytes,
                                            NVGspFwSection *out)
{
    if (!blob) return NV_GSP_FW_CONTAINER_NULL_BLOB;
    if (!out) return NV_GSP_FW_CONTAINER_NULL_OUTPUT;
    // The selector is a bounded caller span including exactly one final NUL.
    // Data-section refusal codes retain their original .fwimage spellings.
    if (!wantedName || wantedNameBytes < 2u || wantedNameBytes > NV_GSP_FW_SECTION_NAME_MAX_BYTES ||
        wantedName[wantedNameBytes - 1u] != '\0') return NV_GSP_FW_CONTAINER_BAD_NAME;
    for (NVGspFwU32 i = 0u; i + 1u < wantedNameBytes; ++i)
        if (wantedName[i] == '\0') return NV_GSP_FW_CONTAINER_BAD_NAME;
    if (blobBytes < NV_GSP_FW_ELF32_EHDR_BYTES)
        return NV_GSP_FW_CONTAINER_SHORT;

    if (blob[0] != 0x7fu || blob[1] != 'E' || blob[2] != 'L' || blob[3] != 'F')
        return NV_GSP_FW_CONTAINER_BAD_MAGIC;
    const NVGspFwU8 elfClass = blob[4];
    if (elfClass != NV_GSP_FW_ELFCLASS32 && elfClass != NV_GSP_FW_ELFCLASS64)
        return NV_GSP_FW_CONTAINER_BAD_CLASS;
    if (blob[5] != NV_GSP_FW_ELFDATA2LSB)
        return NV_GSP_FW_CONTAINER_BAD_ENDIAN;
    if (blob[6] != NV_GSP_FW_EV_CURRENT)
        return NV_GSP_FW_CONTAINER_BAD_VERSION;

    NVGspFwU64 shoff = 0ull;
    NVGspFwU16 ehsize = 0u, shentsize = 0u, shnum = 0u, shstrndx = 0u;
    NVGspFwU32 expectedEh = 0u, expectedSh = 0u;
    NVGspFwU32 nameField = 0u, typeField = 4u;
    NVGspFwU32 offsetField = 0u, sizeField = 0u;

    if (elfClass == NV_GSP_FW_ELFCLASS32) {
        expectedEh = NV_GSP_FW_ELF32_EHDR_BYTES;
        expectedSh = NV_GSP_FW_ELF32_SHDR_BYTES;
        shoff = (NVGspFwU64)nvGspFwRead32(blob + 0x20u);
        ehsize = nvGspFwRead16(blob + 0x28u);
        shentsize = nvGspFwRead16(blob + 0x2eu);
        shnum = nvGspFwRead16(blob + 0x30u);
        shstrndx = nvGspFwRead16(blob + 0x32u);
        offsetField = 0x10u;
        sizeField = 0x14u;
    } else {
        if (blobBytes < NV_GSP_FW_ELF64_EHDR_BYTES)
            return NV_GSP_FW_CONTAINER_SHORT;
        expectedEh = NV_GSP_FW_ELF64_EHDR_BYTES;
        expectedSh = NV_GSP_FW_ELF64_SHDR_BYTES;
        shoff = nvGspFwRead64(blob + 0x28u);
        ehsize = nvGspFwRead16(blob + 0x34u);
        shentsize = nvGspFwRead16(blob + 0x3au);
        shnum = nvGspFwRead16(blob + 0x3cu);
        shstrndx = nvGspFwRead16(blob + 0x3eu);
        offsetField = 0x18u;
        sizeField = 0x20u;
    }

    if ((NVGspFwU32)ehsize != expectedEh)
        return NV_GSP_FW_CONTAINER_BAD_EHSIZE;
    if ((NVGspFwU32)shentsize != expectedSh)
        return NV_GSP_FW_CONTAINER_BAD_SHENTSIZE;
    if (shnum == 0u) return NV_GSP_FW_CONTAINER_BAD_SECTION_TABLE;
    if (shstrndx >= shnum) return NV_GSP_FW_CONTAINER_BAD_SHSTRNDX;

    NVGspFwU64 sectionTableBytes = 0ull;
    if (!nvGspFwMulFits((NVGspFwU64)shnum, (NVGspFwU64)expectedSh,
                        &sectionTableBytes) ||
        !nvGspFwRangeFits(blobBytes, shoff, sectionTableBytes))
        return NV_GSP_FW_CONTAINER_BAD_SECTION_TABLE;

    const NVGspFwU64 strHdrOff = shoff + (NVGspFwU64)shstrndx * expectedSh;
    const NVGspFwU8 *strHdr = blob + strHdrOff;
    if (nvGspFwRead32(strHdr + typeField) != NV_GSP_FW_SHT_STRTAB)
        return NV_GSP_FW_CONTAINER_BAD_STRTAB;
    const NVGspFwU64 strOff = elfClass == NV_GSP_FW_ELFCLASS32
        ? (NVGspFwU64)nvGspFwRead32(strHdr + offsetField)
        : nvGspFwRead64(strHdr + offsetField);
    const NVGspFwU64 strBytes = elfClass == NV_GSP_FW_ELFCLASS32
        ? (NVGspFwU64)nvGspFwRead32(strHdr + sizeField)
        : nvGspFwRead64(strHdr + sizeField);
    if (!strBytes || !nvGspFwRangeFits(blobBytes, strOff, strBytes))
        return NV_GSP_FW_CONTAINER_BAD_STRTAB;
    const NVGspFwU8 *strtab = blob + strOff;

    bool found = false;
    NVGspFwImageSection staged = {};
    for (NVGspFwU32 i = 0u; i < (NVGspFwU32)shnum; ++i) {
        const NVGspFwU8 *sh = blob + shoff + (NVGspFwU64)i * expectedSh;
        const NVGspFwU32 nameOff = nvGspFwRead32(sh + nameField);
        bool wellFormed = false;
        const bool isWanted = nvGspFwNameIsExact(strtab, strBytes, nameOff,
                                                 wantedName,
                                                 &wellFormed);
        if (!wellFormed) return NV_GSP_FW_CONTAINER_BAD_NAME;
        if (!isWanted) continue;
        if (found) return NV_GSP_FW_CONTAINER_DUPLICATE;

        const NVGspFwU32 type = nvGspFwRead32(sh + typeField);
        if (type != NV_GSP_FW_SHT_PROGBITS)
            return NV_GSP_FW_CONTAINER_BAD_IMAGE_TYPE;
        const NVGspFwU64 imageOff = elfClass == NV_GSP_FW_ELFCLASS32
            ? (NVGspFwU64)nvGspFwRead32(sh + offsetField)
            : nvGspFwRead64(sh + offsetField);
        const NVGspFwU64 imageBytes = elfClass == NV_GSP_FW_ELFCLASS32
            ? (NVGspFwU64)nvGspFwRead32(sh + sizeField)
            : nvGspFwRead64(sh + sizeField);
        if (!imageBytes) return NV_GSP_FW_CONTAINER_EMPTY_IMAGE;
        if (!nvGspFwRangeFits(blobBytes, imageOff, imageBytes))
            return NV_GSP_FW_CONTAINER_IMAGE_OUTSIDE;

        staged.elfClass = elfClass;
        staged.sectionIndex = i;
        staged.fileOffset = imageOff;
        staged.fileBytes = imageBytes;
        found = true;
    }

    if (!found) return NV_GSP_FW_CONTAINER_NOT_FOUND;
    *out = staged;
    return NV_GSP_FW_CONTAINER_OK;
}

// Compatibility entry point: the legacy image-only rehearsal still has the
// same validation and result codes; it does not imply firmware-release checks.
static inline NVGspFwU32 nvGspFindFwImageSection(const NVGspFwU8 *blob,
                                                NVGspFwU64 blobBytes,
                                                NVGspFwImageSection *out)
{
    return nvGspFindFwSection(blob, blobBytes, NV_GSP_FW_IMAGE_NAME,
                             sizeof(NV_GSP_FW_IMAGE_NAME), out);
}

// Source basis under reference/open-gpu-kernel-modules:
// src/nvidia/src/kernel/gpu/gsp/kernel_gsp.c:5715-5773 verifies .fwversion
// against NV_VERSION_STRING by exact size and bytes. :5839-5885 performs that
// check BEFORE selecting .fwimage and the chip-specific signature section.
// src/nvidia/generated/g_kernel_gsp_nvoc.h:273-278 gives the section names.
// src/nvidia/arch/nvalloc/common/inc/nv-firmware-chip-family-select.h:46-50
// maps non-GA100 Ampere (including GA107) to GA10X;
// src/nvidia/arch/nvalloc/common/inc/nv-firmware.h:68 names it ga10x.
// This helper models that ordinary, non-CC GA10x container only.
//
// POLICY: refuse embedded NUL/control/non-ASCII version bytes, overlapping
// critical sections, and output aliasing. Signature bytes remain opaque: size
// and presence do not prove authentication or Booter/RPC compatibility. Callers
// keep input spans stable throughout a call. Nothing is allocated or executed.
#define NV_GSP_FW_META_NOT_ATTEMPTED           0u
#define NV_GSP_FW_META_OK                       1u
#define NV_GSP_FW_META_NULL_BLOB                2u
#define NV_GSP_FW_META_NULL_OUTPUT              3u
#define NV_GSP_FW_META_VERSION_SECTION          4u
#define NV_GSP_FW_META_VERSION_FORMAT           5u
#define NV_GSP_FW_META_IMAGE_SECTION            6u
#define NV_GSP_FW_META_SIGNATURE_SECTION        7u
#define NV_GSP_FW_META_OVERLAP                  8u
#define NV_GSP_FW_META_EXPECTED_VERSION         9u
#define NV_GSP_FW_META_VERSION_MISMATCH         10u
#define NV_GSP_FW_META_OUTPUT_ALIAS             11u
#define NV_GSP_FW_META_LIMIT                    12u

struct NVGspFwMetadata {
    NVGspFwSection versionSection;
    NVGspFwSection imageSection;
    NVGspFwSection signatureSection;
    NVGspFwU32 versionBytes; // includes the final NUL, always less than 64
    char version[NV_GSP_FW_VERSION_STORAGE_BYTES];
};

static inline bool nvGspFwMetadataSucceeded(NVGspFwU32 verdict)
{
    return verdict == NV_GSP_FW_META_OK;
}

static inline const char *nvGspFwMetadataVerdictName(NVGspFwU32 verdict)
{
    switch (verdict) {
    case NV_GSP_FW_META_NOT_ATTEMPTED:    return "not-attempted";
    case NV_GSP_FW_META_OK:               return "ok";
    case NV_GSP_FW_META_NULL_BLOB:        return "null-blob";
    case NV_GSP_FW_META_NULL_OUTPUT:      return "null-output";
    case NV_GSP_FW_META_VERSION_SECTION: return "version-section-refused";
    case NV_GSP_FW_META_VERSION_FORMAT:  return "version-format-refused";
    case NV_GSP_FW_META_IMAGE_SECTION:   return "image-section-refused";
    case NV_GSP_FW_META_SIGNATURE_SECTION:return "ga10x-signature-section-refused";
    case NV_GSP_FW_META_OVERLAP:         return "critical-sections-overlap";
    case NV_GSP_FW_META_EXPECTED_VERSION:return "expected-version-span-refused";
    case NV_GSP_FW_META_VERSION_MISMATCH:return "firmware-release-mismatch";
    case NV_GSP_FW_META_OUTPUT_ALIAS:    return "output-alias-or-span-wrap";
    default:                             return "unknown";
    }
}

#if defined(__UINTPTR_TYPE__)
using NVGspFwPtr = __UINTPTR_TYPE__;
#elif defined(_MSC_VER) && defined(_WIN64)
using NVGspFwPtr = unsigned __int64;
#elif defined(_MSC_VER)
using NVGspFwPtr = unsigned int;
#else
#error "NVGspFwContainer.hpp requires a pointer-sized unsigned integer type"
#endif

static inline bool nvGspFwOutputAliases(const void *a, NVGspFwU64 aBytes,
                                        const void *b, NVGspFwU64 bBytes)
{
    const NVGspFwPtr ap = (NVGspFwPtr)a, bp = (NVGspFwPtr)b;
    const NVGspFwPtr max = ~(NVGspFwPtr)0;
    if (aBytes > max - ap || bBytes > max - bp) return true;
    return aBytes && bBytes && ap < bp + bBytes && bp < ap + aBytes;
}

static inline bool nvGspFwVersionSpanValid(const char *version, NVGspFwU64 bytes)
{
    if (!version || bytes < 2u || bytes >= NV_GSP_FW_VERSION_STORAGE_BYTES ||
        version[bytes - 1u] != '\0') return false;
    for (NVGspFwU64 i = 0u; i + 1u < bytes; ++i) {
        const NVGspFwU8 c = (NVGspFwU8)version[i];
        if (c < 0x21u || c > 0x7eu) return false;
    }
    return true;
}

// Internal helpers mutate only an invocation-owned temporary, never public out.
static inline NVGspFwU32 nvGspFwMetadataVersion(const NVGspFwU8 *blob,
    NVGspFwU64 blobBytes, NVGspFwMetadata &staged)
{
    if (nvGspFindFwSection(blob, blobBytes, NV_GSP_FW_VERSION_NAME,
            sizeof(NV_GSP_FW_VERSION_NAME), &staged.versionSection) != NV_GSP_FW_CONTAINER_OK)
        return NV_GSP_FW_META_VERSION_SECTION;
    const char *version = (const char *)(blob + staged.versionSection.fileOffset);
    if (!nvGspFwVersionSpanValid(version, staged.versionSection.fileBytes))
        return NV_GSP_FW_META_VERSION_FORMAT;
    staged.versionBytes = (NVGspFwU32)staged.versionSection.fileBytes;
    for (NVGspFwU32 i = 0u; i < staged.versionBytes; ++i) staged.version[i] = version[i];
    return NV_GSP_FW_META_OK;
}

static inline bool nvGspFwSectionsOverlap(const NVGspFwSection &a, const NVGspFwSection &b)
{
    // Called only on spans already bounded against the same container.
    return a.fileOffset < b.fileOffset + b.fileBytes && b.fileOffset < a.fileOffset + a.fileBytes;
}

static inline NVGspFwU32 nvGspFwMetadataPayloads(const NVGspFwU8 *blob,
    NVGspFwU64 blobBytes, NVGspFwMetadata &staged)
{
    if (nvGspFindFwImageSection(blob, blobBytes, &staged.imageSection) != NV_GSP_FW_CONTAINER_OK)
        return NV_GSP_FW_META_IMAGE_SECTION;
    if (nvGspFindFwSection(blob, blobBytes, NV_GSP_FW_GA10X_SIGNATURE_NAME,
            sizeof(NV_GSP_FW_GA10X_SIGNATURE_NAME), &staged.signatureSection) != NV_GSP_FW_CONTAINER_OK)
        return NV_GSP_FW_META_SIGNATURE_SECTION;
    if (nvGspFwSectionsOverlap(staged.versionSection, staged.imageSection) ||
        nvGspFwSectionsOverlap(staged.versionSection, staged.signatureSection) ||
        nvGspFwSectionsOverlap(staged.imageSection, staged.signatureSection)) return NV_GSP_FW_META_OVERLAP;
    return NV_GSP_FW_META_OK;
}

// Observe a complete GA10x container without asserting an expected driver release.
// Every refusal leaves public output untouched.
static inline NVGspFwU32 nvGspReadGa10xFwMetadata(const NVGspFwU8 *blob,
    NVGspFwU64 blobBytes, NVGspFwMetadata *out)
{
    if (!blob) return NV_GSP_FW_META_NULL_BLOB;
    if (!out) return NV_GSP_FW_META_NULL_OUTPUT;
    if (nvGspFwOutputAliases(out, sizeof(*out), blob, blobBytes)) return NV_GSP_FW_META_OUTPUT_ALIAS;
    NVGspFwMetadata staged = {};
    NVGspFwU32 verdict = nvGspFwMetadataVersion(blob, blobBytes, staged);
    if (verdict != NV_GSP_FW_META_OK) return verdict;
    verdict = nvGspFwMetadataPayloads(blob, blobBytes, staged);
    if (verdict != NV_GSP_FW_META_OK) return verdict;
    *out = staged;
    return NV_GSP_FW_META_OK;
}

// expectedVersion is a bounded span INCLUDING NUL. Equality is byte-exact, as
// in OpenRM; no normalization or cross-release compatibility is inferred.
// Version mismatch takes precedence over image/signature selection failures.
static inline NVGspFwU32 nvGspPlanGa10xFwForRelease(const NVGspFwU8 *blob,
    NVGspFwU64 blobBytes, const char *expectedVersion, NVGspFwU32 expectedBytes,
    NVGspFwMetadata *out)
{
    if (!blob) return NV_GSP_FW_META_NULL_BLOB;
    if (!out) return NV_GSP_FW_META_NULL_OUTPUT;
    if (nvGspFwOutputAliases(out, sizeof(*out), blob, blobBytes) ||
        nvGspFwOutputAliases(out, sizeof(*out), expectedVersion, expectedBytes)) return NV_GSP_FW_META_OUTPUT_ALIAS;
    if (!nvGspFwVersionSpanValid(expectedVersion, expectedBytes)) return NV_GSP_FW_META_EXPECTED_VERSION;
    NVGspFwMetadata staged = {};
    NVGspFwU32 verdict = nvGspFwMetadataVersion(blob, blobBytes, staged);
    if (verdict != NV_GSP_FW_META_OK) return verdict;
    if (staged.versionBytes != expectedBytes) return NV_GSP_FW_META_VERSION_MISMATCH;
    for (NVGspFwU32 i = 0u; i < expectedBytes; ++i)
        if (staged.version[i] != expectedVersion[i]) return NV_GSP_FW_META_VERSION_MISMATCH;
    verdict = nvGspFwMetadataPayloads(blob, blobBytes, staged);
    if (verdict != NV_GSP_FW_META_OK) return verdict;
    *out = staged;
    return NV_GSP_FW_META_OK;
}

#endif // NV_GSP_FW_CONTAINER_HPP
