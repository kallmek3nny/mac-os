// SPDX-License-Identifier: MIT
#pragma once

// A single source for the replay and the two fixed 12p1 kernels in the driver.
#define IGGT_TRANSFER_SOURCE \
    "#include <metal_stdlib>\nusing namespace metal;\n" \
    "kernel void transfer(device const uint *a [[buffer(0)]], device uint *b [[buffer(1)]]," \
    " uint i [[thread_position_in_grid]]) { b[i]=a[i]; }\n" \
    "kernel void paint(device const uint *a [[buffer(0)]], device uint *b [[buffer(1)]]," \
    " constant uint4 *p [[buffer(2)]], uint i [[thread_position_in_grid]]) { b[i]=p[0].x; }"
