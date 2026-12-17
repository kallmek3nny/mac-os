// SIMD8. Store a known dword to eight distinct offsets through BTI 1.
// This shader uses no cross-thread arguments or surface other than BTI 1.
(W) mov (8|M0) r2.0<1>:ud 0x76543210:v
(W) shl (8|M0) r2.0<1>:ud r2.0<8;8,1>:ud 2:ud {@1}
(W) add (8|M0) r2.0<1>:ud r2.0<8;8,1>:ud 0x400:ud {@1}
(W) mov (8|M0) r3.0<1>:ud 0x4C475445:ud
send.dc1 (8|M0) null r2 r3 0x40 0x02026E01 {@2,$0}

// Use the same synchronized global fence and EOT as the IGT square kernel.
(W) mov (8|M0) r127.0<1>:ud r0.0<1;1,0>:ud
(W) send.dc0 (8|M0) r4 r127 null 0x0 0x0219E000 {@1,$1}
(W) mov (8|M0) null<1>:ud r4.0<8;8,1>:ud {$1.dst}
(W) send.ts (8|M0) null r127 null 0x0 0x02000010 {EOT}
