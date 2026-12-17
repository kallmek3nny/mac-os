// SPDX-License-Identifier: MIT
// Tiger Lake 12p1 SIMD8 textured pixel shader.
// Payload (3DSTATE_WM BIM_PERSPECTIVE_PIXEL, 3DSTATE_PS setup start = r4):
//   r2: bary u, r3: bary v
//   r4.0..3: Attr0.x (u plane), r4.4..7: Attr0.y (v plane)
// Samples 2D texture at BTI 1 with Sampler 0 (SAMPLE_LZ, SIMD8), writes RT0 (BTI 0).
(W) mad (8|M0) r120.0<1>:f r4.3<0;0>:f r2.0<8;1>:f r4.0<0>:f
(W) mad (8|M0) r121.0<1>:f r4.7<0;0>:f r2.0<8;1>:f r4.4<0>:f
(W) mad (8|M0) r120.0<1>:f r120.0<8;1>:f r3.0<8;1>:f r4.1<0>:f {@1}
(W) mad (8|M0) r121.0<1>:f r121.0<8;1>:f r3.0<8;1>:f r4.5<0>:f
// SIMD8 SAMPLE_LZ, BTI 1, Sampler 0, mlen=2 (r120..r121), rlen=4 (r124..r127).
send.smpl (8|M0) r124 r120 null 0x0 0x04438001 {@1,$0}
(W) sync.nop (1|M0) null {$0.dst}
sendc.rc (8|M0) null r124 null 0x0 0x08031400 {@1,EOT}
