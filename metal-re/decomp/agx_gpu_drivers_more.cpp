/* Instruction-matching C++ decompilation shared across all four 26B131-arm64e
 * Apple Silicon GPU drivers (AGXMetalG18G M6, AGXMetalG19P A20 Pro,
 * AGXMetalG17P A19 Pro, AGXMetal13_3 M1): UserCommonShaderFactory and
 * RayTracingGPUBuilderGen1 block-invoke helpers.
 */

extern "C" {
extern char agxm_str[] __attribute__((visibility("hidden")));
void agxm_fn2(void *a, void *b);
void agxm_fn3(void *a, void *b, void *c);

/* x15/driver: UserCommonShaderFactory block_invoke (3 insns) */
void agxm_ucsf_blk(const char *blk, void *a1) {
    agxm_fn3(*(void *const *)(blk + 0x20), a1, a1);
}
/* x14/driver: RayTracingGPUBuilderGen1 block_invoke (4 insns) */
void agxm_rt_blk(const char *blk) {
    agxm_fn2(*(void *const *)(blk + 0x20), agxm_str);
}
}
