/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (MLIR RegisteredOperationName::Model<Op>,
 * PAC-signed interface-map constructors, BytecodeOpInterface / VectorUnrollOpInterface /
 * OpAsmOpInterface / PtrLikeTypeInterface / InferIntRangeInterface / CallableOpInterface
 * trait models, Builder::getAffineDimExpr, llvm::function_ref capture trampolines,
 * Swift Bool & void PAC wrappers, StringRef op/attribute name getters, and Swift metadata).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

static char mgm_local_tbl[64];

extern "C" {
extern char mgm_meta[] __attribute__((visibility("hidden")));
void mgm_fn0(void) __attribute__((visibility("hidden")));
void mgm_fn1(void *a);
void mgm_fn2(void *a, void *b);
void mgm_fn3(void *a, void *b, void *c);
void mgm_fn4(void *a, void *b, void *c, void *d);
void mgm_fn5(void *a, void *b, void *c, void *d, void *e);
void *mgm_fn2_ret(void *a, void *b);
uint32_t mgm_fn1_u32(void *a);
uint64_t mgm_fn3_u64(void *a, void *b, void *c);
[[noreturn]] void mgm_noreturn(void);

/* x976: RegisteredOperationName::Model<Op> 4-arg drop-self forwarder (5 insns) */
void mgm_model_fwd4(void *self, void *a, void *b, void *c, void *d) {
    (void)self;
    mgm_fn4(a, b, c, d);
}

/* x274: RegisteredOperationName::Model<Op> 4-arg drop-2 forwarder (5 insns) */
void mgm_model_fwd4_drop2(void *a, void *b, void *c, void *d, void *e, void *f) {
    (void)a; (void)b;
    mgm_fn4(c, d, e, f);
}

/* x699: Swift/C++ bool PAC wrapper (7 insns) */
bool mgm_pac_wrap_bool(void *a) {
    return (mgm_fn1_u32(a) & 1U) != 0;
}

/* x38: Swift/C++ void PAC wrapper (6 insns) */
void mgm_pac_wrap_void(void) {
    mgm_fn0();
}

/* x47: noreturn D0 / trap call (4 insns) */
[[noreturn]] void mgm_noreturn_wrap(void) {
    mgm_noreturn();
}

/* x641: RegisteredOperationName::Model<Op> PAC-signed fn + tagged table ptr (9 insns) */
struct TaggedFnRet { void (*fn)(void); uint64_t p1; uint64_t p2; uint64_t tagged; };
TaggedFnRet mgm_pac_fn_tagged(void) {
    TaggedFnRet r;
    r.fn = mgm_fn0;
    r.tagged = (uint64_t)mgm_local_tbl | 2ULL;
    return r;
}

/* x159: llvm::function_ref<InFlightDiagnostic(...)> stack struct init (12 insns) */
struct DiagBuf { uint64_t d[4]; uint16_t tag; uint16_t pad[3]; };
struct InFlightDiag { uint64_t w[3]; };
InFlightDiag mgm_fn2_diag(void *a, void *b);
InFlightDiag mgm_fref_diag(void *const *ctx) {
    void *arg = *ctx;
    DiagBuf b;
    b.tag = 0x101U;
    return mgm_fn2_diag(arg, &b);
}

/* x76: mlir::Builder::getAffineDimExpr swap-and-deref (4 insns) */
void mgm_builder_swap_deref(void *const *self, void *a) {
    mgm_fn2(a, *self);
}

/* x67: llvm::function_ref<Attribute(Attribute, S16, S16)> (13 insns) */
struct Pair16 { uint64_t a, b; };
void mgm_fref_pair16_2(void *ctx, void *op, Pair16 a, Pair16 b) {
    (void)ctx;
    Pair16 ca = a, cb = b;
    mgm_fn3(op, &ca, &cb);
}

/* x58: llvm::function_ref<void(TypeStorage*)> (13 insns) */
struct CapCtxPtr { void *const *p; void *ctx; };
void mgm_fref_store_res(const CapCtxPtr *c, void **out) {
    *out = mgm_fn2_ret(c->ctx, *c->p);
}

/* x41: CallableOpInterfaceInterfaceTraits::Model<Op> (5 insns) */
void mgm_callable_iface_30_60_18(void *self, char *op) {
    (void)self;
    char *p = *(char *const *)(op + 0x30);
    char *q = *(char *const *)(p + 0x60);
    mgm_fn2(op, *(void *const *)(q + 0x18));
}

/* x283: VectorUnrollOpInterfaceInterfaceTraits::Model<Op> (10 insns) */
void mgm_iface_op_arg0(void *self, void *op) {
    (void)self;
    void *slot = op;
    mgm_fn1(&slot);
}

/* x550: BytecodeOpInterfaceInterfaceTraits::Model<Op> (11 insns) */
void mgm_iface_op_arg1(void *self, void *op, void *arg) {
    (void)self;
    void *slot = op;
    mgm_fn2(&slot, arg);
}

/* x83: OpAsmOpInterfaceInterfaceTraits::Model<Op> (12 insns) */
void mgm_iface_op_arg2(void *self, void *op, void *a, void *b) {
    (void)self;
    void *slot = op;
    mgm_fn3(&slot, a, b);
}

/* x63: PtrLikeTypeInterfaceInterfaceTraits::Model<Op> (13 insns) */
void mgm_iface_op_arg3(void *self, void *op, void *a, void *b, void *c) {
    (void)self;
    void *slot = op;
    mgm_fn4(&slot, a, b, c);
}

/* x39: InferIntRangeInterfaceInterfaceTraits::Model<Op> (14 insns) */
void mgm_iface_op_arg4(void *self, void *op, void *a, void *b, void *c, void *d) {
    (void)self;
    void *slot = op;
    mgm_fn5(&slot, a, b, c, d);
}

/* x383: RegisteredOperationName::Model<Op> offset-0x38 + return {res, 1} (10 insns) */
struct OptRes { uint64_t val; uint32_t ok; };
OptRes mgm_model_off38_ok(void *self, char *op, void *a, void *b) {
    (void)self;
    uint64_t r = mgm_fn3_u64(op + 0x38, a, b);
    return { r, 1U };
}

/* x136: llvm::function_ref<void(Op*)> 2-capture unpacker (4 insns) */
struct Cap2 { void *a; void *b; };
void mgm_fref_cap2(const Cap2 *cap, void *op) {
    mgm_fn3(op, cap->b, cap->a);
}

/* x87: Swift MetalPerformanceShadersGraph type metadata accessor (4 insns) */
struct MetaPair { void *meta; uint64_t state; };
MetaPair mgm_swift_meta(void) {
    return { mgm_meta, 0ULL };
}

/* StringRef constant name getters (lengths 1..40, 4 insns each!) */
struct StrRef { const char *ptr; uint64_t len; };

StrRef mgm_strref_1(void) { return { mgm_meta, 1ULL }; }
StrRef mgm_strref_2(void) { return { mgm_meta, 2ULL }; }
StrRef mgm_strref_3(void) { return { mgm_meta, 3ULL }; }
StrRef mgm_strref_4(void) { return { mgm_meta, 4ULL }; }
StrRef mgm_strref_5(void) { return { mgm_meta, 5ULL }; }
StrRef mgm_strref_6(void) { return { mgm_meta, 6ULL }; }
StrRef mgm_strref_7(void) { return { mgm_meta, 7ULL }; }
StrRef mgm_strref_8(void) { return { mgm_meta, 8ULL }; }
StrRef mgm_strref_9(void) { return { mgm_meta, 9ULL }; }
StrRef mgm_strref_10(void) { return { mgm_meta, 10ULL }; }
StrRef mgm_strref_11(void) { return { mgm_meta, 11ULL }; }
StrRef mgm_strref_12(void) { return { mgm_meta, 12ULL }; }
StrRef mgm_strref_13(void) { return { mgm_meta, 13ULL }; }
StrRef mgm_strref_14(void) { return { mgm_meta, 14ULL }; }
StrRef mgm_strref_15(void) { return { mgm_meta, 15ULL }; }
StrRef mgm_strref_16(void) { return { mgm_meta, 16ULL }; }
StrRef mgm_strref_17(void) { return { mgm_meta, 17ULL }; }
StrRef mgm_strref_18(void) { return { mgm_meta, 18ULL }; }
StrRef mgm_strref_19(void) { return { mgm_meta, 19ULL }; }
StrRef mgm_strref_20(void) { return { mgm_meta, 20ULL }; }
StrRef mgm_strref_21(void) { return { mgm_meta, 21ULL }; }
StrRef mgm_strref_22(void) { return { mgm_meta, 22ULL }; }
StrRef mgm_strref_23(void) { return { mgm_meta, 23ULL }; }
StrRef mgm_strref_24(void) { return { mgm_meta, 24ULL }; }
StrRef mgm_strref_25(void) { return { mgm_meta, 25ULL }; }
StrRef mgm_strref_26(void) { return { mgm_meta, 26ULL }; }
StrRef mgm_strref_27(void) { return { mgm_meta, 27ULL }; }
StrRef mgm_strref_28(void) { return { mgm_meta, 28ULL }; }
StrRef mgm_strref_29(void) { return { mgm_meta, 29ULL }; }
StrRef mgm_strref_30(void) { return { mgm_meta, 30ULL }; }
StrRef mgm_strref_31(void) { return { mgm_meta, 31ULL }; }
StrRef mgm_strref_32(void) { return { mgm_meta, 32ULL }; }
StrRef mgm_strref_33(void) { return { mgm_meta, 33ULL }; }
StrRef mgm_strref_34(void) { return { mgm_meta, 34ULL }; }
StrRef mgm_strref_35(void) { return { mgm_meta, 35ULL }; }
StrRef mgm_strref_36(void) { return { mgm_meta, 36ULL }; }
StrRef mgm_strref_37(void) { return { mgm_meta, 37ULL }; }
StrRef mgm_strref_38(void) { return { mgm_meta, 38ULL }; }
StrRef mgm_strref_39(void) { return { mgm_meta, 39ULL }; }
StrRef mgm_strref_40(void) { return { mgm_meta, 40ULL }; }

void mgm_fn6(void *a, void *b, void *c, void *d, void *e, void *f);
void mgm_model_fwd1(void *self, void *a) { (void)self; mgm_fn1(a); }
void mgm_model_fwd2(void *self, void *a, void *b) { (void)self; mgm_fn2(a, b); }
void mgm_model_fwd3(void *self, void *a, void *b, void *c) { (void)self; mgm_fn3(a, b, c); }
void mgm_model_fwd5(void *self, void *a, void *b, void *c, void *d, void *e) { (void)self; mgm_fn5(a, b, c, d, e); }
void mgm_model_fwd6(void *self, void *a, void *b, void *c, void *d, void *e, void *f) { (void)self; mgm_fn6(a, b, c, d, e, f); }
void mgm_model_fwd1_drop2(void *a, void *b, void *c) { (void)a; (void)b; mgm_fn1(c); }
void mgm_model_fwd2_drop2(void *a, void *b, void *c, void *d) { (void)a; (void)b; mgm_fn2(c, d); }
void mgm_model_fwd3_drop2(void *a, void *b, void *c, void *d, void *e) { (void)a; (void)b; mgm_fn3(c, d, e); }
void mgm_model_fwd5_drop2(void *a, void *b, void *c, void *d, void *e, void *f, void *g) { (void)a; (void)b; mgm_fn5(c, d, e, f, g); }
void mgm_model_fwd6_drop2(void *a, void *b, void *c, void *d, void *e, void *f, void *g, void *h) { (void)a; (void)b; mgm_fn6(c, d, e, f, g, h); }
}
