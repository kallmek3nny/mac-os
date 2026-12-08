//
//  NVVbiosAcquire.hpp
//  Bounded, callback-driven acquisition of the COMPLETE GA107 VBIOS image --
//  the input row 1 of 3050-gsp-boot-gap.md has been blocked on since the
//  65,024-byte dump turned out to end before the falcon ucode table.
//
//  Like NVGspFwsecVbios.hpp this is DELIBERATELY DEPENDENCY-FREE: quoted
//  sibling headers only, every type a plain builtin, no allocation, no sleep,
//  no IOKit. Every byte it obtains arrives through a caller-supplied callback,
//  so tests/test_nv_vbios_acquire.cpp drives the identical file against
//  synthetic sources and the kext drives it against ACPI and BAR0.
//
//  WHAT IT DOES
//    1. Pulls bytes from ONE source at a time, lazily, only as far as the
//       image's own structures say the image extends.
//    2. Walks the PCI expansion-ROM image chain and computes the total length
//       and the expansion-ROM offset exactly as OpenRM's s_locateExpansionRoms
//       does. No length a source or a caller states is trusted.
//    3. Hands the assembled bytes to nvFwsecLookup() (NVGspFwsecVbios.hpp) and
//       then to nvFwsecFrtsLocateDmem() (NVGspFwsecFrts.hpp) so the verdict
//       says whether a FWSEC image is really inside what was assembled.
//
//  Transcribed from NVIDIA/open-gpu-kernel-modules (SPDX: MIT). Paths are
//  relative to reference/open-gpu-kernel-modules/ and are abbreviated below:
//    V = src/nvidia/src/kernel/gpu/gsp/arch/turing/kernel_gsp_vbios_tu102.c
//    P = src/nvidia/inc/kernel/platform/pci_exp_table.h
//    B = src/common/inc/swref/published/turing/tu102/dev_bus.h
//    E = src/common/inc/swref/published/turing/tu102/dev_ext_devices.h
//    A = src/nvidia/inc/kernel/platform/acpi_common.h
//    O = src/nvidia/arch/nvalloc/unix/src/os.c
//    L = kernel-open/nvidia/nv-acpi.c
//    N = src/nvidia/generated/g_kernel_gsp_nvoc.c
//
//  ===========================================================================
//  WHICH SOURCE IS THE REFERENCE ONE -- READ THIS BEFORE TRUSTING A SOURCE
//  ===========================================================================
//
//  OpenRM obtains the VBIOS it parses FWSEC out of in exactly one way on
//  GA107: kgspExtractVbiosFromRom_TU102 (V:441-569; GA107 is bound to it at
//  N:1396-1398; the caller is kernel_gsp.c:4922). That function reads
//  NV_PROM_DATA through BAR0 and issues NO register write. It skips an
//  optional IFR header (V:201-273) and walks the chain (V:276-416).
//
//  So the PROM source here has two modes:
//
//    READ_ONLY    the OpenRM path, source-backed end to end. Zero writes.
//    SHADOW_GATE  additionally clears a "ROM shadow" bit before reading and
//                 restores it afterwards. This is NOT in the vendored
//                 reference. It models nouveau's PROM path, and nouveau is
//                 not vendored in this tree, so the register and the bit are
//                 CALLER-SUPPLIED POLICY and this header defines no default
//                 for them. See NV_VBIOS_SHADOW_GATE_* below for what is and
//                 is not established about the two candidate registers.
//
//  ACPI _ROM is not how OpenRM gets FWSEC at all (its only _ROM use is the
//  display control at disp_common_ctrl_acpi.c:447-457). It is offered because
//  it touches no GPU register, which makes it the cheapest thing to try first
//  on a muxless laptop. Whether this laptop's _ROM serves the extension
//  images is NOT KNOWN; that is exactly what the content walk decides.
//  ===========================================================================
//

#ifndef NVVbiosAcquire_hpp
#define NVVbiosAcquire_hpp

#include "NVGspFwsecFrts.hpp"   // nvFwsecLookup, nvFwsecFits/Add/Read*, nvFwsecFrtsLocateDmem

// ---------------------------------------------------------------------------
// PCI expansion ROM header and PCI data structure -- P:31-40, P:68-84.
// ---------------------------------------------------------------------------

#define NV_VBIOS_ROM_SIGNATURE                0xAA55       // P:31
#define NV_VBIOS_ROM_SIGNATURE_NV             0x4E56       // P:32, "VN"
#define NV_VBIOS_ROM_SIGNATURE_NV2            0xBB77       // P:33
#define NV_VBIOS_ROM_PCIR_PTR_OFFSET          0x18         // P:40, u16
#define NV_VBIOS_ROM_HEADER_READ_BYTES        0x1A         // signature .. PCIR pointer

#define NV_VBIOS_PCIR_SIGNATURE               0x52494350   // P:68, "PCIR"
#define NV_VBIOS_PCIR_SIGNATURE_NPDS          0x5344504E   // P:69, "NPDS"
#define NV_VBIOS_PCIR_SIGNATURE_RGIS          0x53494752   // P:70, "RGIS"
#define NV_VBIOS_PCIR_LEN_OFFSET              0x0A         // P:80, u16
#define NV_VBIOS_PCIR_IMAGE_LEN_OFFSET        0x10         // P:83, u16, 512-byte blocks
#define NV_VBIOS_PCIR_CODE_TYPE_OFFSET        0x14         // P:82, u8
#define NV_VBIOS_PCIR_LAST_IMAGE_OFFSET       0x15         // P:84, u8
#define NV_VBIOS_PCIR_READ_BYTES              0x16         // signature .. last-image byte

#define NV_VBIOS_LAST_IMAGE_BIT               0x80         // P:75, PCI_LAST_IMAGE
#define NV_VBIOS_IMAGE_BLOCK_BYTES            512          // P:76

// ---------------------------------------------------------------------------
// NVIDIA PCI data extension -- P:104-113. It sits on the next 16-byte boundary
// after the PCI data structure (V:331) and, when its revision is 1.0 or 1.1,
// its sub-image length REPLACES the PCIR image length (V:351) and its
// last-image byte replaces the PCIR one (V:355-359).
// ---------------------------------------------------------------------------

#define NV_VBIOS_NPDE_SIGNATURE               0x4544504E   // P:104, "NPDE"
#define NV_VBIOS_NPDE_REV_10                  0x100        // P:105
#define NV_VBIOS_NPDE_REV_11                  0x101        // P:106
#define NV_VBIOS_NPDE_REV_OFFSET              0x04         // P:110, u16
#define NV_VBIOS_NPDE_LEN_OFFSET              0x06         // P:109, u16
#define NV_VBIOS_NPDE_SUBIMAGE_LEN_OFFSET     0x08         // P:111, u16, 512-byte blocks
#define NV_VBIOS_NPDE_LAST_IMAGE_OFFSET       0x0A         // P:112, u8
#define NV_VBIOS_NPDE_READ_BYTES              0x0B         // signature .. last-image byte

// PCIR code types that decide the expansion-ROM offset -- V:46-47, V:377-384.
#define NV_VBIOS_CODE_TYPE_BASE               0x00
#define NV_VBIOS_CODE_TYPE_EXT                0xE0

// ---------------------------------------------------------------------------
// PROM through BAR0 -- E:27, and the IFR header in front of some images.
// ---------------------------------------------------------------------------

#define NV_VBIOS_PROM_DATA_BASE               0x00300000   // E:27, NV_PROM_DATA(i)

// s_getBaseBiosMaxSize_TU102, V:422-429: 1 MB, used as maxOffset for every
// PROM read (V:477, V:136-145) and as the refusal bound for the chain total
// (V:519-524). It is the default ceiling for EVERY source here, so an image
// OpenRM would refuse from PROM is refused from ACPI too.
#define NV_VBIOS_MAX_BYTES                    0x00100000

#define NV_VBIOS_IFR_FIXED0_OFFSET            0x00         // B:30
#define NV_VBIOS_IFR_SIGNATURE                0x4947564E   // B:32, "NVGI"
#define NV_VBIOS_IFR_FIXED1_OFFSET            0x04         // B:33
#define NV_VBIOS_IFR_FIXED1_VERSION_SHIFT     8            // B:34, VERSIONSW 15:8
#define NV_VBIOS_IFR_FIXED1_VERSION_MASK      0xFF
#define NV_VBIOS_IFR_FIXED1_DATA_SIZE_SHIFT   16           // B:35, FIXED_DATA_SIZE 30:16
#define NV_VBIOS_IFR_FIXED1_DATA_SIZE_MASK    0x7FFF
#define NV_VBIOS_IFR_FIXED2_OFFSET            0x08         // B:36
#define NV_VBIOS_IFR_FIXED2_TOTAL_SIZE_MASK   0x000FFFFF   // B:37, TOTAL_DATA_SIZE 19:0
#define NV_VBIOS_ROM_DIRECTORY_SIGNATURE      0x44524652   // V:44, "RFRD"
#define NV_VBIOS_ROM_DIRECTORY_GAP_BYTES      4096         // V:245

// ---------------------------------------------------------------------------
// ACPI _ROM -- A:106 ROM_METHOD_MAX_RETURN_BUFFER_SIZE, enforced at O:3136.
// L:958-970 evaluates _ROM(offset, length) and accepts a buffer of AT LEAST
// length bytes. This reader is stricter: see NV_VBIOS_ACQ_ERR_SOURCE_OVERRUN.
// ---------------------------------------------------------------------------

#define NV_VBIOS_ACPI_ROM_CHUNK_BYTES         0x1000

//
// POLICY, not a claim about hardware: OpenRM's chain loop (V:296-395) has no
// image-count bound and never terminates on a chain that does not end. Real
// NVIDIA ROMs carry a handful of images; 16 is the same bound
// tools/parse-vbios.py walks with.
//
#define NV_VBIOS_MAX_IMAGES_POLICY            16

// ---------------------------------------------------------------------------
// The ROM-shadow gate candidates. NEITHER IS SOURCE-BACKED IN THIS TREE.
//
// The vendored OpenRM reads NV_PROM_DATA with no preceding write (V:441-569),
// so nothing in reference/ names a shadow-control register for GA107. What is
// recorded here is only what can be said honestly about two addresses:
//
//   0x00088050  PCI config offset 0x50 seen through the NV_PCFG mirror. The
//               mirror base 0x00088000 is source-backed
//               (ampere/ga102/dev_nv_pcfg_xve_regmap.h:27), and that file's
//               GA102 maps mark dword 0x50 both valid (:35) and writable
//               (:54). That bit 0 of it means "ROM shadow enabled" is from
//               nouveau (nvkm_pci_rom_shadow), which is NOT vendored here:
//               UNVERIFIED.
//   0x00001850  NV_PBUS_PCI_NV_20, the register the 3050-handoff54 assignment
//               named. It appears nowhere in the vendored GA10x or TU10x
//               headers: UNVERIFIED, and not known to exist on GA107.
//
// The reader therefore takes the register and mask from the caller
// (NVVbiosAcquirePolicy) and never substitutes one of these itself.
// ---------------------------------------------------------------------------

#define NV_VBIOS_SHADOW_GATE_REG_PCFG_0x50_UNVERIFIED     0x00088050
#define NV_VBIOS_SHADOW_GATE_REG_PBUS_NV_20_UNVERIFIED    0x00001850
#define NV_VBIOS_SHADOW_GATE_MASK_BIT0_UNVERIFIED         0x00000001

// A field no stage reached reads NONE, never 0: same rule as NV_FWSEC_NONE.
#define NV_VBIOS_NONE                         0xFFFFFFFFu

// ---------------------------------------------------------------------------
// Callbacks.
//
// read32 / write32 have the NVGspRead32Fn / NVGspWrite32Fn shapes from
// NVGspBoot.hpp on purpose, so the shell's guarded accessors fit unchanged:
// an ABSOLUTE BAR0 offset in, a value out, and a refusal reported the way
// NV3050Probe::regRead32() reports every refusal -- as all-ones.
//
// acpiRom evaluates _ROM(offset, length). It must store AT MOST `length`
// bytes at dst and report in *returnedBytes the length of the buffer the
// firmware actually handed back, EVEN IF THAT IS LARGER than `length`. It
// returns false when the method is absent, evaluation failed, or the result
// was not a buffer.
// ---------------------------------------------------------------------------

typedef NVU32 (*NVVbiosRead32Fn)(void *ctx, NVU32 bar0Offset);
typedef void  (*NVVbiosWrite32Fn)(void *ctx, NVU32 bar0Offset, NVU32 value);
typedef bool  (*NVVbiosAcpiRomFn)(void *ctx, NVU32 offset, NVU32 length,
                                  unsigned char *dst, NVU32 *returnedBytes);

typedef struct {
    NVVbiosAcpiRomFn acpiRom;    // null: no ACPI source
    NVVbiosRead32Fn  read32;     // null: no PROM source
    NVVbiosWrite32Fn write32;    // null: no write route exists at all
    void            *ctx;
    bool             allowWrites; // false: the gate write is REFUSED, not attempted
} NVVbiosAcquireIo;

typedef enum {
    NV_VBIOS_SOURCE_NONE = 0,
    NV_VBIOS_SOURCE_MEMORY,      // an image the caller already holds
    NV_VBIOS_SOURCE_ACPI_ROM,
    NV_VBIOS_SOURCE_PROM,
    NV_VBIOS_SOURCE_LIMIT
} NVVbiosSource;

static inline const char *nvVbiosSourceName(NVVbiosSource s)
{
    switch (s) {
    case NV_VBIOS_SOURCE_NONE:     return "none";
    case NV_VBIOS_SOURCE_MEMORY:   return "caller-held image";
    case NV_VBIOS_SOURCE_ACPI_ROM: return "ACPI _ROM";
    case NV_VBIOS_SOURCE_PROM:     return "PROM through BAR0";
    default:                       return "unrecognised VBIOS source";
    }
}

typedef enum {
    NV_VBIOS_PROM_MODE_NONE = 0,     // PROM is not to be touched
    NV_VBIOS_PROM_MODE_READ_ONLY,    // the OpenRM path: reads only
    NV_VBIOS_PROM_MODE_SHADOW_GATE,  // clear the caller's gate bit, read, restore
    NV_VBIOS_PROM_MODE_LIMIT
} NVVbiosPromMode;

typedef struct {
    bool            tryAcpiRom;
    NVVbiosPromMode promMode;
    NVU32           shadowGateRegister;  // BAR0 offset; SHADOW_GATE mode only
    NVU32           shadowGateMask;      // bit(s) to clear; SHADOW_GATE mode only
    NVU32           maxBytes;            // ceiling for the assembled image
    NVU32           maxImages;           // chain bound
    bool            useDebugFwsec;       // as nvFwsecLookup: the caller's fuse read
} NVVbiosAcquirePolicy;

//
// ACPI only, PROM untouched, source-derived ceiling. PROM has to be asked for.
//
static inline NVVbiosAcquirePolicy nvVbiosAcquireDefaultPolicy(void)
{
    NVVbiosAcquirePolicy p;
    p.tryAcpiRom         = true;
    p.promMode           = NV_VBIOS_PROM_MODE_NONE;
    p.shadowGateRegister = NV_VBIOS_NONE;
    p.shadowGateMask     = 0;
    p.maxBytes           = NV_VBIOS_MAX_BYTES;
    p.maxImages          = NV_VBIOS_MAX_IMAGES_POLICY;
    p.useDebugFwsec      = false;
    return p;
}

// ---------------------------------------------------------------------------
// Verdicts. An enum for the same reason as NVFwsecVerdict: this is the
// driver's bookkeeping, not hardware, and the name switch below has no gaps
// the test loop would not find.
//
// ORDER IS NOT A RANKING. nvVbiosAcquireRank() is.
// ---------------------------------------------------------------------------

typedef enum {
    NV_VBIOS_ACQ_OK = 0,

    NV_VBIOS_ACQ_ERR_BAD_ARGUMENT,        // null io/buffer/result, or a zero ceiling
    NV_VBIOS_ACQ_ERR_SOURCE_DISABLED,     // policy or a null callback rules the source out
    NV_VBIOS_ACQ_ERR_SOURCE_UNAVAILABLE,  // the very first fetch failed outright
    NV_VBIOS_ACQ_ERR_SOURCE_OVERRUN,      // a callback claimed more bytes than asked

    NV_VBIOS_ACQ_ERR_GATE_POLICY,         // SHADOW_GATE with no usable register/mask
    NV_VBIOS_ACQ_ERR_GATE_UNREADABLE,     // the gate register read back all-ones
    NV_VBIOS_ACQ_ERR_WRITE_NOT_ALLOWED,   // the gate needs a write; none was permitted
    NV_VBIOS_ACQ_ERR_GATE_NOT_OBSERVED,   // the gate write did not read back
    NV_VBIOS_ACQ_ERR_GATE_RESTORE_FAILED, // the restore did not read back

    NV_VBIOS_ACQ_ERR_PROM_DEAD_READ,      // PROM word 0 is all-ones or all-zeroes
    NV_VBIOS_ACQ_ERR_IFR_INVALID,         // IFR header names an unusable image offset
    NV_VBIOS_ACQ_ERR_IFR_VERSION,         // IFR version this path does not know

    NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE,    // no 0xAA55 / 0x4E56 / 0xBB77 at an image start
    NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE,        // PCIR pointer leaves the image or the source
    NV_VBIOS_ACQ_ERR_PCIR_SIGNATURE,      // not PCIR / NPDS / RGIS
    NV_VBIOS_ACQ_ERR_IMAGE_LENGTH_ZERO,   // an image declares zero blocks
    NV_VBIOS_ACQ_ERR_TOO_MANY_IMAGES,     // chain longer than the policy bound
    NV_VBIOS_ACQ_ERR_CHAIN_LAYOUT,        // extension image below the base image's end
    NV_VBIOS_ACQ_ERR_CEILING,             // the chain claims more than the ceiling
    NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ,    // the source ended before the chain did

    NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA, // BIT falcon-data pointer past the image
    NV_VBIOS_ACQ_ERR_FWSEC_IMAGE_OUTSIDE,   // descriptor found; its ucode runs off the image
    NV_VBIOS_ACQ_ERR_NO_FWSEC,              // chain complete; see fwsecVerdict for why

    NV_VBIOS_ACQ_VERDICT_LIMIT
} NVVbiosAcquireVerdict;

static inline const char *nvVbiosAcquireVerdictName(NVVbiosAcquireVerdict v)
{
    switch (v) {
    case NV_VBIOS_ACQ_OK:                       return "complete VBIOS image with FWSEC";
    case NV_VBIOS_ACQ_ERR_BAD_ARGUMENT:         return "bad argument";
    case NV_VBIOS_ACQ_ERR_SOURCE_DISABLED:      return "source not enabled";
    case NV_VBIOS_ACQ_ERR_SOURCE_UNAVAILABLE:   return "source returned nothing";
    case NV_VBIOS_ACQ_ERR_SOURCE_OVERRUN:       return "source returned more than asked";
    case NV_VBIOS_ACQ_ERR_GATE_POLICY:          return "shadow gate register or mask not supplied";
    case NV_VBIOS_ACQ_ERR_GATE_UNREADABLE:      return "shadow gate register unreadable";
    case NV_VBIOS_ACQ_ERR_WRITE_NOT_ALLOWED:    return "refused: PROM shadow gate write not allowed";
    case NV_VBIOS_ACQ_ERR_GATE_NOT_OBSERVED:    return "shadow gate write not observed";
    case NV_VBIOS_ACQ_ERR_GATE_RESTORE_FAILED:  return "shadow gate restore not observed";
    case NV_VBIOS_ACQ_ERR_PROM_DEAD_READ:       return "PROM dead read";
    case NV_VBIOS_ACQ_ERR_IFR_INVALID:          return "IFR header names no usable image";
    case NV_VBIOS_ACQ_ERR_IFR_VERSION:          return "IFR version not supported";
    case NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE:     return "no ROM signature at image start";
    case NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE:         return "PCI data structure out of bounds";
    case NV_VBIOS_ACQ_ERR_PCIR_SIGNATURE:       return "PCI data structure signature invalid";
    case NV_VBIOS_ACQ_ERR_IMAGE_LENGTH_ZERO:    return "image declares zero length";
    case NV_VBIOS_ACQ_ERR_TOO_MANY_IMAGES:      return "image chain exceeds policy bound";
    case NV_VBIOS_ACQ_ERR_CHAIN_LAYOUT:         return "extension image inside base image";
    case NV_VBIOS_ACQ_ERR_CEILING:              return "image chain exceeds length ceiling";
    case NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ:     return "short read: source ended mid-chain";
    case NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA: return "truncated: falcon data pointer beyond image";
    case NV_VBIOS_ACQ_ERR_FWSEC_IMAGE_OUTSIDE:  return "FWSEC ucode image outside assembled image";
    case NV_VBIOS_ACQ_ERR_NO_FWSEC:             return "chain complete but no FWSEC located";
    default:                                    return "unrecognised VBIOS acquisition verdict";
    }
}

//
// What one attempt established. Everything a publisher needs is here so that
// nothing has to be re-derived, and every field a stage did not reach reads
// NV_VBIOS_NONE or false -- never a plausible zero.
//
typedef struct {
    NVVbiosAcquireVerdict verdict;       // the answer
    NVVbiosAcquireVerdict chainVerdict;  // the chain walk's own answer, kept
                                         // when `verdict` is refined from it
    NVVbiosSource         source;

    //
    // imageBytes is the ONLY length a caller may publish as "the image": the
    // end of the last image whose every byte was fetched. It is 0 when not
    // even one image completed. On NV_VBIOS_ACQ_OK it equals chainBytes.
    //
    NVU32 imageBytes;
    NVU32 fetchedBytes;        // what the source delivered; >= imageBytes
    NVU32 chainBytes;          // end of the chain by its own last-image mark
    NVU32 failOffset;          // image-relative offset the refusal names
    NVU32 imageCount;          // images whose headers decoded
    bool  chainComplete;
    bool  lastImageDisagree;   // some image's PCIR and NPDE disagree on "last"

    // PROM only.
    NVU32 promImageOffset;     // where the ROM signature sits inside NV_PROM
    NVU32 ifrVersion;          // NONE when the PROM starts with the ROM itself

    // V:377-412.
    NVU32 baseRomBytes;        // first code-type 0x00 image's length, or 0
    NVU32 extRomOffset;        // first code-type 0xE0 image's offset, or 0
    NVU32 expansionRomOffset;  // what nvFwsecLookup() must be given

    // The FWSEC half. fwsecVerdict is meaningful only when fwsecLookupRan.
    bool           fwsecLookupRan;
    NVFwsecVerdict fwsecVerdict;
    NVFwsecDesc    fwsec;
    NVU32          requiredBytes;   // table header end the BIT pointer demands
    bool           fwsecPresent;    // descriptor AND its ucode lie inside the image

    // Accounting, so a test can assert what was touched.
    NVU32 acpiCalls;
    NVU32 regReads;
    NVU32 regWrites;

    // Shadow gate. gateOriginal is meaningful only when gateWasRead.
    bool  gateWasRead;
    NVU32 gateOriginal;
    bool  gateClearIssued;
    bool  gateRestoreIssued;
    bool  gateRestoreObserved;
    bool  writeWasRefused;        // a write was needed and not issued
    NVU32 refusedWriteRegister;   // the write it would have issued
    NVU32 refusedWriteValue;

    // Diagnostics over buf[0 .. imageBytes). NOT integrity protection.
    NVU32 fnv1a32;
    NVU32 byteSum8;
} NVVbiosAcquireResult;

static inline void nvVbiosAcquireResultClear(NVVbiosAcquireResult *r)
{
    r->verdict             = NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    r->chainVerdict        = NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    r->source              = NV_VBIOS_SOURCE_NONE;
    r->imageBytes          = 0;
    r->fetchedBytes        = 0;
    r->chainBytes          = NV_VBIOS_NONE;
    r->failOffset          = NV_VBIOS_NONE;
    r->imageCount          = 0;
    r->chainComplete       = false;
    r->lastImageDisagree   = false;
    r->promImageOffset     = NV_VBIOS_NONE;
    r->ifrVersion          = NV_VBIOS_NONE;
    r->baseRomBytes        = 0;
    r->extRomOffset        = 0;
    r->expansionRomOffset  = NV_VBIOS_NONE;
    r->fwsecLookupRan      = false;
    r->fwsecVerdict        = NV_FWSEC_ERR_NO_BIT_HEADER;
    nvFwsecDescClear(&r->fwsec);
    r->requiredBytes       = NV_VBIOS_NONE;
    r->fwsecPresent        = false;
    r->acpiCalls           = 0;
    r->regReads            = 0;
    r->regWrites           = 0;
    r->gateWasRead         = false;
    r->gateOriginal        = NV_VBIOS_NONE;
    r->gateClearIssued     = false;
    r->gateRestoreIssued   = false;
    r->gateRestoreObserved = false;
    r->writeWasRefused     = false;
    r->refusedWriteRegister = NV_VBIOS_NONE;
    r->refusedWriteValue   = NV_VBIOS_NONE;
    r->fnv1a32             = 0;
    r->byteSum8            = 0;
}

// ---------------------------------------------------------------------------
// Small pure helpers.
// ---------------------------------------------------------------------------

static inline bool nvVbiosRomSignatureValid(NVU32 sig16)
{
    // IS_VALID_PCI_ROM_SIG, P:34-36.
    return sig16 == NV_VBIOS_ROM_SIGNATURE ||
           sig16 == NV_VBIOS_ROM_SIGNATURE_NV ||
           sig16 == NV_VBIOS_ROM_SIGNATURE_NV2;
}

static inline bool nvVbiosPcirSignatureValid(NVU32 sig32)
{
    // IS_VALID_PCI_DATA_SIG, P:71-73.
    return sig32 == NV_VBIOS_PCIR_SIGNATURE ||
           sig32 == NV_VBIOS_PCIR_SIGNATURE_NPDS ||
           sig32 == NV_VBIOS_PCIR_SIGNATURE_RGIS;
}

//
// FNV-1a, 32-bit. POLICY: chosen because it needs no table and no 64-bit
// type. It lets an operator compare the IORegistry copy against a file, and
// nothing more -- it is not a signature and proves nothing about provenance.
//
static inline NVU32 nvVbiosFnv1a32(const unsigned char *buf, NVU32 len)
{
    NVU32 h = 0x811C9DC5u;
    for (NVU32 i = 0; i < len; ++i) {
        h ^= (NVU32)buf[i];
        h *= 0x01000193u;
    }
    return h;
}

static inline NVU32 nvVbiosByteSum8(const unsigned char *buf, NVU32 len)
{
    NVU32 sum = 0;
    for (NVU32 i = 0; i < len; ++i) {
        sum += (NVU32)buf[i];
    }
    return sum & 0xFFu;
}

// ---------------------------------------------------------------------------
// The stream: a growing, always-contiguous prefix of the image.
//
// Bytes are fetched LAZILY -- only when the walk needs an offset the prefix
// does not cover yet -- so a source is never asked for anything the image's
// own structures did not name. That is what keeps a _ROM implementation that
// answers every offset with a full zero buffer from running to the ceiling,
// and what keeps the PROM read count equal to the image's size in words.
// ---------------------------------------------------------------------------

typedef enum {
    NV_VBIOS_STREAM_OK = 0,
    NV_VBIOS_STREAM_SHORT,        // the source ended before `need`
    NV_VBIOS_STREAM_CEILING,      // `need` is more than this attempt may hold
    NV_VBIOS_STREAM_OVERRUN,      // a callback claimed more than it was asked for
    NV_VBIOS_STREAM_UNAVAILABLE   // the first fetch failed and nothing was read
} NVVbiosStreamStatus;

typedef struct {
    const NVVbiosAcquireIo *io;
    NVVbiosSource source;
    const unsigned char *data;    // the prefix, for reading
    unsigned char *sink;          // the same bytes, for the fetchers; null for MEMORY
    NVU32 limit;                  // most bytes this attempt may hold
    NVU32 promBase;               // PROM: image start inside NV_PROM
    NVU32 fetched;
    bool  exhausted;
    bool  failedOutright;
    NVU32 acpiCalls;
    NVU32 regReads;
} NVVbiosStream;

static inline NVVbiosStreamStatus nvVbiosStreamEnsure(NVVbiosStream *s, NVU32 need)
{
    if (need <= s->fetched) {
        return NV_VBIOS_STREAM_OK;
    }
    if (need > s->limit) {
        return NV_VBIOS_STREAM_CEILING;
    }

    if (s->source == NV_VBIOS_SOURCE_ACPI_ROM) {
        while (s->fetched < need && !s->exhausted) {
            NVU32 want = s->limit - s->fetched;
            if (want > NV_VBIOS_ACPI_ROM_CHUNK_BYTES) {
                want = NV_VBIOS_ACPI_ROM_CHUNK_BYTES;
            }
            NVU32 got = 0;
            bool ok = s->io->acpiRom(s->io->ctx, s->fetched, want,
                                     s->sink + s->fetched, &got);
            s->acpiCalls++;
            if (!ok) {
                s->exhausted = true;
                if (s->fetched == 0) {
                    s->failedOutright = true;
                }
                break;
            }
            if (got > want) {
                //
                // The callback's contract is "at most `want` bytes stored".
                // A claim of more means the firmware's buffer did not match
                // the request, so which bytes landed is no longer knowable.
                // Linux takes the first `length` of such a buffer (L:970);
                // this reader asks only in whole chunks, where a longer
                // answer has no innocent reading, and refuses.
                //
                s->exhausted = true;
                return NV_VBIOS_STREAM_OVERRUN;
            }
            if (got == 0 && s->fetched == 0) {
                // An empty first buffer is "nothing", same as a failed call.
                s->failedOutright = true;
            }
            s->fetched += got;
            if (got < want) {
                s->exhausted = true;
            }
        }
    } else if (s->source == NV_VBIOS_SOURCE_PROM) {
        //
        // V:540-544. Aligned 32-bit reads, stored little-endian. limit and
        // promBase are multiples of 4 here, so fetched never passes limit.
        //
        while (s->fetched < need) {
            NVU32 word = s->io->read32(s->io->ctx,
                                       NV_VBIOS_PROM_DATA_BASE + s->promBase + s->fetched);
            s->regReads++;
            s->sink[s->fetched]     = (unsigned char)(word & 0xFFu);
            s->sink[s->fetched + 1] = (unsigned char)((word >> 8) & 0xFFu);
            s->sink[s->fetched + 2] = (unsigned char)((word >> 16) & 0xFFu);
            s->sink[s->fetched + 3] = (unsigned char)((word >> 24) & 0xFFu);
            s->fetched += 4;
        }
    }
    // NV_VBIOS_SOURCE_MEMORY arrives with everything fetched and exhausted.

    if (s->fetched >= need) {
        return NV_VBIOS_STREAM_OK;
    }
    return s->failedOutright ? NV_VBIOS_STREAM_UNAVAILABLE : NV_VBIOS_STREAM_SHORT;
}

// ---------------------------------------------------------------------------
// The chain walk -- s_locateExpansionRoms, V:276-416.
//
// Departures from OpenRM, every one in the refusing direction:
//   - the ROM signature is checked on EVERY image, not only the first
//     (V:492-510 checks image 0 and V:308-319 checks only the data-structure
//     signature afterwards). The accepted set is OpenRM's own, P:34-36.
//   - a zero-length image is refused. OpenRM would spin on it (V:393).
//   - the PCI data structure must lie inside the image it describes.
//   - the chain is bounded by policy->maxImages.
//   - an extension image that starts below the end of the base image is
//     refused; V:407 would wrap an unsigned subtraction there.
//
// alignBase is the image's own offset inside its source (the IFR size for
// PROM, 0 otherwise). OpenRM rounds the NPDE address up on the ABSOLUTE PROM
// offset (V:331, where baseOffset includes pciOffset), so the same is done
// here and the result converted back to image-relative.
// ---------------------------------------------------------------------------

static inline NVVbiosAcquireVerdict nvVbiosStreamRefusal(NVVbiosStreamStatus st,
                                                         NVVbiosAcquireVerdict whenShort)
{
    switch (st) {
    case NV_VBIOS_STREAM_CEILING:     return NV_VBIOS_ACQ_ERR_CEILING;
    case NV_VBIOS_STREAM_OVERRUN:     return NV_VBIOS_ACQ_ERR_SOURCE_OVERRUN;
    case NV_VBIOS_STREAM_UNAVAILABLE: return NV_VBIOS_ACQ_ERR_SOURCE_UNAVAILABLE;
    default:                          return whenShort;
    }
}

static inline NVVbiosAcquireVerdict nvVbiosWalkChain(NVVbiosStream *s,
                                                     NVU32 alignBase,
                                                     NVU32 maxImages,
                                                     NVVbiosAcquireResult *r)
{
    NVU32 cur = 0;

    for (;;) {
        r->failOffset = cur;
        if (r->imageCount >= maxImages) {
            return NV_VBIOS_ACQ_ERR_TOO_MANY_IMAGES;
        }

        // ---- expansion ROM header: signature and PCIR pointer --------------
        NVU32 need;
        if (!nvFwsecAdd(cur, NV_VBIOS_ROM_HEADER_READ_BYTES, &need)) {
            return NV_VBIOS_ACQ_ERR_CEILING;
        }
        NVVbiosStreamStatus st = nvVbiosStreamEnsure(s, need);
        if (st != NV_VBIOS_STREAM_OK) {
            return nvVbiosStreamRefusal(st, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        }
        if (!nvVbiosRomSignatureValid(nvFwsecRead16(s->data, cur))) {
            return NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE;
        }

        // ---- PCI data structure --------------------------------------------
        NVU32 pcirRel = nvFwsecRead16(s->data, cur + NV_VBIOS_ROM_PCIR_PTR_OFFSET);
        NVU32 pcirOff;
        if (!nvFwsecAdd(cur, pcirRel, &pcirOff) ||
            !nvFwsecAdd(pcirOff, NV_VBIOS_PCIR_READ_BYTES, &need)) {
            return NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE;
        }
        r->failOffset = pcirOff;
        st = nvVbiosStreamEnsure(s, need);
        if (st == NV_VBIOS_STREAM_SHORT || st == NV_VBIOS_STREAM_CEILING) {
            // The pointer names bytes the source or the ceiling does not have.
            return NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE;
        }
        if (st != NV_VBIOS_STREAM_OK) {
            return nvVbiosStreamRefusal(st, NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE);
        }
        if (!nvVbiosPcirSignatureValid(nvFwsecRead32(s->data, pcirOff))) {
            return NV_VBIOS_ACQ_ERR_PCIR_SIGNATURE;
        }

        NVU32 pcirLen  = nvFwsecRead16(s->data, pcirOff + NV_VBIOS_PCIR_LEN_OFFSET);
        NVU32 imgLen   = nvFwsecRead16(s->data, pcirOff + NV_VBIOS_PCIR_IMAGE_LEN_OFFSET);
        NVU32 codeType = nvFwsecRead8(s->data, pcirOff + NV_VBIOS_PCIR_CODE_TYPE_OFFSET);
        bool pcirLast  = (nvFwsecRead8(s->data, pcirOff + NV_VBIOS_PCIR_LAST_IMAGE_OFFSET) &
                          NV_VBIOS_LAST_IMAGE_BIT) != 0;
        NVU32 subLen   = imgLen;
        bool  last     = pcirLast;

        // ---- NVIDIA PCI data extension, V:327-368 --------------------------
        // pcirOff <= 0x1FFFE and pcirLen <= 0xFFFF beyond a chain bounded by
        // the ceiling, but the adds are checked rather than argued.
        NVU32 npdeAbs;
        NVU32 npdeOff = NV_VBIOS_NONE;
        if (nvFwsecAdd(alignBase, pcirOff, &npdeAbs) &&
            nvFwsecAdd(npdeAbs, pcirLen, &npdeAbs) &&
            nvFwsecAdd(npdeAbs, 0xFu, &npdeAbs)) {
            npdeOff = (npdeAbs & ~(NVU32)0xFu) - alignBase;
        }
        bool npdeReadable = false;
        if (npdeOff != NV_VBIOS_NONE &&
            nvFwsecAdd(npdeOff, NV_VBIOS_NPDE_READ_BYTES, &need)) {
            st = nvVbiosStreamEnsure(s, need);
            if (st == NV_VBIOS_STREAM_OK) {
                npdeReadable = true;
            } else if (st == NV_VBIOS_STREAM_OVERRUN ||
                       st == NV_VBIOS_STREAM_UNAVAILABLE) {
                r->failOffset = npdeOff;
                return nvVbiosStreamRefusal(st, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
            } else {
                //
                // The window could not be fetched. That is only innocent when
                // it lies outside the image the PCIR itself declares: then
                // there is no extension to read, and the PCIR fields stand.
                // Inside the declared image it means the image is cut short.
                //
                NVU32 pcirEnd = 0;
                if (imgLen == 0 ||
                    !nvFwsecAdd(cur, imgLen * NV_VBIOS_IMAGE_BLOCK_BYTES, &pcirEnd) ||
                    need <= pcirEnd) {
                    r->failOffset = npdeOff;
                    return nvVbiosStreamRefusal(st, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
                }
            }
        }
        if (npdeReadable &&
            nvFwsecRead32(s->data, npdeOff) == NV_VBIOS_NPDE_SIGNATURE) {
            NVU32 rev = nvFwsecRead16(s->data, npdeOff + NV_VBIOS_NPDE_REV_OFFSET);
            if (rev == NV_VBIOS_NPDE_REV_10 || rev == NV_VBIOS_NPDE_REV_11) {
                NVU32 extLen = nvFwsecRead16(s->data, npdeOff + NV_VBIOS_NPDE_LEN_OFFSET);
                subLen = nvFwsecRead16(s->data, npdeOff + NV_VBIOS_NPDE_SUBIMAGE_LEN_OFFSET);
                if (NV_VBIOS_NPDE_LAST_IMAGE_OFFSET + 1u <= extLen) {
                    last = (nvFwsecRead8(s->data, npdeOff + NV_VBIOS_NPDE_LAST_IMAGE_OFFSET) &
                            NV_VBIOS_LAST_IMAGE_BIT) != 0;
                } else if (subLen < imgLen) {
                    last = false;
                }
                if (last != pcirLast) {
                    r->lastImageDisagree = true;
                }
            }
        }

        // ---- this image's extent, V:370-384 --------------------------------
        r->failOffset = cur;
        NVU32 blockBytes = subLen * NV_VBIOS_IMAGE_BLOCK_BYTES;   // <= 0x1FFFE00
        if (blockBytes == 0) {
            return NV_VBIOS_ACQ_ERR_IMAGE_LENGTH_ZERO;
        }
        if (!nvFwsecFits(blockBytes, pcirRel, NV_VBIOS_PCIR_READ_BYTES)) {
            r->failOffset = pcirOff;
            return NV_VBIOS_ACQ_ERR_PCIR_OUTSIDE;
        }

        if (r->extRomOffset == 0 && codeType == NV_VBIOS_CODE_TYPE_EXT) {
            r->extRomOffset = cur;
        } else if (r->baseRomBytes == 0 && codeType == NV_VBIOS_CODE_TYPE_BASE) {
            r->baseRomBytes = blockBytes;
        }
        r->imageCount++;

        NVU32 end;
        if (!nvFwsecAdd(cur, blockBytes, &end)) {
            return NV_VBIOS_ACQ_ERR_CEILING;
        }
        st = nvVbiosStreamEnsure(s, end);
        if (st != NV_VBIOS_STREAM_OK) {
            return nvVbiosStreamRefusal(st, NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ);
        }
        r->imageBytes = end;

        if (last) {
            r->chainBytes = end;
            r->chainComplete = true;
            r->failOffset = NV_VBIOS_NONE;
            return NV_VBIOS_ACQ_OK;
        }
        cur = end;
    }
}

// ---------------------------------------------------------------------------
// Judging the assembled bytes.
// ---------------------------------------------------------------------------

//
// V:403-412. Refuses the one shape OpenRM would wrap on.
//
static inline bool nvVbiosExpansionRomOffset(NVU32 extRomOffset, NVU32 baseRomBytes,
                                             NVU32 *out)
{
    if (extRomOffset > 0 && baseRomBytes > 0) {
        if (extRomOffset < baseRomBytes) {
            return false;
        }
        *out = extRomOffset - baseRomBytes;
        return true;
    }
    *out = 0;
    return true;
}

//
// Is the ucode the located descriptor names inside the image? The bound is
// nvFwsecFrtsLocateDmem()'s, which owns it; only its IMAGE_RANGE verdict is
// consumed. Its later verdicts depend on the FWSEC ucode fuse version, which
// this header does not read and must not guess, so they are deliberately not
// interpreted here -- 0 is passed and anything other than IMAGE_RANGE means
// "the range checks, which run first, passed".
//
static inline bool nvVbiosFwsecImageInside(const unsigned char *buf, NVU32 len,
                                           NVU32 expansionRomOffset,
                                           bool useDebugFwsec,
                                           const NVFwsecDesc *desc)
{
    NVFwsecFrtsInput in;
    in.vbios              = buf;
    in.vbiosBytes         = len;
    in.expansionRomOffset = expansionRomOffset;
    in.useDebugFwsec      = useDebugFwsec;
    in.ucodeFuseVersion   = 0;
    in.wprMeta            = nullptr;   // not read by nvFwsecFrtsLocateDmem

    NVFwsecFrtsPlan plan = {};
    plan.descriptor = *desc;
    return nvFwsecFrtsLocateDmem(in, plan) != NV_FWSEC_FRTS_ERR_IMAGE_RANGE;
}

//
// Fold the chain verdict and the FWSEC lookup into the answer.
//
// The lookup runs over the COMPLETE images only (r->imageBytes), whatever the
// chain walk said, because the evidence is worth having either way:
//
//   chain complete, lookup OK, ucode inside   -> OK
//   lookup says the falcon table is off-image -> TRUNCATED_FALCON_DATA, when
//       the chain was complete OR ended for want of a further image. A chain
//       that calls itself complete while its own BIT pointer leaves it is the
//       65,024-byte dump's shape exactly, and "complete" is the wrong word.
//   chain complete, anything else             -> FWSEC_IMAGE_OUTSIDE / NO_FWSEC
//   chain refused, anything else              -> the chain's refusal stands
//
static inline void nvVbiosJudge(NVVbiosAcquireVerdict chain,
                                const unsigned char *buf,
                                bool useDebugFwsec,
                                NVVbiosAcquireResult *r)
{
    r->chainVerdict = chain;
    r->verdict = chain;

    if (r->imageBytes == 0) {
        return;
    }

    r->fnv1a32  = nvVbiosFnv1a32(buf, r->imageBytes);
    r->byteSum8 = nvVbiosByteSum8(buf, r->imageBytes);

    NVU32 rebase = 0;
    if (!nvVbiosExpansionRomOffset(r->extRomOffset, r->baseRomBytes, &rebase)) {
        if (chain == NV_VBIOS_ACQ_OK) {
            r->verdict = NV_VBIOS_ACQ_ERR_CHAIN_LAYOUT;
        }
        return;
    }
    r->expansionRomOffset = rebase;

    r->fwsecVerdict = nvFwsecLookup(buf, r->imageBytes, rebase, useDebugFwsec, &r->fwsec);
    r->fwsecLookupRan = true;
    if (r->fwsec.tableOffset != NV_FWSEC_NONE) {
        NVU32 required;
        if (nvFwsecAdd(r->fwsec.tableOffset, NV_FWSEC_TABLE_HDR_V1_SIZE_6, &required)) {
            r->requiredBytes = required;
        }
    }

    bool missingNextImage = (chain == NV_VBIOS_ACQ_ERR_CHAIN_SHORT_READ ||
                             chain == NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE);
    if (r->fwsecVerdict == NV_FWSEC_ERR_TABLE_OUTSIDE &&
        (chain == NV_VBIOS_ACQ_OK || missingNextImage)) {
        r->verdict = NV_VBIOS_ACQ_ERR_TRUNCATED_FALCON_DATA;
        return;
    }
    if (chain != NV_VBIOS_ACQ_OK) {
        return;
    }
    if (r->fwsecVerdict != NV_FWSEC_OK) {
        r->verdict = NV_VBIOS_ACQ_ERR_NO_FWSEC;
        return;
    }
    if (!nvVbiosFwsecImageInside(buf, r->imageBytes, rebase, useDebugFwsec, &r->fwsec)) {
        r->verdict = NV_VBIOS_ACQ_ERR_FWSEC_IMAGE_OUTSIDE;
        return;
    }
    r->fwsecPresent = true;
    r->verdict = NV_VBIOS_ACQ_OK;
}

static inline NVU32 nvVbiosAttemptLimit(const NVVbiosAcquirePolicy *policy, NVU32 capacity)
{
    NVU32 limit = policy->maxBytes;
    if (limit > capacity) {
        limit = capacity;
    }
    return limit;
}

static inline void nvVbiosStreamInit(NVVbiosStream *s, const NVVbiosAcquireIo *io,
                                     NVVbiosSource source, const unsigned char *data,
                                     unsigned char *sink, NVU32 limit)
{
    s->io             = io;
    s->source         = source;
    s->data           = data;
    s->sink           = sink;
    s->limit          = limit;
    s->promBase       = 0;
    s->fetched        = 0;
    s->exhausted      = false;
    s->failedOutright = false;
    s->acpiCalls      = 0;
    s->regReads       = 0;
}

// ---------------------------------------------------------------------------
// Source 0: an image the caller already holds.
//
// The same walk and the same judgement, over bytes that are simply all there.
// This is what validates a dump taken some other way (the laptop's Windows
// install, nvflash) and what a consumer of the published image must run
// before believing it. Pass the original PROM offset for IFR-backed captures
// so NPDE alignment is computed against the same source coordinates.
// ---------------------------------------------------------------------------

static inline NVVbiosAcquireVerdict nvVbiosValidateImageAtOffset(
    const unsigned char *image, NVU32 imageBytes, const NVVbiosAcquirePolicy *policy,
    NVU32 alignBase, NVVbiosAcquireResult *out)
{
    if (!out) {
        return NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    }
    nvVbiosAcquireResultClear(out);
    out->source = NV_VBIOS_SOURCE_MEMORY;
    if (!image || !policy || policy->maxBytes == 0 || policy->maxImages == 0 ||
        alignBase >= NV_VBIOS_MAX_BYTES ||
        (alignBase && imageBytes > NV_VBIOS_MAX_BYTES - alignBase)) {
        return out->verdict;
    }

    NVVbiosStream s;
    nvVbiosStreamInit(&s, nullptr, NV_VBIOS_SOURCE_MEMORY, image, nullptr, policy->maxBytes);
    //
    // A held image longer than the ceiling is still walked: only the chain's
    // own claim is held to the ceiling, never the caller's stated length.
    //
    s.fetched   = (imageBytes < policy->maxBytes) ? imageBytes : policy->maxBytes;
    s.exhausted = true;
    out->fetchedBytes = s.fetched;

    NVVbiosAcquireVerdict chain = nvVbiosWalkChain(&s, alignBase, policy->maxImages, out);
    nvVbiosJudge(chain, image, policy->useDebugFwsec, out);
    return out->verdict;
}

static inline NVVbiosAcquireVerdict nvVbiosValidateImage(const unsigned char *image,
                                                         NVU32 imageBytes,
                                                         const NVVbiosAcquirePolicy *policy,
                                                         NVVbiosAcquireResult *out)
{
    return nvVbiosValidateImageAtOffset(image, imageBytes, policy, 0, out);
}

// ---------------------------------------------------------------------------
// Source 1: ACPI _ROM.
// ---------------------------------------------------------------------------

static inline NVVbiosAcquireVerdict nvVbiosAcquireFromAcpiRom(const NVVbiosAcquireIo *io,
                                                              const NVVbiosAcquirePolicy *policy,
                                                              unsigned char *buf,
                                                              NVU32 capacity,
                                                              NVVbiosAcquireResult *out)
{
    if (!out) {
        return NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    }
    nvVbiosAcquireResultClear(out);
    out->source = NV_VBIOS_SOURCE_ACPI_ROM;
    if (!io || !policy || !buf || capacity == 0 ||
        policy->maxBytes == 0 || policy->maxImages == 0) {
        return out->verdict;
    }
    if (!policy->tryAcpiRom || !io->acpiRom) {
        out->verdict = out->chainVerdict = NV_VBIOS_ACQ_ERR_SOURCE_DISABLED;
        return out->verdict;
    }

    NVVbiosStream s;
    nvVbiosStreamInit(&s, io, NV_VBIOS_SOURCE_ACPI_ROM, buf, buf,
                      nvVbiosAttemptLimit(policy, capacity));

    NVVbiosAcquireVerdict chain = nvVbiosWalkChain(&s, 0, policy->maxImages, out);
    out->fetchedBytes = s.fetched;
    out->acpiCalls    = s.acpiCalls;
    nvVbiosJudge(chain, buf, policy->useDebugFwsec, out);
    return out->verdict;
}

// ---------------------------------------------------------------------------
// Source 2: PROM through BAR0.
// ---------------------------------------------------------------------------

//
// s_romImgReadGeneric for a 32-bit value, V:98-169: an unaligned read made of
// one or two ALIGNED word reads, bounded by maxOffset (V:136-145). Returns
// false where OpenRM returns NV_ERR_INVALID_OFFSET.
//
static inline bool nvVbiosPromRead32(const NVVbiosAcquireIo *io, NVU32 promOffset,
                                     NVU32 *regReads, NVU32 *out)
{
    NVU32 end;
    if (!nvFwsecAdd(promOffset, 4, &end) || end > NV_VBIOS_MAX_BYTES) {
        return false;
    }
    NVU32 shift   = (promOffset & 3u) * 8u;
    NVU32 aligned = promOffset & ~(NVU32)3u;

    NVU32 lo = io->read32(io->ctx, NV_VBIOS_PROM_DATA_BASE + aligned);
    (*regReads)++;
    if (shift == 0) {
        *out = lo;
        return true;
    }
    NVU32 hi = io->read32(io->ctx, NV_VBIOS_PROM_DATA_BASE + aligned + 4u);
    (*regReads)++;
    *out = (lo >> shift) | (hi << (32u - shift));
    return true;
}

//
// Where the ROM starts inside NV_PROM -- V:491-510 and
// s_romImgFindPciHeader_TU102, V:201-273.
//
// One POLICY addition in front: PROM word 0 reading all-ones or all-zeroes is
// reported as a dead read. It would fail the signature test anyway; naming it
// tells the operator the card is not decoding (D3, memory space off, wrong
// BAR) rather than that the ROM is malformed. Same split as
// nvLooksLikeDeadRead()'s own comment in NVDecode.hpp.
//
static inline NVVbiosAcquireVerdict nvVbiosPromFindImage(const NVVbiosAcquireIo *io,
                                                         NVVbiosAcquireResult *r)
{
    NVU32 fixed0 = 0;
    if (!nvVbiosPromRead32(io, NV_VBIOS_IFR_FIXED0_OFFSET, &r->regReads, &fixed0)) {
        return NV_VBIOS_ACQ_ERR_IFR_INVALID;
    }
    if (nvLooksLikeDeadRead(fixed0)) {
        return NV_VBIOS_ACQ_ERR_PROM_DEAD_READ;
    }
    if (nvVbiosRomSignatureValid(fixed0 & 0xFFFFu)) {
        r->promImageOffset = 0;
        return NV_VBIOS_ACQ_OK;
    }
    if (fixed0 != NV_VBIOS_IFR_SIGNATURE) {
        // V:230 false, imageOffset stays 0, V:505 then refuses.
        return NV_VBIOS_ACQ_ERR_NO_ROM_SIGNATURE;
    }

    NVU32 fixed1 = 0;
    NVU32 fixed2 = 0;
    if (!nvVbiosPromRead32(io, NV_VBIOS_IFR_FIXED1_OFFSET, &r->regReads, &fixed1) ||
        !nvVbiosPromRead32(io, NV_VBIOS_IFR_FIXED2_OFFSET, &r->regReads, &fixed2)) {
        return NV_VBIOS_ACQ_ERR_IFR_INVALID;
    }

    NVU32 imageOffset = 0;
    NVU32 version = (fixed1 >> NV_VBIOS_IFR_FIXED1_VERSION_SHIFT) &
                    NV_VBIOS_IFR_FIXED1_VERSION_MASK;
    r->ifrVersion = version;
    if (version == 1 || version == 2) {
        // V:236-240.
        NVU32 extended = (fixed1 >> NV_VBIOS_IFR_FIXED1_DATA_SIZE_SHIFT) &
                         NV_VBIOS_IFR_FIXED1_DATA_SIZE_MASK;
        if (!nvVbiosPromRead32(io, extended + 4u, &r->regReads, &imageOffset)) {
            return NV_VBIOS_ACQ_ERR_IFR_INVALID;
        }
    } else if (version == 3) {
        // V:242-259.
        NVU32 total = fixed2 & NV_VBIOS_IFR_FIXED2_TOTAL_SIZE_MASK;
        NVU32 flashStatus = 0;
        NVU32 directory = 0;
        NVU32 directorySig = 0;
        if (!nvVbiosPromRead32(io, total, &r->regReads, &flashStatus) ||
            !nvFwsecAdd(flashStatus, NV_VBIOS_ROM_DIRECTORY_GAP_BYTES, &directory) ||
            !nvVbiosPromRead32(io, directory, &r->regReads, &directorySig) ||
            directorySig != NV_VBIOS_ROM_DIRECTORY_SIGNATURE) {
            return NV_VBIOS_ACQ_ERR_IFR_INVALID;
        }
        NVU32 pointerAt;
        if (!nvFwsecAdd(directory, 8u, &pointerAt) ||
            !nvVbiosPromRead32(io, pointerAt, &r->regReads, &imageOffset)) {
            return NV_VBIOS_ACQ_ERR_IFR_INVALID;
        }
    } else {
        return NV_VBIOS_ACQ_ERR_IFR_VERSION;   // V:261-264
    }

    // V:269 asserts 4-byte alignment. The lower bound is POLICY: an image
    // "offset" inside the three fixed words would be the IFR header itself.
    if ((imageOffset & 3u) != 0 || imageOffset < 12u ||
        imageOffset >= NV_VBIOS_MAX_BYTES) {
        return NV_VBIOS_ACQ_ERR_IFR_INVALID;
    }
    r->promImageOffset = imageOffset;
    return NV_VBIOS_ACQ_OK;
}

//
// The read-only half: find the image, walk it, judge it. Zero writes.
//
static inline void nvVbiosPromReadImage(const NVVbiosAcquireIo *io,
                                        const NVVbiosAcquirePolicy *policy,
                                        unsigned char *buf, NVU32 capacity,
                                        NVVbiosAcquireResult *out)
{
    NVVbiosAcquireVerdict found = nvVbiosPromFindImage(io, out);
    if (found != NV_VBIOS_ACQ_OK) {
        out->verdict = out->chainVerdict = found;
        return;
    }

    // V:136-145: no read may pass 1 MB ABSOLUTE, so the image may hold at
    // most what is left of the window after the IFR. Floored to whole words.
    NVU32 limit = nvVbiosAttemptLimit(policy, capacity);
    NVU32 window = NV_VBIOS_MAX_BYTES - out->promImageOffset;
    if (limit > window) {
        limit = window;
    }
    limit &= ~(NVU32)3u;

    NVVbiosStream s;
    nvVbiosStreamInit(&s, io, NV_VBIOS_SOURCE_PROM, buf, buf, limit);
    s.promBase = out->promImageOffset;

    NVVbiosAcquireVerdict chain = nvVbiosWalkChain(&s, out->promImageOffset,
                                                   policy->maxImages, out);
    out->fetchedBytes = s.fetched;
    out->regReads    += s.regReads;
    nvVbiosJudge(chain, buf, policy->useDebugFwsec, out);
}

//
// PROM, in whichever mode the policy names.
//
// THE SHADOW GATE'S ONE INVARIANT: a clear that was issued is followed by a
// restore of the ORIGINAL word on every path out of this function -- success,
// a parse refusal, or the clear not reading back. regWrites is therefore 0 or
// 2 and never 1, and tests/test_nv_vbios_acquire.cpp asserts exactly that
// over every failure it can provoke between the two.
//
// The gate is judged by READ-BACK, not by the write callback returning: the
// callback is void (it is NVGspWrite32Fn's shape), and a shell that refuses a
// store returns exactly as one that performed it. "Issued" and "observed"
// are kept as separate facts for that reason.
//
static inline NVVbiosAcquireVerdict nvVbiosAcquireFromProm(const NVVbiosAcquireIo *io,
                                                           const NVVbiosAcquirePolicy *policy,
                                                           unsigned char *buf,
                                                           NVU32 capacity,
                                                           NVVbiosAcquireResult *out)
{
    if (!out) {
        return NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    }
    nvVbiosAcquireResultClear(out);
    out->source = NV_VBIOS_SOURCE_PROM;
    if (!io || !policy || !buf || capacity < 4u ||
        policy->maxBytes == 0 || policy->maxImages == 0) {
        return out->verdict;
    }
    if (!io->read32 ||
        (policy->promMode != NV_VBIOS_PROM_MODE_READ_ONLY &&
         policy->promMode != NV_VBIOS_PROM_MODE_SHADOW_GATE)) {
        out->verdict = out->chainVerdict = NV_VBIOS_ACQ_ERR_SOURCE_DISABLED;
        return out->verdict;
    }

    if (policy->promMode == NV_VBIOS_PROM_MODE_READ_ONLY) {
        nvVbiosPromReadImage(io, policy, buf, capacity, out);
        return out->verdict;
    }

    // ---- SHADOW_GATE -------------------------------------------------------
    const NVU32 reg  = policy->shadowGateRegister;
    const NVU32 mask = policy->shadowGateMask;
    if (reg == NV_VBIOS_NONE || (reg & 3u) != 0 || mask == 0) {
        out->verdict = out->chainVerdict = NV_VBIOS_ACQ_ERR_GATE_POLICY;
        return out->verdict;
    }

    NVU32 original = io->read32(io->ctx, reg);
    out->regReads++;
    if (original == 0xFFFFFFFFu) {
        // What every refused read looks like. Zero is NOT refused here: it is
        // a legal word with the gate bit already clear.
        out->verdict = out->chainVerdict = NV_VBIOS_ACQ_ERR_GATE_UNREADABLE;
        return out->verdict;
    }
    out->gateWasRead  = true;
    out->gateOriginal = original;

    if ((original & mask) == 0) {
        // Already open. Nothing to write, so nothing to restore.
        nvVbiosPromReadImage(io, policy, buf, capacity, out);
        return out->verdict;
    }

    const NVU32 cleared = original & ~mask;
    if (!io->allowWrites || !io->write32) {
        out->writeWasRefused      = true;
        out->refusedWriteRegister = reg;
        out->refusedWriteValue    = cleared;
        out->verdict = out->chainVerdict = NV_VBIOS_ACQ_ERR_WRITE_NOT_ALLOWED;
        return out->verdict;
    }

    io->write32(io->ctx, reg, cleared);
    out->regWrites++;
    out->gateClearIssued = true;

    NVU32 afterClear = io->read32(io->ctx, reg);
    out->regReads++;
    bool clearObserved = (afterClear != 0xFFFFFFFFu) && ((afterClear & mask) == 0);
    if (clearObserved) {
        nvVbiosPromReadImage(io, policy, buf, capacity, out);
    } else {
        out->verdict = out->chainVerdict = NV_VBIOS_ACQ_ERR_GATE_NOT_OBSERVED;
    }

    // The restore. Unconditional from here: the clear was issued.
    io->write32(io->ctx, reg, original);
    out->regWrites++;
    out->gateRestoreIssued = true;

    NVU32 afterRestore = io->read32(io->ctx, reg);
    out->regReads++;
    out->gateRestoreObserved = (afterRestore != 0xFFFFFFFFu) &&
                               ((afterRestore & mask) == (original & mask));
    if (!out->gateRestoreObserved) {
        //
        // Outranks everything, including success: the image may be perfect,
        // but the card was left in a state this driver changed and could not
        // put back, and that is the fact an operator has to see first.
        //
        out->verdict = NV_VBIOS_ACQ_ERR_GATE_RESTORE_FAILED;
    }
    return out->verdict;
}

// ---------------------------------------------------------------------------
// Choosing between attempts, by content.
// ---------------------------------------------------------------------------

//
// How much an attempt established. Higher is better; ties go to the attempt
// with more complete bytes, then to the earlier source.
//
//   2  complete image with FWSEC
//   1  at least one complete image, and something wrong
//   0  nothing usable
//
// Deliberately coarse. Among results that are NOT a complete image with
// FWSEC, the only honest ordering is "more complete bytes": every finer
// distinction tried here ended up preferring a one-image result over a
// two-image one because of which refusal each happened to stop on.
//
// GATE_RESTORE_FAILED ranks 0 on purpose: an attempt that left the card
// modified is never "the better result", whatever it read.
//
static inline NVU32 nvVbiosAcquireRank(const NVVbiosAcquireResult *r)
{
    if (!r || r->imageBytes == 0 ||
        r->verdict == NV_VBIOS_ACQ_ERR_GATE_RESTORE_FAILED) {
        return 0;
    }
    return (r->verdict == NV_VBIOS_ACQ_OK) ? 2 : 1;
}

static inline bool nvVbiosAcquireBetter(const NVVbiosAcquireResult *candidate,
                                        const NVVbiosAcquireResult *incumbent)
{
    NVU32 a = nvVbiosAcquireRank(candidate);
    NVU32 b = nvVbiosAcquireRank(incumbent);
    if (a != b) {
        return a > b;
    }
    return candidate->imageBytes > incumbent->imageBytes;
}

#define NV_VBIOS_ACQUIRE_MAX_ATTEMPTS         2

typedef struct {
    NVVbiosAcquireResult attempts[NV_VBIOS_ACQUIRE_MAX_ATTEMPTS];
    NVU32 attemptCount;
    NVU32 selected;                // index into attempts[], or NV_VBIOS_NONE
    const unsigned char *image;    // the selected attempt's bytes, or null
    NVU32 imageBytes;              // == attempts[selected].imageBytes
} NVVbiosAcquireOutcome;

//
// ACPI first, then PROM -- and PROM ONLY when ACPI did not produce a complete
// image with FWSEC and the policy asked for a PROM mode. An ACPI success
// therefore costs zero BAR0 accesses.
//
// Two buffers of `capacity` bytes each, so that a failed second attempt
// cannot destroy a better first one: each attempt writes the buffer that does
// not hold the current best. They must not overlap.
//
// Returns the selected attempt's verdict, or the last attempt's when nothing
// was selectable. out->image is non-null only when some attempt completed at
// least one image.
//
static inline NVVbiosAcquireVerdict nvVbiosAcquire(const NVVbiosAcquireIo *io,
                                                   const NVVbiosAcquirePolicy *policy,
                                                   unsigned char *bufA,
                                                   unsigned char *bufB,
                                                   NVU32 capacity,
                                                   NVVbiosAcquireOutcome *out)
{
    if (!out) {
        return NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    }
    if ((bufA && nvFwsecFrtsAliases(out, sizeof(*out), bufA, capacity)) ||
        (bufB && nvFwsecFrtsAliases(out, sizeof(*out), bufB, capacity)) ||
        (io && (nvFwsecFrtsAliases(out, sizeof(*out), io, sizeof(*io)) ||
                nvFwsecFrtsAliases(bufA, capacity, io, sizeof(*io)) ||
                nvFwsecFrtsAliases(bufB, capacity, io, sizeof(*io)))) ||
        (policy && (nvFwsecFrtsAliases(out, sizeof(*out), policy, sizeof(*policy)) ||
                    nvFwsecFrtsAliases(bufA, capacity, policy, sizeof(*policy)) ||
                    nvFwsecFrtsAliases(bufB, capacity, policy, sizeof(*policy))))) {
        return NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    }
    for (NVU32 i = 0; i < NV_VBIOS_ACQUIRE_MAX_ATTEMPTS; ++i) {
        nvVbiosAcquireResultClear(&out->attempts[i]);
    }
    out->attemptCount = 0;
    out->selected     = NV_VBIOS_NONE;
    out->image        = nullptr;
    out->imageBytes   = 0;

    if (!io || !policy || !bufA || !bufB || capacity == 0 ||
        nvFwsecFrtsAliases(bufA, capacity, bufB, capacity)) {
        return NV_VBIOS_ACQ_ERR_BAD_ARGUMENT;
    }

    const unsigned char *selectedBuf = nullptr;
    NVVbiosAcquireVerdict lastVerdict = NV_VBIOS_ACQ_ERR_SOURCE_DISABLED;

    if (policy->tryAcpiRom && io->acpiRom) {
        NVVbiosAcquireResult *r = &out->attempts[out->attemptCount];
        lastVerdict = nvVbiosAcquireFromAcpiRom(io, policy, bufA, capacity, r);
        if (nvVbiosAcquireRank(r) > 0) {
            out->selected = out->attemptCount;
            selectedBuf = bufA;
        }
        out->attemptCount++;
    }

    bool acpiSucceeded = (out->selected != NV_VBIOS_NONE &&
                          out->attempts[out->selected].verdict == NV_VBIOS_ACQ_OK);
    bool promWanted = (policy->promMode == NV_VBIOS_PROM_MODE_READ_ONLY ||
                       policy->promMode == NV_VBIOS_PROM_MODE_SHADOW_GATE);
    if (!acpiSucceeded && promWanted && io->read32) {
        unsigned char *target = (selectedBuf == bufA) ? bufB : bufA;
        NVVbiosAcquireResult *r = &out->attempts[out->attemptCount];
        lastVerdict = nvVbiosAcquireFromProm(io, policy, target, capacity, r);
        if (nvVbiosAcquireRank(r) > 0 &&
            (out->selected == NV_VBIOS_NONE ||
             nvVbiosAcquireBetter(r, &out->attempts[out->selected]))) {
            out->selected = out->attemptCount;
            selectedBuf = target;
        }
        out->attemptCount++;
    }

    if (out->selected == NV_VBIOS_NONE) {
        return lastVerdict;
    }
    out->image      = selectedBuf;
    out->imageBytes = out->attempts[out->selected].imageBytes;
    return out->attempts[out->selected].verdict;
}

#endif /* NVVbiosAcquire_hpp */
