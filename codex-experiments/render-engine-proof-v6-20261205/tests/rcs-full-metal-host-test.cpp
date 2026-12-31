// SPDX-License-Identifier: MIT
#include "../IntelGtRcsFullMetal.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <vector>

static int gChecks = 0, gFails = 0;
static void check(bool ok, const char *msg) {
    ++gChecks;
    if (!ok) { ++gFails; std::fprintf(stderr, "FAIL: %s\n", msg); }
}
static IGU32 f32(float v) { IGU32 u = 0u; std::memcpy(&u, &v, 4u); return u; }

int main(int argc, char **argv) {
    // 1. Verify igGtRcsU8UnormToF32Bits for ALL 256 byte values against IEEE-754 float!
    bool allU8Exact = true;
    for (IGU32 c = 0u; c <= 255u; ++c) {
        if (igGtRcsU8UnormToF32Bits(c) != f32(static_cast<float>(c) / 255.0f)) {
            std::fprintf(stderr, "u8 mismatch c=%u got=0x%08x exp=0x%08x\n",
                         c, igGtRcsU8UnormToF32Bits(c), f32(static_cast<float>(c) / 255.0f));
            allU8Exact = false;
        }
    }
    check(allU8Exact, "igGtRcsU8UnormToF32Bits exact for all 0..255");

    // 2. Verify viewport encoding up to 1920x1080!
    check(igGtRcsSmallU32ToF32Bits(1280u, true, false) == f32(640.0f), "1280/2 exact");
    check(igGtRcsSmallU32ToF32Bits(720u, true, true) == f32(-360.0f), "-720/2 exact");
    check(igGtRcsSmallU32ToF32Bits(1920u, true, false) == f32(960.0f), "1920/2 exact");
    check(igGtRcsSmallU32ToF32Bits(1080u, true, true) == f32(-540.0f), "-1080/2 exact");
    check(IGGT_FULL_SURF_OFFSET + IGGT_FULL_SURF_BYTES == 24u*1024u*1024u &&
          IGGT_FULL_LARGE_TEX_OFFSET==IGGT_FULL_SURF_OFFSET+IGGT_FULL_SURF_BYTES &&
          IGGT_FULL_LARGE_TEX_OFFSET+IGGT_FULL_LARGE_TEX_BYTES==IGGT_FULL_ARENA_BYTES,
          "24 MiB fixed layout followed by the large texture allocation");
    check(IGGT_FULL_PITCH_BYTES * IGGT_FULL_MAX_HEIGHT <= IGGT_FULL_COLOR_BYTES, "1920x1080 BGRA8 fits 8 MiB color");
    check(IGGT_FULL_PITCH_BYTES * ((IGGT_FULL_MAX_HEIGHT + 31u) & ~31u) <= IGGT_FULL_DEPTH_BYTES, "1920x1080 TileY depth fits 8.5 MiB");

    // 3. Allocate simulated 128 KiB base pool + 16 MiB Full-Metal Arena.
    std::vector<IGU32> base(IG_GTHR_BASE_BYTES / 4u, 0u);
    std::vector<IGU32> arena(IGGT_FULL_ARENA_BYTES / 4u, 0u);
    bool validPd=true;
    for (IGU32 i=0;i<IGGT_FULL_ARENA_PT_COUNT;++i) {
        const IGU32 pd=igGtFullArenaPdIndex(i);
        if (pd!=(i<12u ? 16u+i : 128u+i-12u) || pd>=512u) validPd=false;
    }
    check(validPd && IGGT_FULL_ARENA_PT_COUNT==60u,"legacy and large texture page directories are disjoint");
    {
        const IGU64 bus=0x124700000ull;
        std::vector<IGU64> pages(512u);
        for (IGU32 i=0;i<512u;++i) pages[i]=(bus+4096ull*i)|0x9bull;
        const auto initial=pages;
        check(!igGtFullRemoveTableAliases(nullptr,32u,bus),"Require a bootstrap PT");
        check(!igGtFullRemoveTableAliases(pages.data(),31u,bus) && pages==initial,"Incomplete bootstrap");
        check(!igGtFullRemoveTableAliases(pages.data(),32u,bus+1u) && pages==initial,"Misaligned bus address");
        check(!igGtFullRemoveTableAliases(pages.data(),32u,~IGU64(4095)) && pages==initial,"Wrapped bus range");
        pages[31]=pages[22];
        auto broken=pages;
        check(!igGtFullRemoveTableAliases(pages.data(),32u,bus) && pages==broken,"Second table alias refuses atomically");
        pages=initial; pages[23]&=~IGU64(1); broken=pages;
        check(!igGtFullRemoveTableAliases(pages.data(),32u,bus) && pages==broken,"Missing leaf refuses atomically");
        pages=initial;
        check(igGtFullRemoveTableAliases(pages.data(),32u,bus),"Isolate all four physical table pages");
        bool exact=true;
        for (IGU32 i=0;i<512u;++i)
            if (pages[i]!=((i>=20u && i<=23u) ? 0ull : initial[i])) exact=false;
        check(exact,"Keep fence, batch, command state and high-resolution leaves intact");
    }
    IGU32 *codeHeap = arena.data() + IGGT_FULL_CODE_OFFSET / 4u;

    // Install fake custom VS (copy of proven MVP_VS) at +0x10000, custom PS (copy of LIT_TEX_PS) at +0x11000,
    // custom CS ending with send.ts EOT (0x02000010 -> op=0x31, dw1 bit 2 = 1) at +0x12000.
    std::memcpy(codeHeap + 0x10000u / 4u, IG_GTR3D_MVP_VS, sizeof(IG_GTR3D_MVP_VS));
    std::memcpy(codeHeap + 0x11000u / 4u, IG_GTR3D_LIT_TEX_PS, sizeof(IG_GTR3D_LIT_TEX_PS));
    codeHeap[0x12000u / 4u + 0u] = 0x00030131u; // uncompacted SEND
    codeHeap[0x12000u / 4u + 1u] = 0x00000004u; // EOT bit 34 set
    codeHeap[0x12000u / 4u + 2u] = 0x00000000u;
    codeHeap[0x12000u / 4u + 3u] = 0x02000010u;

    check(igGtRcsFullValidateShader(codeHeap, 0x10000u, sizeof(IG_GTR3D_MVP_VS)), "valid custom VS");
    check(igGtRcsFullValidateShader(codeHeap, 0x11000u, sizeof(IG_GTR3D_LIT_TEX_PS)), "valid custom PS");
    check(igGtRcsFullValidateShader(codeHeap, 0x12000u, 16u), "valid custom CS");
    check(!igGtRcsFullValidateShader(codeHeap, 0x0000u, sizeof(IG_GTR3D_MVP_VS)), "reject built-in region");
    check(!igGtRcsFullValidateShader(codeHeap, 0x10010u, sizeof(IG_GTR3D_MVP_VS)), "reject non-64B aligned offset");
    check(!igGtRcsFullValidateShader(codeHeap, 0x10000u, 12u), "reject non-16B size");
    // Strip EOT bit -> must reject!
    codeHeap[0x12000u / 4u + 1u] = 0x00000000u;
    check(!igGtRcsFullValidateShader(codeHeap, 0x12000u, 16u), "reject shader missing EOT");
    codeHeap[0x12000u / 4u + 1u] = 0x00000004u;

    // 4. Full 1280x720 HD 3D render pass: GPU Sub-pass 0 clear + 2 draws (built-in + custom VS/PS with
    //    4-GRF VS uniforms & 2-GRF PS push constants & 512x512 texture) + Sub-pass 2 live 1920x1080 present!
    IgGtFullRenderRequest req = {};
    req.width = 1280u; req.height = 720u;
    req.loadAction = IGGT_LOAD_ACTION_CLEAR;
    req.clearColor = 0xFF101828u;
    req.clearDepthBits = 0x3F800000u;
    req.flags = IGGT_RENDER_FLAG_DEPTH_ENABLE | IGGT_FULL_FLAG_GPU_CLEAR |
                IGGT_HIGHRES_FLAG_PRESENT_SCANOUT | IGGT_HIGHRES_FLAG_PRESENT_LINEAR |
                IGGT_FULL_FLAG_READBACK_COLOR;
    req.presentX = 0u; req.presentY = 0u; req.presentWidth = 1920u; req.presentHeight = 1080u;
    req.flushVertBytes = 4096u;
    req.drawCount = 2u;

    // Draw 0: custom VS (4 GRFs) + custom PS (2 GRFs push constants) + 512x512 texture
    req.draws[0].vertexStart = 0u; req.draws[0].vertexCount = 36u;
    req.draws[0].topology = IGGT_TOPO_TRILIST;
    req.draws[0].cullMode = IGGT_CULL_BACK; req.draws[0].frontWinding = 1u;
    req.draws[0].depthTestEnable = 1u; req.draws[0].depthWriteEnable = 1u; req.draws[0].depthCompareOp = IGGT_CMP_LESS;
    req.draws[0].samplerFilter = IGGT_FILTER_LINEAR; req.draws[0].samplerAddrMode = IGGT_ADDR_CLAMP;
    req.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS |
                             IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS | IGGT_FULL_DRAW_PS_PUSH_CONSTANTS |
                             IGGT_FULL_DRAW_USE_TEX;
    req.draws[0].vsCodeOffset = 0x10000u; req.draws[0].vsCodeBytes = sizeof(IG_GTR3D_MVP_VS);
    req.draws[0].psCodeOffset = 0x11000u; req.draws[0].psCodeBytes = sizeof(IG_GTR3D_LIT_TEX_PS);
    req.draws[0].texOffset = 0u; req.draws[0].texWidth = 512u; req.draws[0].texHeight = 512u; req.draws[0].texPitchBytes = 2048u;
    req.draws[0].vsMvpBits[0] = req.draws[0].vsMvpBits[5] = req.draws[0].vsMvpBits[10] = req.draws[0].vsMvpBits[15] = 0x3F800000u;
    req.draws[0].vsParamsBits[0] = f32(1.5f);
    req.draws[0].psParamsBits[0] = f32(0.75f);

    // Draw 1: built-in MVP VS + RGB PS overlay
    req.draws[1].vertexStart = 36u; req.draws[1].vertexCount = 6u;
    req.draws[1].topology = IGGT_TOPO_TRILIST;
    req.draws[1].cullMode = IGGT_CULL_NONE;
    req.draws[1].blendEnable = 1u;
    req.draws[1].srcColorFactor = IGGT_BLEND_SRC_ALPHA; req.draws[1].dstColorFactor = IGGT_BLEND_INV_SRC_ALPHA;
    req.draws[1].srcAlphaFactor = IGGT_BLEND_ONE; req.draws[1].dstAlphaFactor = IGGT_BLEND_INV_SRC_ALPHA;
    req.draws[1].samplerFilter = IGGT_FILTER_NEAREST; req.draws[1].samplerAddrMode = IGGT_ADDR_CLAMP;
    req.draws[1].psMode = IGGT_PS_MODE_VERTEX_COLOR;
    req.draws[1].vsMvpBits[0] = req.draws[1].vsMvpBits[5] = req.draws[1].vsMvpBits[10] = req.draws[1].vsMvpBits[15] = 0x3F800000u;

    IgGtRcsScanoutPresentSpec pres = {0x200000ull, 7680u, 1920u, 1080u, true};
    IGU32 renderWords = 0u;
    check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                      &req, &pres, 0x52435331u, 0xD0000020u, &renderWords),
          "1280x720 full render + GPU clear + custom VS/PS + 1920x1080 present composed");
    check(renderWords > 400u && renderWords < 1000u, "render batch size in expected range");

    // Verify 3DSTATE_CONSTANT_PS (0x78170009 | WB_MOCS<<8) appears in batch, while presentRt keeps UC_MOCS!
    const IGU32 *rb = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
    IGU32 constPsHits = 0u, primHits = 0u, constVs4Hits = 0u, dsLessHits = 0u, dsClearHits = 0u;
    for (IGU32 i = 0u; i < renderWords; ++i) {
        if (rb[i] == (0x78170009u | (IG_GTRT_WB_MOCS << 8))) ++constPsHits;
        if (rb[i] == 0x7B000005u) ++primHits;
        if (rb[i] == (0x78150009u | (IG_GTRT_WB_MOCS << 8)) && i + 2u < renderWords && rb[i + 2u] == (4u << 16))
            ++constVs4Hits;
        if (rb[i] == 0x784E0002u && i + 1u < renderWords) {
            if (rb[i + 1u] == ((IGGT_CMP_LESS << 5) | (1u << 1) | 1u)) ++dsLessHits;
            if (rb[i + 1u] == ((IGGT_CMP_ALWAYS << 5) | (1u << 1) | 1u)) ++dsClearHits;
        }
    }
    const IGU32 *presSurf = arena.data() + (IGGT_FULL_SURF_OFFSET + IG_GTFM_PRES_SURF_BASE) / 4u;
    check(((presSurf[1] >> 24) & 0x7Fu) == IG_GTRT_UC_MOCS, "presentRt scanout surface retains UC_MOCS");
    check(constPsHits == 1u, "3DSTATE_CONSTANT_PS emitted for custom push-constant draw");
    check(constVs4Hits == 1u, "3DSTATE_CONSTANT_VS 4-GRF emitted for custom extra-uniform VS");
    check(dsClearHits == 1u, "Sub-pass 0 GPU clear has exact Gen12 3DSTATE_WM_DEPTH_STENCIL ALWAYS+TEST+WRITE bits");
    check(dsLessHits == 1u, "Draw 0 has exact Gen12 3DSTATE_WM_DEPTH_STENCIL LESS+TEST+WRITE bits");
    check(primHits == 4u, "4 3DPRIMITIVE packets (1 clear + 2 draws + 1 present)");
    check(renderWords > 0u && rb[renderWords - 1u] == (IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23), "render batch ends with BB_END");

    if (argc >= 2) {
        if (FILE *fp = std::fopen(argv[1], "wb")) {
            std::fwrite(rb, sizeof(IGU32), renderWords, fp);
            std::fclose(fp);
        }
    }

    // 5. Verify SBE4, URB192, 4-GRF PS push constants, custom raw uniform bits (0x7FC00000),
    //    and multi-format RT/texture (RGBA16F + R8) encoding!
    {
        IGU32 sbe4Hits = 0u, urb384Hits = 0u, vsDw8Hits = 0u;
        for (IGU32 i = 0u; i + 2u < renderWords; ++i) {
            if (rb[i] == 0x781F0004u && rb[i + 1u] == ((3u << 28) | (4u << 22) | (1u << 21) | (2u << 11) | (1u << 5)))
                ++sbe4Hits;
            if (rb[i] == 0x78580001u && rb[i + 1u] == (((4u << 10) | (4u << 21)) | 5u))
                ++urb384Hits;
            if (rb[i] == 0x78100007u && i + 8u < renderWords && rb[i + 8u] == ((1u << 21) | (2u << 16)))
                ++vsDw8Hits;
        }
        check(sbe4Hits >= 1u, "3DSTATE_SBE configured for 4 attributes");
        check(urb384Hits == 1u, "3DSTATE_URB_ALLOC_VS allocates 384B (24 VUE slots) per vertex");
        check(vsDw8Hits == 1u, "3DSTATE_VS dw8=0x220000 emitted for custom VS");

        IgGtFullRenderRequest fmtReq = {};
        fmtReq.width = 256u; fmtReq.height = 128u;
        fmtReq.colorFormat = IGGT_SURF_FMT_RGBA16_FLOAT;
        fmtReq.loadAction = IGGT_LOAD_ACTION_CLEAR;
        fmtReq.clearColor = 0xFF102030u;
        fmtReq.flags = IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_READBACK_COLOR;
        fmtReq.drawCount = 1u;
        fmtReq.draws[0].vertexCount = 6u;
        fmtReq.draws[0].topology = IGGT_TOPO_TRILIST;
        fmtReq.draws[0].samplerFilter = IGGT_FILTER_LINEAR;
        fmtReq.draws[0].samplerAddrMode = IGGT_ADDR_CLAMP;
        fmtReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS |
                                    IGGT_FULL_DRAW_PS_PUSH_CONSTANTS | IGGT_FULL_DRAW_PS_EXTRA_CONSTANTS |
                                    IGGT_FULL_DRAW_USE_TEX;
        fmtReq.draws[0].vsCodeOffset = 0x10000u; fmtReq.draws[0].vsCodeBytes = sizeof(IG_GTR3D_MVP_VS);
        fmtReq.draws[0].psCodeOffset = 0x11000u; fmtReq.draws[0].psCodeBytes = sizeof(IG_GTR3D_LIT_TEX_PS);
        fmtReq.draws[0].texOffset = 0u; fmtReq.draws[0].texWidth = 64u; fmtReq.draws[0].texHeight = 64u;
        fmtReq.draws[0].texPitchBytes = 64u; fmtReq.draws[0].texFormat = IGGT_SURF_FMT_R8_UNORM;
        fmtReq.draws[0].psParamsBits[9] = 0x7FC00000u; // Liquid Glass raw quiet-NaN padding allowed for custom PS!
        fmtReq.draws[0].psParamsExtraBits[0] = 0xDEADBEEFu;
        IGU32 fmtWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &fmtReq, nullptr, 0x52435333u, 0xD0000020u, &fmtWords),
              "RGBA16F RT + R8 texture + 4-GRF PS push constants + raw 0x7FC00000 uniform accepted");
        const IGU32 *surf = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        const IGU32 *uni  = arena.data() + IGGT_FULL_UNI_OFFSET / 4u;
        check(((surf[0] >> 18) & 0x1FFu) == IGGT_SURF_FMT_RGBA16_FLOAT, "RT RENDER_SURFACE_STATE format is RGBA16F");
        check(((surf[16] >> 18) & 0x1FFu) == IGGT_SURF_FMT_R8_UNORM, "Tex RENDER_SURFACE_STATE format is R8_UNORM");
        check(uni[(IG_GTFM_PS_UNI_OFF + 64u) / 4u] == 0xDEADBEEFu, "psParamsExtraBits copied to UNI + PS_UNI_OFF + 64");
        bool sawConstPs4 = false;
        for (IGU32 i = 0u; i + 2u < fmtWords; ++i)
            if (rb[i] == (0x78170009u | (IG_GTRT_WB_MOCS << 8)) && rb[i + 2u] == (4u << 16)) sawConstPs4 = true;
        check(sawConstPs4, "3DSTATE_CONSTANT_PS emits 4-GRF length when PS_EXTRA_CONSTANTS set");

        // Wave 93: Dynamic RT pitch allows wide WindowServer blur targets (1984x72 BGRA8 / RGBA16F)
        // and SCS DW7 swizzle propagation, while still rejecting color buffers exceeding 8 MiB!
        fmtReq.colorFormat = IGGT_SURF_FMT_RGBA16_FLOAT;
        fmtReq.width = 1984u; fmtReq.height = 72u;
        fmtReq.draws[0].samplerFlags = IGGT_SAMPLER_FLAG_SCS_SET | (0x004u << IGGT_SAMPLER_SCS_SHIFT); // A8 -> (0,0,0,R)
        IGU32 w93Words = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &fmtReq, nullptr, 0x52435334u, 0xD0000020u, &w93Words),
              "Wave 93: accept 1984x72 RGBA16F blur RT with custom SCS swizzle");
        check((surf[3] + 1u) == 15872u, "Wave 93: 1984x72 RGBA16F RT pitch is 128B-aligned 15872B");
        check(((surf[16 + 7] >> 16) & 0xFFFu) == 0x004u, "Wave 93: Tex RENDER_SURFACE_STATE DW7 preserves SCS swizzle");
        fmtReq.draws[0].samplerFlags = (0x004u << IGGT_SAMPLER_SCS_SHIFT); // SCS bits without SCS_SET
        check(!igGtRcsFullValidateRenderRequest(&fmtReq, codeHeap), "Wave 93: reject SCS bits without SCS_SET");
        fmtReq.draws[0].samplerFlags = 0u;

        // Negative controls + Wave 120 large RGBA16F / tall RT spilling into unused DEPTH arena (<= 16.5 MiB)
        fmtReq.colorFormat = 0x1FFu;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq, codeHeap), "reject unsupported RT surface format");
        fmtReq.colorFormat = IGGT_SURF_FMT_RGBA16_FLOAT;
        fmtReq.width = 1984u; fmtReq.height = 1080u; // 15872 * 1080 = 16.35 MiB <= IGGT_FULL_TEX_OFFSET (16.5 MiB) when !DEPTH
        check(igGtRcsFullValidateRenderRequest(&fmtReq, codeHeap), "Wave 120: accept 1984x1080 RGBA16F without depth (<= 16.5 MiB)");
        fmtReq.flags |= IGGT_RENDER_FLAG_DEPTH_ENABLE;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq, codeHeap), "reject RGBA16F target exceeding 8 MiB color arena when DEPTH enabled");
        fmtReq.flags &= ~IGGT_RENDER_FLAG_DEPTH_ENABLE;
        fmtReq.width = 2048u; fmtReq.height = 1088u; // 16384 * 1088 = 17.0 MiB > IGGT_FULL_TEX_OFFSET (16.5 MiB)
        check(!igGtRcsFullValidateRenderRequest(&fmtReq, codeHeap), "reject RGBA16F target exceeding 16.5 MiB COLOR+DEPTH arena");
        // Wave 120: iconservicesagent 1184x1184 RGBA16F (10.70 MiB) + S8 stencil (1.41 MiB) + custom texBaseOffset
        fmtReq.width = 1184u; fmtReq.height = 1184u;
        fmtReq.flags = IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_STENCIL_ENABLE;
        fmtReq.stencilOffset = IGGT_FULL_DEPTH_OFFSET; // overlaps 10.70 MiB color tail (0xAB2000) -> must reject!
        check(!igGtRcsFullValidateRenderRequest(&fmtReq, codeHeap), "Wave 120: reject 1184x1184 RGBA16F when stencil overlaps color tail");
        fmtReq.stencilOffset = 0xAB2000u; // page-aligned end of 1184 * 9472 = 11,214,848
        fmtReq.texBaseOffset = 0xC24000u; // after 1280 * 1184 = 0x172000 Gen12 TileY stencil
        fmtReq.texPoolBytesOverride = IGGT_FULL_DATA_OFFSET - fmtReq.texBaseOffset;
        check(igGtRcsFullValidateRenderRequest(&fmtReq, codeHeap), "Wave 120: accept 1184x1184 RGBA16F + stencil + custom tex pool");
        fmtReq.flags &= ~IGGT_FULL_FLAG_STENCIL_ENABLE;
        fmtReq.stencilOffset=0u;
        fmtReq.width=64u; fmtReq.height=32u;
        fmtReq.texBaseOffset=32u*IGGT_FULL_PITCH_BYTES;
        fmtReq.texPoolBytesOverride=4096u*4096u;
        auto &glyph=fmtReq.draws[0];
        glyph.texWidth=glyph.texHeight=glyph.texPitchBytes=4096u;
        glyph.samplerFlags=IGGT_SAMPLER_FLAG_NON_NORM;
        glyph.samplerFilter=IGGT_FILTER_NEAREST;
        check(igGtRcsFullWriteRenderImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                                          &fmtReq,nullptr,0x52435335u,0xD0000020u,&fmtWords),
              "4096-square R8 pixel atlas fits behind the small color attachment");
        check(surf[16+2]==((4095u<<16)|4095u) && surf[16+8]==IGGT_FULL_ARENA_BASE_VA+fmtReq.texBaseOffset,
              "atlas dimensions and custom base reach the hardware surface record");
        --fmtReq.texPoolBytesOverride;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"one byte short rejects the full atlas");
        ++fmtReq.texPoolBytesOverride;
        fmtReq.texBaseOffset-=4096u;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"reject overlap with the last color page");
        fmtReq.texBaseOffset=IGGT_FULL_DEPTH_OFFSET;
        fmtReq.flags|=IGGT_RENDER_FLAG_DEPTH_ENABLE;
        glyph.texWidth=glyph.texHeight=glyph.texPitchBytes=64u;
        fmtReq.texPoolBytesOverride=4096u;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"depth reservation excludes color-only layout");
        fmtReq.texBaseOffset+=32u*IGGT_FULL_PITCH_BYTES;
        check(igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"accept texture immediately after used depth rows");
        fmtReq.width=4096u; fmtReq.height=128u; fmtReq.colorFormat=IGGT_SURF_FMT_R8_UNORM;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"depth still enforces the narrower target limit");
        fmtReq.flags&=~IGGT_RENDER_FLAG_DEPTH_ENABLE;
        check(igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"accept wide R8 color-only target");
        fmtReq.texBaseOffset=IGGT_FULL_LARGE_TEX_OFFSET;
        fmtReq.texPoolBytesOverride=IGGT_FULL_LARGE_TEX_BYTES;
        glyph.texWidth=glyph.texHeight=glyph.texPitchBytes=8192u;
        check(igGtRcsFullWriteRenderImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                                          &fmtReq,nullptr,0x52435336u,0xD0000020u,&fmtWords) &&
              surf[16+8]==IGGT_FULL_LARGE_TEX_VA,"8192 R8 atlas binds the high PD window");
        glyph.texOffset=IGGT_FULL_LARGE_TEX_BYTES-glyph.texPitchBytes*glyph.texHeight;
        check(igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"atlas ends exactly at the window limit");
        glyph.texOffset+=64u;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"reject texture overrun in high PD window");
        glyph.texOffset=0u;
        {
            auto pool=std::make_unique<IgGtFullRenderRequest>(fmtReq);
            pool->flags=IGGT_FULL_FLAG_GPU_CLEAR|IGGT_FULL_FLAG_POOL_COLOR|IGGT_FULL_FLAG_READBACK_COLOR;
            pool->loadAction=IGGT_LOAD_ACTION_CLEAR;
            pool->rtPitchBytes=4096u;
            pool->texPoolBytesOverride=8192u*8192u;
            check(igGtRcsFullWriteRenderImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                  pool.get(),nullptr,0x52435346u,0xD0000020u,&fmtWords),"render after a full GPU input atlas");
            check(surf[8]==IGGT_FULL_LARGE_TEX_VA+8192u*8192u && surf[IG_GTFM_CLR_SURF_BASE/4u+8u]==surf[8] &&
                  surf[16+8]==IGGT_FULL_LARGE_TEX_VA && igGtFullColorOffset(pool.get())==IGGT_FULL_LARGE_TEX_OFFSET+8192u*8192u,
                  "draw, clear and owner readback agree on the image following the texture pool");
            pool->texPoolBytesOverride-=4096u;
            check(!igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"input atlas may not alias output");
            pool->texPoolBytesOverride=IGGT_FULL_LARGE_TEX_BYTES-4096u;
            check(!igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"pool color must fit remaining mapped pages");
            pool->texPoolBytesOverride=8192u*8192u+64u;
            check(!igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"pool color starts on a page boundary");
            pool->texPoolBytesOverride=8192u*8192u;
            pool->flags|=IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
            pool->presentWidth=1920u; pool->presentHeight=128u;
            check(!igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"display never uses a pooled offscreen attachment");
            pool->flags&=~IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
            pool->flags|=IGGT_FULL_FLAG_RESIDENT_COLOR;
            pool->residentColorOffset=0u;
            pool->texPoolBytesOverride=IGGT_FULL_LARGE_TEX_BYTES;
            check(!igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"resident target cannot sample itself");
            auto &sample=pool->draws[0];
            sample.texOffset=pool->height*pool->rtPitchBytes;
            check(igGtRcsFullWriteRenderImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                  pool.get(),nullptr,0x52435347u,0xD0000020u,&fmtWords) && surf[8]==IGGT_FULL_LARGE_TEX_VA &&
                  surf[16+8]==surf[8]+sample.texOffset,"resident color region ends immediately before input");
            sample.texOffset-=64u;
            check(!igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"resident load prevents one-line overlap");
            sample.texOffset=0u;
            pool->residentColorOffset=8192u*8192u;
            check(igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"sampled image can precede the resident attachment");
            pool->flushTexOffset=pool->residentColorOffset;
            pool->flushTexBytes=64u;
            check(!igGtRcsFullValidateRenderRequest(pool.get(),codeHeap),"reject CPU texture flush into a resident image");
        }
        fmtReq.texBaseOffset=IGGT_FULL_CODE_OFFSET;
        check(!igGtRcsFullValidateRenderRequest(&fmtReq,codeHeap),"reject texture base in code");
        IgGtFullRenderRequest badFix = req;
        badFix.draws[1].vsMvpBits[0] = 0x7FC00000u; // built-in MVP VS still enforces finite floats!
        check(!igGtRcsFullValidateRenderRequest(&badFix, codeHeap), "reject NaN in built-in fixed-function VS");
    }

    // 6. Verify Unified Selector 21 Programmable Compute Batch (SIMD8 + SIMD32 + CoreImage BTI 4 2D texture)!
    IgGtFullComputeRequest creq = {};
    creq.csCodeOffset = 0x12000u; creq.csCodeBytes = 16u;
    creq.inBufOffset = 0u; creq.inBufBytes = 65536u;
    creq.outBufOffset = 65536u; creq.outBufBytes = 65536u;
    creq.groupCountX = 2048u; creq.groupCountY = 1u; creq.threadsPerGroup = 1u;
    creq.flags = IGGT_FULL_FLAG_FLUSH_CODE; // Must NOT collide with IGGT_FULL_COMPUTE_BIND_TEX!
    creq.paramsBits[0] = 16384u; // count
    creq.paramsBits[1] = f32(2.5f);
    IGU32 compWords = 0u;
    check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                       &creq, 0x52435332u, &compWords),
          "Selector 21 programmable compute batch with FLUSH_CODE (no BIND_TEX) composed");
    check(compWords > 60u && compWords < 200u, "compute batch size in expected range");
    const IGU32 *cb = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
    check(compWords > 0u && cb[compWords - 1u] == (IG_GT_MI_OPCODE_BB_END_I915_0x0A << 23), "compute batch ends with BB_END");
    bool sawTglVfe = false;
    for (IGU32 i = 0u; i + 5u < compWords; ++i)
        if (cb[i] == 0x70000007u && cb[i + 3u] == 0x006F0100u && cb[i + 5u] == 0x07C00000u)
            sawTglVfe = true;
    check(sawTglVfe, "MEDIA_VFE_STATE sets 112 max threads (0x6F) and 0x7C0 URB size for TGL 1-DSS");

    // Non-textured SIMD32 + RAW_INDIRECT + FLUSH_CODE (matches --coreimage-bisect Step 1/2!)
    {
        IgGtFullComputeRequest rawReq = creq;
        rawReq.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_SIMD32 | IGGT_FULL_COMPUTE_RAW_INDIRECT;
        rawReq.groupCountX = 4u; rawReq.groupCountY = 4u; rawReq.threadsPerGroup = 32u;
        rawReq.indirectDataBytes = 6272u; rawReq.curbeReadRegs = 6u; rawReq.crossThreadRegs = 3u;
        IGU32 rawWords = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &rawReq, 0x52435333u, &rawWords),
              "SIMD32 + RAW_INDIRECT + FLUSH_CODE without BIND_TEX validates and composes");
    }

    // SIMD32 + CoreImage BTI 4 output texture + BTI 3 input texture!
    {
        IgGtFullComputeRequest ciReq = {};
        ciReq.csCodeOffset = 0x12000u; ciReq.csCodeBytes = 16u;
        ciReq.inBufOffset = 0u; ciReq.inBufBytes = 4096u;
        ciReq.outBufOffset = 4096u; ciReq.outBufBytes = 4096u;
        ciReq.groupCountX = 4u; ciReq.groupCountY = 16u; ciReq.threadsPerGroup = 32u;
        ciReq.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_SIMD32 |
                      IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT |
                      IGGT_FULL_COMPUTE_TEX_TILEY | IGGT_FULL_COMPUTE_SAMPLER_UNORM;
        ciReq.texOffset = 0u; ciReq.texWidth = 128u; ciReq.texHeight = 128u;
        ciReq.texPitchBytes = 512u; ciReq.texFormat = IGGT_SURF_FMT_BGRA8_UNORM; ciReq.texBti = 4u;
        ciReq.texInOffset = 65536u; ciReq.texInWidth = 128u; ciReq.texInHeight = 128u;
        ciReq.texInPitchBytes = 1024u; ciReq.texInFormat = IGGT_SURF_FMT_RGBA16_FLOAT; ciReq.texInBti = 3u;
        ciReq.indirectDataBytes = 4352u; // 8 cross-thread GRFs + 32 threads x 4 GRFs
        ciReq.curbeReadRegs = 4u;
        ciReq.crossThreadRegs = 8u;
        arena[IGGT_FULL_UNI_OFFSET / 4u + 0u] = 0xCAFEBABEu;
        arena[IGGT_FULL_UNI_OFFSET / 4u + 1000u] = 0x12345678u;
        IGU32 ciWords = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &ciReq, 0x52435334u, &ciWords),
              "CoreImage SIMD32 + BTI 4/3 TileY + RAW_INDIRECT compute batch composed");
        const IGU32 *surf = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        const IGU32 *dyn  = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
        check(arena[IGGT_FULL_UNI_OFFSET / 4u + 0u] == 0xCAFEBABEu &&
              arena[IGGT_FULL_UNI_OFFSET / 4u + 1000u] == 0x12345678u,
              "RAW_INDIRECT preserves caller-staged UNI indirect payload");
        check(dyn[2] == 0x00180000u, "Compute IDD DW2 sets DenormMode|ThreadPreemptionDisable");
        check(dyn[3] == (0x40u | (1u << 2)), "Compute IDD DW3 binds SAMPLER_STATE at +0x40 when texIn present");
        check(dyn[0x40u / 4u] == ((2u << 27) | (IGGT_FILTER_LINEAR << 17) | (IGGT_FILTER_LINEAR << 14)) &&
              ((dyn[0x40u / 4u + 3u] >> 10) & 1u) == 1u,
              "Compute SAMPLER_STATE DW0 bilinear + DW3 bit 10 NonNormalizedCoordinateEnable");
        check(dyn[4] == (0x140u | 8u), "Compute IDD binds 8-entry BTI table at +0x140");
        check(dyn[5] == (4u << 16) && dyn[7] == 8u, "Compute IDD curbeReadRegs=4 crossThreadRegs=8");
        check(dyn[6] == 32u, "Compute IDD threadsPerGroup=32");
        check(surf[0x140u / 4u + 4u] == 0xC0u, "Compute BTI[4] points to output 2D texture at +0xC0");
        check(surf[0x140u / 4u + 3u] == 0x100u, "Compute BTI[3] points to input 2D texture at +0x100");
        check(((surf[0xC0u / 4u] >> 18) & 0x1FFu) == IGGT_SURF_FMT_BGRA8_UNORM &&
              ((surf[0xC0u / 4u] >> 12) & 3u) == 3u && (surf[0xC0u / 4u] & 0x3Fu) == 0u &&
              (surf[0xC0u / 4u + 1u] & 0x7FFFu) == 32u && surf[0xC0u / 4u + 5u] == 0x00004000u,
              "Compute BTI[4] TileY BGRA8 surface state matches Gen12 typed surface write spec");
        check(((surf[0x100u / 4u] >> 18) & 0x1FFu) == IGGT_SURF_FMT_RGBA16_FLOAT, "Compute BTI[3] format RGBA16F");
        bool sawSimd32Walker = false;
        for (IGU32 i = 0u; i + 13u < ciWords; ++i)
            if (cb[i] == 0x7105000Du && cb[i + 2u] == 4352u &&
                cb[i + 4u] == ((2u << 30) | 31u) && cb[i + 13u] == 0xFFFFFFFFu)
                sawSimd32Walker = true;
        check(sawSimd32Walker, "GPGPU_WALKER emits SIMD32 + 32 threads + 4352B indirect + 0xFFFFFFFF exec mask");

        // Negative controls
        ciReq.texPitchBytes = 576u; // 64B-aligned but not 128B-aligned for TileY
        check(!igGtRcsFullValidateComputeRequest(&ciReq, codeHeap), "reject non-128B-aligned TileY compute texture pitch");
        ciReq.texPitchBytes = 512u;
        ciReq.indirectDataBytes = 48u; // not 32B aligned
        check(!igGtRcsFullValidateComputeRequest(&ciReq, codeHeap), "reject unaligned RAW_INDIRECT size");
        ciReq.indirectDataBytes = 4352u;
        ciReq.flags |= IGGT_FULL_COMPUTE_SIMD16;
        check(!igGtRcsFullValidateComputeRequest(&ciReq, codeHeap), "reject SIMD16|SIMD32 simultaneously");
        ciReq.flags &= ~IGGT_FULL_COMPUTE_SIMD16;
        ciReq.texInBti = ciReq.texBti;
        check(!igGtRcsFullValidateComputeRequest(&ciReq, codeHeap), "reject colliding texInBti == texBti");
        ciReq.texInBti = 1u;
        ciReq.flags &= ~IGGT_FULL_COMPUTE_RAW_INDIRECT;
        check(!igGtRcsFullValidateComputeRequest(&ciReq, codeHeap), "reject non-RAW_INDIRECT texInBti < 2 (reserved raw buffers)");
    }

    // Extended 12 MiB sampled texture pool (1920x1080 BGRA8 WindowServer layer compositing when !DEPTH_ENABLE)
    {
        IgGtFullRenderRequest extReq = req;
        extReq.width = 1920u;
        extReq.height = 1080u;
        extReq.flags = IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_FLUSH_TEX |
                       IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_FLAG_TEX_EXTENDED;
        extReq.drawCount = 1u;
        extReq.draws[0].depthTestEnable = 0u;
        extReq.draws[0].depthWriteEnable = 0u;
        extReq.draws[0].customViewport = 0u;
        extReq.draws[0].scissorEnable = 0u;
        extReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS | IGGT_FULL_DRAW_USE_TEX;
        extReq.draws[0].texOffset = 0u;
        extReq.draws[0].texWidth = 1920u;
        extReq.draws[0].texHeight = 1080u;
        extReq.draws[0].texPitchBytes = 7680u;
        extReq.draws[0].texFormat = IGGT_SURF_FMT_BGRA8_UNORM;
        extReq.flushTexOffset = 0u;
        extReq.flushTexBytes = 7680u * 1080u;
        IGU32 extWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &extReq, nullptr, 0x52435335u, 0xD0000020u, &extWords),
              "1920x1080 extended texture pool render pass composed when !DEPTH_ENABLE");
        const IGU32 *surf = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        check(surf[16 + 8] == IG_GTFM_DEPTH_VA && ((surf[16 + 2] & 0x3FFFu) == 1919u) &&
              (((surf[16 + 2] >> 16) & 0x3FFFu) == 1079u),
              "Extended 1920x1080 texture binds IG_GTFM_DEPTH_VA with exact dimensions");
        check(IGGT_SURF_FMT_RGBA16_FLOAT == 0x084u && igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_A8_UNORM) == 1u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RGB10A2_UNORM) == 4u,
              "Measured Gen12 surface format codes (RGBA16F=0x084, A8=0x144, RGB10A2=0x0C2)");
        extReq.flags |= IGGT_RENDER_FLAG_DEPTH_ENABLE;
        check(!igGtRcsFullValidateRenderRequest(&extReq, codeHeap),
              "reject IGGT_FULL_FLAG_TEX_EXTENDED combined with DEPTH_ENABLE");
    }

    // Present-only (0-draw) IOAccelDisplayPipe live scanout flip pass!
    {
        IgGtFullRenderRequest flipReq = {};
        flipReq.width = 1920u;
        flipReq.height = 1080u;
        flipReq.colorFormat = IGGT_SURF_FMT_BGRA8_UNORM;
        flipReq.loadAction = IGGT_LOAD_ACTION_LOAD;
        flipReq.flags = IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
        flipReq.presentX = 0u;
        flipReq.presentY = 0u;
        flipReq.presentWidth = 1920u;
        flipReq.presentHeight = 1080u;
        flipReq.drawCount = 0u;
        IgGtRcsScanoutPresentSpec flipPres = {0x000010000000ULL, 7680u, 1920u, 1080u, false};
        IGU32 flipWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &flipReq, &flipPres, 0x52435336u, 0xD0000020u, &flipWords),
              "0-draw present-only IOAccelDisplayPipe flip pass validates and composes");
        flipReq.flags = 0u;
        check(!igGtRcsFullValidateRenderRequest(&flipReq, codeHeap),
              "reject 0-draw render pass when PRESENT_SCANOUT is not set");
    }

    // Wide SBE (sbeAttrs=6) + wide PS push constants (psConstGrfs=11, CATextLayer / 1080p shadow uber-shader!)
    {
        auto wideReqP = std::make_unique<IgGtFullRenderRequest>(req);
        IgGtFullRenderRequest &wideReq = *wideReqP;
        wideReq.flags &= ~IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
        wideReq.drawCount = 1u;
        wideReq.draws[0].sbeAttrs = 6u;
        wideReq.draws[0].vsConstGrfs = 17u;
        wideReq.draws[0].vsParamsExtBits[15] = 0x40400000u; // VS GRF 5 DW7!
        wideReq.draws[0].vsParamsExtBits[103] = 0x41200000u; // VS GRF 16 DW7!
        wideReq.draws[0].psConstGrfs = 11u;
        wideReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS |
                                     IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS |
                                     IGGT_FULL_DRAW_PS_PUSH_CONSTANTS | IGGT_FULL_DRAW_PS_EXTRA_CONSTANTS;
        wideReq.draws[0].psParamsExtBits[55] = 0x3F800000u; // GRF 10 DW7!
        IGU32 wideWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &wideReq, nullptr, 0x52435337u, 0xD0000020u, &wideWords),
              "wide sbeAttrs=6 + vsConstGrfs=17 + psConstGrfs=11 draw validates and composes");
        const IGU32 *uni = arena.data() + IGGT_FULL_UNI_OFFSET / 4u;
        check(uni[128u / 4u + 15u] == 0x40400000u && uni[128u / 4u + 103u] == 0x41200000u,
              "wide vsParamsExtBits lands at UNI+128..+1023");
        check(uni[(IG_GTFM_PS_UNI_OFF + 128u) / 4u + 55u] == 0x3F800000u, "wide psParamsExtBits lands at UNI+PS_UNI_OFF+128");
        // Verify BTI[6] at +384 points BTI 2..5 -> SURFTYPE_NULL at +128 (and BTI 1 -> SURFTYPE_NULL when !useTex)
        const IGU32 *surfW = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        check(surfW[128u / 4u] == (7u << 29), "draw 0 +128 holds SURFTYPE_NULL surface state");
        check(surfW[384u / 4u + 0u] == 0u && surfW[384u / 4u + 1u] == 128u && surfW[384u / 4u + 2u] == 128u &&
              surfW[384u / 4u + 3u] == 128u && surfW[384u / 4u + 4u] == 128u && surfW[384u / 4u + 5u] == 128u,
              "draw 0 BTI[6] at +384 binds RT0=0 and unused TEX/RT1 slots to SURFTYPE_NULL(128)");
        wideReq.draws[0].sbeAttrs = 17u;
        check(!igGtRcsFullValidateRenderRequest(&wideReq, codeHeap), "reject sbeAttrs > 16");
        wideReq.draws[0].sbeAttrs = 6u;
        wideReq.draws[0].psConstGrfs = 17u;
        check(!igGtRcsFullValidateRenderRequest(&wideReq, codeHeap), "reject psConstGrfs > 16");
        wideReq.draws[0].psConstGrfs = 11u;
        wideReq.draws[0].vsConstGrfs = 33u;
        check(!igGtRcsFullValidateRenderRequest(&wideReq, codeHeap), "reject vsConstGrfs > 32");
        wideReq.draws[0].vsConstGrfs = 6u;

        // Multi-texture (4 textures: BTI 1, 3, 4, 5 + 4 samplers) & programmable-blend RT Read inter-draw flush!
        wideReq.draws[0].psConstGrfs = 4u;
        wideReq.draws[0].drawFlags |= IGGT_FULL_DRAW_USE_TEX | IGGT_FULL_DRAW_RT_READ;
        wideReq.draws[0].texOffset = 0u; wideReq.draws[0].texWidth = 64u; wideReq.draws[0].texHeight = 64u;
        wideReq.draws[0].texPitchBytes = 256u; wideReq.draws[0].texFormat = IGGT_SURF_FMT_BGRA8_UNORM;
        for (IGU32 et = 0u; et < 3u; ++et) {
            wideReq.draws[0].extraTex[et].enabled = 1u;
            wideReq.draws[0].extraTex[et].texOffset = (et + 1u) * 16384u;
            wideReq.draws[0].extraTex[et].texWidth = 32u;
            wideReq.draws[0].extraTex[et].texHeight = 32u;
            wideReq.draws[0].extraTex[et].texPitchBytes = 128u;
            wideReq.draws[0].extraTex[et].texFormat = (et == 0u) ? IGGT_SURF_FMT_RGBA8_UNORM : IGGT_SURF_FMT_R8_UNORM;
            wideReq.draws[0].extraTex[et].samplerFilter = (et & 1u) ? IGGT_FILTER_NEAREST : IGGT_FILTER_LINEAR;
            wideReq.draws[0].extraTex[et].samplerAddrMode = (et == 2u) ? IGGT_ADDR_WRAP : IGGT_ADDR_CLAMP;
        }
        IGU32 mtWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &wideReq, nullptr, 0x52435339u, 0xD0000020u, &mtWords),
              "4-texture + 4-sampler + RT_READ draw validates and composes");
        check(surfW[384u / 4u + 0u] == 0u && surfW[384u / 4u + 1u] == 64u && surfW[384u / 4u + 2u] == 128u &&
              surfW[384u / 4u + 3u] == 192u && surfW[384u / 4u + 4u] == 256u && surfW[384u / 4u + 5u] == 320u,
              "draw 0 BTI[6] binds RT0=0, TEX0=64, NULL=128, TEX1=192, TEX2=256, TEX3=320");
        const IGU32 *dynW = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
        check(((dynW[(0x5000u + 16u) / 4u] >> 17) & 7u) == IGGT_FILTER_LINEAR &&
              ((dynW[(0x5000u + 32u) / 4u] >> 17) & 7u) == IGGT_FILTER_NEAREST &&
              ((dynW[(0x5000u + 48u + 12u) / 4u] >> 6) & 7u) == IGGT_ADDR_WRAP,
              "4 independent per-draw SAMPLER_STATE entries populated at DYN+0x5000");
        bool sawRtReadPc = false;
        for (IGU32 i = 0u; i + 1u < mtWords; ++i)
            if (rb[i] == (IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004 | IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200) &&
                rb[i + 1u] == ((1u << 28) | IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000 |
                               (1u << 13) | (1u << 12) | (1u << 5) | 1u))
                sawRtReadPc = true;
        check(sawRtReadPc, "IGGT_FULL_DRAW_RT_READ emits coherent RT+DC flush PIPE_CONTROL before draw");
        wideReq.draws[0].extraTex[0].texPitchBytes = 100u; // not 64B aligned
        check(!igGtRcsFullValidateRenderRequest(&wideReq, codeHeap), "reject unaligned extraTex pitch");
        wideReq.draws[0].extraTex[0].texPitchBytes = 128u;
        wideReq.draws[0].drawFlags &= ~IGGT_FULL_DRAW_CUSTOM_PS;
        check(!igGtRcsFullValidateRenderRequest(&wideReq, codeHeap), "reject extraTex without CUSTOM_PS");
    }

    // BISECT 3 k_tex: RAW_INDIRECT allows texBti=1 + texInBti=0 (while non-RAW_INDIRECT rejects texBti < 2)
    {
        IgGtFullComputeRequest b3 = {};
        b3.csCodeOffset = 0x12000u; b3.csCodeBytes = 16u;
        b3.inBufOffset = 0u; b3.inBufBytes = 4096u;
        b3.outBufOffset = 4096u; b3.outBufBytes = 4096u;
        b3.groupCountX = 4u; b3.groupCountY = 4u; b3.threadsPerGroup = 32u;
        b3.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_SIMD32 |
                   IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT |
                   IGGT_FULL_COMPUTE_TEX_TILEY;
        b3.texOffset = 0u; b3.texWidth = 128u; b3.texHeight = 128u;
        b3.texPitchBytes = 512u; b3.texFormat = IGGT_SURF_FMT_BGRA8_UNORM; b3.texBti = 1u;
        b3.texInOffset = 65536u; b3.texInWidth = 128u; b3.texInHeight = 128u;
        b3.texInPitchBytes = 512u; b3.texInFormat = IGGT_SURF_FMT_BGRA8_UNORM; b3.texInBti = 0u;
        b3.indirectDataBytes = 4096u; b3.curbeReadRegs = 4u; b3.crossThreadRegs = 4u;
        IGU32 b3Words = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &b3, 0x52435338u, &b3Words),
              "RAW_INDIRECT compute accepts texBti=1 + texInBti=0 (BISECT 3 k_tex layout)");
        b3.flags &= ~IGGT_FULL_COMPUTE_RAW_INDIRECT;
        check(!igGtRcsFullValidateComputeRequest(&b3, codeHeap),
              "non-RAW_INDIRECT compute still rejects texBti < 2");
    }

    // Wave 14c: exact f32 GPU clear (IGGT_FULL_FLAG_CLEAR_F32), extended topologies (POINT/LINE/TRIFAN),
    // and texIn-only compute (BISECT 3 k_tex: texWidth==0, texInWidth>0)!
    {
        auto cReqP = std::make_unique<IgGtFullRenderRequest>(req);
        IgGtFullRenderRequest &cReq = *cReqP;
        cReq.width = 960u; cReq.height = 540u;
        cReq.flags = (cReq.flags & ~IGGT_HIGHRES_FLAG_PRESENT_SCANOUT) | IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_CLEAR_F32;
        cReq.loadAction = IGGT_LOAD_ACTION_CLEAR;
        cReq.colorFormat = IGGT_SURF_FMT_RGBA16_FLOAT;
        cReq.clearColorRgbaBits[0] = 0x40000000u; // HDR 2.0f
        cReq.clearColorRgbaBits[1] = 0x3E800000u; // 0.25f
        cReq.clearColorRgbaBits[2] = 0xBF000000u; // -0.5f
        cReq.clearColorRgbaBits[3] = 0x3F800000u; // 1.0f
        cReq.drawCount = 1u;
        cReq.draws[0].topology = IGGT_TOPO_LINELIST;
        cReq.draws[0].vertexCount = 2u;
        IGU32 cWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &cReq, nullptr, 0x5243533Au, 0xD0000020u, &cWords),
              "CLEAR_F32 + RGBA16F + LINELIST(2 verts) validates and composes");
        const IGU32 *clrV = arena.data() + (IGGT_FULL_DATA_OFFSET + IG_GTFM_CLEAR_QUAD_VERT * sizeof(IgGtRenderVertex3DBits)) / 4u;
        check(clrV[4] == 0x40000000u && clrV[5] == 0x3E800000u && clrV[6] == 0xBF000000u && clrV[7] == 0x3F800000u,
              "CLEAR_F32 writes exact HDR IEEE-754 float bits to clear quad (no 8-bit quantization or swap)");
        cReq.draws[0].topology = IGGT_TOPO_POINTLIST;
        cReq.draws[0].vertexCount = 1u;
        check(igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "POINTLIST(1 vert) validates");
        cReq.draws[0].topology = IGGT_TOPO_LINESTRIP;
        cReq.draws[0].vertexCount = 1u;
        check(!igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "LINESTRIP(1 vert) rejected");
        cReq.draws[0].vertexCount = 2u;
        check(igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "LINESTRIP(2 verts) validates");
        cReq.draws[0].topology = IGGT_TOPO_TRIFAN;
        cReq.draws[0].vertexCount = 3u;
        check(igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "TRIFAN(3 verts) validates");
        cReq.clearColorRgbaBits[0] = 0x7FC00000u; // NaN
        check(!igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "CLEAR_F32 rejects NaN clear float");

        // texIn-only compute dispatch (texWidth==0, texInWidth==64 @ BTI 1 with RAW_INDIRECT!)
        IgGtFullComputeRequest tiOnly = {};
        tiOnly.csCodeOffset = 0x12000u; tiOnly.csCodeBytes = 16u;
        tiOnly.inBufOffset = 0u; tiOnly.inBufBytes = 4096u;
        tiOnly.outBufOffset = 4096u; tiOnly.outBufBytes = 4096u;
        tiOnly.groupCountX = 4u; tiOnly.groupCountY = 4u; tiOnly.threadsPerGroup = 1u;
        tiOnly.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_SIMD16 |
                       IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT |
                       IGGT_FULL_COMPUTE_SAMPLER_NEAREST | IGGT_FULL_COMPUTE_SAMPLER_BORDER;
        tiOnly.texInOffset = 0u; tiOnly.texInWidth = 64u; tiOnly.texInHeight = 64u;
        tiOnly.texInPitchBytes = 256u; tiOnly.texInFormat = IGGT_SURF_FMT_BGRA8_UNORM; tiOnly.texInBti = 1u;
        tiOnly.indirectDataBytes = 64u; tiOnly.curbeReadRegs = 2u; tiOnly.crossThreadRegs = 2u;
        IGU32 tiWords = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &tiOnly, 0x5243533Bu, &tiWords),
              "texIn-only RAW_INDIRECT compute (texWidth=0, texInBti=1, NEAREST+CLAMP_BORDER) validates and composes");
        const IGU32 *cSurf = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        const IGU32 *cDyn  = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
        check(cSurf[0x140u / 4u + 1u] == 0x100u, "texIn-only compute binds BTI 1 to texIn SURFACE_STATE at +0x100");
        check(((cDyn[0x40u / 4u + 0u] >> 17) & 7u) == IGGT_FILTER_NEAREST &&
              cDyn[0x40u / 4u + 2u] == 0x80u &&
              ((cDyn[0x40u / 4u + 3u] >> 6) & 7u) == IGGT_ADDR_CLAMP_BORDER,
              "Compute SAMPLER_STATE encodes NEAREST + CLAMP_BORDER(4) + zeroed border ptr 0x80");
        cReq.clearColorRgbaBits[0] = 0x40000000u; // restore finite clear float
        cReq.draws[0].samplerAddrMode = IGGT_ADDR_CLAMP_BORDER;
        check(igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "3D render accepts CLAMP_BORDER (clampToZero)");
        cReq.draws[0].samplerAddrMode = IGGT_ADDR_MIRROR;
        check(igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "3D render accepts MIRROR");
        cReq.draws[0].samplerAddrMode = 7u;
        check(!igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "3D render rejects unknown addr mode 7");
        tiOnly.texInWidth = 0u; tiOnly.texInHeight = 0u;
        check(!igGtRcsFullValidateComputeRequest(&tiOnly, codeHeap),
              "BIND_TEX with neither texOut nor texIn is rejected");

        // Wave 15: 1920x1080 dual-texture compute (IGGT_FULL_COMPUTE_TEX_EXTENDED, 20 MiB @ IG_GTFM_COLOR_VA) + gy=1080!
        IgGtFullComputeRequest hdC = {};
        hdC.csCodeOffset = 0x12000u; hdC.csCodeBytes = 16u;
        hdC.inBufOffset = 0u; hdC.inBufBytes = 64u;
        hdC.outBufOffset = 64u; hdC.outBufBytes = 64u;
        hdC.groupCountX = 240u; hdC.groupCountY = 1080u; hdC.threadsPerGroup = 1u;
        hdC.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_SIMD16 |
                    IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT |
                    IGGT_FULL_COMPUTE_TEX_EXTENDED;
        hdC.texOffset = 0u; hdC.texWidth = 1920u; hdC.texHeight = 1080u;
        hdC.texPitchBytes = 7680u; hdC.texFormat = IGGT_SURF_FMT_BGRA8_UNORM; hdC.texBti = 4u;
        hdC.texInOffset = 0x800000u; hdC.texInWidth = 1920u; hdC.texInHeight = 1080u;
        hdC.texInPitchBytes = 7680u; hdC.texInFormat = IGGT_SURF_FMT_BGRA8_UNORM; hdC.texInBti = 5u;
        hdC.indirectDataBytes = 64u; hdC.curbeReadRegs = 2u; hdC.crossThreadRegs = 2u;
        IGU32 hdWords = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &hdC, 0x5243533Cu, &hdWords),
              "1920x1080 dual-texture TEX_EXTENDED compute (gy=1080) validates and composes");
        check(cSurf[0xC0u / 4u + 8u] == IG_GTFM_COLOR_VA && cSurf[0x100u / 4u + 8u] == IG_GTFM_COLOR_VA + 0x800000u,
              "TEX_EXTENDED compute binds texOut/texIn SURFACE_STATE VAs in 20 MiB IG_GTFM_COLOR_VA window");
        hdC.groupCountY = 2049u;
        check(!igGtRcsFullValidateComputeRequest(&hdC, codeHeap), "reject compute groupCountY > 2048");
        hdC.groupCountY = 1080u;
        hdC.texInWidth=hdC.texInHeight=0u;
        hdC.texWidth=3840u; hdC.texHeight=2160u;
        hdC.texPitchBytes=7680u; hdC.texFormat=IGGT_SURF_FMT_R16_UNORM;
        check(igGtRcsFullValidateComputeRequest(&hdC,codeHeap),"4K R16 compute surface fits extended arena");
        hdC.texPitchBytes=16384u;
        check(!igGtRcsFullValidateComputeRequest(&hdC,codeHeap),"padded 4K compute surface exceeds extended arena");
        hdC.flags|=IGGT_FULL_COMPUTE_LARGE_TEX;
        check(igGtRcsFullWriteComputeImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                                           &hdC,0x5243533Du,&hdWords) && cSurf[0xc0u/4u+8u]==IGGT_FULL_LARGE_TEX_VA &&
              igGtFullComputeTexOffset(hdC.flags)==IGGT_FULL_LARGE_TEX_OFFSET,"large compute texture GPU VA and CPU offset");
        {
            auto yuv=hdC;
            yuv.texPitchBytes=30720u; yuv.texFormat=IGGT_SURF_FMT_RGBA16_FLOAT;
            yuv.texInOffset=30720u*2160u; yuv.texInWidth=3840u; yuv.texInHeight=2160u;
            yuv.texInPitchBytes=7680u; yuv.texInFormat=IGGT_SURF_FMT_R16_UNORM;
            yuv.texIn2Offset=yuv.texInOffset+7680u*2160u;
            yuv.texIn2Width=1920u; yuv.texIn2Height=1080u;
            yuv.texIn2PitchBytes=7680u; yuv.texIn2Format=IGGT_SURF_FMT_RG16_UNORM; yuv.texIn2Bti=6u;
            check(igGtRcsFullWriteComputeImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                  &yuv,0x5243533Eu,&hdWords),"4K RGBA16F and two 10-bit video planes fit together");
            yuv.texIn2Offset=IGGT_FULL_LARGE_TEX_BYTES-7680u*1080u+4096u;
            check(!igGtRcsFullValidateComputeRequest(&yuv,codeHeap),"last video plane overflows arena by a page");
        }
        hdC.flags&=~IGGT_FULL_COMPUTE_TEX_EXTENDED;
        check(!igGtRcsFullValidateComputeRequest(&hdC,codeHeap),"large compute requires extended binding");
        hdC.flags=(hdC.flags&~IGGT_FULL_COMPUTE_LARGE_TEX)|IGGT_FULL_COMPUTE_TEX_EXTENDED;
        hdC.texPitchBytes=7680u;
        hdC.flags &= ~IGGT_FULL_COMPUTE_BIND_TEX;
        check(!igGtRcsFullValidateComputeRequest(&hdC, codeHeap), "reject TEX_EXTENDED without BIND_TEX");

        // Wave 15: Per-draw COLOR_CALC_STATE constant blend color + Reverse-Z viewport + depthBiasClamp!
        cReq.draws[0].samplerAddrMode = IGGT_ADDR_CLAMP;
        cReq.draws[0].blendEnable = 1u;
        cReq.draws[0].srcColorFactor = IGGT_BLEND_CONST_COLOR;
        cReq.draws[0].dstColorFactor = IGGT_BLEND_INV_CONST_ALPHA;
        cReq.draws[0].srcAlphaFactor = IGGT_BLEND_SRC_ALPHA_SATURATE;
        cReq.draws[0].dstAlphaFactor = IGGT_BLEND_ZERO;
        cReq.draws[0].blendConstRgbaBits[0] = 0x3E800000u; // 0.25f
        cReq.draws[0].blendConstRgbaBits[1] = 0x3F000000u; // 0.50f
        cReq.draws[0].blendConstRgbaBits[2] = 0x3F400000u; // 0.75f
        cReq.draws[0].blendConstRgbaBits[3] = 0x3F800000u; // 1.00f
        cReq.draws[0].customViewport = 1u;
        cReq.draws[0].vpOriginX = 0u; cReq.draws[0].vpOriginY = 0u;
        cReq.draws[0].vpWidth = 960u; cReq.draws[0].vpHeight = 540u;
        cReq.draws[0].vpMinDepthBits = 0u; cReq.draws[0].vpMaxDepthBits = 0x3F800000u;
        cReq.draws[0].vpScaleZBits = 0xBF800000u; // -1.0f Reverse-Z
        cReq.draws[0].vpTransZBits = 0x3F800000u; // +1.0f Reverse-Z
        cReq.draws[0].depthBiasBits = 0x3F800000u;
        cReq.draws[0].depthSlopeBiasBits = 0x40000000u;
        cReq.draws[0].depthBiasClampBits = 0x3DCCCCCDu;
        IGU32 ccWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &cReq, nullptr, 0x5243533Du, 0xD0000020u, &ccWords),
              "CONST_COLOR blend + Reverse-Z SF_CLIP_VIEWPORT + depthBiasClamp validates and composes");
        const IGU32 *dW = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
        check(dW[0] == 0u && dW[1] == 0u && dW[2] == 0u && dW[3] == 0u,
              "DYN+0 remains all-zeroed for transparent-black SAMPLER_BORDER_COLOR_STATE");
        check(dW[IG_GTFM_CC_BASE / 4u + 2u] == 0x3E800000u && dW[IG_GTFM_CC_BASE / 4u + 5u] == 0x3F800000u,
              "Per-draw COLOR_CALC_STATE at IG_GTFM_CC_BASE holds exact blendConstRgbaBits");
        check(dW[IG_GTHR_SFCLIP_BASE_OFFSET / 4u + 2u] == 0xBF800000u &&
              dW[IG_GTHR_SFCLIP_BASE_OFFSET / 4u + 5u] == 0x3F800000u,
              "SF_CLIP_VIEWPORT m22/m32 carries exact Reverse-Z vpScaleZBits/vpTransZBits");
        cReq.draws[0].blendConstRgbaBits[0] = 0x7FC00000u; // NaN
        check(!igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "reject NaN blendConstRgbaBits");

        // Wave 19: 3D SAMPLER_STATE fidelity (NON_NORMALIZED_COORDINATES, asymmetric min/mag, tcX/tcY, OVERRIDE)
        cReq.draws[0].blendConstRgbaBits[0] = 0x3E800000u;
        cReq.draws[0].samplerFilter = IGGT_FILTER_LINEAR;
        cReq.draws[0].samplerAddrMode = IGGT_ADDR_WRAP;
        cReq.draws[0].samplerFlags = IGGT_SAMPLER_FLAG_NON_NORM | IGGT_SAMPLER_FLAG_MIN_SET |
                                     IGGT_SAMPLER_FLAG_ADDR_V_SET | (IGGT_ADDR_CLAMP_BORDER << IGGT_SAMPLER_ADDR_V_SHIFT);
        cReq.draws[0].extraTex[0].enabled = 0u;
        cReq.draws[0].extraTex[0].samplerFilter = IGGT_FILTER_NEAREST;
        cReq.draws[0].extraTex[0].samplerAddrMode = IGGT_ADDR_MIRROR;
        cReq.draws[0].extraTex[0].samplerFlags = IGGT_SAMPLER_FLAG_OVERRIDE | IGGT_SAMPLER_FLAG_NON_NORM;
        IGU32 spWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &cReq, nullptr, 0x5243533Eu, 0xD0000020u, &spWords),
              "3D SAMPLER_STATE NON_NORM + asymmetric min/mag + tcX/tcY + OVERRIDE validates and composes");
        const IGU32 *s0W = dW + IG_GTFM_SAMPLER4_BASE / 4u;
        const IGU32 *s1W = s0W + 4u;
        check(((s0W[0] >> 17) & 7u) == IGGT_FILTER_LINEAR && ((s0W[0] >> 14) & 7u) == IGGT_FILTER_NEAREST &&
              ((s0W[3] >> 10) & 1u) == 1u && ((s0W[3] >> 6) & 7u) == IGGT_ADDR_WRAP &&
              ((s0W[3] >> 3) & 7u) == IGGT_ADDR_CLAMP_BORDER,
              "SAMPLER[0] encodes mag=LINEAR, min=NEAREST, NON_NORM=1, tcX=WRAP, tcY=CLAMP_BORDER");
        check(((s1W[0] >> 17) & 7u) == IGGT_FILTER_NEAREST && ((s1W[3] >> 10) & 1u) == 1u &&
              ((s1W[3] >> 6) & 7u) == IGGT_ADDR_MIRROR,
              "SAMPLER[1] emits independent OVERRIDE sampler even when extraTex[0].enabled==0");
        cReq.draws[0].samplerFlags = IGGT_SAMPLER_FLAG_OVERRIDE;
        check(!igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "reject OVERRIDE flag on primary sampler[0]");
        cReq.draws[0].samplerFlags = IGGT_SAMPLER_FLAG_ADDR_V_SET | (3u << IGGT_SAMPLER_ADDR_V_SHIFT);
        check(!igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "reject invalid tcY address mode 3 in samplerFlags");
        cReq.draws[0].samplerFlags = IGGT_SAMPLER_FLAG_MIN_LINEAR; // missing MIN_SET
        check(!igGtRcsFullValidateRenderRequest(&cReq, codeHeap), "reject MIN_LINEAR without MIN_SET");
        cReq.draws[0].samplerFlags = 0u;
        cReq.draws[0].extraTex[0].samplerFlags = 0u;

        // Wave 20: Compute SAMPLER_WRAP / SAMPLER_MIRROR + mutually-exclusive address-mode rejection!
        tiOnly.texInWidth = 64u; tiOnly.texInHeight = 64u;
        tiOnly.flags = (tiOnly.flags & ~IGGT_FULL_COMPUTE_SAMPLER_BORDER) | IGGT_FULL_COMPUTE_SAMPLER_WRAP;
        IGU32 swWords = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &tiOnly, 0x5243533Fu, &swWords),
              "Compute SAMPLER_WRAP validates and composes");
        check(((cDyn[0x40u / 4u + 3u] >> 6) & 7u) == IGGT_ADDR_WRAP && cDyn[0x40u / 4u + 2u] == 0u,
              "Compute SAMPLER_WRAP encodes TCX/Y/Z=WRAP(0)");
        tiOnly.flags = (tiOnly.flags & ~IGGT_FULL_COMPUTE_SAMPLER_WRAP) | IGGT_FULL_COMPUTE_SAMPLER_MIRROR;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &tiOnly, 0x52435340u, &swWords),
              "Compute SAMPLER_MIRROR validates and composes");
        check(((cDyn[0x40u / 4u + 3u] >> 6) & 7u) == IGGT_ADDR_MIRROR,
              "Compute SAMPLER_MIRROR encodes TCX/Y/Z=MIRROR(1)");
        tiOnly.flags |= IGGT_FULL_COMPUTE_SAMPLER_WRAP;
        check(!igGtRcsFullValidateComputeRequest(&tiOnly, codeHeap),
              "Reject mutually-exclusive Compute SAMPLER_WRAP | SAMPLER_MIRROR");

        // Wave 22: Custom PS SIMD16 (3DSTATE_PS DW6 bit 1, StartGRF0=7) + PixelShaderKillsPixel (3DSTATE_PS_EXTRA bit 25)!
        auto s16ReqP = std::make_unique<IgGtFullRenderRequest>(cReq);
        IgGtFullRenderRequest &s16Req = *s16ReqP;
        s16Req.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS |
                                    IGGT_FULL_DRAW_PS_SIMD16 | IGGT_FULL_DRAW_PS_KILLS;
        s16Req.draws[0].vsCodeOffset = 0x10000u; s16Req.draws[0].vsCodeBytes = sizeof(IG_GTR3D_MVP_VS);
        s16Req.draws[0].psCodeOffset = 0x11000u; s16Req.draws[0].psCodeBytes = sizeof(IG_GTR3D_LIT_TEX_PS);
        IGU32 s16Words = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &s16Req, nullptr, 0x52435341u, 0xD0000020u, &s16Words),
              "PS_SIMD16 + PS_KILLS validates and composes");
        const IGU32 *s16B = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
        bool sawPs16 = false, sawKills = false;
        for (IGU32 i = 0u; i + 7u < s16Words; ++i) {
            if (s16B[i] == 0x7820000Au && s16B[i + 1u] == 0x11000u &&
                (s16B[i + 6u] & 3u) == 2u && (s16B[i + 7u] >> 16) == 7u)
                sawPs16 = true;
            if (s16B[i] == 0x784F0000u && (s16B[i + 1u] & ((1u << 31) | (1u << 28))) == ((1u << 31) | (1u << 28)))
                sawKills = true;
        }
        check(sawPs16, "IGGT_FULL_DRAW_PS_SIMD16 emits 3DSTATE_PS DW6=16-pixel dispatch and DW7 StartGRF0=7");
        check(sawKills, "IGGT_FULL_DRAW_PS_KILLS emits 3DSTATE_PS_EXTRA PixelShaderKillsPixel (bit 28)");
        s16Req.draws[0].drawFlags &= ~IGGT_FULL_DRAW_CUSTOM_PS;
        check(!igGtRcsFullValidateRenderRequest(&s16Req, codeHeap),
              "Reject PS_SIMD16 / PS_KILLS without CUSTOM_PS");

        // Wave 53: Complete uncompressed Gen12 surface format coverage (integer, packed 16-bit, RGB9E5, RGBA32F).
        check(igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RGBA16_SINT) == 8u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RGBA16_UINT) == 8u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RG32_SINT) == 8u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RG32_UINT) == 8u,
              "8-bpp integer surface formats (RGBA16_SINT/UINT, RG32_SINT/UINT) report bpp=8");
        check(igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RG16_SINT) == 4u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RG16_UINT) == 4u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RGB9E5_SHAREDEXP) == 4u,
              "4-bpp surface formats (RG16_SINT/UINT, RGB9E5_SHAREDEXP) report bpp=4");
        check(igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_B5G6R5_UNORM) == 2u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_B5G5R5A1_UNORM) == 2u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_B4G4R4A4_UNORM) == 2u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RG8_SINT) == 2u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_RG8_UINT) == 2u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_R16_UINT) == 2u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_R16_SINT) == 2u &&
              igGtRcsFullSurfaceBpp(IGGT_SURF_FMT_R8_SINT) == 1u,
              "2-bpp & 1-bpp packed/integer formats (B5G6R5, B5G5R5A1, B4G4R4A4, RG8_SINT/UINT, R16_UINT/SINT, R8_SINT) report exact bpp");
        check(igGtRcsFullSurfaceBpp(0x1FFu) == 0u, "Unknown surface format 0x1FF rejected (bpp=0)");
        auto fmt53ReqP = std::make_unique<IgGtFullRenderRequest>(req);
        IgGtFullRenderRequest &fmt53Req = *fmt53ReqP;
        fmt53Req.flags &= ~IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
        fmt53Req.width = 64u; fmt53Req.height = 64u;
        fmt53Req.colorFormat = IGGT_SURF_FMT_RGBA32_FLOAT;
        fmt53Req.drawCount = 1u;
        fmt53Req.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS | IGGT_FULL_DRAW_USE_TEX;
        fmt53Req.draws[0].texWidth = 32u; fmt53Req.draws[0].texHeight = 32u;
        fmt53Req.draws[0].texPitchBytes = 64u; fmt53Req.draws[0].texFormat = IGGT_SURF_FMT_R16_UINT;
        check(igGtRcsFullValidateRenderRequest(&fmt53Req, codeHeap),
              "3D render validates RGBA32_FLOAT RT + R16_UINT sampled texture");

        // Wave 56: Compute SURFTYPE_NULL at surf+0x00, 4x SAMPLER_STATE on texOut-only BIND_TEX, & texIn2 BTI binding!
        IgGtFullComputeRequest c56 = {};
        c56.csCodeOffset = 0x12000u; c56.csCodeBytes = 16u;
        c56.inBufOffset = 0u; c56.inBufBytes = 64u;
        c56.outBufOffset = 64u; c56.outBufBytes = 64u;
        c56.groupCountX = 2u; c56.groupCountY = 2u; c56.threadsPerGroup = 1u;
        c56.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT |
                    IGGT_FULL_COMPUTE_SAMPLER_NEAREST | IGGT_FULL_COMPUTE_SAMPLER_WRAP;
        c56.texOffset = 0u; c56.texWidth = 32u; c56.texHeight = 32u;
        c56.texPitchBytes = 128u; c56.texFormat = IGGT_SURF_FMT_BGRA8_UNORM; c56.texBti = 3u;
        c56.indirectDataBytes = 64u; c56.curbeReadRegs = 2u; c56.crossThreadRegs = 2u;
        IGU32 c56Words = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &c56, 0x52435356u, &c56Words),
              "Wave 56 texOut-only BIND_TEX compute validates & composes");
        const IGU32 *s56 = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        const IGU32 *d56 = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
        check(s56[0] == (7u << 29) && s56[0x140u / 4u + 2u] == 0u && s56[0x140u / 4u + 3u] == 0xC0u,
              "Compute surf+0x00 is SURFTYPE_NULL for unbound BTI 2..7 while BTI 3 binds texOut");
        check(d56[3] == (0x40u | (1u << 2)) &&
              d56[0x40u / 4u] == d56[0x50u / 4u] &&
              d56[0x40u / 4u] == d56[0x60u / 4u] &&
              d56[0x40u / 4u] == d56[0x70u / 4u] &&
              d56[0x40u / 4u] != 0u,
              "texOut-only BIND_TEX populates IDD SamplerCount=1 and all 4 SAMPLER_STATE slots (+0x40..+0x70)");
        c56.texInOffset = 0x10000u; c56.texInWidth = 32u; c56.texInHeight = 32u;
        c56.texInPitchBytes = 128u; c56.texInFormat = IGGT_SURF_FMT_RGBA8_UNORM; c56.texInBti = 1u;
        c56.texIn2Offset = 0x20000u; c56.texIn2Width = 32u; c56.texIn2Height = 32u;
        c56.texIn2PitchBytes = 128u; c56.texIn2Format = IGGT_SURF_FMT_RGBA32_FLOAT; c56.texIn2PitchBytes = 512u;
        c56.texIn2Bti = 2u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &c56, 0x52435357u, &c56Words) &&
              s56[0x140u / 4u + 2u] == 0x180u && (s56[0x180u / 4u] >> 29) == 1u &&
              ((s56[0x180u / 4u] >> 18) & 0x1FFu) == 0x000u,
              "3-texture compute binds texIn2 RGBA32_FLOAT (HW 0x000) at surf+0x180 via BTI 2");

        // Wave 100: MRT1 (RT1 at BTI 2 + RT1 GPU clear + BLEND_STATE entries 0/1/2) + Stencil + 1920x1152!
        {
            auto mrtReqP = std::make_unique<IgGtFullRenderRequest>();
            IgGtFullRenderRequest &mrtReq = *mrtReqP;
            mrtReq.width = 128u; mrtReq.height = 128u;
            mrtReq.colorFormat = IGGT_SURF_FMT_BGRA8_UNORM;
            mrtReq.loadAction = IGGT_LOAD_ACTION_CLEAR;
            mrtReq.flags = IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_RT1_ENABLE | IGGT_FULL_FLAG_RT1_CLEAR |
                           IGGT_FULL_FLAG_READBACK_RT1 | IGGT_FULL_FLAG_STENCIL_ENABLE | IGGT_FULL_FLAG_STENCIL_CLEAR |
                           IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_FLUSH_CODE;
            mrtReq.rt1Format = IGGT_SURF_FMT_RG16_FLOAT;
            mrtReq.clearRt1RgbaBits[0] = 0x3F800000u; // 1.0f
            mrtReq.stencilOffset = IGGT_FULL_DEPTH_OFFSET + 0x10000u; // after 64 KiB 128x128 RG16F RT1
            mrtReq.clearStencil = 0xA5u;
            mrtReq.texBaseOffset = IGGT_FULL_DEPTH_OFFSET + 0x14000u;
            mrtReq.texPoolBytesOverride = IGGT_FULL_DATA_OFFSET - mrtReq.texBaseOffset;
            mrtReq.drawCount = 1u;
            mrtReq.draws[0].vertexStart = 0u; mrtReq.draws[0].vertexCount = 3u;
            mrtReq.draws[0].topology = IGGT_TOPO_TRILIST;
            mrtReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS;
            mrtReq.draws[0].vsCodeOffset = 0x10000u; mrtReq.draws[0].vsCodeBytes = sizeof(IG_GTR3D_MVP_VS);
            mrtReq.draws[0].psCodeOffset = 0x11000u; mrtReq.draws[0].psCodeBytes = sizeof(IG_GTR3D_LIT_TEX_PS);
            mrtReq.draws[0].colorWriteDisableMask = 0xFu; // RT0 write-disabled (mask pass!)
            mrtReq.draws[0].rt1BlendEnable = 1u;
            mrtReq.draws[0].rt1SrcColorFactor = IGGT_BLEND_ONE;
            mrtReq.draws[0].rt1DstColorFactor = IGGT_BLEND_INV_SRC_ALPHA;
            mrtReq.draws[0].rt1SrcAlphaFactor = IGGT_BLEND_ONE;
            mrtReq.draws[0].rt1DstAlphaFactor = IGGT_BLEND_INV_SRC_ALPHA;
            mrtReq.draws[0].stencilDw1 = (1u << 3) | (1u << 2) | (2u << 8); // stencil test + write
            mrtReq.draws[0].stencilDw2 = 0xFFFFFFFFu;
            mrtReq.draws[0].stencilDw3 = 0x00000101u;
            IGU32 mrtWords = 0u;
            check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                              &mrtReq, nullptr, 0x52435400u, 0xD0000020u, &mrtWords),
                  "Wave 100 MRT1 + RT1_CLEAR + STENCIL + dynamic texBaseOffset validates and composes");
            const IGU32 *sM = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
            const IGU32 *dM = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
            const IGU32 *bM = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
            check(sM[384u / 4u + 2u] == 448u &&
                  ((sM[448u / 4u + 0u] >> 18) & 0x1FFu) == IGGT_SURF_FMT_RG16_FLOAT &&
                  sM[448u / 4u + 8u] == IG_GTFM_DEPTH_VA,
                  "Wave 100 BTI[2] binds RT1 RG16_FLOAT RENDER_SURFACE_STATE at sBase+448 -> IG_GTFM_DEPTH_VA");
            check((dM[IG_GTHR_BLEND_BASE_OFFSET / 4u + 1u] & 0xFu) == 0xFu &&
                  ((dM[IG_GTHR_BLEND_BASE_OFFSET / 4u + 3u] >> 31) & 1u) == 1u &&
                  dM[IG_GTHR_BLEND_BASE_OFFSET / 4u + 3u] == dM[IG_GTHR_BLEND_BASE_OFFSET / 4u + 5u],
                  "Wave 100 BLEND_STATE masks RT0 (0xF) and mirrors RT1 blend in Entry 1 and Entry 2");
            auto countStencilClears = [&](IGU32 words, IGU32 value) {
                IGU32 n = 0u;
                for (IGU32 i = 0u; i + 3u < words; ++i)
                    if (bM[i] == 0x784E0002u && bM[i + 1u] == 0x4900000Cu && bM[i + 2u] == 0x00FF0000u &&
                        bM[i + 3u] == (value << 8)) ++n;
                return n;
            };
            check(countStencilClears(mrtWords, 0xA5u) == 1u, "STENCIL_CLEAR emits one GPU stencil REPLACE draw");
            {
                // Per-draw clear with the request-level flag off, e.g. a second encoder on the same target.
                auto dcReqP = std::make_unique<IgGtFullRenderRequest>(mrtReq);
                IgGtFullRenderRequest &dcReq = *dcReqP;
                dcReq.flags &= ~IGGT_FULL_FLAG_STENCIL_CLEAR;
                dcReq.drawCount = 2u;
                dcReq.draws[1] = dcReq.draws[0];
                dcReq.draws[1].drawFlags |= IGGT_FULL_DRAW_CLEAR_STENCIL | (0x05u << IGGT_FULL_DRAW_CLEAR_STENCIL_SHIFT);
                IGU32 dcWords = 0u;
                check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                                  &dcReq, nullptr, 0x52435402u, 0xD0000020u, &dcWords) &&
                      countStencilClears(dcWords, 0x05u) == 1u && countStencilClears(dcWords, 0xA5u) == 0u,
                      "Per-draw CLEAR_STENCIL emits exactly one clear with its own value");
                dcReq.draws[1].drawFlags &= ~IGGT_FULL_DRAW_CLEAR_STENCIL;
                check(!igGtRcsFullValidateRenderRequest(&dcReq, codeHeap), "Reject a stencil value without CLEAR_STENCIL");
                dcReq.draws[1].drawFlags = dcReq.draws[0].drawFlags | IGGT_FULL_DRAW_CLEAR_STENCIL;
                dcReq.flags &= ~IGGT_FULL_FLAG_STENCIL_ENABLE;
                check(!igGtRcsFullValidateRenderRequest(&dcReq, codeHeap), "Reject CLEAR_STENCIL without a stencil buffer");
                check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                                  &mrtReq, nullptr, 0x52435400u, 0xD0000020u, &mrtWords),
                      "Recompose the original request for the checks below");
            }
            bool sawStBuf = false, sawStDs = false;
            for (IGU32 i = 0u; i + 7u < mrtWords; ++i) {
                if (bM[i] == 0x78060006u && (bM[i + 1u] >> 29) == 1u && bM[i + 2u] == IGGT_FULL_ARENA_BASE_VA + mrtReq.stencilOffset)
                    sawStBuf = true;
                if (bM[i] == 0x784E0002u && (bM[i + 1u] & 0x0Cu) == 0x0Cu && bM[i + 2u] == 0xFFFFFFFFu && bM[i + 3u] == 0x00000101u)
                    sawStDs = true;
            }
            check(sawStBuf && sawStDs, "Wave 100 emits 3DSTATE_STENCIL_BUFFER (SURFTYPE_2D) and 3DSTATE_WM_DEPTH_STENCIL stencil words");
            // Gen12 (Tiger Lake) TileY S8 stencil pitches (128B x 32 rows per 4 KiB tile, 1 Bpp).
            check(igGtRcsFullStencilPitchBytes(64u) == 128u && igGtRcsFullStencilPitchBytes(128u) == 128u &&
                  igGtRcsFullStencilPitchBytes(200u) == 256u && igGtRcsFullStencilPitchBytes(288u) == 384u &&
                  igGtRcsFullStencilPitchBytes(640u) == 640u && igGtRcsFullStencilPitchBytes(1920u) == 1920u,
                  "Stencil pitch matches Gen12 TileY S8 layout");
            check(igGtRcsFullStencilBytes(64u, 32u) == 4096u && igGtRcsFullStencilBytes(288u, 128u) == 384u * 128u &&
                  igGtRcsFullStencilBytes(1920u, 1080u) == 1920u * 1088u,
                  "Stencil size is 128x32 TileY pages (4 KiB per tile)");
            // Stencil-only draw without a fragment shader: nothing dispatches, stencil state still emitted.
            mrtReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_NO_PS;
            mrtReq.draws[0].psCodeOffset = 0u; mrtReq.draws[0].psCodeBytes = 0u;
            IGU32 npWords = 0u;
            check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                              &mrtReq, nullptr, 0x52435401u, 0xD0000020u, &npWords),
                  "NO_PS stencil draw validates and composes");
            IGU32 npLast = 0u;
            for (IGU32 i = 0u; i + 7u < npWords; ++i)
                if (bM[i] == 0x7B000005u) npLast = i;
            bool npPs = false, npExtra = false, npBlend = false, npStencil = false;
            for (IGU32 i = (npLast > 48u) ? (npLast - 48u) : 0u; i < npLast; ++i) {
                if (bM[i] == 0x7820000Au) npPs = (bM[i + 6u] & 7u) == 0u;
                if (bM[i] == 0x784F0000u) npExtra = bM[i + 1u] == 0u;
                if (bM[i] == 0x784D0000u) npBlend = bM[i + 1u] == 0u;
                if (bM[i] == 0x784E0002u) npStencil = (bM[i + 1u] & 0x0Cu) == 0x0Cu;
            }
            check(npPs && npExtra && npBlend && npStencil,
                  "NO_PS emits no dispatch width, PixelShaderValid=0, HasWriteableRT=0 and keeps stencil test+write");
            mrtReq.draws[0].drawFlags |= IGGT_FULL_DRAW_CUSTOM_PS;
            check(!igGtRcsFullValidateRenderRequest(&mrtReq, codeHeap), "Reject NO_PS combined with CUSTOM_PS");
            mrtReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_NO_PS | IGGT_FULL_DRAW_PS_KILLS;
            check(!igGtRcsFullValidateRenderRequest(&mrtReq, codeHeap), "Reject NO_PS combined with PS_KILLS");
            // 1920x1152 color-only WindowServer tall RT validates (and rejects when DEPTH enabled!)
            auto tallReqP = std::make_unique<IgGtFullRenderRequest>();
            IgGtFullRenderRequest &tallReq = *tallReqP;
            tallReq.width = 1920u; tallReq.height = 1152u;
            tallReq.colorFormat = IGGT_SURF_FMT_BGRA8_UNORM;
            tallReq.loadAction = IGGT_LOAD_ACTION_CLEAR;
            tallReq.flags = IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_FLUSH_CODE;
            tallReq.drawCount = 1u;
            tallReq.draws[0].vertexStart = 0u; tallReq.draws[0].vertexCount = 3u;
            tallReq.draws[0].topology = IGGT_TOPO_TRILIST;
            tallReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS;
            tallReq.draws[0].vsCodeOffset = 0x10000u; tallReq.draws[0].vsCodeBytes = sizeof(IG_GTR3D_MVP_VS);
            tallReq.draws[0].psCodeOffset = 0x11000u; tallReq.draws[0].psCodeBytes = sizeof(IG_GTR3D_LIT_TEX_PS);
            check(igGtRcsFullValidateRenderRequest(&tallReq, codeHeap),
                  "Wave 100 color-only 1920x1152 RT validates");
            tallReq.flags |= IGGT_RENDER_FLAG_DEPTH_ENABLE;
            check(!igGtRcsFullValidateRenderRequest(&tallReq, codeHeap),
                   "Wave 100 rejects 1920x1152 when DEPTH_ENABLE set");
            {
                auto high=std::make_unique<IgGtFullRenderRequest>(tallReq);
                high->width=1840u; high->height=1200u;
                high->flags|=IGGT_FULL_FLAG_HIGH_AUX | IGGT_FULL_FLAG_STENCIL_ENABLE;
                high->stencilOffset=IGGT_FULL_HIGH_STENCIL_OFFSET;
                high->texBaseOffset=IGGT_FULL_LARGE_TEX_OFFSET;
                high->texPoolBytesOverride=IGGT_FULL_HIGH_TEX_BYTES;
                IGU32 nWords=0;
                check(igGtRcsFullWriteRenderImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                      high.get(),nullptr,0x52435349u,0xD0000020u,&nWords),"1840x1200 offscreen depth and stencil");
                bool z=false,st=false;
                for (IGU32 i=0;i+2u<nWords;++i) {
                    if (bM[i]==0x78050006u && bM[i+2u]==IGGT_FULL_HIGH_AUX_VA) z=true;
                    if (bM[i]==0x78060006u && bM[i+2u]==IGGT_FULL_HIGH_STENCIL_VA) st=true;
                }
                check(z && st,"both high attachment VAs are in the batch");
                high->texPoolBytesOverride+=4096u;
                check(!igGtRcsFullValidateRenderRequest(high.get(),codeHeap),"sampled image window overlaps depth");
                high->texPoolBytesOverride-=4096u;
                high->stencilOffset-=4096u;
                check(!igGtRcsFullValidateRenderRequest(high.get(),codeHeap),"stencil overlaps auxiliary tail");
                high->stencilOffset+=4096u;
                high->flags=(high->flags&~IGGT_RENDER_FLAG_DEPTH_ENABLE)|IGGT_FULL_FLAG_RT1_ENABLE;
                high->rt1Format=IGGT_SURF_FMT_RG16_FLOAT;
                check(igGtRcsFullWriteRenderImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                      high.get(),nullptr,0x5243534Au,0xD0000020u,&nWords) && sM[448u/4u+8u]==IGGT_FULL_HIGH_AUX_VA,
                      "high RT1 uses the auxiliary window");
                high->flags|=IGGT_RENDER_FLAG_DEPTH_ENABLE;
                check(!igGtRcsFullValidateRenderRequest(high.get(),codeHeap),"depth and RT1 still mutually exclusive");
            }
            // Wave 112: 1920x1152 + TEX_EXTENDED with texBaseOffset >= 0x880000 validates; overlapping 0x800000 rejects!
            tallReq.flags = IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_FLAG_TEX_EXTENDED;
            tallReq.texBaseOffset = 0u; tallReq.texPoolBytesOverride = 0u;
            check(!igGtRcsFullValidateRenderRequest(&tallReq, codeHeap),
                  "Wave 112 rejects 1920x1152 TEX_EXTENDED when texBaseOffset overlaps color tail");
            tallReq.texBaseOffset = IGGT_FULL_DEPTH_OFFSET + 0x80000u;
            tallReq.texPoolBytesOverride = IGGT_FULL_DATA_OFFSET - tallReq.texBaseOffset;
            check(igGtRcsFullValidateRenderRequest(&tallReq, codeHeap),
                  "Wave 112 accepts 1920x1152 TEX_EXTENDED with texBaseOffset=0x880000");
            // Wave 112: Compute wide BTI (>= 8, e.g. iconservicesagent btCount=10 BTI 9) binds table at +0x200!
            IgGtFullComputeRequest wbReq = {};
            wbReq.flags = IGGT_FULL_COMPUTE_BIND_TEX | IGGT_FULL_COMPUTE_RAW_INDIRECT;
            wbReq.csCodeOffset = 0x10000u; wbReq.csCodeBytes = sizeof(IG_GTR3D_MVP_VS);
            wbReq.inBufOffset = 0u; wbReq.inBufBytes = 4096u;
            wbReq.outBufOffset = 4096u; wbReq.outBufBytes = 4096u;
            wbReq.groupCountX = 1u; wbReq.groupCountY = 1u; wbReq.threadsPerGroup = 1u;
            wbReq.indirectDataBytes = 64u; wbReq.curbeReadRegs = 2u; wbReq.crossThreadRegs = 2u;
            wbReq.texOffset = 0u; wbReq.texWidth = 32u; wbReq.texHeight = 32u;
            wbReq.texPitchBytes = 128u; wbReq.texFormat = IGGT_SURF_FMT_RGBA8_UNORM; wbReq.texBti = 9u;
            wbReq.texInOffset = 4096u; wbReq.texInWidth = 32u; wbReq.texInHeight = 32u;
            wbReq.texInPitchBytes = 128u; wbReq.texInFormat = IGGT_SURF_FMT_RGBA8_UNORM; wbReq.texInBti = 8u;
            IGU32 wbWords = 0u;
            check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                               &wbReq, 0xD0000021u, &wbWords),
                  "Wave 112 wide compute BTI (8/9) validates and composes");
            const IGU32 *wbDyn = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
            const IGU32 *wbSurf = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
            check(wbDyn[4] == (0x200u | 31u) && wbSurf[0x200u / 4u + 9u] == 0xC0u && wbSurf[0x200u / 4u + 8u] == 0x100u,
                  "Wave 112 wide compute BTI writes 31-entry table at +0x200 with BTI[8]=0x100, BTI[9]=0xC0");
        }

        // Wave 78: SURFTYPE_1D SurfaceArray=1 (SkyLight/CoreDisplay 256x3 R16_UNORM ColorSync gamma LUT)
        auto lutReqP = std::make_unique<IgGtFullRenderRequest>(req);
        IgGtFullRenderRequest &lutReq = *lutReqP;
        lutReq.flags &= ~IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
        lutReq.drawCount = 1u;
        lutReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS | IGGT_FULL_DRAW_USE_TEX;
        lutReq.draws[0].extraTex[0].enabled = 1u;
        lutReq.draws[0].extraTex[0].texOffset = 0x100000u;
        lutReq.draws[0].extraTex[0].texWidth = 256u;
        lutReq.draws[0].extraTex[0].texHeight = 3u;
        lutReq.draws[0].extraTex[0].texPitchBytes = 512u;
        lutReq.draws[0].extraTex[0].texFormat = IGGT_SURF_FMT_R16_UNORM;
        lutReq.draws[0].extraTex[0].samplerFilter = IGGT_FILTER_LINEAR;
        lutReq.draws[0].extraTex[0].samplerAddrMode = IGGT_ADDR_CLAMP;
        lutReq.draws[0].extraTex[0].samplerFlags = IGGT_SAMPLER_FLAG_1D_ARRAY;
        IGU32 lutWords = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &lutReq, nullptr, 0x52435378u, 0xD0000020u, &lutWords),
              "Wave 78 IGGT_SAMPLER_FLAG_1D_ARRAY (256x3 R16_UNORM) validates and composes");
        const IGU32 *sLut = arena.data() + (IGGT_FULL_SURF_OFFSET + 192u) / 4u;
        check((sLut[0] >> 29) == 0u && ((sLut[0] >> 28) & 1u) == 1u &&
              ((sLut[0] >> 18) & 0x1FFu) == IGGT_SURF_FMT_R16_UNORM &&
              (sLut[1] & 0x7FFFu) == 64u && sLut[2] == 255u &&
              ((sLut[3] >> 21) & 0x7FFu) == 2u,
              "Wave 78 1D_ARRAY emits SURFTYPE_1D + SurfaceArray=1 + QPitch=64 + Height=0 + Depth=2");

        // Wave 69: 3D dispatch (groupCountZ), threadgroup SLM + BarrierEnable (IDD DW6), & GPGPU_WALKER tail masks!
        IgGtFullComputeRequest c69 = c56;
        c69.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_SIMD16 | IGGT_FULL_COMPUTE_RAW_INDIRECT;
        c69.threadsPerGroup = 8u;
        c69.groupCountX = 4u; c69.groupCountY = 3u; c69.groupCountZ = 5u;
        c69.slmSizeEnc = 5u; // 16 KiB SLM
        c69.barrierEnable = 1u;
        c69.rightExecMask = 0x0FFFu;
        c69.bottomExecMask = 0x0000FFFFu;
        IGU32 c69Words = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &c69, 0x52435369u, &c69Words),
              "Wave 69 3D+SLM+Barrier+tailMask compute validates & composes");
        const IGU32 *b69 = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
        bool sawW69Walker = false;
        for (IGU32 i = 0u; i + 14u < c69Words; ++i) {
            if (b69[i] == 0x7105000Du && b69[i + 12u] == 5u &&
                b69[i + 13u] == 0x0FFFu && b69[i + 14u] == 0x0000FFFFu)
                sawW69Walker = true;
        }
        check(d56[6] == (8u | (5u << 16) | (1u << 21)) && sawW69Walker,
              "IDD DW6 encodes tpg=8 | SLM=5(16KB) | BarrierEnable=1 and GPGPU_WALKER emits gz=5 + right/bottom masks");
        c69.slmSizeEnc = 8u;
        check(!igGtRcsFullValidateComputeRequest(&c69, codeHeap), "Reject out-of-range slmSizeEnc > 7");
        c69.slmSizeEnc = 5u; c69.rightExecMask = 0x10000u; // bit 16 exceeds SIMD16!
        check(!igGtRcsFullValidateComputeRequest(&c69, codeHeap), "Reject rightExecMask bits above SIMD16 width");
        c69.rightExecMask = 0x0FFFu;
        for (IGU32 z : {257u,288u,312u,320u,4096u}) {
            c69.groupCountZ=z;
            check(igGtRcsFullWriteComputeImage(base.data(),IG_GTHR_BASE_BYTES,arena.data(),IGGT_FULL_ARENA_BYTES,
                                              &c69,0x52435369u,&c69Words),"Compose deep 3D grid");
            bool exact=false;
            for (IGU32 i=0;i+14u<c69Words;++i) {
                if (b69[i]==0x7105000Du && b69[i+7u]==4u && b69[i+10u]==3u && b69[i+11u]==0u &&
                    b69[i+12u]==z && b69[i+13u]==c69.rightExecMask && b69[i+14u]==c69.bottomExecMask) exact=true;
            }
            check(exact,"Walker retains all Z bits, starts at zero and keeps both masks");
        }
        c69.groupCountZ=4097u;
        check(!igGtRcsFullValidateComputeRequest(&c69,codeHeap),"Reject over-policy grid depth");
        c69.groupCountX=32u; c69.groupCountY=32u; c69.groupCountZ=4096u;
        check(igGtRcsFullValidateComputeRequest(&c69,codeHeap),"Allow exactly 4194304 groups");
        c69.groupCountX=33u;
        check(!igGtRcsFullValidateComputeRequest(&c69,codeHeap),"Depth still counts against maximum grid volume");

        // Wave 70: 3DSTATE_SBE [[flat]] (DW3) + [[point_coord]] (DW2) + 3DSTATE_PS_EXTRA oDepth (DW1[27:26]) & HasUAV (DW1[12])!
        auto w70ReqP = std::make_unique<IgGtFullRenderRequest>(cReq);
        IgGtFullRenderRequest &w70Req = *w70ReqP;
        w70Req.flags = (w70Req.flags & ~(IGGT_FULL_FLAG_TEX_EXTENDED | IGGT_FULL_FLAG_FLUSH_TEX)) | IGGT_RENDER_FLAG_DEPTH_ENABLE;
        w70Req.flushTexOffset = 0u; w70Req.flushTexBytes = 0u;
        w70Req.clearDepthBits = 0x3F800000u;
        w70Req.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS |
                                    IGGT_FULL_DRAW_PS_KILLS | IGGT_FULL_DRAW_PS_HAS_UAV;
        w70Req.draws[0].vsCodeOffset = 0x10000u; w70Req.draws[0].vsCodeBytes = sizeof(IG_GTR3D_MVP_VS);
        w70Req.draws[0].psCodeOffset = 0x11000u; w70Req.draws[0].psCodeBytes = sizeof(IG_GTR3D_LIT_TEX_PS);
        w70Req.draws[0].sbePointSpriteMask = 0x00000002u;
        w70Req.draws[0].sbeConstInterpMask = 0x00000005u;
        w70Req.draws[0].psComputedDepthMode = 2u; // ON_GE ([[depth(greater)]])
        IGU32 w70Words = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &w70Req, nullptr, 0x52435370u, 0xD0000020u, &w70Words),
              "Wave 70 SBE flat/pointSprite + PS oDepth/HasUAV validates & composes");
        const IGU32 *w70B = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
        bool sawSbe70 = false, sawPsEx70 = false;
        for (IGU32 i = 0u; i + 5u < w70Words; ++i) {
            if (w70B[i] == 0x781F0004u && w70B[i + 2u] == 0x00000002u && w70B[i + 3u] == 0x00000005u)
                sawSbe70 = true;
            if (w70B[i] == 0x784F0000u &&
                (w70B[i + 1u] & ((3u << 26) | (1u << 28) | (1u << 2))) == ((2u << 26) | (1u << 28) | (1u << 2)))
                sawPsEx70 = true;
        }
        check(sawSbe70 && sawPsEx70,
              "3DSTATE_SBE emits DW2 pointSprite & DW3 flat masks; 3DSTATE_PS_EXTRA emits oDepth=ON_GE & HasUAV");
        w70Req.flags &= ~IGGT_RENDER_FLAG_DEPTH_ENABLE;
        check(!igGtRcsFullValidateRenderRequest(&w70Req, codeHeap),
              "Reject psComputedDepthMode != 0 without DEPTH_ENABLE");
        w70Req.flags |= IGGT_RENDER_FLAG_DEPTH_ENABLE;
        w70Req.draws[0].psComputedDepthMode = 4u;
        check(!igGtRcsFullValidateRenderRequest(&w70Req, codeHeap),
              "Reject psComputedDepthMode > 3");

        // Wave 73: IGGT_FULL_DRAW_RAW_VIEWPORT exact binary32 negative/oversize/Y-flipped SF_CLIP_VIEWPORT!
        w70Req.draws[0].psComputedDepthMode = 0u;
        w70Req.draws[0].customViewport = 1u;
        w70Req.draws[0].drawFlags |= IGGT_FULL_DRAW_RAW_VIEWPORT;
        w70Req.draws[0].vpScaleXBits = 0x44000000u; // +512.0f (width=1024 > 960!)
        w70Req.draws[0].vpScaleYBits = 0x43960000u; // +300.0f (positive m11 = Y-flipped!)
        w70Req.draws[0].vpTransXBits = 0x43F60000u; // +492.0f (originX = -20!)
        w70Req.draws[0].vpTransYBits = 0x43910000u; // +290.0f (originY = -10!)
        IGU32 w73Words = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES, arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &w70Req, nullptr, 0x52435373u, 0xD0000020u, &w73Words),
              "Wave 73 RAW_VIEWPORT (negative origin + oversize + Y-flipped) validates & composes");
        const IGU32 *vp73 = arena.data() + (IGGT_FULL_DYN_OFFSET + IG_GTHR_SFCLIP_BASE_OFFSET) / 4u;
        check(vp73[0] == 0x44000000u && vp73[1] == 0x43960000u &&
              vp73[3] == 0x43F60000u && vp73[4] == 0x43910000u,
              "RAW_VIEWPORT emits exact binary32 m00/m11/m30/m31 into SF_CLIP_VIEWPORT");
        w70Req.draws[0].vpScaleXBits = 0x7FC00000u; // NaN
        check(!igGtRcsFullValidateRenderRequest(&w70Req, codeHeap), "Reject NaN RAW_VIEWPORT vpScaleXBits");
        w70Req.draws[0].vpScaleXBits = 0x44000000u;
        w70Req.draws[0].customViewport = 0u;
        check(!igGtRcsFullValidateRenderRequest(&w70Req, codeHeap), "Reject RAW_VIEWPORT without customViewport");
    }

    // Waves 116-118: 6 PS textures, bti40 identity Apple BTIs (1..38 + BTI 39 SURFTYPE_NULL),
    // 16 raw PS samplers (IG_GTFM_SAMPLER16_BASE), PS scratch space (IG_GTFM_SCRATCH_VA), and 112-thread compute!
    {
        auto *w118Req = static_cast<IgGtFullRenderRequest *>(std::calloc(1, sizeof(IgGtFullRenderRequest)));
        *w118Req = req;
        w118Req->flags &= ~IGGT_HIGHRES_FLAG_PRESENT_SCANOUT;
        w118Req->drawCount = 1u;
        w118Req->draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS | IGGT_FULL_DRAW_USE_TEX;
        w118Req->draws[0].texOffset    = 0u;
        w118Req->draws[0].texWidth     = 64u;
        w118Req->draws[0].texHeight    = 64u;
        w118Req->draws[0].texPitchBytes = 256u;
        w118Req->draws[0].texFormat    = IGGT_SURF_FMT_BGRA8_UNORM;
        w118Req->draws[0].texBti       = 25u;
        w118Req->draws[0].extraTex[0].enabled = 1u;
        w118Req->draws[0].extraTex[0].texOffset = 16384u;
        w118Req->draws[0].extraTex[0].texWidth = 64u;
        w118Req->draws[0].extraTex[0].texHeight = 64u;
        w118Req->draws[0].extraTex[0].texPitchBytes = 256u;
        w118Req->draws[0].extraTex[0].texFormat = IGGT_SURF_FMT_BGRA8_UNORM;
        w118Req->draws[0].extraTex[0].samplerFilter = IGGT_FILTER_LINEAR;
        w118Req->draws[0].extraTex[0].samplerAddrMode = IGGT_ADDR_CLAMP;
        w118Req->draws[0].extraTexBti[0] = 31u;
        w118Req->draws[0].psBufs[0] = {IG_GTFM_DATA_VA, 4096u};
        w118Req->draws[0].psBufBti[0] = 20u;
        w118Req->draws[0].psSamplerRawCount = 13u;
        for (IGU32 si = 0u; si < 13u; ++si) {
            w118Req->draws[0].psSamplerRaw[si][0] = 0x10024000u;
            w118Req->draws[0].psSamplerRaw[si][1] = 0u;
            w118Req->draws[0].psSamplerRaw[si][2] = 0x12345678u; // must be zeroed to DYN+0!
            w118Req->draws[0].psSamplerRaw[si][3] = 0x0007fc92u;
        }
        w118Req->draws[0].psScratchExp = 2u; // 2 KiB/thread (enc=1)
        IGU32 w118Dw = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES,
                                          arena.data(), IGGT_FULL_ARENA_BYTES,
                                          w118Req, nullptr, 0x52451180u, 0xD0000020u, &w118Dw),
              "Wave 118 bti40 + 16 samplers + PS scratch write succeeded");
        const IGU32 *w118B = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
        const IGU32 *w118Dyn = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
        const IGU32 *w118Surf = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        bool foundSbaScratch = false, foundSamp16 = false, foundPsDw3 = false;
        IGU32 draw0BtiPtr = 0u;
        for (IGU32 i = 0u; i + 12u < w118Dw; ++i) {
            if (w118B[i] == 0x61010014u && (w118B[i + 1u] & ~0xFFFu) == IG_GTFM_SCRATCH_VA &&
                w118B[i + 12u] == (((IGGT_FULL_SCRATCH_BYTES / 4096u) << 12) | 1u))
                foundSbaScratch = true;
            if (w118B[i] == 0x782F0000u && w118B[i + 1u] == IG_GTFM_SAMPLER16_BASE)
                foundSamp16 = true;
            if (w118B[i] == 0x782A0000u && w118B[i + 1u] >= IG_GTFM_PSBUF_SURF_BASE)
                draw0BtiPtr = w118B[i + 1u];
            if (w118B[i] == 0x7820000Au && w118B[i + 1u] == w118Req->draws[0].psCodeOffset) {
                const IGU32 dw3 = w118B[i + 3u];
                const IGU32 dw4 = w118B[i + 4u];
                if (((dw3 >> 27) & 7u) == 4u && ((dw3 >> 18) & 0xFFu) == 64u && (dw3 & 0x7Fu) == 0u && (dw4 & 0xFu) == 1u)
                    foundPsDw3 = true;
            }
        }
        check(foundSbaScratch, "Wave 119 STATE_BASE_ADDRESS points GeneralStateBase at IG_GTFM_SCRATCH_VA (1.5 MiB)");
        check(foundSamp16, "Wave 119 3DSTATE_SAMPLER_STATE_POINTERS_PS uses IG_GTFM_SAMPLER16_BASE");
        check(foundPsDw3, "Wave 119 3DSTATE_PS DW3 encodes SamplerCount=4, BtiCnt=64, DW3[6:0]=0 & DW4[3:0]=1 (2KB scratch)");
        check(w118Dyn[(IG_GTFM_SAMPLER16_BASE + 12u * 16u) / 4u + 0u] == 0x10024000u &&
              w118Dyn[(IG_GTFM_SAMPLER16_BASE + 12u * 16u) / 4u + 2u] == (IG_GTFM_BORDER_COLOR_OFFSET | 0x8u),
              "Wave 119 SAMPLER_STATE[12] preserves DW2[3:0] and points border color at IG_GTFM_BORDER_COLOR_OFFSET");
        check(draw0BtiPtr >= IG_GTFM_PSBUF_SURF_BASE && draw0BtiPtr + 256u <= IG_GTFM_PSBUF_SURF_LIMIT,
              "Wave 119 bti64 allocated strictly below 64 KiB");
        if (draw0BtiPtr >= IG_GTFM_PSBUF_SURF_BASE) {
            const IGU32 *bt = w118Surf + draw0BtiPtr / 4u;
            check(bt[0] == 0u && bt[25] == 64u && bt[31] == 192u && bt[20] >= IG_GTFM_PSBUF_SURF_BASE && bt[63] == 128u,
                  "Wave 119 bti64 maps RT0@0, TEX0@25, TEX1@31, PSBUF0@20, SURFTYPE_NULL@63");
        }
        // Wave 134: 12-texture QuartzCore Liquid Glass draw (BTI[25..36] incl. extraTex[5..10] deduplicated 1x1 states!)
        for (IGU32 et = 1u; et < 11u; ++et) {
            w118Req->draws[0].extraTex[et].enabled = 1u;
            w118Req->draws[0].extraTex[et].texOffset = 32768u;
            w118Req->draws[0].extraTex[et].texWidth = 1u;
            w118Req->draws[0].extraTex[et].texHeight = 1u;
            w118Req->draws[0].extraTex[et].texPitchBytes = 64u;
            w118Req->draws[0].extraTex[et].texFormat = IGGT_SURF_FMT_BGRA8_UNORM;
            w118Req->draws[0].extraTex[et].samplerFilter = IGGT_FILTER_LINEAR;
            w118Req->draws[0].extraTex[et].samplerAddrMode = IGGT_ADDR_CLAMP;
            w118Req->draws[0].extraTexBti[et] = (et < 6u) ? (25u + et) : (26u + et); // 26..30, 32..36
        }
        check(igGtRcsFullValidateRenderRequest(w118Req, codeHeap), "Wave 134 12-texture Liquid Glass BTI[25..36] validates");
        IGU32 w134Dw = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES,
                                          arena.data(), IGGT_FULL_ARENA_BYTES,
                                          w118Req, nullptr, 0x52451340u, 0xD0000020u, &w134Dw),
              "Wave 134 12-texture Liquid Glass BTI[25..36] builds");
        IGU32 w134BtiPtr = 0u;
        for (IGU32 i = 0u; i + 1u < w134Dw; ++i)
            if (w118B[i] == 0x782A0000u && w118B[i + 1u] >= IG_GTFM_PSBUF_SURF_BASE) w134BtiPtr = w118B[i + 1u];
        check(w134BtiPtr >= IG_GTFM_PSBUF_SURF_BASE && w134BtiPtr + 256u <= IG_GTFM_PSBUF_SURF_LIMIT,
              "Wave 134 12-texture bti64 fits < 64 KiB");
        if (w134BtiPtr >= IG_GTFM_PSBUF_SURF_BASE) {
            const IGU32 *bt = w118Surf + w134BtiPtr / 4u;
            check(bt[25] == 64u && bt[31] == 192u && bt[26] == 256u &&
                  bt[32] >= IG_GTFM_PSBUF_SURF_BASE && bt[32] == bt[36] && bt[63] == 128u,
                  "Wave 134 bti64 maps BTI[25..36] and deduplicates identical extraTex[5..10] SURFACE_STATEs");
        }
        w118Req->draws[0].texBti = 63u;
        check(!igGtRcsFullValidateRenderRequest(w118Req, codeHeap), "Reject texBti >= 63");
        w118Req->draws[0].texBti = 25u;
        w118Req->draws[0].psSamplerRawCount = 17u;
        check(!igGtRcsFullValidateRenderRequest(w118Req, codeHeap), "Reject psSamplerRawCount > 16");
        w118Req->draws[0].psSamplerRawCount = 13u;
        w118Req->draws[0].psScratchExp = 5u;
        check(!igGtRcsFullValidateRenderRequest(w118Req, codeHeap), "Reject psScratchExp > 4");
        std::free(w118Req);

        // Wave 117: 112-thread SIMD8 CoreImage compute dispatch (tw=56, th=2 -> GPGPU_WALKER DW4=0x00000137, IDD DW6=112)
        IgGtFullComputeRequest c112 = creq;
        c112.flags = IGGT_FULL_FLAG_FLUSH_CODE | IGGT_FULL_COMPUTE_RAW_INDIRECT;
        c112.threadsPerGroup = 112u;
        c112.indirectDataBytes = 10880u;
        c112.curbeReadRegs = 3u;
        c112.crossThreadRegs = 3u;
        IGU32 c112Dw = 0u;
        check(igGtRcsFullWriteComputeImage(base.data(), IG_GTHR_BASE_BYTES,
                                           arena.data(), IGGT_FULL_ARENA_BYTES,
                                           &c112, 0x434F1170u, &c112Dw),
              "Wave 117 112-thread SIMD8 compute batch accepted");
        const IGU32 *c112B = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
        const IGU32 *c112Dyn = arena.data() + IGGT_FULL_DYN_OFFSET / 4u;
        bool foundW112 = false;
        for (IGU32 i = 0u; i + 5u < c112Dw; ++i) {
            if (c112B[i] == 0x7105000Du && c112B[i + 4u] == 0x00000137u) foundW112 = true;
        }
        check(foundW112 && (c112Dyn[6] & 0x3FFu) == 112u,
              "Wave 117 112-thread compute encodes tw=56/th=2 (0x137) in GPGPU_WALKER DW4 and 112 in IDD DW6");
        c112.threadsPerGroup = 67u; // prime > 64 cannot factor into <=64 x <=64
        check(!igGtRcsFullValidateComputeRequest(&c112, codeHeap), "Reject unfactorable prime threadsPerGroup=67");
        c112.threadsPerGroup = 129u;
        check(!igGtRcsFullValidateComputeRequest(&c112, codeHeap), "Reject threadsPerGroup > 128");
    }

    // Wave 135: Native hardware TileY mipmapped RT (LOD=1 of 128x64 mips=2), 0-draw GPU clear on LOD=1,
    // TileY mipmapped sampled texture, and SURFTYPE_3D sampled texture!
    {
        std::unique_ptr<IgGtFullRenderRequest> tyReqPtr(new IgGtFullRenderRequest{});
        IgGtFullRenderRequest &tyReq = *tyReqPtr;
        tyReq.width = 128u;
        tyReq.height = 64u;
        tyReq.colorFormat = IGGT_SURF_FMT_BGRA8_UNORM;
        tyReq.loadAction = IGGT_LOAD_ACTION_CLEAR;
        tyReq.clearColor = 0xFF00FF00u;
        tyReq.flags = IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_RT_TILEY |
                      IGGT_FULL_FLAG_FLUSH_TEX | IGGT_FULL_FLAG_READBACK_COLOR;
        tyReq.rtPitchBytes = 512u;
        // valid=1, mipCount-1=1 (2 mips), valign=1(4), halign=1(4), mipTail=15, lod=1 -> 64x32 active mip!
        tyReq.rtSurfMeta = 0x80015F01u;
        tyReq.drawCount = 1u;
        tyReq.draws[0] = req.draws[0];
        tyReq.draws[0].depthTestEnable = 0u;
        tyReq.draws[0].depthWriteEnable = 0u;
        tyReq.draws[0].customViewport = 0u;
        tyReq.draws[0].scissorEnable = 1u;
        tyReq.draws[0].scissorMinX = 0u; tyReq.draws[0].scissorMinY = 0u;
        tyReq.draws[0].scissorMaxX = 63u; tyReq.draws[0].scissorMaxY = 31u;
        // Primary tex: TileY 128x64 mips=2 at 4 KiB-aligned offset 0x1000
        tyReq.draws[0].drawFlags = IGGT_FULL_DRAW_CUSTOM_VS | IGGT_FULL_DRAW_CUSTOM_PS |
                                   IGGT_FULL_DRAW_USE_TEX | IGGT_FULL_DRAW_PS_NATIVE_BTI;
        tyReq.draws[0].texOffset = 0x1000u;
        tyReq.draws[0].texWidth = 128u;
        tyReq.draws[0].texHeight = 64u;
        tyReq.draws[0].texPitchBytes = 512u;
        tyReq.draws[0].texFormat = IGGT_SURF_FMT_BGRA8_UNORM;
        tyReq.draws[0].samplerFlags = IGGT_SAMPLER_FLAG_TILEY;
        tyReq.draws[0].texSurfMeta = 0x80005F01u; // mipCount-1=1, minLod=0, mipTail=15, halign=1, valign=1
        // Extra tex 0: SURFTYPE_3D 16x16x16 linear LUT at offset 0x20000
        tyReq.draws[0].extraTex[0].enabled = 1u;
        tyReq.draws[0].extraTex[0].texOffset = 0x20000u;
        tyReq.draws[0].extraTex[0].texWidth = 16u;
        tyReq.draws[0].extraTex[0].texHeight = 16u;
        tyReq.draws[0].extraTex[0].texPitchBytes = 64u;
        tyReq.draws[0].extraTex[0].texFormat = IGGT_SURF_FMT_BGRA8_UNORM;
        tyReq.draws[0].extraTex[0].samplerFilter = IGGT_FILTER_LINEAR;
        tyReq.draws[0].extraTex[0].samplerAddrMode = IGGT_ADDR_CLAMP;
        tyReq.draws[0].extraTex[0].samplerFlags = IGGT_SAMPLER_FLAG_3D;
        tyReq.draws[0].extraTex[0].texSurfMeta = 0x800F5100u; // depth-1=15 (16 slices)
        tyReq.draws[0].extraTex[0].texQPitch = 4u; // 4*4 = 16 rows/slice
        tyReq.flushTexBytes = 0x30000u;
        IGU32 tyDw = 0u;
        check(igGtRcsFullWriteRenderImage(base.data(), IG_GTHR_BASE_BYTES,
                                          arena.data(), IGGT_FULL_ARENA_BYTES,
                                          &tyReq, nullptr, 0x52431350u, 0xD0000020u, &tyDw),
              "Wave 135 TileY mipmapped RT(LOD=1) + TileY mip tex + SURFTYPE_3D LUT accepted");
        const IGU32 *tySurf = arena.data() + IGGT_FULL_SURF_OFFSET / 4u;
        const IGU32 *tyBatch = arena.data() + IGGT_FULL_BATCH_OFFSET / 4u;
        // RT0 SURFACE_STATE at sBase=0: TileMode=3 (bits 13:12), DW2=128x64, DW3=511, DW5=(15<<8)|1
        check(((tySurf[0] >> 12) & 3u) == 3u && tySurf[2] == ((63u << 16) | 127u) &&
              tySurf[3] == 511u && tySurf[5] == ((15u << 8) | 1u),
              "Wave 135 RT0 SURFACE_STATE emits TileY, base 128x64, pitch 512, and DW5 LOD=1");
        // Primary Tex SURFACE_STATE at sBase+64 (dw 16): TileY + MipCount=1
        check(((tySurf[16] >> 12) & 3u) == 3u && tySurf[16 + 5] == ((15u << 8) | 1u),
              "Wave 135 primary tex SURFACE_STATE emits TileY and MipCount=1");
        // Extra Tex 0 SURFACE_STATE at sBase+192 (dw 48): SURFTYPE_3D (2<<29), Depth-1=15, QPitch=4
        check((tySurf[48] >> 29) == 2u && (tySurf[48 + 1] & 0x7FFFu) == 4u &&
              ((tySurf[48 + 3] >> 21) & 0x7FFu) == 15u,
              "Wave 135 extra tex 0 SURFACE_STATE emits SURFTYPE_3D, Depth=16, QPitch=4");
        // 3DSTATE_DRAWING_RECTANGLE uses mip-1 dimensions 64x32!
        bool foundMipDrawRect = false;
        for (IGU32 i = 0u; i + 3u < tyDw; ++i) {
            if (tyBatch[i] == 0x79000002u && tyBatch[i + 2u] == ((31u << 16) | 63u))
                foundMipDrawRect = true;
        }
        check(foundMipDrawRect, "Wave 135 3DSTATE_DRAWING_RECTANGLE uses mip-1 dimensions 64x32");
        // 0-draw GPU clear-only on TileY LOD=1 accepted!
        tyReq.drawCount = 0u;
        tyReq.flushTexBytes = 0u;
        tyReq.flags &= ~IGGT_FULL_FLAG_FLUSH_TEX;
        check(igGtRcsFullValidateRenderRequest(&tyReq, codeHeap),
              "Wave 135 0-draw GPU clear-only on TileY LOD=1 accepted");
        // Negative controls: scissor past mip-1 bounds (64 >= 64) and unaligned TileY texOffset rejected!
        tyReq.drawCount = 1u;
        tyReq.draws[0].scissorMaxX = 64u;
        check(!igGtRcsFullValidateRenderRequest(&tyReq, codeHeap),
              "Wave 135 reject scissorMaxX=64 outside 64x32 mip-1 bounds");
        tyReq.draws[0].scissorMaxX = 63u;
        tyReq.draws[0].texOffset = 0x1040u; // not 4 KiB-aligned for TileY!
        check(!igGtRcsFullValidateRenderRequest(&tyReq, codeHeap),
              "Wave 135 reject non-4KiB-aligned TileY texture offset");
        // Wave 136: VIEW_MIP1 (minLod=1, mipCount-1=0) requires minLod+mipCount-1+1 = 2 mips (96 rows for 128x64)!
        check(igGtRcsFullSurfTotalRows(64u, 0x80005F10u, 0u, true, false) == 96u,
              "Wave 136 VIEW_MIP1 (minLod=1, mipCntM1=0) reserves full 96 TileY rows covering mip 0..1");
    }

    if (argc >= 3) {
        if (FILE *fp = std::fopen(argv[2], "wb")) {
            std::fwrite(cb, sizeof(IGU32), compWords, fp);
            std::fclose(fp);
        }
    }

    std::printf("rcs-full-metal-host-test: %d checks, %d failures (render=%u dw, compute=%u dw)\n",
                gChecks, gFails, renderWords, compWords);
    return gFails ? 1 : 0;
}
