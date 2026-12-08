// SPDX-License-Identifier: MIT
// Tiger Lake SIMD8 vertex shader for a single offscreen triangle.
// Dispatch starts attributes at r2, with X and Y in consecutive GRFs.
// Write the VUE header and clip-space (x, y, 0, 1) in one URB message.
// The EOT message payload occupies r112 through r120.
(W) mov (8|M0) r112.0<1>:ud r1.0<8;8,1>:ud
(W) mov (8|M0) r113.0<1>:ud 0:ud
(W) mov (8|M0) r114.0<1>:ud 0:ud
(W) mov (8|M0) r115.0<1>:ud 0:ud
(W) mov (8|M0) r116.0<1>:ud 0:ud
(W) mov (8|M0) r117.0<1>:ud r2.0<8;8,1>:ud
(W) mov (8|M0) r118.0<1>:ud r3.0<8;8,1>:ud
(W) mov (8|M0) r119.0<1>:ud 0:ud
(W) mov (8|M0) r120.0<1>:ud 0x3F800000:ud
// SIMD8 write, header present, nine payload GRFs, global offset zero.
send.urb (8|M0) null r112 null 0x0 0x12080007 {@1,EOT}
