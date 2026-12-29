/* Instruction-matching C++ decompilation of two-member llvm::SmallVector
 * destructors, call+tail-call wrappers, ObjC base-forwarding thunks, Z3 smap
 * destructors, Swift swift_once global accessors, libc++ std::__tree::destroy,
 * and llvm::callDefaultCtor across 26B131-arm64e Metal/LLVM/AGX/GPUTools/ShaderGraph.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

struct FwdPair { void *v; void *u; };
struct TreeNode { TreeNode *left; TreeNode *right; };

extern long svc_swift_once_tok __attribute__((visibility("hidden")));
extern char svc_swift_global[] __attribute__((visibility("hidden")));
__attribute__((visibility("hidden"))) void svc_swift_once_init(void);
void svc_swift_once(long *tok, void (*fn)(void));

void *svc_call1(void *a);
void svc_tail1(void *a);
FwdPair svc_objc_base(void *s);
void svc_fwd3(void *a0, void *u, void *a2);
void svc_fwd4(void *a0, void *u, void *a2, void *a3);
void svc_fwd5(void *a0, void *u, void *a2, void *a3, void *a4);
void svc_free(void *p);
void svc_base_dtor(void *p);
void *svc_talloc(uint32_t sz, uint64_t tok);
void svc_pass_ctor(void *p);

/* 10i: call + tail-call wrapper */
void svc_call_tail_10(void *a) { svc_tail1(svc_call1(a)); }

/* 14i, 16i, 20i: ObjC base() + forward 1/2/3 args */
void svc_objc_fwd_14(void *s, void *c, void *a2) { (void)c; auto r = svc_objc_base(s); svc_fwd3(r.v, r.u, a2); }
void svc_objc_fwd_16(void *s, void *c, void *a2, void *a3) { (void)c; auto r = svc_objc_base(s); svc_fwd4(r.v, r.u, a2, a3); }
void svc_objc_fwd_20(void *s, void *c, void *a2, void *a3, void *a4) { (void)c; auto r = svc_objc_base(s); svc_fwd5(r.v, r.u, a2, a3, a4); }

/* 13i: Z3 smap::~smap */
void *svc_z3_smap_13(void **self) {
    void *p = *self;
    if (p) svc_free(p);
    *self = nullptr;
    return self;
}

/* 20i @ -O2: Swift swift_once lazy global accessor */
void *svc_swift_once_20(void) {
    if (__builtin_expect(svc_swift_once_tok != -1L, 0)) {
        svc_swift_once(&svc_swift_once_tok, svc_swift_once_init);
    }
    return svc_swift_global;
}

/* 21i @ -O2: libc++ std::__tree::destroy */
void svc_tree_destroy_21(void *self, TreeNode *nd) {
    if (nd) {
        do {
            svc_tree_destroy_21(self, nd->left);
            TreeNode *r = nd->right;
            svc_free(nd);
            nd = r;
        } while (nd);
    }
}

void *svc_sv2_19_90_38(char *self) {
    char *in0 = self + 0xa8;
    void *p0 = *(void *const *)(self + 0x90);
    if (p0 != in0) svc_free(p0);
    void *p1 = *(void *const *)(self + 0x38);
    if (p1 != self + 0x50) svc_free(p1);
    return self;
}
void svc_sv2_23_88_48(char *self) {
    char *in0 = self + 0xa0;
    void *p0 = *(void *const *)(self + 0x88);
    if (p0 != in0) svc_free(p0);
    void *p1 = *(void *const *)(self + 0x48);
    if (p1 != self + 0x60) svc_free(p1);
    svc_base_dtor(self);
}
void svc_defctor_8_00060c4044c4a2df(void) {
    svc_pass_ctor(svc_talloc(0x8U, 0x60c4044c4a2dfULL));
}
void svc_defctor_10_000a1c40bd48d6d6(void) {
    svc_pass_ctor(svc_talloc(0x10U, 0xa1c40bd48d6d6ULL));
}
void svc_defctor_20_010e1c403785540c(void) {
    svc_pass_ctor(svc_talloc(0x20U, 0x10e1c403785540cULL));
}
void svc_defctor_28_010e1c400bc4d7b2(void) {
    svc_pass_ctor(svc_talloc(0x28U, 0x10e1c400bc4d7b2ULL));
}
void svc_defctor_28_010e1c407c084f8e(void) {
    svc_pass_ctor(svc_talloc(0x28U, 0x10e1c407c084f8eULL));
}
void svc_defctor_30_010e1c405138a89a(void) {
    svc_pass_ctor(svc_talloc(0x30U, 0x10e1c405138a89aULL));
}
void svc_defctor_30_010e1c40fa409324(void) {
    svc_pass_ctor(svc_talloc(0x30U, 0x10e1c40fa409324ULL));
}
void svc_defctor_38_010e1c4001883005(void) {
    svc_pass_ctor(svc_talloc(0x38U, 0x10e1c4001883005ULL));
}
void svc_defctor_38_010e1c400ac24bd4(void) {
    svc_pass_ctor(svc_talloc(0x38U, 0x10e1c400ac24bd4ULL));
}
void svc_defctor_38_010e1c40ed15a91a(void) {
    svc_pass_ctor(svc_talloc(0x38U, 0x10e1c40ed15a91aULL));
}
void svc_defctor_38_010f3c404e915695(void) {
    svc_pass_ctor(svc_talloc(0x38U, 0x10f3c404e915695ULL));
}
void svc_defctor_40_010e1c402674d537(void) {
    svc_pass_ctor(svc_talloc(0x40U, 0x10e1c402674d537ULL));
}
void svc_defctor_40_010e1c40570e2063(void) {
    svc_pass_ctor(svc_talloc(0x40U, 0x10e1c40570e2063ULL));
}
void svc_defctor_40_010e1c407400ae7d(void) {
    svc_pass_ctor(svc_talloc(0x40U, 0x10e1c407400ae7dULL));
}
void svc_defctor_48_010e1c40550a8728(void) {
    svc_pass_ctor(svc_talloc(0x48U, 0x10e1c40550a8728ULL));
}
void svc_defctor_50_010e1c401380b995(void) {
    svc_pass_ctor(svc_talloc(0x50U, 0x10e1c401380b995ULL));
}
void svc_defctor_50_010e1c401fa84e04(void) {
    svc_pass_ctor(svc_talloc(0x50U, 0x10e1c401fa84e04ULL));
}
void svc_defctor_50_010e1c407e285562(void) {
    svc_pass_ctor(svc_talloc(0x50U, 0x10e1c407e285562ULL));
}
void svc_defctor_50_010e1c40d6cd4a4c(void) {
    svc_pass_ctor(svc_talloc(0x50U, 0x10e1c40d6cd4a4cULL));
}
void svc_defctor_50_010e1c40f3c423b8(void) {
    svc_pass_ctor(svc_talloc(0x50U, 0x10e1c40f3c423b8ULL));
}
void svc_defctor_50_010e3c40d71e317d(void) {
    svc_pass_ctor(svc_talloc(0x50U, 0x10e3c40d71e317dULL));
}
void svc_defctor_58_010e1c40495dbbf0(void) {
    svc_pass_ctor(svc_talloc(0x58U, 0x10e1c40495dbbf0ULL));
}
void svc_defctor_58_010e1c4099d0db56(void) {
    svc_pass_ctor(svc_talloc(0x58U, 0x10e1c4099d0db56ULL));
}
void svc_defctor_58_010e1c40a67d5bd6(void) {
    svc_pass_ctor(svc_talloc(0x58U, 0x10e1c40a67d5bd6ULL));
}
void svc_defctor_60_010e1c40061f24a9(void) {
    svc_pass_ctor(svc_talloc(0x60U, 0x10e1c40061f24a9ULL));
}
void svc_defctor_60_010e1c4061286f92(void) {
    svc_pass_ctor(svc_talloc(0x60U, 0x10e1c4061286f92ULL));
}
void svc_defctor_60_010e1c40b1260951(void) {
    svc_pass_ctor(svc_talloc(0x60U, 0x10e1c40b1260951ULL));
}
void svc_defctor_68_010e1c4073e57a91(void) {
    svc_pass_ctor(svc_talloc(0x68U, 0x10e1c4073e57a91ULL));
}
void svc_defctor_68_010e1c40805748d7(void) {
    svc_pass_ctor(svc_talloc(0x68U, 0x10e1c40805748d7ULL));
}
void svc_defctor_78_010e1c401aa1ae43(void) {
    svc_pass_ctor(svc_talloc(0x78U, 0x10e1c401aa1ae43ULL));
}
void svc_defctor_78_010e1c409352ef9a(void) {
    svc_pass_ctor(svc_talloc(0x78U, 0x10e1c409352ef9aULL));
}
void svc_defctor_80_010e1c4064449cc8(void) {
    svc_pass_ctor(svc_talloc(0x80U, 0x10e1c4064449cc8ULL));
}
void svc_defctor_88_010e1c4008e97cd7(void) {
    svc_pass_ctor(svc_talloc(0x88U, 0x10e1c4008e97cd7ULL));
}
void svc_defctor_90_010e1c40aa100410(void) {
    svc_pass_ctor(svc_talloc(0x90U, 0x10e1c40aa100410ULL));
}
void svc_defctor_a8_01072c404912d643(void) {
    svc_pass_ctor(svc_talloc(0xa8U, 0x1072c404912d643ULL));
}
void svc_defctor_b0_010f1c401e179d73(void) {
    svc_pass_ctor(svc_talloc(0xb0U, 0x10f1c401e179d73ULL));
}
void svc_defctor_b8_010e1c4026bab969(void) {
    svc_pass_ctor(svc_talloc(0xb8U, 0x10e1c4026bab969ULL));
}
void svc_defctor_c8_010e1c40a1dc9237(void) {
    svc_pass_ctor(svc_talloc(0xc8U, 0x10e1c40a1dc9237ULL));
}
void svc_defctor_d0_010e1c40cb031e27(void) {
    svc_pass_ctor(svc_talloc(0xd0U, 0x10e1c40cb031e27ULL));
}
void svc_defctor_f0_010e1c40afec9456(void) {
    svc_pass_ctor(svc_talloc(0xf0U, 0x10e1c40afec9456ULL));
}
void svc_defctor_f0_010f1c40f33736ef(void) {
    svc_pass_ctor(svc_talloc(0xf0U, 0x10f1c40f33736efULL));
}
void svc_defctor_f8_010e1c40143e1fa6(void) {
    svc_pass_ctor(svc_talloc(0xf8U, 0x10e1c40143e1fa6ULL));
}
void svc_defctor_100_010e1c4012c6e9df(void) {
    svc_pass_ctor(svc_talloc(0x100U, 0x10e1c4012c6e9dfULL));
}
void svc_defctor_100_010e1c40483b8688(void) {
    svc_pass_ctor(svc_talloc(0x100U, 0x10e1c40483b8688ULL));
}
void svc_defctor_108_010e3c40c820d295(void) {
    svc_pass_ctor(svc_talloc(0x108U, 0x10e3c40c820d295ULL));
}
void svc_defctor_118_010e1c407320f646(void) {
    svc_pass_ctor(svc_talloc(0x118U, 0x10e1c407320f646ULL));
}
void svc_defctor_118_010e1c40be448376(void) {
    svc_pass_ctor(svc_talloc(0x118U, 0x10e1c40be448376ULL));
}
void svc_defctor_128_010e1c404c660004(void) {
    svc_pass_ctor(svc_talloc(0x128U, 0x10e1c404c660004ULL));
}
void svc_defctor_138_010e1c402daeb471(void) {
    svc_pass_ctor(svc_talloc(0x138U, 0x10e1c402daeb471ULL));
}
void svc_defctor_140_010e1c40c700e92b(void) {
    svc_pass_ctor(svc_talloc(0x140U, 0x10e1c40c700e92bULL));
}
void svc_defctor_140_010f3c40641b8f0a(void) {
    svc_pass_ctor(svc_talloc(0x140U, 0x10f3c40641b8f0aULL));
}
void svc_defctor_148_010e3c4081596c80(void) {
    svc_pass_ctor(svc_talloc(0x148U, 0x10e3c4081596c80ULL));
}
void svc_defctor_158_010e1c408974ebec(void) {
    svc_pass_ctor(svc_talloc(0x158U, 0x10e1c408974ebecULL));
}
void svc_defctor_158_010f3c4024bd98af(void) {
    svc_pass_ctor(svc_talloc(0x158U, 0x10f3c4024bd98afULL));
}
void svc_defctor_178_010e1c40f318a6ed(void) {
    svc_pass_ctor(svc_talloc(0x178U, 0x10e1c40f318a6edULL));
}
void svc_defctor_188_010f1c408dd8669f(void) {
    svc_pass_ctor(svc_talloc(0x188U, 0x10f1c408dd8669fULL));
}
void svc_defctor_1a8_010f1c40ebcf9104(void) {
    svc_pass_ctor(svc_talloc(0x1a8U, 0x10f1c40ebcf9104ULL));
}
void svc_defctor_1c0_010f3c40a0ef7a08(void) {
    svc_pass_ctor(svc_talloc(0x1c0U, 0x10f3c40a0ef7a08ULL));
}
void svc_defctor_1d8_010e1c40f8d39cc8(void) {
    svc_pass_ctor(svc_talloc(0x1d8U, 0x10e1c40f8d39cc8ULL));
}
void svc_defctor_1e8_010f1c404b5f1ef9(void) {
    svc_pass_ctor(svc_talloc(0x1e8U, 0x10f1c404b5f1ef9ULL));
}
void svc_defctor_218_010e1c403345a787(void) {
    svc_pass_ctor(svc_talloc(0x218U, 0x10e1c403345a787ULL));
}
void svc_defctor_220_010e3c40982762d9(void) {
    svc_pass_ctor(svc_talloc(0x220U, 0x10e3c40982762d9ULL));
}
void svc_defctor_250_010e1c40985cad0a(void) {
    svc_pass_ctor(svc_talloc(0x250U, 0x10e1c40985cad0aULL));
}
void svc_defctor_260_010f1c400cdf882e(void) {
    svc_pass_ctor(svc_talloc(0x260U, 0x10f1c400cdf882eULL));
}
void svc_defctor_280_010f1c40d423dc44(void) {
    svc_pass_ctor(svc_talloc(0x280U, 0x10f1c40d423dc44ULL));
}
void svc_defctor_2a8_010f1c40ff440db1(void) {
    svc_pass_ctor(svc_talloc(0x2a8U, 0x10f1c40ff440db1ULL));
}
void svc_defctor_2b8_010f1c40816090ca(void) {
    svc_pass_ctor(svc_talloc(0x2b8U, 0x10f1c40816090caULL));
}
void svc_defctor_2d0_010e1c405bb77aed(void) {
    svc_pass_ctor(svc_talloc(0x2d0U, 0x10e1c405bb77aedULL));
}
void svc_defctor_2e0_010e1c409cecc255(void) {
    svc_pass_ctor(svc_talloc(0x2e0U, 0x10e1c409cecc255ULL));
}
void svc_defctor_530_010e1c406d110646(void) {
    svc_pass_ctor(svc_talloc(0x530U, 0x10e1c406d110646ULL));
}
void svc_defctor_7f8_010f1c406f97cc45(void) {
    svc_pass_ctor(svc_talloc(0x7f8U, 0x10f1c406f97cc45ULL));
}
void svc_defctor_900_010e3c40801e0ca3(void) {
    svc_pass_ctor(svc_talloc(0x900U, 0x10e3c40801e0ca3ULL));
}
void svc_defctor_960_010e1c4067ab1726(void) {
    svc_pass_ctor(svc_talloc(0x960U, 0x10e1c4067ab1726ULL));
}
void svc_defctor_968_010e1c40773620bd(void) {
    svc_pass_ctor(svc_talloc(0x968U, 0x10e1c40773620bdULL));
}
void svc_defctor_1610_010e1c409ce23f06(void) {
    svc_pass_ctor(svc_talloc(0x1610U, 0x10e1c409ce23f06ULL));
}
}
