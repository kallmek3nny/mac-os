// SPDX-License-Identifier: MIT
#ifndef IntelGtRcsTriangleImage_hpp
#define IntelGtRcsTriangleImage_hpp

#include "IntelGtRcsTriangleBatch.hpp"

// Tiger Lake 12p1 binaries assembled from the sibling .asm files with IGA.
// Keep the instruction page private. No command or shader bytes enter via ABI.
static const IGU32 IG_GTRT_VS[] = {
    0x80030061u, 0x70050220u, 0x00460105u, 0x00000000u,
    0x80030061u, 0x71054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x72054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x73054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x74054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x75050220u, 0x00460205u, 0x00000000u,
    0x80030061u, 0x76050220u, 0x00460305u, 0x00000000u,
    0x80030061u, 0x77054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x78054220u, 0x00000000u, 0x3F800000u,
    0x00030131u, 0x00000004u, 0x600E704Cu, 0x02000000u,
};
static const IGU32 IG_GTRT_PS[] = {
    0x80030061u, 0x7C054220u, 0x00000000u, 0x3F800000u,
    0x80030061u, 0x7D054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x7E054220u, 0x00000000u, 0x00000000u,
    0x80030061u, 0x7F054220u, 0x00000000u, 0x3F800000u,
    0x00030132u, 0x00000004u, 0x58007C24u, 0x00C40000u,
};

// Copy packed state records to their hardware byte offsets.
template <typename T, unsigned N>
static inline void igGtRcsTriangleCopyRecord(unsigned char *page, IGU32 offset,
                                              const T (&record)[N])
{
    const auto *bytes = reinterpret_cast<const unsigned char *>(record);
    for (IGU32 i = 0; i < sizeof(record); ++i) page[offset + i] = bytes[i];
}

// The CPU pool is mapped at matching private PPGTT offsets by the caller.
// All requests are validated before the first store. The ring, context and
// page tables are outside the pages this composer owns.
static inline bool igGtRcsTriangleWriteImage(IGU32 *pool, IGU32 poolBytes,
                                             IgGtRcsTriangleMode mode,
                                             IGU32 sequence, IGU32 l3Allocation)
{
    static_assert(IG_GTRT_VS_OFFSET + sizeof(IG_GTRT_VS) <= IG_GTRT_PS_OFFSET &&
                  IG_GTRT_PS_OFFSET + sizeof(IG_GTRT_PS) <= IG_GTRT_TARGET_PAGE_BYTES,
                  "shader ranges must fit and be disjoint");
    static_assert(IG_GTRT_SF_CLIP_VIEWPORT_OFFSET + 64u <= IG_GTRT_CC_VIEWPORT_OFFSET &&
                  IG_GTRT_CC_VIEWPORT_OFFSET + 8u <= IG_GTRT_BLEND_OFFSET &&
                  IG_GTRT_BLEND_OFFSET + 12u <= IG_GTRT_COLOR_CALC_OFFSET &&
                  IG_GTRT_COLOR_CALC_OFFSET + 24u <= IG_GTRT_CPS_OFFSET &&
                  IG_GTRT_CPS_OFFSET + 32u <= IG_GTRT_TARGET_PAGE_BYTES,
                  "dynamic state ranges must fit and be disjoint");
    if (!pool || poolBytes < IG_GTRT_KERNEL_VA + IG_GTRT_TARGET_PAGE_BYTES)
        return false;

    IgGtRcsTriangleBatch batch;
    IgGtRcsTriangleState state;
    if (!igGtRcsTriangleComposeBatch(&batch, mode, sequence, l3Allocation) ||
        !igGtRcsTriangleComposeState(&state, IG_GTRT_TARGET_VA, IG_GTRT_VERTEX_VA))
        return false;

    const IGU32 ownedPages[] = {IG_GTRT_VERTEX_VA, IG_GTRT_FENCE_VA, IG_GTRT_BATCH_VA,
                               IG_GTRT_SURFACE_VA, IG_GTRT_DYNAMIC_VA, IG_GTRT_KERNEL_VA};
    for (IGU32 page : ownedPages) {
        for (IGU32 i = 0; i < IG_GTRT_TARGET_DWORDS; ++i)
            pool[page / sizeof(IGU32) + i] = 0u;
    }
    igGtRcsTriangleInitTarget(pool + IG_GTRT_TARGET_VA / sizeof(IGU32), IG_GTRT_TARGET_DWORDS);

    auto *bytes = reinterpret_cast<unsigned char *>(pool);
    igGtRcsTriangleCopyRecord(bytes, IG_GTRT_VERTEX_VA, IG_GTRT_VERTICES);
    for (IGU32 i = 0; i < batch.count; ++i)
        pool[IG_GTRT_BATCH_VA / sizeof(IGU32) + i] = batch.words[i];
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTRT_RENDER_SURFACE_OFFSET,
                              state.renderSurface);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_SURFACE_VA, IG_GTRT_BINDING_TABLE_OFFSET,
                              state.bindingTable);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTRT_SF_CLIP_VIEWPORT_OFFSET,
                              state.sfClipViewport);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTRT_CC_VIEWPORT_OFFSET,
                              state.ccViewport);
    // BLEND_STATE and one entry. Clamp to RT format, all color writes on.
    const IGU32 blend[] = {0u, 0u, (2u << 2) | (1u << 1) | 1u};
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_DYNAMIC_VA, IG_GTRT_BLEND_OFFSET, blend);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTRT_VS_OFFSET, IG_GTRT_VS);
    igGtRcsTriangleCopyRecord(bytes + IG_GTRT_KERNEL_VA, IG_GTRT_PS_OFFSET, IG_GTRT_PS);
    return true;
}

#endif // IntelGtRcsTriangleImage_hpp
