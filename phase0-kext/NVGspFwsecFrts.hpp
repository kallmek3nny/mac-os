// SPDX-License-Identifier: MIT
// Pure GA107 normal-boot FWSEC-FRTS command preparation (gap row 7, t-18be89).
// No allocation, MMIO, fuse read, signature verification, or execution.
//
// Sources in NVIDIA/open-gpu-kernel-modules (paths relative to its root):
//   F = src/nvidia/src/kernel/gpu/gsp/arch/turing/kernel_gsp_frts_tu102.c
//   V = src/nvidia/src/kernel/gpu/gsp/kernel_gsp_fwsec.c
//   T = src/nvidia/src/kernel/gpu/gsp/arch/turing/kernel_gsp_tu102.c
// F:577-588 selects command 0x15. T:442-466 calls it only for normal boot,
// after the RISC-V-enabled check, with pWprMeta->frtsOffset. Those runtime
// prerequisites remain the caller's responsibility; success here is a byte
// construction result, not permission to boot a GPU.
//
// The existing BIT/descriptor parser owns lookup. The small read-only adapter
// below models the DMEM mapping from V:747-807,853-855 (V2/loader) and
// V:912-994,1013-1014 (V3/HS). Only DMEM is emitted, not a loadable code image.
// V3 also needs the caller's observed FWSEC ucode fuse VERSION (not a raw fuse
// register), selected by F:357-383. V2 has no separate signature patch.
//
// Source ABI: F:64-131,311-331. On the 64-bit host/target ABI READ_VBIOS_DESC
// is 24 bytes, FRTS_REGION_DESC is 20, and FRTS_CMD is 48, not packed to 44.
// NvU64 is an unsigned 64-bit type (src/common/sdk/nvidia/inc/nvtypes.h:208-240).
// The last four bytes are C-struct tail padding; F:287 leaves them unspecified.
// POLICY: serialize little-endian bytes explicitly and zero that padding.
//
// Additional fail-closed POLICY, not claims about checks made by open RM:
// - Require interface v1/4/8 and mapper v3 with at least 64 declared bytes.
//   F:188-210 ignores these version/size fields and walks fixed 4/8-byte structs.
//   No invented mapper magic or command-mask meaning: F never checks either.
// - Validate the actual command destination AND its declared capacity. F:241-244
//   merely logs an undersized buffer; F:251 mistakenly adds cmdBufferSize to the
//   LAST ENTRY's dmemOffset instead of cmd_in_buffer_offset.
// - Reject patches overlapping the selected mapper, interface table, or each
//   other; require the V3 signature destination to fit DMEM (F:396, V:968-977
//   only establish an image-relative bound). Check rounding/narrowing overflow.
// - Validate the metadata's FRTS interval/alignment and refuse lossy >>12 casts
//   (F:297-298 only tests nonzero; F:324 narrows). T:816-820 supplies the 128 KiB
//   aligned WPR end and the relation frtsOffset + frtsSize == gspFwWprEnd.
// - Validate everything before writing ANY caller output, and forbid output
//   aliasing inputs/other outputs. F:239 writes init_cmd before its checks.

#ifndef NV_GSP_FWSEC_FRTS_HPP
#define NV_GSP_FWSEC_FRTS_HPP

#include "NVGspFwsecVbios.hpp"
#include "NVGspWprGa107.hpp"

#define NV_FWSEC_FRTS_COMMAND_ID           0x15u
#define NV_FWSEC_FRTS_COMMAND_BYTES        48u
#define NV_FWSEC_FRTS_READ_VBIOS_BYTES     24u
#define NV_FWSEC_FRTS_REGION_BYTES         20u
#define NV_FWSEC_FRTS_INTERFACE_BYTES      4u
#define NV_FWSEC_FRTS_ENTRY_BYTES          8u
#define NV_FWSEC_FRTS_MAPPER_ID            4u
#define NV_FWSEC_FRTS_MAPPER_BYTES         64u
#define NV_FWSEC_FRTS_INIT_CMD_OFFSET      44u
#define NV_FWSEC_FRTS_SIGNATURE_BYTES      384u // V:189,930, RSA3K

enum NVFwsecFrtsVerdict {
    NV_FWSEC_FRTS_OK = 0,
    NV_FWSEC_FRTS_ERR_INPUT,
    NV_FWSEC_FRTS_ERR_OUTPUT,
    NV_FWSEC_FRTS_ERR_VBIOS,
    NV_FWSEC_FRTS_ERR_IMAGE_RANGE,
    NV_FWSEC_FRTS_ERR_FUSE_VERSION,
    NV_FWSEC_FRTS_ERR_SIGNATURE_RANGE,
    NV_FWSEC_FRTS_ERR_METADATA,
    NV_FWSEC_FRTS_ERR_FRTS_SIZE,
    NV_FWSEC_FRTS_ERR_FRTS_OFFSET,
    NV_FWSEC_FRTS_ERR_FRTS_RANGE,
    NV_FWSEC_FRTS_ERR_INTERFACE_RANGE,
    NV_FWSEC_FRTS_ERR_INTERFACE_VERSION,
    NV_FWSEC_FRTS_ERR_INTERFACE_ENTRIES,
    NV_FWSEC_FRTS_ERR_MAPPER_MISSING,
    NV_FWSEC_FRTS_ERR_MAPPER_RANGE,
    NV_FWSEC_FRTS_ERR_MAPPER_VERSION,
    NV_FWSEC_FRTS_ERR_COMMAND_SIZE,
    NV_FWSEC_FRTS_ERR_COMMAND_RANGE,
    NV_FWSEC_FRTS_ERR_PATCH_OVERLAP,
    NV_FWSEC_FRTS_ERR_DESTINATION_SIZE,
    NV_FWSEC_FRTS_ERR_ALIAS,
    NV_FWSEC_FRTS_VERDICT_LIMIT
};

static inline const char *nvFwsecFrtsVerdictName(NVFwsecFrtsVerdict v)
{
    switch (v) {
    case NV_FWSEC_FRTS_OK:                    return "ok";
    case NV_FWSEC_FRTS_ERR_INPUT:             return "null-input";
    case NV_FWSEC_FRTS_ERR_OUTPUT:            return "null-output";
    case NV_FWSEC_FRTS_ERR_VBIOS:             return "fwsec-lookup";
    case NV_FWSEC_FRTS_ERR_IMAGE_RANGE:       return "image-range";
    case NV_FWSEC_FRTS_ERR_FUSE_VERSION:      return "unsupported-fuse-version";
    case NV_FWSEC_FRTS_ERR_SIGNATURE_RANGE:   return "signature-range";
    case NV_FWSEC_FRTS_ERR_METADATA:          return "wpr-metadata-version";
    case NV_FWSEC_FRTS_ERR_FRTS_SIZE:         return "frts-size-not-1MiB";
    case NV_FWSEC_FRTS_ERR_FRTS_OFFSET:       return "frts-offset";
    case NV_FWSEC_FRTS_ERR_FRTS_RANGE:        return "frts-metadata-range";
    case NV_FWSEC_FRTS_ERR_INTERFACE_RANGE:   return "interface-range";
    case NV_FWSEC_FRTS_ERR_INTERFACE_VERSION: return "unsupported-interface-layout";
    case NV_FWSEC_FRTS_ERR_INTERFACE_ENTRIES: return "too-few-interface-entries";
    case NV_FWSEC_FRTS_ERR_MAPPER_MISSING:    return "dmem-mapper-missing";
    case NV_FWSEC_FRTS_ERR_MAPPER_RANGE:      return "dmem-mapper-range";
    case NV_FWSEC_FRTS_ERR_MAPPER_VERSION:    return "unsupported-dmem-mapper-layout";
    case NV_FWSEC_FRTS_ERR_COMMAND_SIZE:     return "command-buffer-too-small";
    case NV_FWSEC_FRTS_ERR_COMMAND_RANGE:    return "command-buffer-range";
    case NV_FWSEC_FRTS_ERR_PATCH_OVERLAP:    return "patch-overlap";
    case NV_FWSEC_FRTS_ERR_DESTINATION_SIZE: return "destination-too-small";
    case NV_FWSEC_FRTS_ERR_ALIAS:            return "output-alias-or-address-wrap";
    default:                                return "unknown";
    }
}

struct NVFwsecFrtsInput {
    const unsigned char *vbios;
    NVU32 vbiosBytes;
    NVU32 expansionRomOffset;
    bool useDebugFwsec;
    NVU32 ucodeFuseVersion; // caller-observed FWSEC version; ignored for V2
    const NVGspWprMetaV1 *wprMeta;
};

struct NVFwsecFrtsPlan {
    NVFwsecDesc descriptor;
    NVU32 dmemSourceOffset;   // file offset, not expansion-ROM-relative
    NVU32 dmemLoadOffset;     // V2 DMEMPhysBase; V3 mapped slice starts at zero
    NVU32 dmemBytes;          // DMEMLoadSize: bound used by F:393,425
    NVU32 mappedDmemBytes;    // V2 rounded allocation; V3 exactly the DMEM slice
    NVU32 interfaceOffset;    // all remaining destinations are DMEM-relative
    NVU32 mapperOffset;
    NVU32 commandOffset;
    NVU32 initCommandOffset;
    NVU32 signatureSourceOffset;
    NVU32 signatureDmemOffset;
    NVU32 signatureBytes;     // zero for V2
    unsigned char command[NV_FWSEC_FRTS_COMMAND_BYTES];
};

#if defined(__UINTPTR_TYPE__)
typedef __UINTPTR_TYPE__ NVFwsecFrtsPtr;
#elif defined(_MSC_VER) && defined(_WIN64)
typedef unsigned __int64 NVFwsecFrtsPtr;
#elif defined(_MSC_VER)
typedef unsigned int NVFwsecFrtsPtr;
#else
#error "NVGspFwsecFrts.hpp needs a pointer-sized unsigned integer type"
#endif

// Address wrap is a refusal too. No relational comparison of unrelated C++
// pointers and no pointer addition before a range has been established.
static inline bool nvFwsecFrtsAliases(const void *a, NVGspWprU64 aBytes,
                                      const void *b, NVGspWprU64 bBytes)
{
    const NVFwsecFrtsPtr ap = (NVFwsecFrtsPtr)a;
    const NVFwsecFrtsPtr bp = (NVFwsecFrtsPtr)b;
    const NVFwsecFrtsPtr max = ~(NVFwsecFrtsPtr)0;
    if (aBytes > max - ap || bBytes > max - bp) return true;
    return aBytes && bBytes && ap < bp + bBytes && bp < ap + aBytes;
}

// Only used after both offset/length pairs have been bounded by nvFwsecFits.
static inline bool nvFwsecFrtsIntersects(NVU32 a, NVU32 aBytes,
                                         NVU32 b, NVU32 bBytes)
{
    return (NVGspWprU64)a < (NVGspWprU64)b + bBytes &&
           (NVGspWprU64)b < (NVGspWprU64)a + aBytes;
}

static inline void nvFwsecFrtsPut32(unsigned char *bytes, NVU32 off, NVU32 value)
{
    for (NVU32 i = 0; i < 4; ++i)
        bytes[off + i] = (unsigned char)((value >> (i * 8)) & 0xffu);
}

// A read-only view of open RM's mapping. V2 zeroes the allocation then copies
// at DMEMPhysBase (V:853-855), so simply rebasing every pointer onto ROM data
// would be wrong for a nonzero base. V3 is a direct slice (V:919-921,1013-1014).
struct NVFwsecFrtsDmemView {
    const unsigned char *source;
    NVU32 loadOffset;
};

static inline NVU32 nvFwsecFrtsDmemRead(const NVFwsecFrtsDmemView &v,
                                       NVU32 off, NVU32 bytes)
{
    NVU32 value = 0;
    for (NVU32 i = 0; i < bytes; ++i) {
        const NVU32 pos = off + i;
        if (pos >= v.loadOffset)
            value |= (NVU32)v.source[pos - v.loadOffset] << (i * 8);
    }
    return value;
}

// Internal adapter. `p.descriptor` was just obtained through nvFwsecLookup;
// this is not a second BIT parser and does not trust an externally cached plan.
static inline NVFwsecFrtsVerdict nvFwsecFrtsLocateDmem(
    const NVFwsecFrtsInput &in, NVFwsecFrtsPlan &p)
{
    const NVU32 desc = p.descriptor.descOffset;
    NVU32 image;
    if (!nvFwsecAdd(desc, p.descriptor.descSize, &image) ||
        image >= in.vbiosBytes)
        return NV_FWSEC_FRTS_ERR_IMAGE_RANGE;

    if (p.descriptor.descVersion == NV_FWSEC_DESC_VERSION_V2) {
        // V:148-168 packed V2 offsets; V:747-807 maps the following spans.
        const NVU32 codeBytes = nvFwsecRead32(in.vbios, desc + 24);
        const NVU32 codeBase = nvFwsecRead32(in.vbios, desc + 20);
        const NVGspWprU64 codeAligned = nvGspWprAlignUp(codeBytes, 256);
        p.interfaceOffset = nvFwsecRead32(in.vbios, desc + 16);
        p.dmemLoadOffset = nvFwsecRead32(in.vbios, desc + 44);
        p.dmemBytes = nvFwsecRead32(in.vbios, desc + 48);
        const NVGspWprU64 dataAligned = nvGspWprAlignUp(p.dmemBytes, 256);
        if (!codeAligned || codeAligned > 0xffffffffull ||
            !dataAligned || dataAligned > 0xffffffffull ||
            !nvFwsecFits((NVU32)codeAligned, codeBase, codeBytes) ||
            !nvFwsecFits(in.vbiosBytes, image, codeBytes) ||
            !nvFwsecFits((NVU32)dataAligned, p.dmemLoadOffset, p.dmemBytes) ||
            !nvFwsecAdd(image, nvFwsecRead32(in.vbios, desc + 40), &p.dmemSourceOffset) ||
            p.dmemSourceOffset >= in.vbiosBytes ||
            !nvFwsecFits(in.vbiosBytes, p.dmemSourceOffset, p.dmemBytes))
            return NV_FWSEC_FRTS_ERR_IMAGE_RANGE;
        p.mappedDmemBytes = (NVU32)dataAligned;
    } else { // nvFwsecLookup accepts only V2 and V3 (V:653-669).
        // V:170-189 packed V3 offsets; V:912-977 bounds the aligned image.
        const NVGspWprU64 imageBytes =
            nvGspWprAlignUp(nvFwsecRead32(in.vbios, desc + 4), 256);
        const NVU32 dataOffset = nvFwsecRead32(in.vbios, desc + 20);
        p.dmemBytes = nvFwsecRead32(in.vbios, desc + 32);
        p.mappedDmemBytes = p.dmemBytes;
        p.interfaceOffset = nvFwsecRead32(in.vbios, desc + 12);
        if (!imageBytes || imageBytes > 0xffffffffull ||
            !nvFwsecFits(in.vbiosBytes, image, (NVU32)imageBytes) ||
            dataOffset >= imageBytes || !p.dmemBytes ||
            !nvFwsecFits((NVU32)imageBytes, dataOffset, p.dmemBytes) ||
            !nvFwsecAdd(image, dataOffset, &p.dmemSourceOffset))
            return NV_FWSEC_FRTS_ERR_IMAGE_RANGE;

        // F:357-383 chooses the population rank of the fuse bit in the sparse
        // VBIOS version mask, NOT the bit number and NOT count-1-version (Booter).
        const NVU32 versions = nvFwsecRead16(in.vbios, desc + NV_FWSEC_DESC_V3_SIGNATURE_VERSIONS_OFFSET);
        if (in.ucodeFuseVersion >= 32 ||
            (versions & (1u << in.ucodeFuseVersion)) == 0)
            return NV_FWSEC_FRTS_ERR_FUSE_VERSION;
        NVU32 rank = 0;
        for (NVU32 bit = 0; bit < in.ucodeFuseVersion; ++bit)
            rank += (versions >> bit) & 1u;
        const NVU32 sigRelative = NV_FWSEC_DESC_V3_SIZE_44 +
                                  rank * NV_FWSEC_FRTS_SIGNATURE_BYTES;
        p.signatureBytes = NV_FWSEC_FRTS_SIGNATURE_BYTES;
        p.signatureDmemOffset = nvFwsecRead32(in.vbios, desc + 8);
        if (!nvFwsecFits(p.descriptor.descSize, sigRelative, p.signatureBytes) ||
            !nvFwsecAdd(desc, sigRelative, &p.signatureSourceOffset) ||
            !nvFwsecFits(in.vbiosBytes, p.signatureSourceOffset, p.signatureBytes) ||
            !nvFwsecFits(p.dmemBytes, p.signatureDmemOffset, p.signatureBytes))
            return NV_FWSEC_FRTS_ERR_SIGNATURE_RANGE;
        // SignatureCount is not used in F's selection/bounds checks. The mask
        // and descriptor-contained signature bytes are authoritative here too.
    }
    return NV_FWSEC_FRTS_OK;
}

// Internal interface walk, F:177-237. Every entry is visited; the LAST id=4
// mapper wins, and even an earlier matching mapper must have a bounded struct.
static inline NVFwsecFrtsVerdict nvFwsecFrtsLocateCommand(
    const NVFwsecFrtsInput &in, NVFwsecFrtsPlan &p)
{
    const NVFwsecFrtsDmemView v = {in.vbios + p.dmemSourceOffset, p.dmemLoadOffset};
    if (!nvFwsecFits(p.dmemBytes, p.interfaceOffset, NV_FWSEC_FRTS_INTERFACE_BYTES))
        return NV_FWSEC_FRTS_ERR_INTERFACE_RANGE;
    if (nvFwsecFrtsDmemRead(v, p.interfaceOffset, 1) != 1 ||
        nvFwsecFrtsDmemRead(v, p.interfaceOffset + 1, 1) != NV_FWSEC_FRTS_INTERFACE_BYTES ||
        nvFwsecFrtsDmemRead(v, p.interfaceOffset + 2, 1) != NV_FWSEC_FRTS_ENTRY_BYTES)
        return NV_FWSEC_FRTS_ERR_INTERFACE_VERSION;
    const NVU32 count = nvFwsecFrtsDmemRead(v, p.interfaceOffset + 3, 1);
    if (count < 2) return NV_FWSEC_FRTS_ERR_INTERFACE_ENTRIES;
    const NVU32 interfaceBytes = NV_FWSEC_FRTS_INTERFACE_BYTES + count * NV_FWSEC_FRTS_ENTRY_BYTES;
    if (!nvFwsecFits(p.dmemBytes, p.interfaceOffset, interfaceBytes))
        return NV_FWSEC_FRTS_ERR_INTERFACE_RANGE;

    bool found = false;
    for (NVU32 i = 0; i < count; ++i) {
        const NVU32 off = p.interfaceOffset + NV_FWSEC_FRTS_INTERFACE_BYTES +
                         i * NV_FWSEC_FRTS_ENTRY_BYTES;
        if (nvFwsecFrtsDmemRead(v, off, 4) != NV_FWSEC_FRTS_MAPPER_ID) continue;
        p.mapperOffset = nvFwsecFrtsDmemRead(v, off + 4, 4);
        if (!nvFwsecFits(p.dmemBytes, p.mapperOffset, NV_FWSEC_FRTS_MAPPER_BYTES))
            return NV_FWSEC_FRTS_ERR_MAPPER_RANGE;
        found = true;
    }
    if (!found) return NV_FWSEC_FRTS_ERR_MAPPER_MISSING;
    const NVU32 mapperBytes = nvFwsecFrtsDmemRead(v, p.mapperOffset + 6, 2);
    if (nvFwsecFrtsDmemRead(v, p.mapperOffset + 4, 2) != 3 ||
        mapperBytes < NV_FWSEC_FRTS_MAPPER_BYTES)
        return NV_FWSEC_FRTS_ERR_MAPPER_VERSION;
    if (!nvFwsecFits(p.dmemBytes, p.mapperOffset, mapperBytes))
        return NV_FWSEC_FRTS_ERR_MAPPER_RANGE;

    p.commandOffset = nvFwsecFrtsDmemRead(v, p.mapperOffset + 8, 4);
    const NVU32 capacity = nvFwsecFrtsDmemRead(v, p.mapperOffset + 12, 4);
    if (capacity < NV_FWSEC_FRTS_COMMAND_BYTES)
        return NV_FWSEC_FRTS_ERR_COMMAND_SIZE;
    if (!nvFwsecFits(p.dmemBytes, p.commandOffset, capacity))
        return NV_FWSEC_FRTS_ERR_COMMAND_RANGE;
    p.initCommandOffset = p.mapperOffset + NV_FWSEC_FRTS_INIT_CMD_OFFSET;

    if (nvFwsecFrtsIntersects(p.interfaceOffset, interfaceBytes, p.mapperOffset, mapperBytes) ||
        nvFwsecFrtsIntersects(p.commandOffset, NV_FWSEC_FRTS_COMMAND_BYTES,
                              p.interfaceOffset, interfaceBytes) ||
        nvFwsecFrtsIntersects(p.commandOffset, NV_FWSEC_FRTS_COMMAND_BYTES,
                              p.mapperOffset, mapperBytes))
        return NV_FWSEC_FRTS_ERR_PATCH_OVERLAP;
    if (p.signatureBytes &&
        (nvFwsecFrtsIntersects(p.signatureDmemOffset, p.signatureBytes,
                               p.interfaceOffset, interfaceBytes) ||
         nvFwsecFrtsIntersects(p.signatureDmemOffset, p.signatureBytes,
                               p.mapperOffset, mapperBytes) ||
         nvFwsecFrtsIntersects(p.signatureDmemOffset, p.signatureBytes,
                               p.commandOffset, NV_FWSEC_FRTS_COMMAND_BYTES)))
        return NV_FWSEC_FRTS_ERR_PATCH_OVERLAP;
    return NV_FWSEC_FRTS_OK;
}

// Reparse on every call; no caller-supplied cached offsets are trusted.
// All refusal paths leave *out byte-for-byte untouched. For detailed lookup
// diagnostics on ERR_VBIOS use nvFwsecLookup, which owns those verdicts.
static inline NVFwsecFrtsVerdict nvFwsecFrtsPlan(
    const NVFwsecFrtsInput *in, NVFwsecFrtsPlan *out)
{
    if (!in || !in->vbios || !in->wprMeta) return NV_FWSEC_FRTS_ERR_INPUT;
    if (!out) return NV_FWSEC_FRTS_ERR_OUTPUT;
    if (nvFwsecFrtsAliases(out, sizeof(*out), in, sizeof(*in)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in->vbios, in->vbiosBytes) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in->wprMeta, sizeof(*in->wprMeta)))
        return NV_FWSEC_FRTS_ERR_ALIAS;

    const NVGspWprMetaV1 &m = *in->wprMeta;
    if (m.magic != NV_GSP_WPR_META_MAGIC || m.revision != NV_GSP_WPR_META_REVISION)
        return NV_FWSEC_FRTS_ERR_METADATA;
    if (m.frtsSize != NV_GSP_GA107_FRTS_BYTES) return NV_FWSEC_FRTS_ERR_FRTS_SIZE;
    if (!m.frtsOffset || (m.frtsOffset & 0xfffull) || (m.frtsOffset >> 12) > 0xffffffffull)
        return NV_FWSEC_FRTS_ERR_FRTS_OFFSET;
    if (!m.fbSize || m.frtsOffset > m.fbSize || m.frtsSize > m.fbSize - m.frtsOffset ||
        m.gspFwWprEnd > m.fbSize || m.gspFwWprEnd < m.frtsOffset ||
        m.gspFwWprEnd - m.frtsOffset != m.frtsSize ||
        (m.gspFwWprEnd & (NV_GSP_WPR_ALIGNMENT_BYTES - 1ull)) ||
        !m.gspFwWprStart || m.gspFwWprStart >= m.frtsOffset ||
        (m.gspFwWprStart & (NV_GSP_WPR_ALIGNMENT_BYTES - 1ull)))
        return NV_FWSEC_FRTS_ERR_FRTS_RANGE;

    NVFwsecFrtsPlan p = {};
    if (nvFwsecLookup(in->vbios, in->vbiosBytes, in->expansionRomOffset,
                       in->useDebugFwsec, &p.descriptor) != NV_FWSEC_OK)
        return NV_FWSEC_FRTS_ERR_VBIOS;
    NVFwsecFrtsVerdict result = nvFwsecFrtsLocateDmem(*in, p);
    if (result != NV_FWSEC_FRTS_OK) return result;
    result = nvFwsecFrtsLocateCommand(*in, p);
    if (result != NV_FWSEC_FRTS_OK) return result;

    // F:311-331. The read-VBIOS image address and size are deliberately ZERO:
    // flag 2 asks FWSEC to read VBIOS itself; no host/fabricated address goes in.
    nvFwsecFrtsPut32(p.command, 0, 1);
    nvFwsecFrtsPut32(p.command, 4, NV_FWSEC_FRTS_READ_VBIOS_BYTES);
    nvFwsecFrtsPut32(p.command, 20, 2);
    nvFwsecFrtsPut32(p.command, 24, 1);
    nvFwsecFrtsPut32(p.command, 28, NV_FWSEC_FRTS_REGION_BYTES);
    nvFwsecFrtsPut32(p.command, 32, (NVU32)(m.frtsOffset >> 12));
    nvFwsecFrtsPut32(p.command, 36, (NVU32)(NV_GSP_GA107_FRTS_BYTES >> 12));
    nvFwsecFrtsPut32(p.command, 40, 2); // F:124,326: framebuffer media
    *out = p;
    return NV_FWSEC_FRTS_OK;
}

// Expected byte of a validated private DMEM mapping. Shared by the builder
// and execution-image validation so the command/signature patch rules have
// one owner. Internal: p must be a fresh successful nvFwsecFrtsPlan result.
static inline unsigned char nvFwsecFrtsPreparedDmemByte(
    const NVFwsecFrtsInput &in, const NVFwsecFrtsPlan &p, NVU32 off)
{
    if (off >= p.signatureDmemOffset && off - p.signatureDmemOffset < p.signatureBytes)
        return in.vbios[p.signatureSourceOffset + (off - p.signatureDmemOffset)];
    if (off >= p.commandOffset && off - p.commandOffset < NV_FWSEC_FRTS_COMMAND_BYTES)
        return p.command[off - p.commandOffset];
    if (off >= p.initCommandOffset && off - p.initCommandOffset < 4)
        return (unsigned char)((NV_FWSEC_FRTS_COMMAND_ID >> ((off - p.initCommandOffset) * 8)) & 0xffu);
    if (off >= p.dmemLoadOffset && off - p.dmemLoadOffset < p.dmemBytes)
        return in.vbios[p.dmemSourceOffset + (off - p.dmemLoadOffset)];
    return 0; // V2 zero prefix / rounded allocation padding (V:853-855)
}

// Emit the privately owned DMEM mapping with the command and (V3) selected
// signature patched in, F:391-397,419-426. `capacity` may exceed mappedDmemBytes;
// that tail is untouched. In V2 the rounded allocation's padding is zeroed as
// in V:853. In V3 this emits only DMEMLoadSize bytes, not the preceding IMEM.
// Neither this buffer nor the plan is a complete executable/load recipe.
static inline NVFwsecFrtsVerdict nvFwsecFrtsBuildDmem(
    const NVFwsecFrtsInput *in, unsigned char *dmem, NVU32 capacity,
    NVFwsecFrtsPlan *out)
{
    if (!out || !dmem) return NV_FWSEC_FRTS_ERR_OUTPUT;
    NVFwsecFrtsPlan p = {};
    const NVFwsecFrtsVerdict result = nvFwsecFrtsPlan(in, &p);
    if (result != NV_FWSEC_FRTS_OK) return result;
    if (capacity < p.mappedDmemBytes) return NV_FWSEC_FRTS_ERR_DESTINATION_SIZE;
    if (nvFwsecFrtsAliases(dmem, p.mappedDmemBytes, in->vbios, in->vbiosBytes) ||
        nvFwsecFrtsAliases(dmem, p.mappedDmemBytes, in, sizeof(*in)) ||
        nvFwsecFrtsAliases(dmem, p.mappedDmemBytes, in->wprMeta, sizeof(*in->wprMeta)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in->vbios, in->vbiosBytes) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in, sizeof(*in)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), in->wprMeta, sizeof(*in->wprMeta)) ||
        nvFwsecFrtsAliases(out, sizeof(*out), dmem, p.mappedDmemBytes))
        return NV_FWSEC_FRTS_ERR_ALIAS;

    for (NVU32 i = 0; i < p.mappedDmemBytes; ++i)
        dmem[i] = nvFwsecFrtsPreparedDmemByte(*in, p, i);
    *out = p;
    return NV_FWSEC_FRTS_OK;
}

#endif // NV_GSP_FWSEC_FRTS_HPP
