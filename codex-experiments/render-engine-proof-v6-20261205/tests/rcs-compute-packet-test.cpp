// Host-side validation of bounded TGL GPGPU state and command construction.
// Passing does not mean the laptop's RCS has executed this stream.
#include <cstdio>
#include <cstring>
#include "IntelGtRcsCompute.hpp"

static unsigned checks;
static unsigned failures;

static void check32(const char *name, IGU32 got, IGU32 want)
{
    ++checks;
    if (got != want) {
        ++failures;
        std::printf("FAIL %s: got 0x%08X want 0x%08X\n",
                    name, (unsigned)got, (unsigned)want);
    }
}

static void check(const char *name, bool ok)
{
    ++checks;
    if (!ok) {
        ++failures;
        std::printf("FAIL %s\n", name);
    }
}

static IGU32 findWord(const IGU32 *words, IGU32 count, IGU32 value)
{
    for (IGU32 i = 0u; i < count; ++i) if (words[i] == value) return i;
    return 0xFFFFFFFFu;
}

int main()
{
    IGU32 surfaces[IG_GTRC_SURFACE_STATE_DWORDS] = {};
    IGU32 dynamic[IG_GTRC_DYNAMIC_STATE_DWORDS] = {};
    IGU32 indirect[IG_GTRC_INDIRECT_DATA_DWORDS] = {};
    IGU32 batch[IG_GTRC_BATCH_MAX_DWORDS] = {};
    IGU32 batchWords = 0u;

    check("RCS compute allocations fit existing 128 KiB pool",
          igGtRcsComputeLayoutFits(128u * 1024u));
    check32("TGL kernel is 576 bytes", IG_TGL_SQUARE_KERNEL_BYTES, 576u);
    check("TGL kernel binary has a nonzero first instruction", IG_TGL_SQUARE_KERNEL[0] != 0u);
    check("surface state composes", igGtRcsComputeWriteSurfaceState(surfaces, 60u));
    check32("input surface points into private PPGTT", surfaces[24], IG_GTRC_INPUT_VA);
    check32("output surface points into private PPGTT", surfaces[40], IG_GTRC_OUTPUT_VA);
    check("short surface span refuses", !igGtRcsComputeWriteSurfaceState(surfaces, 59u));
    check("dynamic state composes",
          igGtRcsComputeWriteDynamicState(dynamic, IG_GTRC_DYNAMIC_STATE_DWORDS));
    check32("square descriptor starts at the instruction base", dynamic[0], 0u);
    check32("probe descriptor reaches its separate kernel", dynamic[8], IG_GTRC_EU_PROBE_KERNEL_OFFSET);
    check32("probe descriptor requests one hardware thread", dynamic[14], 1u);
    const IGU32 bindingTableDword = (dynamic[4] & 0xFFE0u) / sizeof(IGU32);
    check32("descriptor selects binding table at byte 0xC0", bindingTableDword, 48u);
    check32("probe uses the same binding table", dynamic[12], dynamic[4]);
    check32("BTI 0 resolves to the input surface", surfaces[bindingTableDword], 0x40u);
    check32("BTI 1 resolves to the output surface", surfaces[bindingTableDword + 1u], 0x80u);
    check32("output surface reserved tail is zero", surfaces[46] | surfaces[47], 0u);
    check("indirect launch data composes", igGtRcsComputeWriteIndirectData(indirect, 120u));
    check32("first packed launch parameter", indirect[24], 0x00010000u);
    check32("second packed launch parameter", indirect[25], 0x00030002u);
    check32("first IGT-prescribed gap remains zero", indirect[40], 0u);
    check("short indirect span refuses", !igGtRcsComputeWriteIndirectData(indirect, 119u));

    const IGU32 fenceGgtt = 0x12340000u;
    IGU32 ringMarker[4] = {};
    igGtRcsWriteCheckpoint(ringMarker, fenceGgtt + IG_GTRC_RING_MARKER_OFFSET,
                           0xA17E0001u, true);
    check32("ring checkpoint selects GGTT", ringMarker[0], 0x10400002u);
    check32("ring checkpoint targets the separate slot", ringMarker[1], fenceGgtt + 8u);
    check32("ring checkpoint sequence", ringMarker[3], 0xA17E0001u);
    check("GPGPU batch composes", igGtRcsComputeWriteBatch(batch, IG_GTRC_BATCH_MAX_DWORDS,
                                                         0xA17E0001u, fenceGgtt, &batchWords));
    check32("batch has bounded size", batchWords, 168u);
    check32("batch checkpoint selects PPGTT", batch[0], 0x10000002u);
    check32("batch checkpoint targets the separate slot", batch[1], IG_GTRC_FENCE_VA + 16u);
    check32("batch checkpoint sequence", batch[3], 0xA17E0001u);
    check32("pipeline flush precedes masked GPGPU select", batch[7u], 0x7A000004u);
    check32("cache invalidate precedes masked GPGPU select", batch[13u], 0x7A000004u);
    check32("Tiger Lake mask and GPGPU selection", batch[19u], 0x69041312u);
    const IGU32 probe = findWord(batch, batchWords, 0x7105000Du);
    check("batch contains the probe walker", probe < batchWords - 21u);
    if (probe >= batchWords - 21u) return 1;
    check32("probe selects descriptor 1", batch[probe + 1u], 1u);
    check32("probe consumes no indirect arguments", batch[probe + 2u], 0u);
    check32("probe shares the output page with an independent CS store",
            batch[probe - 3u], IG_GTRC_OUTPUT_VA + IG_GTRC_CS_PROBE_OUTPUT_OFFSET);
    const IGU32 walker = probe + 21u;
    check32("batch contains the square walker", batch[walker], 0x7105000Du);
    check32("square selects descriptor 0", batch[walker + 1u], 0u);
    check32("square fetches its indirect arguments", batch[walker + 2u], 0xC80u);
    check32("walker uses private indirect data base offset", batch[walker + 3u], 0u);
    check32("state base uses private surface-state VA",
            batch[57u], IG_GTRC_SURFACE_STATE_VA | 1u);
    check32("Gen12 state base is a 22-dword command", batch[53u], 0x61010014u);
    check32("indirect base high dword has no address bits set", batch[62u], 0u);
    check32("instruction base points directly at the kernel page", batch[63u],
            IG_GTRC_KERNEL_VA | 0x41u);
    check32("post-walker marker uses private PPGTT", batch[walker + 15u], 0x10000002u);
    check32("post-walker marker targets the separate slot", batch[walker + 16u],
            IG_GTRC_FENCE_VA + 24u);
    const IGU32 flush = batchWords - 11u;
    check32("diagnostic store uses PIPE_CONTROL", batch[flush], 0x7A000004u);
    check32("diagnostic store selects GGTT and post-sync store", batch[flush + 1u], 0x01104080u);
    check32("diagnostic store targets a separate GGTT slot", batch[flush + 2u], fenceGgtt + 32u);
    check32("diagnostic store sequence", batch[flush + 4u], 0xA17E0001u);
    check32("completion breadcrumb uses the proven PPGTT store", batch[flush + 6u], 0x10000002u);
    check32("completion breadcrumb targets the original fence slot", batch[flush + 7u], IG_GTRC_FENCE_VA);
    check32("completion breadcrumb sequence", batch[flush + 9u], 0xA17E0001u);
    check32("batch terminates", batch[batchWords - 1u], 0x05000000u);
    check("zero sequence refuses",
          !igGtRcsComputeWriteBatch(batch, IG_GTRC_BATCH_MAX_DWORDS, 0u, fenceGgtt, &batchWords));
    check("unaligned GGTT fence refuses",
          !igGtRcsComputeWriteBatch(batch, IG_GTRC_BATCH_MAX_DWORDS, 1u, fenceGgtt + 4u, &batchWords));

    std::printf("RCS compute packet checks: %u checks, %u failures\n", checks, failures);
    return failures == 0u ? 0 : 1;
}
