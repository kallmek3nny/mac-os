// SPDX-License-Identifier: MIT
#ifndef IntelGtRcsTriangleBatch_hpp
#define IntelGtRcsTriangleBatch_hpp

#include "IntelGtRcs3d.hpp"
#include "IntelGtRcsTriangleState.hpp"

// Match the private PPGTT pages used by the tested RCS compute context.
// This independently composes a batch and never submits it.
static const IGU32 IG_GTRT_VERTEX_VA = 0x11000u;
static const IGU32 IG_GTRT_TARGET_VA = 0x12000u;
static const IGU32 IG_GTRT_FENCE_VA = 0x13000u;
static const IGU32 IG_GTRT_BATCH_VA = 0x18000u;
static const IGU32 IG_GTRT_SURFACE_VA = 0x19000u;
static const IGU32 IG_GTRT_DYNAMIC_VA = 0x1A000u;
static const IGU32 IG_GTRT_KERNEL_VA = 0x1C000u;

static const IGU32 IG_GTRT_FLUSH_MARKER = 0u;
static const IGU32 IG_GTRT_ENTRY_MARKER = 16u;
static const IGU32 IG_GTRT_STATE_MARKER = 24u;
static const IGU32 IG_GTRT_BLEND_OFFSET = 192u;
static const IGU32 IG_GTRT_COLOR_CALC_OFFSET = 256u;
static const IGU32 IG_GTRT_CPS_OFFSET = 320u;
static const IGU32 IG_GTRT_UC_MOCS = 3u << 1;
static const IGU32 IG_GTRT_WB_MOCS = 2u << 1; /* Tiger Lake MOCS[2]: L3 WB + Coherent LLC WB */

enum IgGtRcsTriangleMode {
    IG_GTRT_SETUP_ONLY,
    IG_GTRT_DRAW,
};

// Gen12 L3ALLOC (0xB134), Mesa 25.2.0 tgl_l3_configs. Require a fresh read
// under the owned render context before live submission. The smaller split
// still supplies at least 60 KiB after CCS reservation on a single L3 bank.
// The draw uses 32 KiB reserved for push constants and 4 KiB for VS entries.
static inline bool igGtRcsTriangleL3Ready(IGU32 allocation)
{
    const IGU32 urbAll32 = (32u << 1) | (88u << 25);
    const IGU32 urbAll16 = (16u << 1) | (104u << 25);
    return allocation == urbAll32 || allocation == urbAll16;
}

struct IgGtRcsTriangleBatch {
    IGU32 words[320];
    IGU32 count;

    template <unsigned N>
    void append(const IGU32 (&packet)[N])
    {
        for (IGU32 word : packet) words[count++] = word;
    }
};

static inline bool igGtRcsTriangleComposeBatch(IgGtRcsTriangleBatch *out,
                                               IgGtRcsTriangleMode mode,
                                               IGU32 sequence, IGU32 l3Allocation)
{
    if (!out || !sequence || !igGtRcsTriangleL3Ready(l3Allocation) ||
        (mode != IG_GTRT_SETUP_ONLY && mode != IG_GTRT_DRAW))
        return false;

    IgGtRcsTriangleState state;
    if (!igGtRcsTriangleComposeState(&state, IG_GTRT_TARGET_VA, IG_GTRT_VERTEX_VA))
        return false;

    const IGU32 pc = IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004;
    const IGU32 stall = IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000;
    const IGU32 hdc = IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200;
    const IGU32 rtFlush = 1u << 12;
    const IGU32 dcFlush = 1u << 5;
    const IGU32 store = (0x20u << 23) | 2u; // MI_STORE_DATA_IMM, PPGTT dword.
    const IGU32 entry[] = {store, IG_GTRT_FENCE_VA + IG_GTRT_ENTRY_MARKER, 0u, sequence};
    const IGU32 drain[] = {pc | hdc, stall | rtFlush | dcFlush, 0u, 0u, 0u, 0u};
    const IGU32 readCaches = (1u << 11) | (1u << 10) | (1u << 4) | (1u << 3) | (1u << 2);
    // Gen12 VF invalidation also requires invalidating the L3 read-only cache.
    const IGU32 invalidate[] = {pc | (1u << 10), readCaches, 0u, 0u, 0u, 0u};
    IGU32 preamble[IG_GTR3D_PREAMBLE_DWORDS];
    if (!igGtRcs3dPreambleSucceeded(
            igGtRcs3dWritePreamble(preamble, IG_GTR3D_PREAMBLE_DWORDS, 0)))
        return false;

    const IGU32 baseFlags = (IG_GTRT_UC_MOCS << 4) | 1u;
    const IGU32 onePage = (1u << 12) | 1u; // Size in 4 KiB pages, modify enabled.
    const IGU32 stateBase[] = { // STATE_BASE_ADDRESS, Gen12, 22 dwords.
        0x61010014u, baseFlags, 0u, IG_GTRT_UC_MOCS << 16,
        IG_GTRT_SURFACE_VA | baseFlags, 0u, IG_GTRT_DYNAMIC_VA | baseFlags, 0u,
        baseFlags, 0u, IG_GTRT_KERNEL_VA | baseFlags, 0u,
        1u, onePage, 1u, onePage,
        IG_GTRT_SURFACE_VA | baseFlags, 0u, 0u, baseFlags, 0u, 0u,
    };
    // Mesa's URB layout reserves the first four 8 KiB chunks for constants.
    // All four stages take a legal starting address. Only VS gets 64 entries
    // of 64 bytes each. SF uses per-polygon dereference for this entry count.
    const IGU32 urbStart = (4u << 10) | (4u << 21);
    const IGU32 urb[] = {
        0x78580001u, urbStart, 64u | (64u << 16), // VS
        0x78590001u, urbStart, 0u,               // HS
        0x785A0001u, urbStart, 0u,               // DS
        0x785B0001u, urbStart, 0u,               // GS
    };
    const IGU32 constants[] = {
        0x79120000u, 0u, 0x79130000u, 0u, 0x79140000u, 0u, // VS, HS, DS
        0x79150000u, 0u, 0x79160000u, 0u,                  // GS, PS
        0x786D1F00u, IG_GTRT_UC_MOCS,                      // Empty CONSTANT_ALL
    };
    const IGU32 inactiveStages[] = {
        0x781B0007u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,         // HS
        0x781C0003u, 0u, 0u, 0u, 0u,                         // TE
        0x781D0009u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, // DS
        0x781E0003u, 0u, 0u, 0u, 0u,                         // STREAMOUT
        0x78110008u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,     // GS
        0x786C0004u, 0u, 0u, 0u, 0u, 0u,                     // PRIMITIVE_REPLICATION
    };
    const IGU32 vertexFetch[] = {
        0x780C0200u, 0u,     // VF, enable component packing.
        0x784A0000u, 0u,     // VF_SGVS, no generated values.
        0x78560001u, 0u, 0u, // VF_SGVS_2.
        0x78490001u, 0u, 0u, // VF_INSTANCING, per-vertex element 0.
    };
    const IGU32 raster[] = {
        0x78120002u, 1u << 18, (1u << 31) | (1u << 30) | (1u << 26), 0u, // CLIP
        0x78130002u, 1u << 1, 1u << 29, 8u,                             // SF
        0x78500003u, (1u << 26) | (1u << 16) | 1u, 0u, 0u, 0u,           // RASTER
        0x780D0000u, 0u,                                                // MULTISAMPLE, 1x
        0x78180000u, 1u,                                                // SAMPLE_MASK
        0x78520003u, 0u, 0u, 0u, 0u,                                     // WM_HZ_OP, clear overrides
        0x781F0004u, (3u << 28) | (1u << 11) | (1u << 5),
        0u, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu,                               // SBE, no interpolants
        0x78140000u, 0u,                                                // WM
    };
    const IGU32 depthBlend[] = {
        0x78050006u, (7u << 29) | (1u << 24), 0u, 0u, 0u, IG_GTRT_UC_MOCS, 0u, 0u,
        0x78060006u, 7u << 29, 0u, 0u, 0u, IG_GTRT_UC_MOCS, 0u, 0u,    // Null stencil
        0x78070003u, IG_GTRT_UC_MOCS << 25, 0u, 0u, 0u,                 // Null HiZ
        0x78040001u, 0u, 0u,                                            // CLEAR_PARAMS
        0x784E0002u, 0u, 0u, 0u,                                        // WM_DEPTH_STENCIL, off
        0x78710002u, 0u, 0u, 0u,                                        // DEPTH_BOUNDS, off
        0x78220000u, IG_GTRT_CPS_OFFSET,                                 // CPS_POINTERS, mode none
        0x780E0000u, IG_GTRT_COLOR_CALC_OFFSET | 1u,                      // CC_STATE_POINTERS
        0x78240000u, IG_GTRT_BLEND_OFFSET | 1u,                           // BLEND_STATE_POINTERS
        0x784D0000u, 1u << 30,                                          // PS_BLEND, writable RT
    };
    const IGU32 ready[] = {store, IG_GTRT_FENCE_VA + IG_GTRT_STATE_MARKER, 0u, sequence};
    // Gen12 render flush includes HDC, tile, L3 fabric and render target.
    // The PPGTT qword store is part of that same stalling PIPE_CONTROL.
    const IGU32 flush[] = {pc | hdc, (1u << 28) | (1u << 30) |
        stall | (1u << 14) | (1u << 13) | rtFlush | (1u << 7) | dcFlush | 1u,
        IG_GTRT_FENCE_VA + IG_GTRT_FLUSH_MARKER, 0u, sequence, 0u};
    const IGU32 end[] = {IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23};

    static_assert(sizeof(entry) + sizeof(drain) + sizeof(invalidate) * 2u +
                  sizeof(preamble) + sizeof(stateBase) + sizeof(urb) + sizeof(constants) +
                  sizeof(inactiveStages) + sizeof(vertexFetch) + sizeof(raster) +
                  sizeof(depthBlend) + sizeof(state) + sizeof(ready) + sizeof(flush) +
                  sizeof(end) <= sizeof(out->words), "triangle batch fits");

    out->count = 0;
    out->append(entry);
    out->append(drain);
    out->append(invalidate);
    out->append(preamble);
    out->append(stateBase);
    out->append(invalidate);
    out->append(urb);
    out->append(inactiveStages);
    out->append(constants);
    out->append(state.sfClipViewportPointer);
    out->append(state.ccViewportPointer);
    out->append(state.drawingRectangle);
    out->append(state.vertexBuffer);
    out->append(state.vertexElement);
    out->append(state.componentPacking);
    out->append(vertexFetch);
    out->append(state.topology);
    out->append(state.vertexShader);
    out->append(raster);
    out->append(depthBlend);
    out->append(state.pixelShader);
    out->append(state.pixelShaderExtra);
    out->append(state.pixelShaderBindingTable);
    out->append(ready);
    if (mode == IG_GTRT_DRAW) out->append(state.primitive);
    out->append(flush);
    out->append(end);
    return true;
}

#endif // IntelGtRcsTriangleBatch_hpp
