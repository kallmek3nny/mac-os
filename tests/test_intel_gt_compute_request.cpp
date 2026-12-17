// SPDX-License-Identifier: MIT
#include "IntelGtComputeRequest.h"
#include "IntelGtBlitTransport.hpp"
#include "../codex-experiments/own-driver-compute-queue-20261206/inputs/phase0-kext/IntelGtRcsCompute.hpp"
#include <climits>
#include <cstdio>

static_assert(sizeof(IgGtComputeSquareRequest) == 768);
static_assert(sizeof(IgGtComputeLanesRequest) == 776);
static_assert(sizeof(IgGtComputeSquareResponse) == 768);

static int checks;
static int failures;

static void checkValue(bool passed, const char *message)
{
    ++checks;
    if (passed) return;
    std::fprintf(stderr, "FAIL: %s\n", message);
    ++failures;
}

int main()
{
    for (unsigned lanes = 1; lanes <= 192; ++lanes) {
        IgGtComputeLanesRequest request = {};
        request.laneCount = lanes;
        for (unsigned index = 0; index < lanes; ++index)
            request.data.inputs[index / 64][index % 64] = index % 2 ? -2047 : 2047;
        const unsigned jobs = lanes <= 64 ? 1 : lanes <= 128 ? 2 : 3;
        checkValue(igGtComputeValidateLanes(&request) == jobs, "schedule valid lane count");
        if (lanes < 192) {
            request.data.inputs[lanes / 64][lanes % 64] = 1;
            checkValue(!igGtComputeValidateLanes(&request), "reject nonzero first inactive lane");
            request.data.inputs[lanes / 64][lanes % 64] = 0;
        }
        const unsigned last = lanes - 1;
        request.data.inputs[last / 64][last % 64] = 2048;
        checkValue(!igGtComputeValidateLanes(&request), "reject active value above range");
        request.data.inputs[last / 64][last % 64] = -2048;
        checkValue(!igGtComputeValidateLanes(&request), "reject active value below range");
    }
    IgGtComputeLanesRequest request = {};
    checkValue(!igGtComputeValidateLanes(nullptr), "reject missing request");
    checkValue(!igGtComputeValidateLanes(&request), "reject zero lanes");
    request.laneCount = 193;
    checkValue(!igGtComputeValidateLanes(&request), "reject 193 lanes");
    request.laneCount = UINT_MAX;
    checkValue(!igGtComputeValidateLanes(&request), "reject lane count before arithmetic overflow");
    request.laneCount = 1;
    request.reserved = 1;
    checkValue(!igGtComputeValidateLanes(&request), "reject reserved flags");

    IGGtBlitMethodShape shape = {};
    checkValue(igGtBlitMethodShape(12, &shape) && shape.inputBytes == 768 && shape.outputBytes == 768,
          "preserve selector 12 wire sizes");
    IGGtBlitTransportBuffers transport = {true, true, false, false, 776, 768, 0, 0, 0};
    checkValue(igGtBlitTransportPlan(13, &transport, &shape) &&
              shape.inputBytes == 776 && shape.outputBytes == 768,
          "accept exact inline selector 13 payload");
    checkValue(igGtBlitTransportPlan(14, &transport, &shape) &&
              shape.inputBytes == 776 && shape.outputBytes == 768,
          "accept exact inline selector 14 payload");
    checkValue(!igGtBlitTransportPlan(12, &transport, &shape), "reject selector 13 payload on legacy selector");
    transport.inputInlineBytes = 768;
    checkValue(!igGtBlitTransportPlan(13, &transport, &shape), "reject legacy payload on selector 13");
    transport.inputInlineBytes = 776;
    transport.outputInlineBytes = 767;
    checkValue(!igGtBlitTransportPlan(13, &transport, &shape), "reject undersized output");
    checkValue(!igGtBlitMethodShape(15, &shape), "reject unassigned selector");

    unsigned char kernel[IG_TGL_SQUARE_KERNEL_BYTES+1] = {};
    checkValue(!igGtRcsWriteComputeKernel(kernel, IG_TGL_SQUARE_KERNEL_BYTES-1, true) && kernel[0] == 0,
          "refuse short shader upload before writing");
    kernel[IG_TGL_SQUARE_KERNEL_BYTES] = 0x5a;
    checkValue(igGtRcsWriteComputeKernel(kernel, sizeof(kernel), false), "write square shader");
    for (unsigned index = 0; index < IG_TGL_SQUARE_KERNEL_BYTES; ++index)
        checkValue(kernel[index] == IG_TGL_SQUARE_KERNEL[index], "preserve verified square shader bytes");
    checkValue(igGtRcsWriteComputeKernel(kernel, sizeof(kernel), true), "write absolute shader");
    const unsigned char arithmetic[] = {
        0x61, 0x20, 0x18, 0x60, 0x00, 0x18, 0x13, 0x00,
        0x61, 0x21, 0x1a, 0x66, 0x00, 0x1a, 0x13, 0x00,
    };
    for (unsigned index = 0; index < IG_TGL_SQUARE_KERNEL_BYTES; ++index) {
        const unsigned char expected = index >= 0xf0 && index < 0x100
            ? arithmetic[index-0xf0] : IG_TGL_SQUARE_KERNEL[index];
        checkValue(kernel[index] == expected, "absolute shader changes only its two arithmetic instructions");
    }
    checkValue(kernel[IG_TGL_SQUARE_KERNEL_BYTES] == 0x5a, "preserve byte following shader upload");

    std::printf("\n%d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
