// SPDX-License-Identifier: MIT
#ifndef IntelGtRcsTriangleABI_h
#define IntelGtRcsTriangleABI_h

// Isolated administrator client selectors for Tiger Lake RCS 3D proofs.
// Selector 15: fixed single-color proof (scalar 0 = setup only, 1 = setup + draw).
// Selector 16: parameterized GPU-rasterized RGBA triangle draw (inline struct I/O,
// both request and response strictly <= 4096 bytes so no IOMemoryDescriptor staging).
// Both operations close the isolated runtime window and release RCS + BCS + DMA.
#define IGGT_TRIANGLE_PROOF_SELECTOR 15u
#define IGGT_TRIANGLE_DRAW_SELECTOR  16u
#define IGGT_TRIANGLE_DRAW_CAPABILITY "GTRcsTriangleDrawSupported"

#define IGGT_TRIANGLE_MAX_WIDTH  32u
#define IGGT_TRIANGLE_MAX_HEIGHT 31u
#define IGGT_TRIANGLE_MAX_PIXELS 1000u

// IEEE-754 binary32 bit patterns. Kernel validates ranges with integer math only.
struct IgGtTriangleVertexBits {
    unsigned int xBits;
    unsigned int yBits;
    unsigned int rBits;
    unsigned int gBits;
    unsigned int bBits;
    unsigned int aBits;
};

struct IgGtTriangleDrawRequest {
    unsigned int width;      // 1..32
    unsigned int height;     // 1..31, width * height <= 1000
    unsigned int clearColor; // BGRA8
    unsigned int reserved;   // must be 0
    struct IgGtTriangleVertexBits vertices[3];
};

struct IgGtTriangleDrawResponse {
    unsigned int width;
    unsigned int height;
    unsigned int pitchBytes; // width * 4
    unsigned int bytes;      // width * height * 4
    unsigned int pixels[IGGT_TRIANGLE_MAX_PIXELS];
};

#endif
