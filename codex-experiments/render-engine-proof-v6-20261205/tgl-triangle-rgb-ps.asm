// SPDX-License-Identifier: MIT
// Tiger Lake SIMD8 pixel shader with hardware barycentric RGBA interpolation.
// Payload (3DSTATE_WM BIM_PERSPECTIVE_PIXEL, 3DSTATE_PS setup start = r4):
//   r0: header, r1: subspan coords/masks, r2: bary u, r3: bary v
//   r4: Attr0.R (a1-a0, a2-a0, -, a0) in .0..3; Attr0.G in .4..7
//   r5: Attr0.B (a1-a0, a2-a0, -, a0) in .0..3; Attr0.A in .4..7
// Formula per channel: sat(a0 + u * (a1 - a0) + v * (a2 - a0)).
(W) mad (8|M0) r124.0<1>:f r4.3<0;0>:f r2.0<8;1>:f r4.0<0>:f
(W) mad (8|M0) r125.0<1>:f r4.7<0;0>:f r2.0<8;1>:f r4.4<0>:f
(W) mad (8|M0) r126.0<1>:f r5.3<0;0>:f r2.0<8;1>:f r5.0<0>:f
(W) mad (8|M0) r127.0<1>:f r5.7<0;0>:f r2.0<8;1>:f r5.4<0>:f
(W) mad (8|M0) (sat)r124.0<1>:f r124.0<8;1>:f r3.0<8;1>:f r4.1<0>:f {@1}
(W) mad (8|M0) (sat)r125.0<1>:f r125.0<8;1>:f r3.0<8;1>:f r4.5<0>:f
(W) mad (8|M0) (sat)r126.0<1>:f r126.0<8;1>:f r3.0<8;1>:f r5.1<0>:f
(W) mad (8|M0) (sat)r127.0<1>:f r127.0<8;1>:f r3.0<8;1>:f r5.5<0>:f
// Single source SIMD8, last render target, headerless, four payload GRFs.
sendc.rc (8|M0) null r124 null 0x0 0x08031400 {@1,EOT}
