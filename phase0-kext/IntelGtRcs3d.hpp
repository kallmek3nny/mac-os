// SPDX-License-Identifier: MIT
// Bounded Gen12 RCS 3D-pipeline entry preamble.
//
// Host rehearsal of a bounded Tiger Lake RCS entry sequence. The composer
// writes only to a CPU span and does not claim the full i915 flush policy.
#ifndef IntelGtRcs3d_hpp
#define IntelGtRcs3d_hpp

#include "IntelGtCmd.hpp"

// reference/i915/intel_gpu_commands.h:405-409 supplies the opcodes.
#define IG_GTR3D_PIPELINE_SELECT_I915_0x69040000 \
    ((3u << 29) | (1u << 27) | (1u << 24) | (4u << 16))
#define IG_GTR3D_VF_STATISTICS_I915_0x680B0000 \
    ((3u << 29) | (1u << 27) | (0xBu << 16))

// Mesa 25.2.0 genX(emit_pipeline_select) uses MaskBits = 0x13 on Gen12.
// Pipeline selection 0 is 3D. The media sampler clock-gate bit follows the
// Gen12 command construction in the same source.
#define IG_GTR3D_TGL_PIPELINE_SELECT_FIELDS ((0x13u << 8) | (1u << 4))

// reference/i915/intel_gpu_commands.h:287-310 supplies the header and flags.
// The six-dword form has a 64-bit address and 64-bit immediate after the flags.
#define IG_GTR3D_PIPE_CONTROL_DWORDS 6u
#define IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004 \
    ((3u << 29) | (3u << 27) | (2u << 24) | \
     (IG_GTR3D_PIPE_CONTROL_DWORDS - 2u))
#define IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200 (1u << 9)
#define IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000 (1u << 20)
#define IG_GTR3D_PREAMBLE_DWORDS (IG_GTR3D_PIPE_CONTROL_DWORDS + 2u)

#define IG_GTR3D_PREAMBLE_NOT_ATTEMPTED 0u
#define IG_GTR3D_PREAMBLE_OK 1u
#define IG_GTR3D_PREAMBLE_NULL_SPAN 2u
#define IG_GTR3D_PREAMBLE_SPAN_TOO_SHORT 3u
#define IG_GTR3D_PREAMBLE_LIMIT 4u

static inline bool igGtRcs3dPreambleSucceeded(IGU32 verdict)
{
    return verdict == IG_GTR3D_PREAMBLE_OK;
}

static inline const char *igGtRcs3dPreambleVerdictName(IGU32 verdict)
{
    switch (verdict) {
        case IG_GTR3D_PREAMBLE_NOT_ATTEMPTED: return "not attempted";
        case IG_GTR3D_PREAMBLE_OK: return "ok";
        case IG_GTR3D_PREAMBLE_NULL_SPAN: return "null preamble span";
        case IG_GTR3D_PREAMBLE_SPAN_TOO_SHORT: return "preamble span too short";
        default: return "unknown RCS 3D preamble verdict";
    }
}

static inline IGU32 igGtRcs3dPreambleWords(void)
{
    return IG_GTR3D_PREAMBLE_DWORDS;
}

// Follow the source ordering used before PIPELINE_SELECT: stall and flush HDC,
// then select 3D and emit the disabled VF-statistics command. Leave the
// post-sync operation, address and immediate at zero.
// The caller owns the output span. Refusals are atomic and report zero words.
static inline IGU32 igGtRcs3dWritePreamble(IGU32 *dwords, IGU32 dwordCount,
                                           IGU32 *outDwords)
{
    if (outDwords != 0) *outDwords = 0u;
    if (dwords == 0) return IG_GTR3D_PREAMBLE_NULL_SPAN;
    if (dwordCount < IG_GTR3D_PREAMBLE_DWORDS)
        return IG_GTR3D_PREAMBLE_SPAN_TOO_SHORT;

    IGU32 cursor = 0u;
    dwords[cursor++] = IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004 |
                      IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200;
    dwords[cursor++] = IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000;
    dwords[cursor++] = 0u; // Post-sync address low.
    dwords[cursor++] = 0u; // Post-sync address high.
    dwords[cursor++] = 0u; // Immediate data low.
    dwords[cursor++] = 0u; // Immediate data high.
    dwords[cursor++] = IG_GTR3D_PIPELINE_SELECT_I915_0x69040000 |
                      IG_GTR3D_TGL_PIPELINE_SELECT_FIELDS;
    dwords[cursor++] = IG_GTR3D_VF_STATISTICS_I915_0x680B0000;
    if (outDwords != 0) *outDwords = cursor;
    return IG_GTR3D_PREAMBLE_OK;
}

#endif // IntelGtRcs3d_hpp
