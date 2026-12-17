// Bounded Tiger Lake RCS GPGPU square-kernel packet construction.
//
// This file composes private-PPGTT state for one IGT tgllp square dispatch.
// It does not claim RCS ownership, submit the ring, or prove hardware execution.
#ifndef IntelGtRcsCompute_hpp
#define IntelGtRcsCompute_hpp

#include "IntelGtTglSquareKernel.hpp"
#include "IntelGtCmd.hpp"

#define IG_GTRC_PAGE_BYTES             0x1000u
#define IG_GTRC_RING_VA                0x10000u
#define IG_GTRC_INPUT_VA               0x11000u
#define IG_GTRC_OUTPUT_VA              0x12000u
#define IG_GTRC_FENCE_VA               0x13000u
#define IG_GTRC_BATCH_VA               0x18000u
#define IG_GTRC_SURFACE_STATE_VA       0x19000u
#define IG_GTRC_DYNAMIC_STATE_VA       0x1A000u
#define IG_GTRC_INDIRECT_OBJECT_VA     0x1B000u
#define IG_GTRC_KERNEL_VA              0x1C000u
#define IG_GTRC_SURFACE_STATE_DWORDS   60u
#define IG_GTRC_DYNAMIC_STATE_DWORDS  16u
#define IG_GTRC_INDIRECT_DATA_DWORDS  120u
#define IG_GTRC_BATCH_MAX_DWORDS      192u
#define IG_GTRC_INPUT_FLOATS           64u
static const IGU32 IG_GTRC_EU_PROBE_KERNEL_OFFSET = 1024u;
static const IGU32 IG_GTRC_EU_PROBE_OUTPUT_OFFSET = 1024u;
static const IGU32 IG_GTRC_CS_PROBE_OUTPUT_OFFSET = 1152u;
static const IGU32 IG_GTRC_PROBE_SENTINEL = 0xD15EA5E0u;
static const IGU32 IG_GTRC_EU_PROBE_VALUE = 0x4C475445u;
static const IGU32 IG_GTRC_CS_PROBE_VALUE = 0x4C475443u;
static const IGU32 IG_GTRC_INPUT_SURFACE_OFFSET = 0x40u;
static const IGU32 IG_GTRC_OUTPUT_SURFACE_OFFSET = 0x80u;
static const IGU32 IG_GTRC_BINDING_TABLE_OFFSET = 0xC0u;

static inline bool igGtRcsWriteComputeKernel(unsigned char *bytes, IGU32 count, bool absolute)
{
    if (!bytes || count < IG_TGL_SQUARE_KERNEL_BYTES) return false;
    for (IGU32 i = 0; i < IG_TGL_SQUARE_KERNEL_BYTES; ++i) bytes[i] = IG_TGL_SQUARE_KERNEL[i];
    if (absolute) {
        // Assembled with Intel IGA 1.0.17791.18, platform 12p1. These two
        // compact MOV (abs) instructions replace the SIMD16 MUL at 0xf0 and
        // 0xf8. The registers, dependency tokens, branches and sends agree
        // with the original binary.
        static const unsigned char instructions[] = {
            0x61, 0x20, 0x18, 0x60, 0x00, 0x18, 0x13, 0x00,
            0x61, 0x21, 0x1a, 0x66, 0x00, 0x1a, 0x13, 0x00,
        };
        static_assert(0xf0u + sizeof(instructions) <= IG_TGL_SQUARE_KERNEL_BYTES);
        for (IGU32 i = 0; i < sizeof(instructions); ++i) bytes[0xf0u+i] = instructions[i];
    }
    return true;
}

static inline bool igGtRcsComputeLayoutFits(IGU32 poolBytes)
{
    return poolBytes >= (IG_GTRC_KERNEL_VA + IG_GTRC_PAGE_BYTES);
}

static inline bool igGtRcsComputeWriteSurfaceState(IGU32 *dwords, IGU32 count)
{
    if (!dwords || count < IG_GTRC_SURFACE_STATE_DWORDS) return false;
    for (IGU32 i = 0u; i < IG_GTRC_SURFACE_STATE_DWORDS; ++i) dwords[i] = 0u;

    // IGT lib/intel_compute.c:create_surface_state(), TGL layout.
    dwords[16] = 0x87FD4000u;
    dwords[17] = 0x04000000u;
    dwords[18] = 0x001F007Fu;
    dwords[21] = 0x00004000u;
    dwords[24] = IG_GTRC_INPUT_VA;
    dwords[32] = 0x87FD4000u;
    dwords[33] = 0x04000000u;
    dwords[34] = 0x001F007Fu;
    dwords[37] = 0x00004000u;
    dwords[40] = IG_GTRC_OUTPUT_VA;
    // Keep the two table entries outside the output surface's 64-byte record.
    dwords[IG_GTRC_BINDING_TABLE_OFFSET / sizeof(IGU32)] = IG_GTRC_INPUT_SURFACE_OFFSET;
    dwords[IG_GTRC_BINDING_TABLE_OFFSET / sizeof(IGU32) + 1u] = IG_GTRC_OUTPUT_SURFACE_OFFSET;
    return true;
}

static inline bool igGtRcsComputeWriteDynamicState(IGU32 *dwords, IGU32 count)
{
    if (!dwords || count < IG_GTRC_DYNAMIC_STATE_DWORDS) return false;
    const IGU32 values[IG_GTRC_DYNAMIC_STATE_DWORDS] = {
        0u,
        0x00000000u, 0x00180000u, 0x00000000u, IG_GTRC_BINDING_TABLE_OFFSET,
        0x00060000u, 0x00000010u, 0x00000003u, 0x00000000u,
        0x00000000u, 0x00000000u, 0x00000000u, IG_GTRC_BINDING_TABLE_OFFSET,
        0x00000000u, 0x00000001u, 0x00000000u
    };
    for (IGU32 i = 0u; i < IG_GTRC_DYNAMIC_STATE_DWORDS; ++i) dwords[i] = values[i];
    // Descriptor 1 uses a single hardware thread and no indirect payload.
    dwords[8] = IG_GTRC_EU_PROBE_KERNEL_OFFSET;
    return true;
}

static inline bool igGtRcsComputeWriteIndirectData(IGU32 *dwords, IGU32 count)
{
    if (!dwords || count < IG_GTRC_INDIRECT_DATA_DWORDS) return false;
    for (IGU32 i = 0u; i < IG_GTRC_INDIRECT_DATA_DWORDS; ++i) dwords[i] = 0u;

    IGU32 b = 0u;
    dwords[b++] = 0u; dwords[b++] = 0u; dwords[b++] = 0u; dwords[b++] = 0x200u;
    dwords[b++] = 1u; dwords[b++] = 1u; dwords[b++] = 0u; dwords[b++] = 0u;
    dwords[b++] = IG_GTRC_INPUT_VA; dwords[b++] = 0u;
    dwords[b++] = IG_GTRC_OUTPUT_VA; dwords[b++] = 0u;
    dwords[b++] = 0x400u; dwords[b++] = 0u; dwords[b++] = 0u; dwords[b++] = 0u;
    dwords[b++] = 0x200u; dwords[b++] = 1u; dwords[b++] = 1u; dwords[b++] = 0u;
    dwords[b++] = 0u; dwords[b++] = 0u; dwords[b++] = 0u; dwords[b++] = 0u;

    // IGT's 64-element launch parameter pattern: 32 packed pairs, with the
    // source-prescribed 32-dword gap after each group of 16 pairs.
    for (IGU32 value = 0u, pair = 0u; value < 0x40u; value += 2u, ++pair) {
        dwords[b++] = value | ((value + 1u) << 16);
        if ((pair + 1u) % 16u == 0u) b += 32u;
    }
    return b == IG_GTRC_INDIRECT_DATA_DWORDS;
}

static inline void igGtRcsComputeAppend(IGU32 *out, IGU32 *cursor, IGU32 value)
{
    out[(*cursor)++] = value;
}

static inline void igGtRcsComputeAppendZeros(IGU32 *out, IGU32 *cursor, IGU32 count)
{
    while (count--) igGtRcsComputeAppend(out, cursor, 0u);
}

// IGT's square dispatch and an independent EU write share one private batch.
static const IGU32 IG_GTRC_RING_MARKER_OFFSET = 8u;
static const IGU32 IG_GTRC_BATCH_MARKER_OFFSET = 16u;
static const IGU32 IG_GTRC_WALKER_MARKER_OFFSET = 24u;
static const IGU32 IG_GTRC_PIPE_CONTROL_MARKER_OFFSET = 32u;

// MI_STORE_DATA_IMM, four dwords with a 64-bit address and a 32-bit store.
static inline void igGtRcsWriteCheckpoint(IGU32 *out, IGU32 address,
                                          IGU32 sequence, bool ggtt)
{
    out[0] = (0x20u << 23) | (ggtt ? (1u << 22) : 0u) | 2u;
    out[1] = address;
    out[2] = 0u;
    out[3] = sequence;
}

static inline bool igGtRcsComputeWriteBatch(IGU32 *out, IGU32 count, IGU32 sequence,
                                             IGU32 fenceGgtt,
                                             IGU32 *outDwords)
{
    if (outDwords) *outDwords = 0u;
    if (!out || !outDwords || count < IG_GTRC_BATCH_MAX_DWORDS || sequence == 0u ||
        fenceGgtt == 0u || (fenceGgtt & 7u) != 0u)
        return false;
    igGtRcsWriteCheckpoint(out, IG_GTRC_FENCE_VA + IG_GTRC_BATCH_MARKER_OFFSET,
                           sequence, false);
    IGU32 b = 4u;
#define IG_GTRC_EMIT(v) igGtRcsComputeAppend(out, &b, (IGU32)(v))

    IG_GTRC_EMIT(0x11000001u); IG_GTRC_EMIT(0x00002580u); IG_GTRC_EMIT(0x00060002u);
    // Drain the old pipeline's write caches, then invalidate read caches.
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00101021u); igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00000C0Cu); igGtRcsComputeAppendZeros(out, &b, 4u);
    // Gen12 mask selects both pipeline bits and the media sampler DOP gate.
    IG_GTRC_EMIT(0x69041312u); // PIPELINE_SELECT, GPGPU
    IG_GTRC_EMIT(0x11000001u); IG_GTRC_EMIT(0x00007034u); IG_GTRC_EMIT(0x60000321u);
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00100000u); igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x11000001u); IG_GTRC_EMIT(0x0000E404u); IG_GTRC_EMIT(0x00000100u);
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00101021u); igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x70000007u); igGtRcsComputeAppendZeros(out, &b, 2u);
    IG_GTRC_EMIT(0x00A70100u); igGtRcsComputeAppendZeros(out, &b, 1u);
    IG_GTRC_EMIT(0x07820000u); igGtRcsComputeAppendZeros(out, &b, 3u);
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00100420u); igGtRcsComputeAppendZeros(out, &b, 4u);

    IG_GTRC_EMIT(0x61010014u); // Gen12 STATE_BASE_ADDRESS, 22 dwords
    IG_GTRC_EMIT(0x00000001u); IG_GTRC_EMIT(0x00000000u); IG_GTRC_EMIT(0x00040000u);
    IG_GTRC_EMIT(IG_GTRC_SURFACE_STATE_VA | 1u); IG_GTRC_EMIT(0u);
    IG_GTRC_EMIT(IG_GTRC_DYNAMIC_STATE_VA | 1u); IG_GTRC_EMIT(0u);
    IG_GTRC_EMIT(IG_GTRC_INDIRECT_OBJECT_VA | 1u); IG_GTRC_EMIT(0u);
    IG_GTRC_EMIT(IG_GTRC_KERNEL_VA | 0x41u); IG_GTRC_EMIT(0u);
    IG_GTRC_EMIT(0xFFFFF001u); IG_GTRC_EMIT(0x00010001u);
    IG_GTRC_EMIT(0xFFFFF001u); IG_GTRC_EMIT(0xFFFFF001u);
    IG_GTRC_EMIT(IG_GTRC_SURFACE_STATE_VA | 1u); IG_GTRC_EMIT(0u);
    IG_GTRC_EMIT(0x003BF000u);
    igGtRcsComputeAppendZeros(out, &b, 3u); // Leave bindless sampler base and size unchanged.

    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00100000u); igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00100000u); igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x00000000u); IG_GTRC_EMIT(0x00000000u); // MEDIA_STATE_FLUSH
    IG_GTRC_EMIT(0x70020002u); IG_GTRC_EMIT(0x00000000u);
    IG_GTRC_EMIT(0x00000040u); IG_GTRC_EMIT(0x00000000u);

    igGtRcsWriteCheckpoint(out + b, IG_GTRC_OUTPUT_VA + IG_GTRC_CS_PROBE_OUTPUT_OFFSET,
                           IG_GTRC_CS_PROBE_VALUE, false);
    b += 4u;
    // SIMD8, one thread group, descriptor 1 and no cross-thread arguments.
    IG_GTRC_EMIT(0x7105000Du); IG_GTRC_EMIT(1u);
    igGtRcsComputeAppendZeros(out, &b, 5u);
    IG_GTRC_EMIT(1u); IG_GTRC_EMIT(0u); IG_GTRC_EMIT(0u); IG_GTRC_EMIT(1u);
    IG_GTRC_EMIT(0u); IG_GTRC_EMIT(1u); IG_GTRC_EMIT(0xFFu); IG_GTRC_EMIT(0xFFu);
    // Flush HDC and the data cache before starting the square kernel.
    IG_GTRC_EMIT(0x7A000204u); IG_GTRC_EMIT(0x001000A0u);
    igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x7105000Du); IG_GTRC_EMIT(0x00000000u);
    IG_GTRC_EMIT(0x00000C80u); IG_GTRC_EMIT(0x00000000u);
    IG_GTRC_EMIT(0x8000000Fu); igGtRcsComputeAppendZeros(out, &b, 2u);
    IG_GTRC_EMIT(0x00000002u); igGtRcsComputeAppendZeros(out, &b, 2u);
    IG_GTRC_EMIT(0x00000001u); IG_GTRC_EMIT(0x00000000u);
    IG_GTRC_EMIT(0x00000001u); IG_GTRC_EMIT(0xFFFFFFFFu); IG_GTRC_EMIT(0xFFFFFFFFu);
    igGtRcsWriteCheckpoint(out + b, IG_GTRC_FENCE_VA + IG_GTRC_WALKER_MARKER_OFFSET,
                           sequence, false);
    b += 4u;
    IG_GTRC_EMIT(0x00000000u); IG_GTRC_EMIT(0x00000000u); // MEDIA_STATE_FLUSH
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00100000u); igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x7A000004u); IG_GTRC_EMIT(0x00100120u); igGtRcsComputeAppendZeros(out, &b, 4u);
    IG_GTRC_EMIT(0x7A000204u); IG_GTRC_EMIT(0x001000A0u);
    igGtRcsComputeAppendZeros(out, &b, 4u);
    // Compare the post-sync GGTT store with a breadcrumb using the PPGTT
    // store command already verified by the batch-entry checkpoint.
    IG_GTRC_EMIT(0x7A000004u);
    IG_GTRC_EMIT((1u << 24) | (1u << 20) | (1u << 14) | (1u << 7));
    IG_GTRC_EMIT(fenceGgtt + IG_GTRC_PIPE_CONTROL_MARKER_OFFSET);
    IG_GTRC_EMIT(0u); IG_GTRC_EMIT(sequence); IG_GTRC_EMIT(0u);
    igGtRcsWriteCheckpoint(out + b, IG_GTRC_FENCE_VA, sequence, false);
    b += 4u;
    IG_GTRC_EMIT(0x05000000u); // MI_BATCH_BUFFER_END
#undef IG_GTRC_EMIT

    if (b > count || b > IG_GTRC_BATCH_MAX_DWORDS) return false;
    *outDwords = b;
    return true;
}

#endif // IntelGtRcsCompute_hpp
