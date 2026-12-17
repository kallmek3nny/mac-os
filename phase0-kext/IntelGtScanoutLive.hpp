// SPDX-License-Identifier: MIT
// Read-only checks for the plane and GGTT pages borrowed by the BCS0 backend.
// Matching observations do not lock the display owner or prevent later flips.
#ifndef IntelGtScanoutLive_hpp
#define IntelGtScanoutLive_hpp

#include "IntelFbPresent.hpp"
#include "IntelGtScanoutMap.hpp"

#define IG_GTSL_FIELDS 7u
#define IG_GTSL_CTL 0u
#define IG_GTSL_STRIDE 1u
#define IG_GTSL_SIZE 2u
#define IG_GTSL_SURFACE 3u
#define IG_GTSL_OFFSET 4u
#define IG_GTSL_LIVE 5u
#define IG_GTSL_POSITION 6u
// skl_universal_plane_regs.h:71, PLANE_CTL_ORDER_RGBX. The upload ABI is BGRA8.
#define IG_GTSL_CTL_ORDER_RGBX_I915_BIT20 (1u << 20)

#define IG_GTSL_NOT_ATTEMPTED 0u
#define IG_GTSL_OK 1u
#define IG_GTSL_BAD_STATE 2u
#define IG_GTSL_UNAVAILABLE 3u
#define IG_GTSL_UNSTABLE 4u
#define IG_GTSL_OFFSET_UNSUPPORTED 5u
#define IG_GTSL_ENCRYPTED 6u
#define IG_GTSL_FLIP_PENDING 7u
#define IG_GTSL_NOT_INHERITABLE 8u
#define IG_GTSL_PLANE_CHANGED 9u
#define IG_GTSL_PAGES_CHANGED 10u
#define IG_GTSL_TABLE_CHANGED 11u

struct IGGtScanoutPlaneSample {
    IGU32 words[IG_GTSL_FIELDS];
};

static inline IGU32 igGtScanoutPlaneField(IGU32 index)
{
    switch (index) {
    case IG_GTSL_CTL: return IG_PLANE_CTL;
    case IG_GTSL_STRIDE: return IG_PLANE_STRIDE;
    case IG_GTSL_SIZE: return IG_PLANE_SIZE;
    case IG_GTSL_SURFACE: return IG_PLANE_SURF;
    case IG_GTSL_OFFSET: return IG_PLANE_OFFSET;
    case IG_GTSL_LIVE: return IG_PLANE_SURFLIVE;
    case IG_GTSL_POSITION: return IG_PLANE_POS;
    default: return IG_MMIO_INVALID;
    }
}

static inline bool igGtScanoutPlaneEqual(const IGGtScanoutPlaneSample &a,
                                        const IGGtScanoutPlaneSample &b)
{
    for (IGU32 i=0; i<IG_GTSL_FIELDS; ++i)
        if (a.words[i]!=b.words[i]) return false;
    return true;
}

static inline IGU32 igGtScanoutPlaneVerdict(const IGGtScanoutPlaneSample *a,
                                           const IGGtScanoutPlaneSample *b,
                                           IGU64 aperture)
{
    if (!a || !b || !aperture) return IG_GTSL_BAD_STATE;
    for (IGU32 i=0; i<IG_GTSL_FIELDS; ++i)
        if (a->words[i]==IG_MMIO_INVALID || b->words[i]==IG_MMIO_INVALID)
            return IG_GTSL_UNAVAILABLE;
    if (!igGtScanoutPlaneEqual(*a,*b)) return IG_GTSL_UNSTABLE;
    // PLANE_OFFSET is an X/Y source offset, not a second surface base
    // (skl_universal_plane_regs.h:173-183). Current geometry starts at (0,0).
    if (a->words[IG_GTSL_OFFSET]) return IG_GTSL_OFFSET_UNSUPPORTED;
    if (a->words[IG_GTSL_SURFACE]&IG_FB_SURF_DECRYPT) return IG_GTSL_ENCRYPTED;
    if ((a->words[IG_GTSL_SURFACE]&IG_FB_SURF_ADDR_MASK)!=
        (a->words[IG_GTSL_LIVE]&IG_FB_SURF_ADDR_MASK)) return IG_GTSL_FLIP_PENDING;
    return igPresentVerdict(a->words[IG_GTSL_CTL],a->words[IG_GTSL_STRIDE],
        a->words[IG_GTSL_SIZE],a->words[IG_GTSL_SURFACE],aperture)==IG_PRESENT_OK
        ? IG_GTSL_OK : IG_GTSL_NOT_INHERITABLE;
}

static inline bool igGtScanoutBgra8(IGU32 control)
{
    return igFbFormat(control)==IG_FB_FORMAT_XRGB_8888 &&
        !(control&IG_GTSL_CTL_ORDER_RGBX_I915_BIT20);
}

struct IGGtScanoutPixelSample {
    IGU32 matching;
    IGU64 borderHash;
};

// The input starts one pixel and one row above the tested rectangle. Count
// exact displayed RGB matches and hash the one-pixel border independently.
// The X/alpha byte is immaterial for the inherited XRGB8888 plane.
static inline bool igGtScanoutSamplePixels(const volatile IGU32 *pixels, IGU64 availableWords,
                                           IGU32 pitchWords, IGU32 width, IGU32 height,
                                           IGU32 expected, IGGtScanoutPixelSample *out)
{
    if (!pixels || !out || !width || !height || width>128u || height>128u ||
        pitchWords<width+2u ||
        (IGU64)(height+1u)*pitchWords+width+2u>availableWords) return false;
    constexpr IGU32 rgb=0x00ffffffu;
    IGGtScanoutPixelSample sample={0u,14695981039346656037ull};
    for (IGU32 y=0; y<height+2u; ++y) {
        for (IGU32 x=0; x<width+2u; ++x) {
            const IGU32 value=pixels[(IGU64)y*pitchWords+x] & rgb;
            if (y==0 || y==height+1u || x==0 || x==width+1u)
                sample.borderHash=(sample.borderHash^value)*1099511628211ull;
            else if (value==(expected & rgb)) ++sample.matching;
        }
    }
    *out=sample;
    return true;
}

static inline bool igGtScanoutPageMatches(IGU64 ggttPte, IGU64 privateLeaf, IGU32 pat)
{
    IGU64 address=0;
    return igGtScanoutPteSucceeded(igGtScanoutGgttPage(ggttPte,&address)) &&
        igGtPpgttPatIndexOk(pat) && privateLeaf==igGtPpgttLeafEntry(address,pat);
}

static inline const char *igGtScanoutLiveVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTSL_NOT_ATTEMPTED: return "not-attempted";
    case IG_GTSL_OK: return "observed-current";
    case IG_GTSL_BAD_STATE: return "scanout-owner-unavailable";
    case IG_GTSL_UNAVAILABLE: return "plane-read-unavailable";
    case IG_GTSL_UNSTABLE: return "plane-samples-differ";
    case IG_GTSL_OFFSET_UNSUPPORTED: return "nonzero-plane-source-offset";
    case IG_GTSL_ENCRYPTED: return "encrypted-plane";
    case IG_GTSL_FLIP_PENDING: return "programmed-surface-not-live";
    case IG_GTSL_NOT_INHERITABLE: return "plane-layout-not-inheritable";
    case IG_GTSL_PLANE_CHANGED: return "borrowed-plane-changed";
    case IG_GTSL_PAGES_CHANGED: return "borrowed-pages-changed";
    case IG_GTSL_TABLE_CHANGED: return "private-page-table-changed";
    default: return "unknown-scanout-live-verdict";
    }
}

#endif // IntelGtScanoutLive_hpp
