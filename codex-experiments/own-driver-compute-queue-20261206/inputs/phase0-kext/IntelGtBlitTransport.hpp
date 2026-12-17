// SPDX-License-Identifier: MIT
// Fixed ABI sizing for inline and IOMemoryDescriptor-backed user-client calls.
// Apple switches structures larger than 4096 bytes to out-of-line transport.
// The input and output switches are independent: FILL has an inline request
// and a descriptor-backed response, while COPY uses two descriptors.
// Pinned source and line citations: reference/apple-iokit-transport/PROVENANCE.md.
// This helper reads sizes/flags only; it never touches user memory or a GPU.
#ifndef IntelGtBlitTransport_hpp
#define IntelGtBlitTransport_hpp

#include "IntelGtBlitABI.h"

#define IGGT_TRANSPORT_INBAND_MAX_BYTES 4096u

struct IGGtBlitMethodShape {
    unsigned int inputBytes;
    unsigned int outputBytes;
};

struct IGGtBlitTransportBuffers {
    bool inputInlinePresent;
    bool outputInlinePresent;
    bool inputDescriptorPresent;
    bool outputDescriptorPresent;
    unsigned long long inputInlineBytes;
    unsigned long long outputInlineBytes;
    unsigned long long inputDescriptorBytes;
    unsigned long long outputDescriptorBytes;
    unsigned long long outputDescriptorCapacity;
};

static inline bool igGtBlitMethodShape(unsigned int selector, IGGtBlitMethodShape *out)
{
    if (!out) return false;
    IGGtBlitMethodShape shape = {};
    switch (selector) {
    case IGGT_COPY32_SELECTOR:
        shape = {sizeof(IgGtCopy32Request), sizeof(IgGtCopy32Response)};
        break;
    case IGGT_FILL32_SELECTOR:
        shape = {sizeof(IgGtFill32Request), sizeof(IgGtFill32Response)};
        break;
    case IGGT_SURFACE_ALLOC32_SELECTOR:
        shape = {sizeof(IgGtSurfaceAlloc32Request), sizeof(IgGtSurfaceAlloc32Response)};
        break;
    case IGGT_SURFACE_FREE_SELECTOR:
        shape = {sizeof(IgGtSurfaceFreeRequest), sizeof(IgGtSurfaceFreeResponse)};
        break;
    case IGGT_SURFACE_FILL32_SELECTOR:
        shape = {sizeof(IgGtSurfaceFill32Request), sizeof(IgGtSurfaceFill32Response)};
        break;
    case IGGT_SURFACE_COPY32_SELECTOR:
        shape = {sizeof(IgGtSurfaceCopy32Request), sizeof(IgGtSurfaceCopy32Response)};
        break;
    case IGGT_SCANOUT_FILL32_SELECTOR:
        shape = {sizeof(IgGtScanoutFill32Request), sizeof(IgGtScanoutFill32Response)};
        break;
    case IGGT_SCANOUT_COPY32_SELECTOR:
        shape = {sizeof(IgGtScanoutCopy32Request), sizeof(IgGtScanoutCopy32Response)};
        break;
    case IGGT_SCANOUT_SCROLL32_SELECTOR:
        shape = {sizeof(IgGtScanoutScroll32Request), sizeof(IgGtScanoutScroll32Response)};
        break;
    case IGGT_BACKBUFFER_OPEN_SELECTOR:
        shape = {sizeof(IgGtBackbufferOpenRequest), sizeof(IgGtBackbufferOpenResponse)};
        break;
    case IGGT_BACKBUFFER_FLUSH32_SELECTOR:
        shape = {sizeof(IgGtBackbufferFlush32Request), sizeof(IgGtBackbufferFlush32Response)};
        break;
    case IGGT_BACKBUFFER_CLOSE_SELECTOR:
        shape = {sizeof(IgGtBackbufferCloseRequest), sizeof(IgGtBackbufferCloseResponse)};
        break;
    case IGGT_COMPUTE_SQUARE_SELECTOR:
        shape = {sizeof(IgGtComputeSquareRequest), sizeof(IgGtComputeSquareResponse)};
        break;
    case IGGT_COMPUTE_SQUARE_LANES_SELECTOR:
    case IGGT_COMPUTE_ABS_LANES_SELECTOR:
        shape = {sizeof(IgGtComputeLanesRequest), sizeof(IgGtComputeSquareResponse)};
        break;
    default:
        return false;
    }
    *out = shape;
    return true;
}

// Size fields stay 64-bit until the exact ABI comparison. A descriptor larger
// than 4 GiB must not wrap into a valid small request. An empty in-band pointer
// may coexist with a descriptor: XNU supplies its zero-length MIG buffer too.
// Nonempty in-band data alongside a descriptor is ambiguous and is refused.
// Every refusal leaves the output shape untouched.
static inline bool igGtBlitTransportPlan(unsigned int selector,
                                         const IGGtBlitTransportBuffers *buffers,
                                         IGGtBlitMethodShape *out)
{
    if (!buffers || !out) return false;
    IGGtBlitMethodShape shape = {};
    if (!igGtBlitMethodShape(selector, &shape)) return false;
    const IGGtBlitTransportBuffers &b = *buffers;
    if (b.inputDescriptorPresent) {
        if (b.inputInlineBytes || b.inputDescriptorBytes != shape.inputBytes) return false;
    } else if (!b.inputInlinePresent || b.inputInlineBytes != shape.inputBytes ||
               b.inputInlineBytes > IGGT_TRANSPORT_INBAND_MAX_BYTES || b.inputDescriptorBytes) {
        return false;
    }
    if (b.outputDescriptorPresent) {
        if (b.outputInlineBytes || b.outputDescriptorBytes != shape.outputBytes ||
            b.outputDescriptorCapacity != shape.outputBytes) return false;
    } else if (!b.outputInlinePresent || b.outputInlineBytes != shape.outputBytes ||
               b.outputInlineBytes > IGGT_TRANSPORT_INBAND_MAX_BYTES ||
               b.outputDescriptorBytes || b.outputDescriptorCapacity) {
        return false;
    }
    *out = shape;
    return true;
}

#endif // IntelGtBlitTransport_hpp
