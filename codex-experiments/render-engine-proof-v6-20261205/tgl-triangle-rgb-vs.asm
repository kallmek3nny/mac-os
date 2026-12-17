// SPDX-License-Identifier: MIT
// Tiger Lake SIMD8 vertex shader for a per-vertex RGBA colored triangle.
// Dispatch starts packed attributes at r2: (r2, r3) = XY, (r4..r7) = RGBA.
// Two bounded URB writes (each <= 8 data phases per PRM limit):
//   1. Slot 0..1 (global offset 0): zero VUE header + clip-space (x, y, 0, 1)
//   2. Slot 2    (global offset 2): interpolated varying 0 = RGBA color, EOT
(W) mov (8|M0) r112.0<1>:ud r1.0<8;8,1>:ud
(W) mov (8|M0) r113.0<1>:ud 0:ud
(W) mov (8|M0) r114.0<1>:ud 0:ud
(W) mov (8|M0) r115.0<1>:ud 0:ud
(W) mov (8|M0) r116.0<1>:ud 0:ud
(W) mov (8|M0) r117.0<1>:ud r2.0<8;8,1>:ud
(W) mov (8|M0) r118.0<1>:ud r3.0<8;8,1>:ud
(W) mov (8|M0) r119.0<1>:ud 0:ud
(W) mov (8|M0) r120.0<1>:ud 0x3F800000:ud
// SIMD8 write, header present, 9 payload GRFs, global offset 0, SBID 0.
send.urb (8|M0) null r112 null 0x0 0x12080007 {@1,$0}
(W) mov (8|M0) r121.0<1>:ud r1.0<8;8,1>:ud
(W) mov (8|M0) r122.0<1>:ud r4.0<8;8,1>:ud
(W) mov (8|M0) r123.0<1>:ud r5.0<8;8,1>:ud
(W) mov (8|M0) r124.0<1>:ud r6.0<8;8,1>:ud
(W) mov (8|M0) r125.0<1>:ud r7.0<8;8,1>:ud
// Wait for first send.urb to finish reading r112..r120 before EOT.
(W) sync.nop (1|M0) null {$0.src}
// SIMD8 write, header present, 5 payload GRFs, global offset 2 OWords, EOT.
send.urb (8|M0) null r121 null 0x0 0x0A080027 {@1,EOT}
