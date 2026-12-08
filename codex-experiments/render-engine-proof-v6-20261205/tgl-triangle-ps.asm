// SPDX-License-Identifier: MIT
// Tiger Lake SIMD8 pixel shader. Output opaque red to BGRA8 target 0.
// The four GRFs carry R, G, B and A. The render message uses the pixel mask.
(W) mov (8|M0) r124.0<1>:ud 0x3F800000:ud
(W) mov (8|M0) r125.0<1>:ud 0:ud
(W) mov (8|M0) r126.0<1>:ud 0:ud
(W) mov (8|M0) r127.0<1>:ud 0x3F800000:ud
// Single source SIMD8, last render target, headerless, four payload GRFs.
sendc.rc (8|M0) null r124 null 0x0 0x08031400 {@1,EOT}
