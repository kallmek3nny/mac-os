// SPDX-License-Identifier: MIT
#ifndef IntelGtRcs3dHighResABI_h
#define IntelGtRcs3dHighResABI_h

#include "IntelGtRcs3dRenderABI.h"

// High-resolution (up to 256x256) Tiger Lake RCS 3D render-pass ABI:
// - Selector 18: Offscreen 256x256 render pass with full BGRA8 pixel readback
//                (plus optional simultaneous direct-to-scanout live present).
// - Selector 19: High-FPS 256x256 render pass + direct RCS0 hardware-scaled
//                presentation onto the live Stage 4 inherited eDP scanout
//                (tiny 48-byte response, zero 256 KiB readback copy).
#define IGGT_HIGHRES_RENDER_SELECTOR    18u
#define IGGT_HIGHRES_PRESENT_SELECTOR   19u
#define IGGT_HIGHRES_RENDER_CAPABILITY  "GTRcsHighResRenderSupported"
#define IGGT_LIVE_PRESENT_CAPABILITY    "GTRcsLivePresentSupported"

#define IGGT_HIGHRES_MAX_DIM        256u
#define IGGT_HIGHRES_MAX_PIXELS     (IGGT_HIGHRES_MAX_DIM * IGGT_HIGHRES_MAX_DIM)
#define IGGT_HIGHRES_MAX_TEX_DIM    64u
#define IGGT_HIGHRES_MAX_TEX_PIXELS (IGGT_HIGHRES_MAX_TEX_DIM * IGGT_HIGHRES_MAX_TEX_DIM)
#define IGGT_HIGHRES_MAX_DRAWS      16u
#define IGGT_HIGHRES_MAX_VERTICES   512u
#define IGGT_HIGHRES_PASS_LIMIT     240u

// Additional request flags (combine with IGGT_RENDER_FLAG_*)
#define IGGT_HIGHRES_FLAG_PRESENT_SCANOUT 8u  // Blit rendered target directly onto live eDP scanout
#define IGGT_HIGHRES_FLAG_PRESENT_LINEAR  16u // Use bilinear filter when scaling onto live scanout
#define IGGT_HIGHRES_FLAG_KEEP_TEXTURE    32u // Reuse previously uploaded 2D texture in GPU memory

struct IgGtHighResPassRequest {
    unsigned int width;          // 1..256
    unsigned int height;         // 1..256
    unsigned int loadAction;     // IGGT_LOAD_ACTION_CLEAR or IGGT_LOAD_ACTION_LOAD (reuses prior GPU color target)
    unsigned int clearColor;     // BGRA8
    unsigned int clearDepthBits; // IEEE-754 in [0, 1]
    unsigned int flags;          // IGGT_RENDER_FLAG_* | IGGT_HIGHRES_FLAG_*
    unsigned int texWidth;       // 1..64 when TEX_ENABLE
    unsigned int texHeight;      // 1..64 when TEX_ENABLE
    unsigned int vertexCount;    // 3..512
    unsigned int drawCount;      // 1..16
    unsigned int presentX;       // Screen X (must be multiple of 16 for 64B alignment)
    unsigned int presentY;       // Screen Y
    unsigned int presentWidth;   // Screen rect width (1..1024, inside scanout)
    unsigned int presentHeight;  // Screen rect height (1..1024, inside scanout)
    unsigned int reserved0;
    unsigned int reserved1;
    struct IgGtRenderDrawCmd draws[IGGT_HIGHRES_MAX_DRAWS];
    struct IgGtRenderVertex3DBits vertices[IGGT_HIGHRES_MAX_VERTICES];
    unsigned int texturePixels[IGGT_HIGHRES_MAX_TEX_PIXELS]; // 64x64 BGRA8 (16 KiB)
};

struct IgGtHighResPassResponse {
    unsigned int width;
    unsigned int height;
    unsigned int pitchBytes; // width * 4
    unsigned int bytes;      // width * height * 4
    unsigned int presented;  // 0 or 1
    unsigned int presentX;
    unsigned int presentY;
    unsigned int presentWidth;
    unsigned int presentHeight;
    unsigned int passIndex;
    unsigned int reserved0;
    unsigned int reserved1;
    unsigned int pixels[IGGT_HIGHRES_MAX_PIXELS]; // 256 KiB
};

struct IgGtHighResPresentResponse {
    unsigned int width;
    unsigned int height;
    unsigned int presented;     // 1 on success
    unsigned int presentX;
    unsigned int presentY;
    unsigned int presentWidth;
    unsigned int presentHeight;
    unsigned int scanoutWidth;
    unsigned int scanoutHeight;
    unsigned int passIndex;
    unsigned int reserved0;
    unsigned int reserved1;
};

#endif
