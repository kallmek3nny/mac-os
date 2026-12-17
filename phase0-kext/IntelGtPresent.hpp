// SPDX-License-Identifier: MIT
// IntelGtPresent.hpp -- a GPU present path for the inherited scanout.
//
// WHAT THIS ADDS
// --------------
// Stage 4 (iggt-bringup=4) can already make BCS0 fill a rectangle of the panel
// (selector 6) and upload BGRA pixels to it (selector 7). The upload is the
// only way pixels reach the screen and it is not a present path: every 4 KiB
// of pixels is copied into a staging page and submitted as its own batch, so a
// 1920x1080 frame is 2032 synchronous submissions.
//
// This header is the arithmetic for the two operations a 2D accelerator is
// actually used for:
//
//   SCROLL   copy one rectangle of the scanout to another place on the same
//            scanout. One batch, no pixel crosses the user/kernel boundary.
//
//   FLUSH    copy a rectangle of a driver-owned SHADOW BACK BUFFER to the same
//            rectangle of the scanout. The back buffer has the scanout's exact
//            geometry, is mapped into the client (IOConnectMapMemory64), and is
//            drawn with ordinary CPU stores; the GPU moves the damaged
//            rectangle to the panel in one batch. A full 1920x1080 flush is
//            ONE submission instead of 2032.
//
// Like every sibling in this directory it is dependency-free: no IOKit, no
// allocation, no MMIO. IntelGtPresent.cpp is the IOKit shell and
// tests/test_intel_gt_present.cpp executes every function here on the host.
//
// WHAT IS SOURCE-BACKED AND WHAT IS NOT
// -------------------------------------
// The packet is XY_SRC_COPY_BLT, composed by igGtbWriteCopyBlit() in
// IntelGtBlt.hpp, whose opcode, write-enable, depth and ROP constants are cited
// there against reference/i915/intel_gpu_commands.h (:270-:280). Linux v6.12
// still emits this packet on Gen8+ engines whenever it cannot use the fast
// copy (gt/intel_migrate.c emit_copy(), the `else if (ver >= 8)` arm), so the
// packet is valid on Tiger Lake BCS0.
//
// UNWITNESSED, and stated here rather than hidden: SCROLL names the SAME
// surface as source and destination and lets the two rectangles overlap. The
// basis is Intel's published BLT documentation for XY_SRC_COPY_BLT ("the source
// and destination operands may overlap ... the BLT Engine takes care of all
// situations"), which the classic 2D drivers relied on for scrolling. Nothing
// in reference/i915/ exercises an overlapping copy and this project has never
// run one. The first hardware scroll is therefore an experiment; tools/
// iggt-blit.cpp's --scanout-scroll prints that. A NON-overlapping scroll and
// every FLUSH (two distinct surfaces) do not depend on it.
//
// Coordinates, not rebased addresses. igGtScanoutFillRect32() addresses a
// rectangle by adding its byte offset to the surface base and blitting at
// (0,0). That is right for a fill. An overlapping copy needs the engine to see
// ONE base and two coordinate pairs, because that is the only shape for which
// the overlap rule above is documented; two different rebased addresses that
// happen to alias are not that shape. Both operations here therefore pass the
// page-aligned surface base and real (x, y).
#ifndef IntelGtPresent_hpp
#define IntelGtPresent_hpp

#include "IntelGtScanoutMap.hpp"
#include "IntelGtBlt.hpp"

// ---------------------------------------------------------------------------
// 1. The back-buffer window in the private PPGTT.
//
// POLICY. pd[0] holds the pool, guard and persistent arena; pd[1..32] is the
// borrowed scanout window (IntelGtScanoutMap.hpp). The back buffer takes the
// next 32 page directories' worth, pd[33..64], so it can never share a page
// table with either and its GPU base is a constant no caller chooses.
// ---------------------------------------------------------------------------
#define IG_GTPR_PAGE_BYTES_POLICY_4096                4096u
#define IG_GTPR_FIRST_PD_INDEX_POLICY_33                33u
#define IG_GTPR_MAX_PTS_POLICY_32                       32u
#define IG_GTPR_MAX_PAGES_POLICY_16384               16384u
#define IG_GTPR_GPU_BASE_0x4200000              0x04200000u
#define IG_GTPR_WINDOW_BYTES_0x4000000          0x04000000u
#define IG_GTPR_BYTES_PER_PIXEL_4                        4u
// The fixed batch image, identical in size and tail layout to gtEncodeCopy32():
// ten packet dwords, a four-dword flushing fence, MI_BATCH_BUFFER_END, MI_NOOP.
#define IG_GTPR_BATCH_DWORDS_POLICY_16                  16u
// XY_SRC_COPY_BLT coordinates are 16-bit SIGNED fields. IntelGtBlt.hpp bounds
// them at 65535; a rectangle edge above 32767 would be read as negative, so
// this layer refuses it before the encoder ever sees it.
#define IG_GTPR_MAX_COORD_POLICY_32767               32767u

static_assert(IG_GTPR_FIRST_PD_INDEX_POLICY_33 ==
                  IG_GTSCAN_FIRST_PD_INDEX_POLICY_1 + IG_GTSCAN_MAX_PTS_POLICY_32,
              "the back-buffer window starts where the scanout window ends");
static_assert(IG_GTPR_GPU_BASE_0x4200000 ==
                  IG_GTPR_FIRST_PD_INDEX_POLICY_33 *
                  IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512 * IG_GTPR_PAGE_BYTES_POLICY_4096,
              "the GPU base is the first address pd[33] translates");
static_assert(IG_GTPR_GPU_BASE_0x4200000 ==
                  IG_GTSCAN_GPU_BASE_0x200000 + IG_GTSCAN_WINDOW_BYTES_0x4000000,
              "the two windows are adjacent and disjoint");
static_assert(IG_GTPR_MAX_PAGES_POLICY_16384 ==
                  IG_GTPR_MAX_PTS_POLICY_32 * IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512,
              "page ceiling is what the window's page tables can name");
static_assert(IG_GTPR_WINDOW_BYTES_0x4000000 ==
                  IG_GTPR_MAX_PAGES_POLICY_16384 * IG_GTPR_PAGE_BYTES_POLICY_4096,
              "window bytes follow from the page ceiling");
static_assert(IG_GTPR_FIRST_PD_INDEX_POLICY_33 + IG_GTPR_MAX_PTS_POLICY_32 <=
                  IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512,
              "the window fits in the one page directory the context owns");
static_assert(IG_GTPR_PAGE_BYTES_POLICY_4096 == IG_GTSCAN_PAGE_BYTES_POLICY_4096,
              "one page size");

// ---------------------------------------------------------------------------
// 2. Verdicts. Three families, three prefixes, because
// tools/check-registers.py groups verdict families BY PREFIX (handoff16 s.1).
// ---------------------------------------------------------------------------
#define IG_GTPR_PLAN_NOT_ATTEMPTED        0u
#define IG_GTPR_PLAN_OK                   1u
#define IG_GTPR_PLAN_NULL_OUT             2u
#define IG_GTPR_PLAN_BAD_FORMAT           3u
#define IG_GTPR_PLAN_BAD_PITCH            4u
#define IG_GTPR_PLAN_BAD_SIZE             5u
#define IG_GTPR_PLAN_TOO_LARGE            6u
#define IG_GTPR_PLAN_LIMIT                7u

#define IG_GTPR_MAP_NOT_ATTEMPTED         0u
#define IG_GTPR_MAP_OK                    1u
#define IG_GTPR_MAP_NULL_INPUT            2u
#define IG_GTPR_MAP_BAD_COUNT             3u
#define IG_GTPR_MAP_OUTPUT_TOO_SMALL      4u
#define IG_GTPR_MAP_BAD_SEGMENT           5u
#define IG_GTPR_MAP_BAD_ADDRESS           6u
#define IG_GTPR_MAP_PAGE_COUNT_MISMATCH   7u
#define IG_GTPR_MAP_BAD_PAT               8u
#define IG_GTPR_MAP_BAD_PLAN              9u
#define IG_GTPR_MAP_LIMIT                10u

#define IG_GTPR_OP_NOT_ATTEMPTED          0u
#define IG_GTPR_OP_OK                     1u
#define IG_GTPR_OP_NULL_INPUT             2u
#define IG_GTPR_OP_BAD_TARGET             3u  // scanout plan/geometry not usable
#define IG_GTPR_OP_BAD_BACK_PLAN          4u  // back-buffer plan not usable
#define IG_GTPR_OP_GEOMETRY_MISMATCH      5u  // back buffer is not the scanout's shape
#define IG_GTPR_OP_BAD_SIZE               6u  // empty or oversized rectangle
#define IG_GTPR_OP_OUTSIDE_PLANE          7u  // a rectangle leaves the visible plane
#define IG_GTPR_OP_NOTHING_TO_DO          8u  // scroll by (0, 0): no batch composed
#define IG_GTPR_OP_BAD_FENCE              9u
#define IG_GTPR_OP_ENCODER_REFUSED       10u
#define IG_GTPR_OP_LIMIT                 11u

static inline bool igGtPresentPlanSucceeded(IGU32 verdict)
{
    return verdict == IG_GTPR_PLAN_OK;
}

static inline bool igGtPresentMapSucceeded(IGU32 verdict)
{
    return verdict == IG_GTPR_MAP_OK;
}

// EQUALITY against OK, never "!= some error": NOTHING_TO_DO is not a failure
// and is not a composed batch either, and a negation would submit whatever the
// command page held before.
static inline bool igGtPresentOpComposed(IGU32 verdict)
{
    return verdict == IG_GTPR_OP_OK;
}

static inline const char *igGtPresentPlanVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTPR_PLAN_NOT_ATTEMPTED: return "not-attempted";
        case IG_GTPR_PLAN_OK:            return "ok";
        case IG_GTPR_PLAN_NULL_OUT:      return "null-out";
        case IG_GTPR_PLAN_BAD_FORMAT:    return "bad-format";
        case IG_GTPR_PLAN_BAD_PITCH:     return "bad-pitch";
        case IG_GTPR_PLAN_BAD_SIZE:      return "bad-size";
        case IG_GTPR_PLAN_TOO_LARGE:     return "too-large";
    }
    return "unknown";
}

static inline const char *igGtPresentMapVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTPR_MAP_NOT_ATTEMPTED:       return "not-attempted";
        case IG_GTPR_MAP_OK:                  return "ok";
        case IG_GTPR_MAP_NULL_INPUT:          return "null-input";
        case IG_GTPR_MAP_BAD_COUNT:           return "bad-count";
        case IG_GTPR_MAP_OUTPUT_TOO_SMALL:    return "output-too-small";
        case IG_GTPR_MAP_BAD_SEGMENT:         return "bad-segment";
        case IG_GTPR_MAP_BAD_ADDRESS:         return "bad-address";
        case IG_GTPR_MAP_PAGE_COUNT_MISMATCH: return "page-count-mismatch";
        case IG_GTPR_MAP_BAD_PAT:             return "bad-pat";
        case IG_GTPR_MAP_BAD_PLAN:            return "bad-plan";
    }
    return "unknown";
}

static inline const char *igGtPresentOpVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTPR_OP_NOT_ATTEMPTED:     return "not-attempted";
        case IG_GTPR_OP_OK:                return "ok";
        case IG_GTPR_OP_NULL_INPUT:        return "null-input";
        case IG_GTPR_OP_BAD_TARGET:        return "bad-target";
        case IG_GTPR_OP_BAD_BACK_PLAN:     return "bad-back-plan";
        case IG_GTPR_OP_GEOMETRY_MISMATCH: return "geometry-mismatch";
        case IG_GTPR_OP_BAD_SIZE:          return "bad-size";
        case IG_GTPR_OP_OUTSIDE_PLANE:     return "outside-plane";
        case IG_GTPR_OP_NOTHING_TO_DO:     return "nothing-to-do";
        case IG_GTPR_OP_BAD_FENCE:         return "bad-fence";
        case IG_GTPR_OP_ENCODER_REFUSED:   return "encoder-refused";
    }
    return "unknown";
}

// ---------------------------------------------------------------------------
// 3. The back-buffer plan.
// ---------------------------------------------------------------------------
struct IGGtPresentBackPlan {
    IGU32 firstPdIndex;  // always IG_GTPR_FIRST_PD_INDEX_POLICY_33
    IGU32 ptCount;       // page tables, one per 512 pages
    IGU32 pageCount;     // 4 KiB pages of owned system memory
    IGU32 gpuBase;       // always IG_GTPR_GPU_BASE_0x4200000
    IGU32 mappedBytes;   // pageCount * 4096; what the client maps
    IGU32 usedBytes;     // (height - 1) * strideBytes + width * 4
    IGU32 width;
    IGU32 height;
    IGU32 strideBytes;
};

// The back buffer copies the scanout's width, height and stride so that a
// flush is a 1:1 blit and the client's drawing code uses one pitch. Only the
// visible plane geometry is taken from the scanout; nothing here reads it.
// The caller's output is untouched on every refusal.
static inline IGU32 igGtPresentPlanBackbuffer(IGU32 width,
                                              IGU32 height,
                                              IGU32 strideBytes,
                                              IGU32 bytesPerPixel,
                                              IGGtPresentBackPlan *out)
{
    if (out == 0) return IG_GTPR_PLAN_NULL_OUT;
    if (bytesPerPixel != IG_GTPR_BYTES_PER_PIXEL_4) return IG_GTPR_PLAN_BAD_FORMAT;
    if (width == 0u || height == 0u ||
        width > IG_GTSCAN_FILL_MAX_EXTENT_16384 ||
        height > IG_GTSCAN_FILL_MAX_EXTENT_16384)
        return IG_GTPR_PLAN_BAD_SIZE;
    if (strideBytes == 0u || strideBytes > IG_GTSCAN_FILL_MAX_PITCH_32767 ||
        (strideBytes & 3u) != 0u ||
        (IGU64)width * bytesPerPixel > strideBytes)
        return IG_GTPR_PLAN_BAD_PITCH;

    const IGU64 page = IG_GTPR_PAGE_BYTES_POLICY_4096;
    // Whole rows, so the last row's padding is owned memory too and a client
    // that clears height * stride bytes stays inside its mapping.
    const IGU64 rowBytes = (IGU64)height * strideBytes;
    const IGU64 pages = (rowBytes + page - 1ull) / page;
    if (pages == 0ull || pages > IG_GTPR_MAX_PAGES_POLICY_16384)
        return IG_GTPR_PLAN_TOO_LARGE;

    IGGtPresentBackPlan plan = {};
    plan.firstPdIndex = IG_GTPR_FIRST_PD_INDEX_POLICY_33;
    plan.pageCount = (IGU32)pages;
    plan.ptCount = (IGU32)((pages + IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512 - 1ull) /
                           IG_GTSCAN_PT_LEAVES_GEN8_PLUS_512);
    plan.gpuBase = IG_GTPR_GPU_BASE_0x4200000;
    plan.mappedBytes = (IGU32)(pages * page);
    plan.usedBytes = (IGU32)((IGU64)(height - 1u) * strideBytes +
                             (IGU64)width * bytesPerPixel);
    plan.width = width;
    plan.height = height;
    plan.strideBytes = strideBytes;
    *out = plan;
    return IG_GTPR_PLAN_OK;
}

// A plan this header would itself have produced. Every consumer below calls
// it, so a plan assembled by hand (or a zeroed one) is refused before any
// address is derived from it.
static inline bool igGtPresentBackPlanOk(const IGGtPresentBackPlan *plan)
{
    if (plan == 0) return false;
    IGGtPresentBackPlan again = {};
    if (igGtPresentPlanBackbuffer(plan->width, plan->height, plan->strideBytes,
                                  IG_GTPR_BYTES_PER_PIXEL_4, &again) != IG_GTPR_PLAN_OK)
        return false;
    return again.firstPdIndex == plan->firstPdIndex &&
           again.ptCount == plan->ptCount &&
           again.pageCount == plan->pageCount &&
           again.gpuBase == plan->gpuBase &&
           again.mappedBytes == plan->mappedBytes &&
           again.usedBytes == plan->usedBytes;
}

// ---------------------------------------------------------------------------
// 4. DMA segments -> pages -> private leaves and PD entries.
//
// igGtSurfaceFlattenSegments() (IntelGtSurface.hpp) does the same flattening
// for the 448-page arena and refuses anything larger, correctly for its
// subject. A full-screen back buffer is 2025 pages, so the window has its own
// flattener with its own ceiling rather than a loosened sibling.
// ---------------------------------------------------------------------------
struct IGGtPresentSegment {
    IGU64 address;  // device-visible (IOMMU) address of the segment
    IGU64 length;   // bytes
};

// Flatten page-aligned DMA segments into one device address per 4 KiB page,
// in order. Every segment is validated before the output changes.
static inline IGU32 igGtPresentFlattenSegments(const IGGtPresentSegment *segments,
                                               IGU32 segmentCount,
                                               IGU32 expectedPages,
                                               IGU64 *outPages,
                                               IGU32 outputCapacity)
{
    if (segments == 0 || outPages == 0) return IG_GTPR_MAP_NULL_INPUT;
    if (segmentCount == 0u || expectedPages == 0u ||
        expectedPages > IG_GTPR_MAX_PAGES_POLICY_16384 ||
        segmentCount > expectedPages)
        return IG_GTPR_MAP_BAD_COUNT;
    if (outputCapacity < expectedPages) return IG_GTPR_MAP_OUTPUT_TOO_SMALL;

    const IGU64 page = IG_GTPR_PAGE_BYTES_POLICY_4096;
    IGU64 totalPages = 0ull;
    for (IGU32 i = 0u; i < segmentCount; ++i) {
        const IGU64 address = segments[i].address;
        const IGU64 length = segments[i].length;
        if (length == 0ull || (address & (page - 1ull)) != 0ull ||
            (length & (page - 1ull)) != 0ull)
            return IG_GTPR_MAP_BAD_SEGMENT;
        const IGU64 pages = length / page;
        // A page naming device address 0 is refused: zero is what an unfilled
        // segment array holds, and a leaf built from it would point the GPU at
        // whatever the IOMMU maps there.
        const IGU64 last = address + (pages - 1ull) * page;
        if (address == 0ull || last < address ||
            !igGtPpgttPageAddressOk(address) || !igGtPpgttPageAddressOk(last))
            return IG_GTPR_MAP_BAD_ADDRESS;
        totalPages += pages;
        if (totalPages > expectedPages) return IG_GTPR_MAP_PAGE_COUNT_MISMATCH;
    }
    if (totalPages != expectedPages) return IG_GTPR_MAP_PAGE_COUNT_MISMATCH;

    IGU32 outIndex = 0u;
    for (IGU32 i = 0u; i < segmentCount; ++i) {
        const IGU64 pages = segments[i].length / page;
        for (IGU64 p = 0ull; p < pages; ++p)
            outPages[outIndex++] = segments[i].address + p * page;
    }
    return IG_GTPR_MAP_OK;
}

// Private-PPGTT leaves for the back buffer's pages. Leaf i lands at flat index
// i of the caller's contiguous page-table storage, the layout
// igGtScanoutBuildLeaves() uses for the borrowed window.
static inline IGU32 igGtPresentBuildLeaves(const IGU64 *pages,
                                           IGU32 pageCount,
                                           IGU32 patIndex,
                                           IGU64 *outLeaves,
                                           IGU32 outputCapacity)
{
    if (pages == 0 || outLeaves == 0) return IG_GTPR_MAP_NULL_INPUT;
    if (pageCount == 0u || pageCount > IG_GTPR_MAX_PAGES_POLICY_16384)
        return IG_GTPR_MAP_BAD_COUNT;
    if (outputCapacity < pageCount) return IG_GTPR_MAP_OUTPUT_TOO_SMALL;
    if (!igGtPpgttPatIndexOk(patIndex)) return IG_GTPR_MAP_BAD_PAT;
    for (IGU32 i = 0u; i < pageCount; ++i) {
        if (pages[i] == 0ull ||
            igGtPpgttLeafEntry(pages[i], patIndex) == IG_GTPG_ENTRY_INVALID)
            return IG_GTPR_MAP_BAD_ADDRESS;
    }
    for (IGU32 i = 0u; i < pageCount; ++i)
        outLeaves[i] = igGtPpgttLeafEntry(pages[i], patIndex);
    return IG_GTPR_MAP_OK;
}

// PD entries for plan->ptCount physically contiguous page tables starting at
// ptBusBase. outEntries[k] belongs in pd[plan->firstPdIndex + k].
static inline IGU32 igGtPresentBuildPdEntries(const IGGtPresentBackPlan *plan,
                                              IGU64 ptBusBase,
                                              IGU64 *outEntries,
                                              IGU32 outputCapacity)
{
    if (plan == 0 || outEntries == 0) return IG_GTPR_MAP_NULL_INPUT;
    if (!igGtPresentBackPlanOk(plan)) return IG_GTPR_MAP_BAD_PLAN;
    if (outputCapacity < plan->ptCount) return IG_GTPR_MAP_OUTPUT_TOO_SMALL;

    const IGU64 page = IG_GTPR_PAGE_BYTES_POLICY_4096;
    const IGU64 last = ptBusBase + (IGU64)(plan->ptCount - 1u) * page;
    if (ptBusBase == 0ull || last < ptBusBase ||
        !igGtPpgttPageAddressOk(ptBusBase) || !igGtPpgttPageAddressOk(last))
        return IG_GTPR_MAP_BAD_ADDRESS;
    for (IGU32 k = 0u; k < plan->ptCount; ++k)
        outEntries[k] = igGtPpgttTableEntry(ptBusBase + (IGU64)k * page);
    return IG_GTPR_MAP_OK;
}

// ---------------------------------------------------------------------------
// 5. The scanout as a blit target.
// ---------------------------------------------------------------------------
struct IGGtPresentTarget {
    IGGtScanoutPlan plan;   // the borrowed window, from igGtScanoutPlanMap()
    IGU32 width;            // igPresentWidth()
    IGU32 height;           // igPresentHeight()
    IGU32 strideBytes;      // igPresentBytesPerRow()
    IGU32 bytesPerPixel;    // igPresentBitsPerPixel() / 8
};

// Judged through igGtScanoutFillRect32(), the function every existing scanout
// fill is judged through, over the whole visible plane. One definition of "a
// usable borrowed scanout", not two that agree until one moves.
static inline bool igGtPresentTargetOk(const IGGtPresentTarget *target)
{
    if (target == 0) return false;
    if (target->width > IG_GTPR_MAX_COORD_POLICY_32767 ||
        target->height > IG_GTPR_MAX_COORD_POLICY_32767)
        return false;
    IGGtScanoutFill whole = {};
    return igGtScanoutFillRect32(&target->plan, target->width, target->height,
                                 target->strideBytes, target->bytesPerPixel,
                                 0u, 0u, target->width, target->height,
                                 &whole) == IG_GTSCAN_FILL_OK;
}

static inline bool igGtPresentRectInside(IGU32 x, IGU32 y, IGU32 width, IGU32 height,
                                         IGU32 planeWidth, IGU32 planeHeight)
{
    return (IGU64)x + width <= planeWidth && (IGU64)y + height <= planeHeight;
}

// The fence page lives in the driver's pool below both windows. Refuse a
// fence that is unaligned, zero-sequenced, or that could alias a surface.
static inline bool igGtPresentFenceOk(IGU32 fence, IGU32 sequence)
{
    return sequence != 0u &&
           (fence & (IG_GTPR_PAGE_BYTES_POLICY_4096 - 1u)) == 0u &&
           (IGU64)fence + IG_GTPR_PAGE_BYTES_POLICY_4096 <= IG_GTSCAN_GPU_BASE_0x200000;
}

// The shared tail: four-dword MI_FLUSH_DW with a post-sync dword store into
// the private PPGTT, MI_BATCH_BUFFER_END, MI_NOOP. Byte-identical to the tail
// gtEncodeCopy32() emits (IntelGtBlitter.hpp) -- tests/test_intel_gt_present.cpp
// compares the two dword for dword, so the literals cannot drift apart.
static inline void igGtPresentWriteTail(IGU32 *tail, IGU32 fence, IGU32 sequence)
{
    tail[0] = (0x26u << 23) | (1u << 14) | 2u;
    tail[1] = fence;
    tail[2] = 0u;
    tail[3] = sequence;
    tail[4] = (0x0Au << 23);
    tail[5] = 0u;
}

// Compose into a temporary and copy out only on success, so a refusal never
// leaves a partly written batch in command memory (rule 1 of IntelGtBlt.hpp).
static inline IGU32 igGtPresentComposeCopy(IGU32 *batch,
                                           IGU32 capacity,
                                           IGU64 dstBase, IGU32 dstPitch,
                                           IGU64 srcBase, IGU32 srcPitch,
                                           IGU32 dstX, IGU32 dstY,
                                           IGU32 srcX, IGU32 srcY,
                                           IGU32 width, IGU32 height,
                                           IGU32 fence, IGU32 sequence)
{
    if (batch == 0 || capacity < IG_GTPR_BATCH_DWORDS_POLICY_16)
        return IG_GTPR_OP_NULL_INPUT;
    if (!igGtPresentFenceOk(fence, sequence)) return IG_GTPR_OP_BAD_FENCE;

    IGU32 tmp[IG_GTPR_BATCH_DWORDS_POLICY_16] = {};
    IGU32 written = 0u;
    const IGU32 verdict = igGtbWriteCopyBlit(
        tmp, IG_GTB_XY_SRC_COPY_BLT_DWORDS_POLICY_10,
        dstBase, dstPitch, srcBase, srcPitch,
        dstX, dstY, dstX + width, dstY + height,
        srcX, srcY,
        IG_GTB_DEPTH_32_I915_0x03000000, &written);
    if (!igGtbBlitSucceeded(verdict) ||
        written != IG_GTB_XY_SRC_COPY_BLT_DWORDS_POLICY_10)
        return IG_GTPR_OP_ENCODER_REFUSED;
    igGtPresentWriteTail(tmp + IG_GTB_XY_SRC_COPY_BLT_DWORDS_POLICY_10, fence, sequence);
    for (IGU32 i = 0u; i < IG_GTPR_BATCH_DWORDS_POLICY_16; ++i) batch[i] = tmp[i];
    return IG_GTPR_OP_OK;
}

// ---------------------------------------------------------------------------
// 6. SCROLL: scanout rectangle -> scanout rectangle.
//
// Both rectangles must lie wholly inside the visible plane; nothing is
// clipped, for the reason igGtScanoutFillRect32() gives. A zero displacement
// composes nothing and says so with its own verdict.
// ---------------------------------------------------------------------------
static inline IGU32 igGtPresentEncodeScroll32(IGU32 *batch,
                                              IGU32 capacity,
                                              const IGGtPresentTarget *target,
                                              IGU32 srcX, IGU32 srcY,
                                              IGU32 dstX, IGU32 dstY,
                                              IGU32 width, IGU32 height,
                                              IGU32 fence, IGU32 sequence)
{
    if (batch == 0 || target == 0) return IG_GTPR_OP_NULL_INPUT;
    if (!igGtPresentTargetOk(target)) return IG_GTPR_OP_BAD_TARGET;
    if (width == 0u || height == 0u ||
        width > target->width || height > target->height)
        return IG_GTPR_OP_BAD_SIZE;
    if (!igGtPresentRectInside(srcX, srcY, width, height, target->width, target->height) ||
        !igGtPresentRectInside(dstX, dstY, width, height, target->width, target->height))
        return IG_GTPR_OP_OUTSIDE_PLANE;
    if (srcX == dstX && srcY == dstY) return IG_GTPR_OP_NOTHING_TO_DO;
    return igGtPresentComposeCopy(batch, capacity,
                                  target->plan.gpuBase, target->strideBytes,
                                  target->plan.gpuBase, target->strideBytes,
                                  dstX, dstY, srcX, srcY, width, height,
                                  fence, sequence);
}

// True when the two rectangles of a scroll share at least one pixel, i.e. when
// the operation depends on the UNWITNESSED overlap rule in the file header.
// The shell publishes this so the first hardware result can be attributed.
static inline bool igGtPresentScrollOverlaps(IGU32 srcX, IGU32 srcY,
                                             IGU32 dstX, IGU32 dstY,
                                             IGU32 width, IGU32 height)
{
    const IGU64 sx0 = srcX, sx1 = (IGU64)srcX + width;
    const IGU64 sy0 = srcY, sy1 = (IGU64)srcY + height;
    const IGU64 dx0 = dstX, dx1 = (IGU64)dstX + width;
    const IGU64 dy0 = dstY, dy1 = (IGU64)dstY + height;
    return sx0 < dx1 && dx0 < sx1 && sy0 < dy1 && dy0 < sy1;
}

// ---------------------------------------------------------------------------
// 7. FLUSH: back-buffer rectangle -> the same rectangle of the scanout.
//
// The back buffer must have the scanout's exact visible geometry. That is
// checked here, per call, rather than trusted from allocation time: the plane
// sample the target was built from can be replaced (validateScanoutMapping()
// latches the mapping unusable when it changes) and a flush composed against a
// stale shape would shear.
// ---------------------------------------------------------------------------
static inline IGU32 igGtPresentEncodeFlush32(IGU32 *batch,
                                             IGU32 capacity,
                                             const IGGtPresentBackPlan *back,
                                             const IGGtPresentTarget *target,
                                             IGU32 x, IGU32 y,
                                             IGU32 width, IGU32 height,
                                             IGU32 fence, IGU32 sequence)
{
    if (batch == 0 || back == 0 || target == 0) return IG_GTPR_OP_NULL_INPUT;
    if (!igGtPresentTargetOk(target)) return IG_GTPR_OP_BAD_TARGET;
    if (!igGtPresentBackPlanOk(back)) return IG_GTPR_OP_BAD_BACK_PLAN;
    if (back->width != target->width || back->height != target->height ||
        back->strideBytes != target->strideBytes)
        return IG_GTPR_OP_GEOMETRY_MISMATCH;
    if (width == 0u || height == 0u ||
        width > target->width || height > target->height)
        return IG_GTPR_OP_BAD_SIZE;
    if (!igGtPresentRectInside(x, y, width, height, target->width, target->height))
        return IG_GTPR_OP_OUTSIDE_PLANE;
    return igGtPresentComposeCopy(batch, capacity,
                                  target->plan.gpuBase, target->strideBytes,
                                  back->gpuBase, back->strideBytes,
                                  x, y, x, y, width, height,
                                  fence, sequence);
}

// Byte range of the back buffer a flush rectangle reads, for the CPU cache
// flush the shell performs before the GPU reads those bytes. Returns false and
// leaves the outputs untouched if the rectangle is not inside the plan.
static inline bool igGtPresentFlushByteRange(const IGGtPresentBackPlan *back,
                                             IGU32 x, IGU32 y,
                                             IGU32 width, IGU32 height,
                                             IGU32 *outOffset, IGU32 *outBytes)
{
    if (outOffset == 0 || outBytes == 0 || !igGtPresentBackPlanOk(back)) return false;
    if (width == 0u || height == 0u ||
        !igGtPresentRectInside(x, y, width, height, back->width, back->height))
        return false;
    const IGU64 offset = (IGU64)y * back->strideBytes +
                         (IGU64)x * IG_GTPR_BYTES_PER_PIXEL_4;
    const IGU64 bytes = (IGU64)(height - 1u) * back->strideBytes +
                        (IGU64)width * IG_GTPR_BYTES_PER_PIXEL_4;
    if (offset + bytes > back->usedBytes) return false;
    *outOffset = (IGU32)offset;
    *outBytes = (IGU32)bytes;
    return true;
}

#endif // IntelGtPresent_hpp
