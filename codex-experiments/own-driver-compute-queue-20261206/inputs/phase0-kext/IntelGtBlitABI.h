// SPDX-License-Identifier: MIT
// Fixed-size, pointer-free userspace ABI. No raw GPU address or command input.
#ifndef IntelGtBlitABI_h
#define IntelGtBlitABI_h
// IOServiceOpen connection types; both require administrator privilege.
// Legacy handles are global and survive connection close until explicitly
// freed or the owner tears down its arena. Scoped connections accept only
// their own allocations and reclaim them on close (subject to safe retirement).
// Legacy clients retain global access, including to scoped allocations: the
// opt-in lifetime mode is not a security boundary against legacy clients.
#define IGGT_CLIENT_TYPE_LEGACY 0u
#define IGGT_CLIENT_TYPE_SCOPED 1u

#define IGGT_COPY32_SELECTOR 0
#define IGGT_FILL32_SELECTOR 1
#define IGGT_SURFACE_ALLOC32_SELECTOR 2
#define IGGT_SURFACE_FREE_SELECTOR 3
#define IGGT_SURFACE_FILL32_SELECTOR 4
#define IGGT_SURFACE_COPY32_SELECTOR 5
#define IGGT_SCANOUT_FILL32_SELECTOR 6
#define IGGT_SCANOUT_COPY32_SELECTOR 7
// GPU present path (IntelGtPresent.cpp), iggt-bringup=4 only.
#define IGGT_SCANOUT_SCROLL32_SELECTOR 8
#define IGGT_BACKBUFFER_OPEN_SELECTOR 9
#define IGGT_BACKBUFFER_FLUSH32_SELECTOR 10
#define IGGT_BACKBUFFER_CLOSE_SELECTOR 11
#define IGGT_COMPUTE_SQUARE_SELECTOR 12
#define IGGT_COMPUTE_SQUARE_LANES_SELECTOR 13
#define IGGT_COMPUTE_ABS_LANES_SELECTOR 14
#define IGGT_COMPUTE_LANES_CAPABILITY "GTRcsComputeSquareLanesSupported"
#define IGGT_COMPUTE_ABS_CAPABILITY "GTRcsComputeAbsLanesSupported"
#define IGGT_SELECTOR_COUNT 15
#define IGGT_COMPUTE_JOBS 3u
#define IGGT_COMPUTE_REQUEST_LIMIT 3u
#define IGGT_COMPUTE_LANES 64u
#define IGGT_COMPUTE_MAX_LANES (IGGT_COMPUTE_JOBS * IGGT_COMPUTE_LANES)
#define IGGT_COMPUTE_MAX_INPUT 2047
struct IgGtComputeSquareRequest {
    int inputs[IGGT_COMPUTE_JOBS][IGGT_COMPUTE_LANES];
};
struct IgGtComputeSquareResponse {
    unsigned int outputs[IGGT_COMPUTE_JOBS][IGGT_COMPUTE_LANES];
};
// The counted selectors use the same response layout as selector 12. The
// unused input and output lanes are zero, and reserved must be zero.
struct IgGtComputeLanesRequest {
    unsigned int laneCount;
    unsigned int reserved;
    struct IgGtComputeSquareRequest data;
};
#define IGGT_COPY32_ABI_VERSION 2
#define IGGT_FILL32_ABI_VERSION 1
#define IGGT_SURFACE32_ABI_VERSION 1
#define IGGT_SCANOUT32_ABI_VERSION 1
#define IGGT_SCANOUT_COPY32_ABI_VERSION 1
#define IGGT_PRESENT32_ABI_VERSION 1
// IOConnectMapMemory64() type of the shadow back buffer. Valid only on the
// connection that opened it with IGGT_BACKBUFFER_OPEN_SELECTOR.
#define IGGT_BACKBUFFER_MEMORY_TYPE 1u
#define IGGT_COPY32_MAX_BYTES (64u * 1024u)
#define IGGT_FILL32_MAX_BYTES IGGT_COPY32_MAX_BYTES
struct IgGtCopy32Request {
    unsigned int width, height, pitch, bytes;
    unsigned char pixels[IGGT_COPY32_MAX_BYTES];
};
struct IgGtCopy32Response {
    unsigned char pixels[IGGT_COPY32_MAX_BYTES];
};
struct IgGtFill32Request {
    unsigned int width, height, pitch, bytes, color;
};
struct IgGtFill32Response {
    unsigned char pixels[IGGT_FILL32_MAX_BYTES];
};

// Persistent-surface ABI. The only surface identity that crosses the user/kernel
// boundary is the opaque generation-tagged 64-bit handle. No arena page index,
// PPGTT address, IOVA, DMA address or CPU pointer is ever returned.
struct IgGtSurfaceAlloc32Request {
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
    unsigned int reserved;
};
struct IgGtSurfaceAlloc32Response {
    unsigned long long handle;
};
struct IgGtSurfaceFreeRequest {
    unsigned long long handle;
};
struct IgGtSurfaceFreeResponse {
    unsigned int released;
    unsigned int reserved;
};
struct IgGtSurfaceFill32Request {
    unsigned long long handle;
    unsigned int color;
    unsigned int reserved;
};
struct IgGtSurfaceFill32Response {
    unsigned int completed;
    unsigned int reserved;
};
struct IgGtSurfaceCopy32Request {
    unsigned long long sourceHandle;
    unsigned long long destinationHandle;
};
struct IgGtSurfaceCopy32Response {
    unsigned int completed;
    unsigned int reserved;
};

// Inherited-scanout fill (GT-1k, t-619d61). x, y, width and height are pixels
// of the pipe A plane 1 surface sampled at iggt-bringup=4. No address crosses
// the boundary. The kernel refuses unless that sample was IG_PRESENT_OK and
// x+width and y+height fit inside it. reserved must be zero.
struct IgGtScanoutFill32Request {
    unsigned int x;
    unsigned int y;
    unsigned int width;
    unsigned int height;
    unsigned int color;
    unsigned int reserved;
};
struct IgGtScanoutFill32Response {
    unsigned int completed;
    unsigned int reserved;
};

// Upload BGRA8 pixels to a rectangle of the inherited scanout. Only a linear
// XRGB8888 plane with B,G,R,X byte order is accepted; alpha is not blended.
// pitch/bytes describe the input, not the display stride. A failed multi-band
// upload may have changed earlier bands, but never reports completed = 1.
// The large request uses XNU's descriptor transport; no address crosses the ABI.
struct IgGtScanoutCopy32Request {
    unsigned int x, y, width, height, pitch, bytes, reserved;
    unsigned char pixels[IGGT_COPY32_MAX_BYTES];
};
struct IgGtScanoutCopy32Response {
    unsigned int completed;
    unsigned int reserved;
};

// Scroll: copy one rectangle of the inherited scanout to another place on it,
// in one GPU batch. Both rectangles must lie wholly inside the plane; nothing
// is clipped. Reserved fields must be zero. overlapped = 1 reports that the
// two rectangles shared pixels, the form whose result on Tiger Lake is
// documented by Intel but has not been witnessed by this project.
struct IgGtScanoutScroll32Request {
    unsigned int srcX, srcY, dstX, dstY, width, height, reserved0, reserved1;
};
struct IgGtScanoutScroll32Response {
    unsigned int completed;
    unsigned int overlapped;
};

// Shadow back buffer. OPEN allocates a driver-owned BGRX8888 buffer with the
// scanout's exact width, height and pitch and reports them; the caller then
// maps bytes of it with IOConnectMapMemory64(IGGT_BACKBUFFER_MEMORY_TYPE) and
// draws with ordinary CPU stores. FLUSH copies one rectangle of it to the same
// rectangle of the panel in one GPU batch (the kernel flushes the CPU cache
// for that rectangle first). CLOSE releases it; closing the connection does
// the same. One connection may hold the buffer at a time. No address crosses.
struct IgGtBackbufferOpenRequest {
    unsigned int reserved0, reserved1;
};
struct IgGtBackbufferOpenResponse {
    unsigned int width, height, pitch, bytes;
};
struct IgGtBackbufferFlush32Request {
    unsigned int x, y, width, height, reserved0, reserved1;
};
struct IgGtBackbufferFlush32Response {
    unsigned int completed;
    unsigned int reserved;
};
struct IgGtBackbufferCloseRequest {
    unsigned int reserved0, reserved1;
};
struct IgGtBackbufferCloseResponse {
    unsigned int released;
    unsigned int reserved;
};
#endif
