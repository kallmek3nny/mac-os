/* Instruction-matching Objective-C++ decompilation of 26B131-arm64e MetalTools
 * and Metal.framework (by-value MTLSize 24-byte, MTLScissorRect 32-byte, and
 * MTLRegion 48-byte command-encoder forwarding wrappers).
 */

using uint64_t = unsigned long long;

struct MTLSize24 { uint64_t w, h, d; };
struct MTLRect32 { uint64_t x, y, w, h; };
struct MTLRegion48 { uint64_t ox, oy, oz, w, h, d; };

extern "C" {
void *mts_base(void *self);
void mts_fwd24(void *obj, void *u_sel, MTLSize24 s);
void mts_fwd32(void *obj, void *u_sel, MTLRect32 r);
void mts_fwd48(void *obj, void *u_sel, MTLRegion48 r);

/* 17 insns: -[MTLCountersRenderCommandEncoder dispatchThreadsPerTile:] */
void mts_enc_size24(void *self, void *cmd, MTLSize24 s) {
    (void)cmd;
    void *u;
    mts_fwd24(mts_base(self), u, s);
}
/* 16 insns: 32-byte MTLScissorRect */
void mts_enc_rect32(void *self, void *cmd, MTLRect32 r) {
    (void)cmd;
    void *u;
    mts_fwd32(mts_base(self), u, r);
}
/* 17 insns: -[MTLToolsComputeCommandEncoder setStageInRegion:] */
void mts_enc_region48(void *self, void *cmd, MTLRegion48 r) {
    (void)cmd;
    void *u;
    mts_fwd48(mts_base(self), u, r);
}
}
