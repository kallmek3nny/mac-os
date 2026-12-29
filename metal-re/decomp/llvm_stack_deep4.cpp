/* Instruction-matching C++ decompilation shared across 26B131-arm64e
 * libLLVMContainer.dylib and libLLVM-32023.dylib:
 * ObjectFile::getRelocationHidden (9i), sys::MutexImpl::{acquire,~MutexImpl} (9i, 14i),
 * DAGTypeLegalizer::SoftenFloatRes_MERGE_VALUES (15i), Function::addAttributes (19i),
 * LoopBase::LoopBase (16i), RTLIB::getFPTOSINT (29i RAW), DominanceFrontierBase::
 * releaseMemory (18i), GlobalVariable::removeFromParent (16i), ValueMapper::mapValue
 * (16i), TextChangeReporter::omitAfter (19i), OuterAnalysisManagerProxy::Result (8i),
 * and CommonArchiveMemberHeader::getRawLastModified (26i).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using v2u64 = uint64_t __attribute__((vector_size(16)));

extern "C" {
extern const double ls4_d0 __attribute__((visibility("hidden")));
extern const char ls4_s0[] __attribute__((visibility("hidden")));

void *ls4_err_ok(void);
uint32_t ls4_mutex_op(void *m);
void ls4_fn1(void *a);
void ls4_fn2(void *a, void *b);
void ls4_fn3(void *a, const char *b, void *c);
void *ls4_ret1(void *a);
void *ls4_ret2(void *a, void *b);
void *ls4_add_attrs(void *slot, void *ctx, uint64_t idx, void *attrs);
struct SdVal { void *node; uint64_t res; };
SdVal ls4_get_op(void *self, void *n);
SdVal ls4_set_soft(void *self, void *n, uint64_t res_zext, void *n2);
uint64_t ls4_find_last_not(void *str, const char *pat, uint32_t a2, uint64_t a3);

/* libLLVMContainer: ObjectFile::getRelocationHidden (9 insns) */
struct ErrPair { uint64_t code; void *cat; };
ErrPair ls4_reloc_hidden_false(const void *self, uint64_t dr, uint8_t *out) {
    (void)self; (void)dr;
    *out = 0U;
    return { 0ULL, ls4_err_ok() };
}

/* libLLVMContainer: sys::MutexImpl::acquire (9 insns) */
bool ls4_mutex_acquire(void *const *self) {
    return ls4_mutex_op(*self) == 0U;
}

/* libLLVMContainer: sys::MutexImpl::~MutexImpl (14 insns) */
void *ls4_mutex_dtor(void *const *self) {
    void *m = *self;
    ls4_fn1(m);
    ls4_fn1(m);
    return (void *)self;
}

/* libLLVMContainer: DAGTypeLegalizer::SoftenFloatRes_MERGE_VALUES (15 insns) */
SdVal ls4_soften_merge(void *self, void *node) {
    SdVal v = ls4_get_op(self, node);
    SdVal r = ls4_set_soft(self, v.node, (uint64_t)(uint32_t)v.res, v.node);
    return { r.node, (uint64_t)(uint32_t)r.res };
}

/* libLLVMContainer: llvm::Function::addAttributes (19 insns) */
void ls4_fn_add_attrs(char *fn, uint64_t idx, void *attrs) {
    void *cur = *(void *const *)(fn + 0x90);
    void *ctx = **(void *const *const *)(fn + 0x10);
    *(void **)(fn + 0x90) = ls4_add_attrs(&cur, ctx, idx, attrs);
}

/* libLLVMContainer: llvm::LoopBase<MachineBasicBlock, MachineLoop>::LoopBase (16 insns) */
void ls4_loop_base_ctor(char *self) {
    v2u64 z = { 0ULL, 0ULL };
    v2u64 ones = { ~0ULL, ~0ULL };
    *(v2u64 *)(self + 0x10) = z;
    *(v2u64 *)(self + 0x20) = z;
    *(v2u64 *)self = z;
    char *arr = self + 0x58;
    *(v2u64 *)arr = ones;
    *(uint64_t *)(self + 0x30) = 0ULL;
    *(char **)(self + 0x38) = arr;
    *(char **)(self + 0x40) = arr;
    *(v2u64 *)(self + 0x68) = ones;
    *(v2u64 *)(self + 0x78) = ones;
    *(v2u64 *)(self + 0x88) = ones;
    *(double *)(self + 0x48) = ls4_d0;
    *(uint32_t *)(self + 0x50) = 0U;
}

/* libLLVM-32023: DominanceFrontierBase::releaseMemory (18 insns) */
void ls4_domfront_release(char *self) {
    void **head = (void **)(self + 8);
    void *root = *head;
    void **ptr = head;
    ls4_fn2(&ptr, root);
    *(void **)self = head;
    *(uint64_t *)(self + 0x10) = 0ULL;
    *head = nullptr;
}

/* libLLVM-32023: GlobalVariable::removeFromParent (16 insns) */
void ls4_gv_remove_from_parent(char *self) {
    char *parent = *(char *const *)(self + 0x28);
    ls4_fn2(parent + 8, self);
    char *prev = *(char *const *)(self + 0x38);
    char *next = *(char *const *)(self + 0x40);
    *(char **)next = prev;
    *(char **)(prev + 8) = next;
    *(uint64_t *)(self + 0x38) = 0ULL;
    *(uint64_t *)(self + 0x40) = 0ULL;
}

/* libLLVM-32023: ValueMapper::mapValue (16 insns) */
void *ls4_value_mapper(void *const *self, void *val) {
    void *impl = *self;
    void *r = ls4_ret2(impl, val);
    ls4_fn1(&impl);
    return r;
}

/* libLLVM-32023: TextChangeReporter::omitAfter (19 insns) */
struct StrRef { const char *p; uint64_t n; };
struct TextBuf { uint64_t w[10]; };
void ls4_text_omit_after(const char *self, const char *p, uint64_t n) {
    StrRef sr = { p, n };
    void *os = *(void *const *)(self + 0x28);
    TextBuf buf;
    ls4_fn3(&buf, ls4_s0, &sr);
    ls4_fn2(&buf, os);
}

/* libLLVM-32023: CommonArchiveMemberHeader::getRawLastModified (26 insns) */
StrRef ls4_archive_raw_field12(const char *self) {
    StrRef sr = { *(const char *const *)(self + 0x10) + 0x10, 12ULL };
    uint64_t pos = ls4_find_last_not(&sr, ls4_s0, 1U, ~0ULL);
    uint64_t end = (pos + 1ULL >= sr.n) ? sr.n : pos + 1ULL;
    uint64_t rem = sr.n + end - 12ULL;
    return { sr.p, sr.n < rem ? sr.n : rem };
}
}
