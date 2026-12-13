// SPDX-License-Identifier: MIT
#ifndef IntelGtRcs3dRenderABI_h
#define IntelGtRcs3dRenderABI_h

// Unified bounded Tiger Lake RCS 3D render-pass ABI (selector 17).
// Pointer-free fixed-size struct: supports multi-draw 3D meshes, 4x4 MVP
// vertex transforms, hardware D32_FLOAT TileY depth testing, hardware alpha
// blending, custom viewports/scissors, LoadActionClear/LoadActionLoad,
// 2D hardware-sampled textures (BTI 1 / Sampler 0), and multi-submission
// sessions (up to 8 passes per runtime window).
#define IGGT_RENDER_PASS_SELECTOR   17u
#define IGGT_RENDER_PASS_CAPABILITY "GTRcsRenderPassSupported"

#define IGGT_RENDER_MAX_WIDTH    32u
#define IGGT_RENDER_MAX_HEIGHT   31u
#define IGGT_RENDER_MAX_PIXELS   1000u
#define IGGT_RENDER_MAX_VERTICES 128u
#define IGGT_RENDER_MAX_DRAWS    8u
#define IGGT_RENDER_PASS_LIMIT   8u

// Load actions
#define IGGT_LOAD_ACTION_CLEAR 0u
#define IGGT_LOAD_ACTION_LOAD  1u

// Request flags
#define IGGT_RENDER_FLAG_RELEASE_AFTER 1u
#define IGGT_RENDER_FLAG_DEPTH_ENABLE  2u
#define IGGT_RENDER_FLAG_TEX_ENABLE    4u

// Primitive topologies (exact Gen12 3D_Prim_Topo_Type values)
#define IGGT_TOPO_TRILIST  4u
#define IGGT_TOPO_TRISTRIP 5u

// Fragment shader modes
#define IGGT_PS_MODE_VERTEX_COLOR   0u
#define IGGT_PS_MODE_TEXTURE_2D     1u
#define IGGT_PS_MODE_LIT_TEXTURE_2D 2u

// Cull modes (exact Gen12 3DSTATE_RASTER Cull Mode values)
#define IGGT_CULL_NONE  1u
#define IGGT_CULL_FRONT 2u
#define IGGT_CULL_BACK  3u

// Depth compare functions (exact Gen12 3D_Compare_Function values)
#define IGGT_CMP_ALWAYS   0u
#define IGGT_CMP_NEVER    1u
#define IGGT_CMP_LESS     2u
#define IGGT_CMP_EQUAL    3u
#define IGGT_CMP_LEQUAL   4u
#define IGGT_CMP_GREATER  5u
#define IGGT_CMP_NOTEQUAL 6u
#define IGGT_CMP_GEQUAL   7u

// Blend factors (exact Gen12 3D_Color_Buffer_Blend_Factor values)
#define IGGT_BLEND_ONE           1u
#define IGGT_BLEND_SRC_COLOR     2u
#define IGGT_BLEND_SRC_ALPHA     3u
#define IGGT_BLEND_DST_ALPHA     4u
#define IGGT_BLEND_DST_COLOR     5u
#define IGGT_BLEND_ZERO          17u
#define IGGT_BLEND_INV_SRC_COLOR 18u
#define IGGT_BLEND_INV_SRC_ALPHA 19u
#define IGGT_BLEND_INV_DST_ALPHA 20u
#define IGGT_BLEND_INV_DST_COLOR 21u

// Blend operations (exact Gen12 3D_Color_Buffer_Blend_Function values)
#define IGGT_BLEND_OP_ADD              0u
#define IGGT_BLEND_OP_SUBTRACT         1u
#define IGGT_BLEND_OP_REVERSE_SUBTRACT 2u
#define IGGT_BLEND_OP_MIN              3u
#define IGGT_BLEND_OP_MAX              4u

// Sampler filter / address modes (exact Gen12 SAMPLER_STATE values)
#define IGGT_FILTER_NEAREST 0u
#define IGGT_FILTER_LINEAR  1u
#define IGGT_ADDR_WRAP      0u
#define IGGT_ADDR_MIRROR    1u
#define IGGT_ADDR_CLAMP     2u

// Polygon fill modes (exact Gen12 3DSTATE_RASTER Fill Mode values)
#define IGGT_FILL_SOLID     0u
#define IGGT_FILL_WIREFRAME 1u

// Color write-disable bitmask (exact Gen12 BLEND_STATE_ENTRY DW0 bits 0..3)
#define IGGT_WRITE_DISABLE_BLUE  1u
#define IGGT_WRITE_DISABLE_GREEN 2u
#define IGGT_WRITE_DISABLE_RED   4u
#define IGGT_WRITE_DISABLE_ALPHA 8u
#define IGGT_WRITE_DISABLE_ALL   15u

// 32-byte 3D vertex as raw IEEE-754 binary32 bit patterns (no kernel FP ops).
struct IgGtRenderVertex3DBits {
    unsigned int xBits, yBits, zBits, wBits;
    unsigned int a0Bits, a1Bits, a2Bits, a3Bits; // RGBA color or (u, v, 0, 1)
};

struct IgGtRenderDrawCmd {
    unsigned int topology;         // IGGT_TOPO_TRILIST or IGGT_TOPO_TRISTRIP
    unsigned int vertexStart;      // index into request.vertices[]
    unsigned int vertexCount;      // >= 3, vertexStart + vertexCount <= request.vertexCount
    unsigned int psMode;           // IGGT_PS_MODE_VERTEX_COLOR or IGGT_PS_MODE_TEXTURE_2D

    unsigned int cullMode;         // IGGT_CULL_NONE / FRONT / BACK
    unsigned int frontCCW;         // 0 = CW, 1 = CCW
    unsigned int depthTestEnable;  // 0 or 1 (requires IGGT_RENDER_FLAG_DEPTH_ENABLE)
    unsigned int depthWriteEnable; // 0 or 1
    unsigned int depthCompareFunc; // IGGT_CMP_* (0..7)

    unsigned int blendEnable;      // 0 or 1
    unsigned int srcColorFactor;   // IGGT_BLEND_*
    unsigned int dstColorFactor;   // IGGT_BLEND_*
    unsigned int colorBlendOp;     // IGGT_BLEND_OP_*
    unsigned int srcAlphaFactor;   // IGGT_BLEND_*
    unsigned int dstAlphaFactor;   // IGGT_BLEND_*
    unsigned int alphaBlendOp;     // IGGT_BLEND_OP_*

    unsigned int scissorEnable;    // 0 or 1
    unsigned int scissorMinX;      // inclusive, <= scissorMaxX < width
    unsigned int scissorMinY;      // inclusive, <= scissorMaxY < height
    unsigned int scissorMaxX;
    unsigned int scissorMaxY;

    unsigned int customViewport;   // 0 = full target (0..width, 0..height), 1 = use viewport* below
    unsigned int vpOriginX;        // integer pixel origin (0..width-1)
    unsigned int vpOriginY;        // integer pixel origin (0..height-1)
    unsigned int vpWidth;          // 1..width - vpOriginX
    unsigned int vpHeight;         // 1..height - vpOriginY
    unsigned int vpMinDepthBits;   // IEEE-754 in [0, 1]
    unsigned int vpMaxDepthBits;   // IEEE-754 in [0, 1]

    unsigned int samplerFilter;          // IGGT_FILTER_NEAREST or IGGT_FILTER_LINEAR
    unsigned int samplerAddrMode;        // IGGT_ADDR_WRAP / MIRROR / CLAMP
    unsigned int fillMode;               // IGGT_FILL_SOLID or IGGT_FILL_WIREFRAME
    unsigned int colorWriteDisableMask;  // bitmask of IGGT_WRITE_DISABLE_* (0..15)
    unsigned int depthClipDisable;       // 0 = clip [0,1], 1 = clamp
    unsigned int depthBiasEnable;        // 0 or 1
    unsigned int depthBiasConstantBits;  // finite IEEE-754 binary32
    unsigned int depthBiasSlopeBits;     // finite IEEE-754 binary32
    unsigned int depthBiasClampBits;     // finite IEEE-754 binary32
    unsigned int reserved0;
    unsigned int reserved1;

    // 4x4 column-major MVP matrix (IEEE-754 binary32 bits, all finite).
    unsigned int mvpBits[16];
};

struct IgGtRenderPassRequest {
    unsigned int width;          // 1..32
    unsigned int height;         // 1..31, width * height <= 1000
    unsigned int loadAction;     // IGGT_LOAD_ACTION_CLEAR or IGGT_LOAD_ACTION_LOAD
    unsigned int clearColor;     // BGRA8 (used when loadAction == CLEAR)
    unsigned int clearDepthBits; // IEEE-754 in [0, 1] (used when DEPTH_ENABLE)
    unsigned int flags;          // bitmask of IGGT_RENDER_FLAG_*
    unsigned int texWidth;       // 1..32 when TEX_ENABLE, else 0
    unsigned int texHeight;      // 1..31 when TEX_ENABLE, else 0
    unsigned int vertexCount;    // 3..128
    unsigned int drawCount;      // 1..8
    unsigned int reserved0;
    unsigned int reserved1;
    struct IgGtRenderDrawCmd draws[IGGT_RENDER_MAX_DRAWS];
    struct IgGtRenderVertex3DBits vertices[IGGT_RENDER_MAX_VERTICES];
    unsigned int initialPixels[IGGT_RENDER_MAX_PIXELS]; // used when loadAction == LOAD
    unsigned int texturePixels[IGGT_RENDER_MAX_PIXELS]; // used when TEX_ENABLE
};

struct IgGtRenderPassResponse {
    unsigned int width;
    unsigned int height;
    unsigned int pitchBytes; // width * 4
    unsigned int bytes;      // width * height * 4
    unsigned int pixels[IGGT_RENDER_MAX_PIXELS];
};

#endif
