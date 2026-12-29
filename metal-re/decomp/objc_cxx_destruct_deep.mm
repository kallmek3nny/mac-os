/* Instruction-matching Objective-C++ decompilation of non-fragile, adjacent-array,
 * and fixed-offset Objective-C .cxx_destruct methods across 26B131-arm64e Metal,
 * AGX (M1-M6 & A19/A20 Pro), MTL3On4, MetalTools, GPUTools, MPSGraph,
 * MPSNDArray, and MetalFX: mixed ARC strong, weak/C++ member destructors,
 * std::vector teardown, std::__tree teardown, and libc++ SSO std::string teardown.
 */

using int8_t = signed char;

extern "C" {
extern int cd_arr[64] __attribute__((visibility("hidden")));

extern int cd_o0 __attribute__((visibility("hidden")));
extern int cd_o1 __attribute__((visibility("hidden")));
extern int cd_o2 __attribute__((visibility("hidden")));
extern int cd_o3 __attribute__((visibility("hidden")));
extern int cd_o4 __attribute__((visibility("hidden")));
extern int cd_o5 __attribute__((visibility("hidden")));
extern int cd_o6 __attribute__((visibility("hidden")));
extern int cd_o7 __attribute__((visibility("hidden")));
extern int cd_o8 __attribute__((visibility("hidden")));
extern int cd_o9 __attribute__((visibility("hidden")));
extern int cd_o10 __attribute__((visibility("hidden")));
extern int cd_o11 __attribute__((visibility("hidden")));
extern int cd_o12 __attribute__((visibility("hidden")));
extern int cd_o13 __attribute__((visibility("hidden")));
extern int cd_o14 __attribute__((visibility("hidden")));
extern int cd_o15 __attribute__((visibility("hidden")));
extern int cd_o16 __attribute__((visibility("hidden")));
extern int cd_o17 __attribute__((visibility("hidden")));
extern int cd_o18 __attribute__((visibility("hidden")));
extern int cd_o19 __attribute__((visibility("hidden")));
extern int cd_o20 __attribute__((visibility("hidden")));
extern int cd_o21 __attribute__((visibility("hidden")));
extern int cd_o22 __attribute__((visibility("hidden")));
extern int cd_o23 __attribute__((visibility("hidden")));

void cd_ss(void *slot, void *val);
void cd_dtor(void *p);
void cd_free(void *p);
void cd_rel(void *p);
void cd_tree(void *t, void *root);

static inline void cd_vec(void *slot) {
    void **v = (void **)slot;
    void *p = v[0];
    if (p) { v[1] = p; cd_free(p); }
}
static inline void cd_str0(char *p) {
    if (*(const int8_t *)(p + 0x17) < 0) cd_free(*(void *const *)p);
}
static inline void cd_str8(char *p) {
    if (*(const int8_t *)(p + 0x1f) < 0) cd_free(*(void *const *)(p + 8));
}
static inline void cd_rb(char *p) {
    cd_tree(p, *(void *const *)(p + 8));
}

void cd_aa0_aa1(char *s) { cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[1], nullptr); }
void cd_aa0_aa2(char *s) { cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[2], nullptr); }
void cd_aa0_aa2_aa4(char *s) { cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[4], nullptr); }
void cd_aa0_aa8_aa6_aa5_aa3_aa7_aa4_aa2_aa1(char *s) { cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[8], nullptr); cd_ss(s + cd_arr[6], nullptr); cd_ss(s + cd_arr[5], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[7], nullptr); cd_ss(s + cd_arr[4], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[1], nullptr); }
void cd_aa1_aa0(char *s) { cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa1_aa0_aa2(char *s) { cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[2], nullptr); }
void cd_aa1_aa0_nw0_nw1_nw2(char *s) { cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_dtor(s + cd_o0); cd_dtor(s + cd_o1); cd_dtor(s + cd_o2); }
void cd_aa1_aa2_aa0(char *s) { cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa2_aa0(char *s) { cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa2_aa0_aa3(char *s) { cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[3], nullptr); }
void cd_aa2_aa0_aa3_aa1_na0_na1(char *s) { cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_o0, nullptr); cd_ss(s + cd_o1, nullptr); }
void cd_aa2_aa0_aa4(char *s) { cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[4], nullptr); }
void cd_aa2_aa1_aa0(char *s) { cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa3_aa2_aa0(char *s) { cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa3_aa2_aa1_aa0(char *s) { cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa4_aa3_aa0(char *s) { cd_ss(s + cd_arr[4], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa5_aa3_aa2_aa4_aa1_aa0(char *s) { cd_ss(s + cd_arr[5], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[4], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa5_aa6_aa4_aa3_aa2_aa1_aa0(char *s) { cd_ss(s + cd_arr[5], nullptr); cd_ss(s + cd_arr[6], nullptr); cd_ss(s + cd_arr[4], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa6_aa5_aa4_aa3_aa2_aa1_aa0(char *s) { cd_ss(s + cd_arr[6], nullptr); cd_ss(s + cd_arr[5], nullptr); cd_ss(s + cd_arr[4], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aa7_aa2_aa8_aa3_aa4_aa1_aa0(char *s) { cd_ss(s + cd_arr[7], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[8], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[4], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_aaa_aa9_aa0_na0_na1_na2(char *s) { cd_ss(s + cd_arr[10], nullptr); cd_ss(s + cd_arr[9], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_o0, nullptr); cd_ss(s + cd_o1, nullptr); cd_ss(s + cd_o2, nullptr); }
void cd_aab_aa9_aaa_aa7_aae_aa6_aa5_aad_aac_aa2_aa3_aa4_aa1_aa0_aa10(char *s) { cd_ss(s + cd_arr[11], nullptr); cd_ss(s + cd_arr[9], nullptr); cd_ss(s + cd_arr[10], nullptr); cd_ss(s + cd_arr[7], nullptr); cd_ss(s + cd_arr[14], nullptr); cd_ss(s + cd_arr[6], nullptr); cd_ss(s + cd_arr[5], nullptr); cd_ss(s + cd_arr[13], nullptr); cd_ss(s + cd_arr[12], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[4], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[16], nullptr); }
void cd_aa13_aa12_aa3_aa2_aa0_aa1_aae_aad_na0_na1_na2_na3_na4(char *s) { cd_ss(s + cd_arr[19], nullptr); cd_ss(s + cd_arr[18], nullptr); cd_ss(s + cd_arr[3], nullptr); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[1], nullptr); cd_ss(s + cd_arr[14], nullptr); cd_ss(s + cd_arr[13], nullptr); cd_ss(s + cd_o0, nullptr); cd_ss(s + cd_o1, nullptr); cd_ss(s + cd_o2, nullptr); cd_ss(s + cd_o3, nullptr); cd_ss(s + cd_o4, nullptr); }
void cd_aa20_aa14_aab_aaa_aa9_aa0_aa21(char *s) { cd_ss(s + cd_arr[32], nullptr); cd_ss(s + cd_arr[20], nullptr); cd_ss(s + cd_arr[11], nullptr); cd_ss(s + cd_arr[10], nullptr); cd_ss(s + cd_arr[9], nullptr); cd_ss(s + cd_arr[0], nullptr); cd_ss(s + cd_arr[33], nullptr); }
void cd_aw1_aa2_aa0(char *s) { cd_dtor(s + cd_arr[1]); cd_ss(s + cd_arr[2], nullptr); cd_ss(s + cd_arr[0], nullptr); }
void cd_fa28_fa18_fa8(char *s) { cd_ss(s + 0x28, nullptr); cd_ss(s + 0x18, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_fa28_fa18_fa10_fa8(char *s) { cd_ss(s + 0x28, nullptr); cd_ss(s + 0x18, nullptr); cd_ss(s + 0x10, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_fa30_fw28(char *s) { cd_ss(s + 0x30, nullptr); cd_dtor(s + 0x28); }
void cd_fa30_fw28_fa18(char *s) { cd_ss(s + 0x30, nullptr); cd_dtor(s + 0x28); cd_ss(s + 0x18, nullptr); }
void cd_fa48_fa30_fa8(char *s) { cd_ss(s + 0x48, nullptr); cd_ss(s + 0x30, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_fa88_fa80_fa78_fa70_fa68_fa60_fr48_fr40_fr38_fr30_fr28_fr20_fr10_fa8(char *s) { cd_ss(s + 0x88, nullptr); cd_ss(s + 0x80, nullptr); cd_ss(s + 0x78, nullptr); cd_ss(s + 0x70, nullptr); cd_ss(s + 0x68, nullptr); cd_ss(s + 0x60, nullptr); cd_rel(*(void *const *)(s + 0x48)); cd_rel(*(void *const *)(s + 0x40)); cd_rel(*(void *const *)(s + 0x38)); cd_rel(*(void *const *)(s + 0x30)); cd_rel(*(void *const *)(s + 0x28)); cd_rel(*(void *const *)(s + 0x20)); cd_rel(*(void *const *)(s + 0x10)); cd_ss(s + 0x8, nullptr); }
void cd_fa88_fr70_fr40_fr38_fa8(char *s) { cd_ss(s + 0x88, nullptr); cd_rel(*(void *const *)(s + 0x70)); cd_rel(*(void *const *)(s + 0x40)); cd_rel(*(void *const *)(s + 0x38)); cd_ss(s + 0x8, nullptr); }
void cd_fa98_fa58_fa50_fa48_fr40_fr38_fr28_fr18_fa10_fa8(char *s) { cd_ss(s + 0x98, nullptr); cd_ss(s + 0x58, nullptr); cd_ss(s + 0x50, nullptr); cd_ss(s + 0x48, nullptr); cd_rel(*(void *const *)(s + 0x40)); cd_rel(*(void *const *)(s + 0x38)); cd_rel(*(void *const *)(s + 0x28)); cd_rel(*(void *const *)(s + 0x18)); cd_ss(s + 0x10, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_faa0_fa98_fa58_fa50_fa48_fr40_fr38_fr28_fr18_fa10_fa8(char *s) { cd_ss(s + 0xa0, nullptr); cd_ss(s + 0x98, nullptr); cd_ss(s + 0x58, nullptr); cd_ss(s + 0x50, nullptr); cd_ss(s + 0x48, nullptr); cd_rel(*(void *const *)(s + 0x40)); cd_rel(*(void *const *)(s + 0x38)); cd_rel(*(void *const *)(s + 0x28)); cd_rel(*(void *const *)(s + 0x18)); cd_ss(s + 0x10, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_faa0_fa98_fa90_fa88_fa80_fa78_fa70_fa68_fa60_fa58_fw10_fa8(char *s) { cd_ss(s + 0xa0, nullptr); cd_ss(s + 0x98, nullptr); cd_ss(s + 0x90, nullptr); cd_ss(s + 0x88, nullptr); cd_ss(s + 0x80, nullptr); cd_ss(s + 0x78, nullptr); cd_ss(s + 0x70, nullptr); cd_ss(s + 0x68, nullptr); cd_ss(s + 0x60, nullptr); cd_ss(s + 0x58, nullptr); cd_dtor(s + 0x10); cd_ss(s + 0x8, nullptr); }
void cd_faa0_fa98_fa90_fa88_fa80_fr68_fr60_fr58_fr40_fr38_fr28_fr10_fa8(char *s) { cd_ss(s + 0xa0, nullptr); cd_ss(s + 0x98, nullptr); cd_ss(s + 0x90, nullptr); cd_ss(s + 0x88, nullptr); cd_ss(s + 0x80, nullptr); cd_rel(*(void *const *)(s + 0x68)); cd_rel(*(void *const *)(s + 0x60)); cd_rel(*(void *const *)(s + 0x58)); cd_rel(*(void *const *)(s + 0x40)); cd_rel(*(void *const *)(s + 0x38)); cd_rel(*(void *const *)(s + 0x28)); cd_rel(*(void *const *)(s + 0x10)); cd_ss(s + 0x8, nullptr); }
void cd_fac8_fa88_fa80_fa78_fa70_fr60_fr58_fr50_fr40_fr38_fr28_fr18_fa10_fa8(char *s) { cd_ss(s + 0xc8, nullptr); cd_ss(s + 0x88, nullptr); cd_ss(s + 0x80, nullptr); cd_ss(s + 0x78, nullptr); cd_ss(s + 0x70, nullptr); cd_rel(*(void *const *)(s + 0x60)); cd_rel(*(void *const *)(s + 0x58)); cd_rel(*(void *const *)(s + 0x50)); cd_rel(*(void *const *)(s + 0x40)); cd_rel(*(void *const *)(s + 0x38)); cd_rel(*(void *const *)(s + 0x28)); cd_rel(*(void *const *)(s + 0x18)); cd_ss(s + 0x10, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_fac8_fac0_fab8_fab0_faa8_faa0_fa98_fa90_fa88_fa80_fa78_fa70_fa68_fa60_fa58_fr50_fa8(char *s) { cd_ss(s + 0xc8, nullptr); cd_ss(s + 0xc0, nullptr); cd_ss(s + 0xb8, nullptr); cd_ss(s + 0xb0, nullptr); cd_ss(s + 0xa8, nullptr); cd_ss(s + 0xa0, nullptr); cd_ss(s + 0x98, nullptr); cd_ss(s + 0x90, nullptr); cd_ss(s + 0x88, nullptr); cd_ss(s + 0x80, nullptr); cd_ss(s + 0x78, nullptr); cd_ss(s + 0x70, nullptr); cd_ss(s + 0x68, nullptr); cd_ss(s + 0x60, nullptr); cd_ss(s + 0x58, nullptr); cd_rel(*(void *const *)(s + 0x50)); cd_ss(s + 0x8, nullptr); }
void cd_fae8_fae0_fad8_fad0_fac8_fac0_fab8_fab0_faa8_faa0_fa98_fa90_fa88_fa80_fa78_fa70_fa68_fa10_fa8(char *s) { cd_ss(s + 0xe8, nullptr); cd_ss(s + 0xe0, nullptr); cd_ss(s + 0xd8, nullptr); cd_ss(s + 0xd0, nullptr); cd_ss(s + 0xc8, nullptr); cd_ss(s + 0xc0, nullptr); cd_ss(s + 0xb8, nullptr); cd_ss(s + 0xb0, nullptr); cd_ss(s + 0xa8, nullptr); cd_ss(s + 0xa0, nullptr); cd_ss(s + 0x98, nullptr); cd_ss(s + 0x90, nullptr); cd_ss(s + 0x88, nullptr); cd_ss(s + 0x80, nullptr); cd_ss(s + 0x78, nullptr); cd_ss(s + 0x70, nullptr); cd_ss(s + 0x68, nullptr); cd_ss(s + 0x10, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_fa100_faf8_faf0_fae8_fae0_fad8_frb8_frb0_fra0_fr98_fr80_fr78_fr70_fr68_fr60_fr58_fr38_fr20_fa18_fa10_fa8(char *s) { cd_ss(s + 0x100, nullptr); cd_ss(s + 0xf8, nullptr); cd_ss(s + 0xf0, nullptr); cd_ss(s + 0xe8, nullptr); cd_ss(s + 0xe0, nullptr); cd_ss(s + 0xd8, nullptr); cd_rel(*(void *const *)(s + 0xb8)); cd_rel(*(void *const *)(s + 0xb0)); cd_rel(*(void *const *)(s + 0xa0)); cd_rel(*(void *const *)(s + 0x98)); cd_rel(*(void *const *)(s + 0x80)); cd_rel(*(void *const *)(s + 0x78)); cd_rel(*(void *const *)(s + 0x70)); cd_rel(*(void *const *)(s + 0x68)); cd_rel(*(void *const *)(s + 0x60)); cd_rel(*(void *const *)(s + 0x58)); cd_rel(*(void *const *)(s + 0x38)); cd_rel(*(void *const *)(s + 0x20)); cd_ss(s + 0x18, nullptr); cd_ss(s + 0x10, nullptr); cd_ss(s + 0x8, nullptr); }
void cd_fa108_fa100_faf8_faf0_fae8_fae0_fad8_fad0_fac8_fa90_fa88_fr78_fr70_fr40_fr38_fr30_fr28_fr10_fa8(char *s) { cd_ss(s + 0x108, nullptr); cd_ss(s + 0x100, nullptr); cd_ss(s + 0xf8, nullptr); cd_ss(s + 0xf0, nullptr); cd_ss(s + 0xe8, nullptr); cd_ss(s + 0xe0, nullptr); cd_ss(s + 0xd8, nullptr); cd_ss(s + 0xd0, nullptr); cd_ss(s + 0xc8, nullptr); cd_ss(s + 0x90, nullptr); cd_ss(s + 0x88, nullptr); cd_rel(*(void *const *)(s + 0x78)); cd_rel(*(void *const *)(s + 0x70)); cd_rel(*(void *const *)(s + 0x40)); cd_rel(*(void *const *)(s + 0x38)); cd_rel(*(void *const *)(s + 0x30)); cd_rel(*(void *const *)(s + 0x28)); cd_rel(*(void *const *)(s + 0x10)); cd_ss(s + 0x8, nullptr); }
void cd_fv48_fv30_fv18(char *s) { cd_vec(s + 0x48); cd_vec(s + 0x30); cd_vec(s + 0x18); }
void cd_fv50_fw10(char *s) { cd_vec(s + 0x50); cd_dtor(s + 0x10); }
void cd_fw10_fa8(char *s) { cd_dtor(s + 0x10); cd_ss(s + 0x8, nullptr); }
void cd_fw20_fr8_fr10(char *s) { cd_dtor(s + 0x20); cd_rel(*(void *const *)(s + 0x8)); cd_rel(*(void *const *)(s + 0x10)); }
void cd_fw20_fw10(char *s) { cd_dtor(s + 0x20); cd_dtor(s + 0x10); }
void cd_fw40_fv8(char *s) { cd_dtor(s + 0x40); cd_vec(s + 0x8); }
void cd_fw40_fw70_fw40(char *s) { cd_dtor(s + 0x40); cd_dtor(s + 0x70); cd_dtor(s + 0x40); }
void cd_fw50_fv38_fv18(char *s) { cd_dtor(s + 0x50); cd_vec(s + 0x38); cd_vec(s + 0x18); }
void cd_fw60_fw50_fw40(char *s) { cd_dtor(s + 0x60); cd_dtor(s + 0x50); cd_dtor(s + 0x40); }
void cd_fw78_fw58_fw48(char *s) { cd_dtor(s + 0x78); cd_dtor(s + 0x58); cd_dtor(s + 0x48); }
void cd_nS0(char *s) { cd_str8(s + cd_o0); }
void cd_nt0_nv1_nv2(char *s) { cd_rb(s + cd_o0); cd_vec(s + cd_o1); cd_vec(s + cd_o2); }
void cd_nt0_nw1(char *s) { cd_rb(s + cd_o0); cd_dtor(s + cd_o1); }
void cd_nv0_nv1(char *s) { cd_vec(s + cd_o0); cd_vec(s + cd_o1); }
void cd_nv0_nv1_nv2(char *s) { cd_vec(s + cd_o0); cd_vec(s + cd_o1); cd_vec(s + cd_o2); }
void cd_nv0_nv1_nw2_nw3(char *s) { cd_vec(s + cd_o0); cd_vec(s + cd_o1); cd_dtor(s + cd_o2); cd_dtor(s + cd_o3); }
void cd_nv0_nw1(char *s) { cd_vec(s + cd_o0); cd_dtor(s + cd_o1); }
void cd_nw0_nt1(char *s) { cd_dtor(s + cd_o0); cd_rb(s + cd_o1); }
void cd_nw0_nv1_nv2(char *s) { cd_dtor(s + cd_o0); cd_vec(s + cd_o1); cd_vec(s + cd_o2); }
void cd_nw0_nw1_nv2_nw3_nv4_nv5(char *s) { cd_dtor(s + cd_o0); cd_dtor(s + cd_o1); cd_vec(s + cd_o2); cd_dtor(s + cd_o3); cd_vec(s + cd_o4); cd_vec(s + cd_o5); }
}
