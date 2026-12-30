/* Instruction-matching C++ decompilation of high-multiplier MLIR and LLVM
 * compiler helpers in 26B131-arm64e MetalPerformanceShadersGraph and
 * libLLVMContainer:
 *   - mlir::detail::InterfaceMap::insertModel<T> (N = 1..28 function-pointer tables)
 *   - mlir::OpConversionPatternMPSToANEC<Op>::matchAndRewrite (39i SSO string setup)
 *   - mlir::detail::InferTypeOpInterface::Model::isCompatibleReturnTypes (36i)
 *   - llvm::initialize*Pass(PassRegistry &) (51i CAS-spin PassInfo registration)
 */

using uint8_t = unsigned char;
using int8_t = signed char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int64_t = long long;
using size_t = unsigned long;
typedef uint64_t v2u64 __attribute__((vector_size(16)));
typedef uint8_t  v16u8 __attribute__((vector_size(16), aligned(1)));

extern "C" {

/* === 1. mlir::detail::InferTypeOpInterface::isCompatibleReturnTypes (36i x 83+) === */
void *wm_t33_get(void *base, uint64_t idx);
bool wm_t33_infer_compat_36(void *l_base, uint64_t l_sz, void *r_base, uint64_t r_sz) {
    if (l_sz != r_sz) return false;
    if (l_sz == 0ULL) return true;
    for (uint64_t i = 0; i < l_sz; ++i) {
        if (wm_t33_get(l_base, i) != wm_t33_get(r_base, i)) return false;
    }
    return true;
}

/* === 2. llvm::initialize*Pass(PassRegistry &) in libLLVMContainer (51i x 47+) === */
struct WmPassGlob { int id; volatile int state; };
extern WmPassGlob wm_p41_g __attribute__((visibility("hidden")));
extern const char wm_p41_arg[] __attribute__((visibility("hidden")));
extern const char wm_p41_name[] __attribute__((visibility("hidden")));
bool wm_p41_cas(volatile int *p, int desired, int expected);
void wm_p41_fence(void);
void *wm_p41_alloc(size_t sz, uint64_t tid);
void *wm_p41_ctor(void);
void wm_p41_reg(void *reg, void *pi, bool should_free);

struct WmPassInfo {
    const char *name; const char *arg; const void *id;
    bool cfg_only; bool is_analysis; bool is_group; uint8_t pad[5];
    void *f20; void *f28; void *f30;
    void *(*ctor)(void); void *target_ctor;
};

void wm_t41_init_pass_51(void *reg) {
    if (wm_p41_cas(&wm_p41_g.state, 1, 0)) {
        int v;
        do { v = wm_p41_g.state; wm_p41_fence(); } while (v != 2);
        return;
    }
    WmPassInfo *pi = (WmPassInfo *)wm_p41_alloc(0x48ULL, 0x010d0c405752d73cULL);
    pi->name = wm_p41_name;
    pi->arg = wm_p41_arg;
    pi->id = &wm_p41_g.id;
    pi->cfg_only = false; pi->is_analysis = false; pi->is_group = false;
    pi->f20 = nullptr; pi->f28 = nullptr; pi->f30 = nullptr;
    pi->ctor = wm_p41_ctor; pi->target_ctor = nullptr;
    wm_p41_reg(reg, pi, true);
    wm_p41_fence();
    wm_p41_g.state = 2;
}

/* === 3. mlir::OpConversionPatternMPSToANEC::matchAndRewrite (39i x 130+) === */
struct WmStdStr {
    char *ptr; uint64_t len;
    union { int64_t cap; struct { uint8_t pad[7]; int8_t tag; }; };
};
void *wm_m15_new(size_t sz);
void wm_m15_del(void *p);
bool wm_m15_call(WmStdStr *s, void *a1, void *a2);
extern const char wm_m15_lit[0x6c] __attribute__((visibility("hidden")));
static const v2u64 wm_m15_hdr = { 0x6bULL, 0x8000000000000070ULL };

bool wm_t15_mps2anec_39(void *self, char *op, void *a2, void *rew) {
    WmStdStr s;
    char *buf = (char *)wm_m15_new(0x70ULL);
    v2u64 h = *(const volatile v2u64 *)&wm_m15_hdr;
    s.ptr = buf;
    *(v2u64 *)&s.len = h;
    v16u8 c4 = *(const v16u8 *)(wm_m15_lit + 0x40), c5 = *(const v16u8 *)(wm_m15_lit + 0x50);
    *(v16u8 *)(buf + 0x40) = c4; *(v16u8 *)(buf + 0x50) = c5;
    *(v16u8 *)(buf + 0x5b) = *(const v16u8 *)(wm_m15_lit + 0x5b);
    v16u8 c0 = *(const v16u8 *)(wm_m15_lit + 0x00), c1 = *(const v16u8 *)(wm_m15_lit + 0x10);
    *(v16u8 *)(buf + 0x00) = c0; *(v16u8 *)(buf + 0x10) = c1;
    v16u8 c3 = *(const v16u8 *)(wm_m15_lit + 0x30), c2 = *(const v16u8 *)(wm_m15_lit + 0x20);
    *(v16u8 *)(buf + 0x30) = c3; *(v16u8 *)(buf + 0x20) = c2;
    buf[0x6b] = 0;
    bool res = wm_m15_call(&s, *(void *const *)(op + 0x18), rew);
    if (s.tag < 0) wm_m15_del(s.ptr);
    return res;
}

/* === 4. mlir::detail::InterfaceMap::insertModel<Model> (N = 1..28 fn ptrs!) === */
void *wm_im_new(size_t sz);
__attribute__((cold)) void wm_im_init_tid(void);
void wm_im_insert(void *self, void *tid, void *model);
extern uint8_t wm_im_guard __attribute__((visibility("hidden")));
extern void *wm_im_tid __attribute__((visibility("hidden")));

void wm_im_f0(void)  __attribute__((visibility("hidden")));
void wm_im_f1(void)  __attribute__((visibility("hidden")));
void wm_im_f2(void)  __attribute__((visibility("hidden")));
void wm_im_f3(void)  __attribute__((visibility("hidden")));
void wm_im_f4(void)  __attribute__((visibility("hidden")));
void wm_im_f5(void)  __attribute__((visibility("hidden")));
void wm_im_f6(void)  __attribute__((visibility("hidden")));
void wm_im_f7(void)  __attribute__((visibility("hidden")));
void wm_im_f8(void)  __attribute__((visibility("hidden")));
void wm_im_f9(void)  __attribute__((visibility("hidden")));
void wm_im_f10(void) __attribute__((visibility("hidden")));
void wm_im_f11(void) __attribute__((visibility("hidden")));
void wm_im_f12(void) __attribute__((visibility("hidden")));
void wm_im_f13(void) __attribute__((visibility("hidden")));
void wm_im_f14(void) __attribute__((visibility("hidden")));
void wm_im_f15(void) __attribute__((visibility("hidden")));
void wm_im_f16(void) __attribute__((visibility("hidden")));
void wm_im_f17(void) __attribute__((visibility("hidden")));
void wm_im_f18(void) __attribute__((visibility("hidden")));
void wm_im_f19(void) __attribute__((visibility("hidden")));
void wm_im_f20(void) __attribute__((visibility("hidden")));
void wm_im_f21(void) __attribute__((visibility("hidden")));
void wm_im_f22(void) __attribute__((visibility("hidden")));
void wm_im_f23(void) __attribute__((visibility("hidden")));
void wm_im_f24(void) __attribute__((visibility("hidden")));
void wm_im_f25(void) __attribute__((visibility("hidden")));
void wm_im_f26(void) __attribute__((visibility("hidden")));
void wm_im_f27(void) __attribute__((visibility("hidden")));

}

template<int N>
static inline void wm_im_impl(void *self) {
    void (*volatile *m)(void) = (void (*volatile *)(void))wm_im_new((size_t)N * 8ULL);
    if constexpr (N > 0)  m[0]  = wm_im_f0;
    if constexpr (N > 1)  m[1]  = wm_im_f1;
    if constexpr (N > 2)  m[2]  = wm_im_f2;
    if constexpr (N > 3)  m[3]  = wm_im_f3;
    if constexpr (N > 4)  m[4]  = wm_im_f4;
    if constexpr (N > 5)  m[5]  = wm_im_f5;
    if constexpr (N > 6)  m[6]  = wm_im_f6;
    if constexpr (N > 7)  m[7]  = wm_im_f7;
    if constexpr (N > 8)  m[8]  = wm_im_f8;
    if constexpr (N > 9)  m[9]  = wm_im_f9;
    if constexpr (N > 10) m[10] = wm_im_f10;
    if constexpr (N > 11) m[11] = wm_im_f11;
    if constexpr (N > 12) m[12] = wm_im_f12;
    if constexpr (N > 13) m[13] = wm_im_f13;
    if constexpr (N > 14) m[14] = wm_im_f14;
    if constexpr (N > 15) m[15] = wm_im_f15;
    if constexpr (N > 16) m[16] = wm_im_f16;
    if constexpr (N > 17) m[17] = wm_im_f17;
    if constexpr (N > 18) m[18] = wm_im_f18;
    if constexpr (N > 19) m[19] = wm_im_f19;
    if constexpr (N > 20) m[20] = wm_im_f20;
    if constexpr (N > 21) m[21] = wm_im_f21;
    if constexpr (N > 22) m[22] = wm_im_f22;
    if constexpr (N > 23) m[23] = wm_im_f23;
    if constexpr (N > 24) m[24] = wm_im_f24;
    if constexpr (N > 25) m[25] = wm_im_f25;
    if constexpr (N > 26) m[26] = wm_im_f26;
    if constexpr (N > 27) m[27] = wm_im_f27;
    if (__builtin_expect_with_probability((__atomic_load_n(&wm_im_guard, __ATOMIC_ACQUIRE) & 1U) == 0U, 0, 0.99999)) {
        wm_im_init_tid();
    }
    wm_im_insert(self, wm_im_tid, (void *)m);
}

extern "C" {

void wm_im_1(void *s)  { wm_im_impl<1>(s); }
void wm_im_2(void *s)  { wm_im_impl<2>(s); }
void wm_im_3(void *s)  { wm_im_impl<3>(s); }
void wm_im_4(void *s)  { wm_im_impl<4>(s); }
void wm_im_5(void *s)  { wm_im_impl<5>(s); }
void wm_im_6(void *s)  { wm_im_impl<6>(s); }
void wm_im_7(void *s)  { wm_im_impl<7>(s); }
void wm_im_8(void *s)  { wm_im_impl<8>(s); }
void wm_im_9(void *s)  { wm_im_impl<9>(s); }
void wm_im_10(void *s) { wm_im_impl<10>(s); }
void wm_im_11(void *s) { wm_im_impl<11>(s); }
void wm_im_12(void *s) { wm_im_impl<12>(s); }
void wm_im_13(void *s) { wm_im_impl<13>(s); }
void wm_im_14(void *s) { wm_im_impl<14>(s); }
void wm_im_15(void *s) { wm_im_impl<15>(s); }
void wm_im_16(void *s) { wm_im_impl<16>(s); }
void wm_im_17(void *s) { wm_im_impl<17>(s); }
void wm_im_18(void *s) { wm_im_impl<18>(s); }
void wm_im_19(void *s) { wm_im_impl<19>(s); }
void wm_im_20(void *s) { wm_im_impl<20>(s); }
void wm_im_21(void *s) { wm_im_impl<21>(s); }
void wm_im_22(void *s) { wm_im_impl<22>(s); }
void wm_im_23(void *s) { wm_im_impl<23>(s); }
void wm_im_24(void *s) { wm_im_impl<24>(s); }
void wm_im_25(void *s) { wm_im_impl<25>(s); }
void wm_im_26(void *s) { wm_im_impl<26>(s); }
void wm_im_27(void *s) { wm_im_impl<27>(s); }
void wm_im_28(void *s) { wm_im_impl<28>(s); }
}
