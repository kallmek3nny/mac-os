/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalTools.framework (MTLGPUDebugDevice newRenderPipelineStateWith* forwarders,
 * stringifyMTLTelemetry* lookup tables, MTLGPUDebugSetValidationChecksOptions).
 */

using uint64_t = unsigned long long;

extern "C" {
extern const char *mtd_str_tbl[];
void mtd_fn0(void);
void mtd_fn6(void *a, void *b, void *c, void *d, void *e, void *f);

/* x8: MTLGPUDebugDevice newRenderPipelineStateWith* (4 insns reloc) */
void mtd_gpudebug_new_rp(void *self, void *sel, void *desc, void *err) {
    mtd_fn6(self, sel, desc, nullptr, nullptr, err);
}

/* x4: stringifyMTLTelemetryCompareFunc (4 insns reloc) */
const char *mtd_stringify_u64(uint64_t idx) {
    return mtd_str_tbl[idx];
}

/* x4: MTLGPUDebugSetValidationChecksOptions (6 insns reloc) */
void mtd_pac_wrap_void(void) {
    mtd_fn0();
}
}
