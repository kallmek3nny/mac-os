// SPDX-License-Identifier: MIT
// Tiger Lake 12p1 SIMD8 lit/alpha-modulated 2D textured pixel shader.
// Payload (3DSTATE_WM BIM_PERSPECTIVE_PIXEL, 3DSTATE_PS setup start = r4):
//   r2: bary u, r3: bary v
//   r4.0..3: Attr0.x (u), r4.4..7: Attr0.y (v)
//   r5.0..3: Attr0.z (diffuse light), r5.4..7: Attr0.w (alpha scale)
// Samples BTI 1 / Sampler 0 (SAMPLE_LZ, SIMD8), modulates RGB*light and A*alpha,
// writes RGBA to RT0 (BTI 0) with EOT.
(W) mad (8|M0) r120.0<1>:f r4.3<0;0>:f r2.0<8;1>:f r4.0<0>:f
(W) mad (8|M0) r121.0<1>:f r4.7<0;0>:f r2.0<8;1>:f r4.4<0>:f
(W) mad (8|M0) r122.0<1>:f r5.3<0;0>:f r2.0<8;1>:f r5.0<0>:f
(W) mad (8|M0) r123.0<1>:f r5.7<0;0>:f r2.0<8;1>:f r5.4<0>:f
(W) mad (8|M0) r120.0<1>:f r120.0<8;1>:f r3.0<8;1>:f r4.1<0>:f {@1}
(W) mad (8|M0) r121.0<1>:f r121.0<8;1>:f r3.0<8;1>:f r4.5<0>:f
(W) mad (8|M0) r122.0<1>:f r122.0<8;1>:f r3.0<8;1>:f r5.1<0>:f
(W) mad (8|M0) r123.0<1>:f r123.0<8;1>:f r3.0<8;1>:f r5.5<0>:f
send.smpl (8|M0) r124 r120 null 0x0 0x04438001 {@1,$0}
(W) sync.nop (1|M0) null {$0.dst}
(W) mul (8|M0) r124.0<1>:f r124.0<8;8,1>:f r122.0<8;8,1>:f
(W) mul (8|M0) r125.0<1>:f r125.0<8;8,1>:f r122.0<8;8,1>:f
(W) mul (8|M0) r126.0<1>:f r126.0<8;8,1>:f r122.0<8;8,1>:f
(W) mul (8|M0) r127.0<1>:f r127.0<8;8,1>:f r123.0<8;8,1>:f
sendc.rc (8|M0) null r124 null 0x0 0x08031400 {@1,EOT}
