/* Instruction-matching C++ decompilation of 26B131-arm64e
 * GPUToolsReplay.framework (Metal 4 GTSMMTL4ArgumentTable GPU-address binding
 * bitmap set & query PURE RAW, GTMTLIndirectCommandEncoder, GTMTLCoreSync_waitCPU,
 * MakeMTLComputePipelineDescriptor, MTLAccelerationStructureCommandEncoder,
 * GTTransport::connect, and AccelerationStructureViewer::DataSource).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char grd_sym[];
void grd_fn1(void *a);
void grd_fn3(void *a, void *b, void *c);
void grd_fn4_0(void *a, void *b, void *c, void *d);
void grd_fn4_w(void *a, void *b, void *c, uint32_t d);

/* x5: _GTSMMTL4ArgumentTable_setBufferBindingAsGPUAddress (9 insns PURE RAW!) */
void grd_mtl4_argtbl_set_gpu_addr(char *tbl, uint64_t idx) {
    uint64_t *bits = (uint64_t *)(tbl + 0x40);
    bits[idx >> 6] |= (1ULL << (idx & 63ULL));
}

/* x4: _GTSMMTL4ArgumentTable_isBufferBindingGPUAddress (7 insns PURE RAW!) */
uint32_t grd_mtl4_argtbl_is_gpu_addr(const char *tbl, uint64_t idx) {
    const uint64_t *bits = (const uint64_t *)(tbl + 0x40);
    return (uint32_t)((bits[idx >> 6] >> (idx & 63ULL)) & 1ULL);
}

/* x4: _GTMTLIndirectCommandEncoder_setDepthClipMode (4 insns PURE RAW!) */
void grd_icb_set_u32_68(const char *enc, char *dst, uint32_t val) {
    uint64_t off = *(const uint64_t *)(enc + 0x68);
    *(uint32_t *)(dst + off) = val;
}

/* x6: MTLAccelerationStructureCommandEncoder useResource:usage: (4 insns reloc) */
void grd_as_use_resource(const char *blk, void *res) {
    void *enc = *(void *const *)(blk + 0x20);
    void *u;
    grd_fn4_w(enc, u, res, 1U);
}

/* x5: MakeMTLComputePipelineDescriptor (6 insns reloc) */
void grd_make_cpso_desc(void) {
    grd_fn4_0(grd_sym, nullptr, nullptr, nullptr);
}

/* x3: GTMTLCoreSync_waitCPU (5 insns reloc) */
void grd_sync_wait_cpu(const char *sync, void *a1, void *a2) {
    uint64_t val = *(const uint64_t *)(sync + 0x10) - 1ULL;
    grd_fn4_0((void *)sync, (void *)val, a1, a2);
}

/* x3: -[GTTransport connect] (8 insns reloc) */
void *grd_transport_connect(void *self, void *sel) {
    void *u;
    grd_fn3(self, u, sel);
    return nullptr;
}
}
