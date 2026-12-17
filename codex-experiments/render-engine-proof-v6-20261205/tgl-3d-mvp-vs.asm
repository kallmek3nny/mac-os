// SPDX-License-Identifier: MIT
// Tiger Lake 12p1 SIMD8 vertex shader with 4x4 column-major MVP transform.
// Push constants (3DSTATE_CONSTANT_ALL, 2 GRFs = 64 bytes):
//   r2.0..3: col0, r2.4..7: col1, r3.0..3: col2, r3.4..7: col3
// Packed vertex inputs (3DSTATE_VS start GRF = r4, 1 URB read unit = 8 GRFs):
//   r4..r7: pos (x, y, z, w); r8..r11: varying 0 (RGBA color or UV coords)
// Outputs two bounded URB writes (each <= 8 data phases):
//   1. Slot 0..1 (offset 0): zero VUE header + clip-space M * pos
//   2. Slot 2    (offset 2): varying 0 (r8..r11), EOT
(W) mov (8|M0) r112.0<1>:ud r1.0<8;8,1>:ud
(W) mov (8|M0) r113.0<1>:ud 0:ud
(W) mov (8|M0) r114.0<1>:ud 0:ud
(W) mov (8|M0) r115.0<1>:ud 0:ud
(W) mov (8|M0) r116.0<1>:ud 0:ud
(W) mul (8|M0) r117.0<1>:f  r4.0<8;8,1>:f  r2.0<0;1,0>:f
(W) mul (8|M0) r118.0<1>:f  r4.0<8;8,1>:f  r2.1<0;1,0>:f
(W) mul (8|M0) r119.0<1>:f  r4.0<8;8,1>:f  r2.2<0;1,0>:f
(W) mul (8|M0) r120.0<1>:f  r4.0<8;8,1>:f  r2.3<0;1,0>:f
(W) mad (8|M0) r117.0<1>:f  r117.0<8;1>:f  r5.0<8;1>:f  r2.4<0>:f {@1}
(W) mad (8|M0) r118.0<1>:f  r118.0<8;1>:f  r5.0<8;1>:f  r2.5<0>:f
(W) mad (8|M0) r119.0<1>:f  r119.0<8;1>:f  r5.0<8;1>:f  r2.6<0>:f
(W) mad (8|M0) r120.0<1>:f  r120.0<8;1>:f  r5.0<8;1>:f  r2.7<0>:f
(W) mad (8|M0) r117.0<1>:f  r117.0<8;1>:f  r6.0<8;1>:f  r3.0<0>:f {@1}
(W) mad (8|M0) r118.0<1>:f  r118.0<8;1>:f  r6.0<8;1>:f  r3.1<0>:f
(W) mad (8|M0) r119.0<1>:f  r119.0<8;1>:f  r6.0<8;1>:f  r3.2<0>:f
(W) mad (8|M0) r120.0<1>:f  r120.0<8;1>:f  r6.0<8;1>:f  r3.3<0>:f
(W) mad (8|M0) r117.0<1>:f  r117.0<8;1>:f  r7.0<8;1>:f  r3.4<0>:f {@1}
(W) mad (8|M0) r118.0<1>:f  r118.0<8;1>:f  r7.0<8;1>:f  r3.5<0>:f
(W) mad (8|M0) r119.0<1>:f  r119.0<8;1>:f  r7.0<8;1>:f  r3.6<0>:f
(W) mad (8|M0) r120.0<1>:f  r120.0<8;1>:f  r7.0<8;1>:f  r3.7<0>:f
send.urb (8|M0) null r112 null 0x0 0x12080007 {@1,$0}
(W) mov (8|M0) r121.0<1>:ud r1.0<8;8,1>:ud
(W) mov (8|M0) r122.0<1>:ud r8.0<8;8,1>:ud
(W) mov (8|M0) r123.0<1>:ud r9.0<8;8,1>:ud
(W) mov (8|M0) r124.0<1>:ud r10.0<8;8,1>:ud
(W) mov (8|M0) r125.0<1>:ud r11.0<8;8,1>:ud
(W) sync.nop (1|M0) null {$0.src}
send.urb (8|M0) null r121 null 0x0 0x0A080027 {@1,EOT}
