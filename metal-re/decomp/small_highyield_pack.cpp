/* Instruction-matching C++ decompilation of high-multiplier small helpers across
 * 26B131-arm64e Metal, AGX, GPUToolsReplay, WebGPU, and MetalPerformanceShadersGraph:
 *   - AGX / Metal endEncoding-style call-then-tail-call wrappers (14i..22i)
 *   - MLIR RegisteredOperationName::Model nullable copy-or-zero tail thunks (10i)
 *   - GPUToolsReplay dual-subobject scalar/pointer forwarding setters (19i)
 *   - WebGPU / C++ shrink-wrapped refcount release helpers (15i)
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
void sh_f1(void *a0);
void sh_f2(void *a0, void *a1);
void sh_f3(void *a0, void *a1, void *a2);
void sh_t1(void *a0);
void sh_t2(void *a0, void *a1);
void sh_t3(void *a0, void *a1, void *a2);
void sh_t4(void *a0, void *a1, void *a2, void *a3);

/* 1. call-then-tail-call wrappers (AGX endEncoding 14i across 11+ images!) */
void sh_call_tail_1(void *a0) { sh_f1(a0); [[clang::musttail]] return sh_t1(a0); }
void sh_call_tail_2(void *a0, void *a1) { sh_f2(a0, a1); [[clang::musttail]] return sh_t2(a0, a1); }
void sh_call_tail_3(void *a0, void *a1, void *a2) { sh_f3(a0, a1, a2); [[clang::musttail]] return sh_t3(a0, a1, a2); }
void sh_call_tail_1_a1(void *a0, void *a1) { sh_f1(a0); [[clang::musttail]] return sh_t2(a0, a1); }
void sh_call_tail_1_a2(void *a0, void *a1, void *a2) { sh_f1(a0); [[clang::musttail]] return sh_t3(a0, a1, a2); }

/* 2. MLIR nullable-copy-or-zero tail thunks (10i x 38+ with -tail-dup-placement-threshold=8!) */
void sh_null_copy64(void *a0, void *a1, uint64_t *a2, const uint64_t *a3) {
    if (a3) { *a2 = *a3; sh_t2(a1, a2); }
    else    { *a2 = 0ULL; sh_t2(a1, a2); }
}
void sh_null_copy32(void *a0, void *a1, uint32_t *a2, const uint32_t *a3) {
    if (a3) { *a2 = *a3; sh_t2(a1, a2); }
    else    { *a2 = 0U; sh_t2(a1, a2); }
}

/* 3. Dual-subobject forwarding setters (float/double/u64/u32 at offsets 8/10, 10/18, 18/20) */
void sh_set_f(void *o, float v);
void sh_set_d(void *o, double v);
void sh_set_u64(void *o, uint64_t v);
void sh_set_u32(void *o, uint32_t v);
void sh_set_sf(void *o, void *sel, float v);
void sh_set_sd(void *o, void *sel, double v);

#define DEF_DUAL_SET(TAG, OFF1, OFF2) \
void sh_dual_f_##TAG(char *s, float v)    { sh_set_f(*(void**)(s+(OFF1)), v);   sh_set_f(*(void**)(s+(OFF2)), v); } \
void sh_dual_d_##TAG(char *s, double v)   { sh_set_d(*(void**)(s+(OFF1)), v);   sh_set_d(*(void**)(s+(OFF2)), v); } \
void sh_dual_u64_##TAG(char *s, uint64_t v){ sh_set_u64(*(void**)(s+(OFF1)), v); sh_set_u64(*(void**)(s+(OFF2)), v); } \
void sh_dual_u32_##TAG(char *s, uint32_t v){ sh_set_u32(*(void**)(s+(OFF1)), v); sh_set_u32(*(void**)(s+(OFF2)), v); } \
void sh_dual_sf_##TAG(char *s, void *sel, float v)  { sh_set_sf(*(void**)(s+(OFF1)), sel, v); sh_set_sf(*(void**)(s+(OFF2)), sel, v); } \
void sh_dual_sd_##TAG(char *s, void *sel, double v) { sh_set_sd(*(void**)(s+(OFF1)), sel, v); sh_set_sd(*(void**)(s+(OFF2)), sel, v); }

DEF_DUAL_SET(08_10, 0x08, 0x10)
DEF_DUAL_SET(10_18, 0x10, 0x18)
DEF_DUAL_SET(18_20, 0x18, 0x20)

/* 4. WebGPU / C++ refcount release (15i x 23+!) */
void sh_dtor(void *o);
void sh_free(void *o);
#define DEF_REL(OFF) \
void sh_rel_a_##OFF(char *o) { \
    uint32_t *p = (uint32_t *)(o + (OFF)); \
    uint32_t r = *p - 1U; \
    if (r == 0U) { sh_dtor(o); sh_free(o); } else { *p = r; } \
} \
void sh_rel_b_##OFF(char *o) { \
    uint32_t *p = (uint32_t *)(o + (OFF)); \
    if (--(*p) == 0U) { sh_dtor(o); sh_free(o); } \
}
DEF_REL(0)
DEF_REL(4)
DEF_REL(8)
DEF_REL(12)
DEF_REL(16)
}
