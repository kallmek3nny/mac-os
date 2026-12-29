/* Instruction-matching decompilation of 26B131-arm64e libmetallinker.dylib
 * (Apple's Metal AIR bitcode/binary linker: all 22 clang::metalfe::isAIR*Intrinsic
 * classifiers, AIR metadata & function/version/compile-options decoders,
 * AIUberFunctionConstant, std::to_string(AIRIntrinsicID), Bind stream printers,
 * llvm::StringSwitch, SmallVector, libc++ RB-tree/string/std::function helpers).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {
size_t strlen(const char *s);
void *memcpy(void *dst, const void *src, size_t n);
void *operator_new_typed(size_t sz, uint64_t type_id);
void operator_delete_raw(void *p);
void operator_delete_typed(void *p, uint64_t type_id);
[[noreturn]] void __assert_rtn(const char *func, const char *file, int line, const char *expr);
[[noreturn]] void ml_throw_bad_array_new_length_impl(void);
[[noreturn]] void ml_throw_bad_function_call_impl(const char *msg);

void ml_optimize_used_list_impl(void *a, void *b, void *c);
void ml_rb_balance_after_insert(void *root, void *node);
void *ml_module_get_named_metadata(const void *mod, const void *twine);
void *ml_named_md_get_operand(const void *nmd, uint32_t idx);
void *ml_get_ai_func_by_kind(const char *kind, size_t len, const void *fn);
void ml_sv_grow(void *sv, void *firstEl, size_t minSize, size_t tSize);
void *ml_mdnode_get_operand(const void *node, uint32_t idx);
struct StringRefPair { const char *data; size_t len; };
StringRefPair ml_value_get_name(const void *val);
StringRefPair ml_named_md_get_name(const void *nmd);
void *ml_mdnode_get_temporary(void *ctx, const void *arr, size_t len);
void *ml_mdnode_get_distinct(void *ctx, const void *arr, size_t len);
void *ml_mdnode_get(void *ctx, const void *arr, size_t len);
void *ml_mdnode_get_context(const void *node);
void *ml_type_get_int1(void *ctx);
void *ml_const_int_get(void *ty, uint32_t val, bool isSigned);
void ml_mdnode_replace_operand(void *node, uint32_t idx, void *val);
uint32_t ml_get_air_intrinsic_id(const void *fn);
char *ml_string_init_len(void *str, size_t len);
void *ml_llvm_dbgs(void);
void *ml_raw_ostream_write_cstr(void *os, const char *s);
void *ml_raw_ostream_write_u32(void *os, uint32_t v);
void ml_value_print(const void *val, void *os, const void *slotTracker);
void ml_diag_handler_invoke(void *ctx, const void *diag);
uint32_t ml_get_next_diag_kind(void);

__attribute__((visibility("hidden"))) extern const char *const g_airIntrinsicNames[];
__attribute__((visibility("hidden"))) extern uint32_t g_uberDiagKind;

void MTLOptimizeUsedListForFunctionConstants(void *a, void *b, void *c) {
    ml_optimize_used_list_impl(a, b, c);
}

struct TreeNode {
    TreeNode *left;
    TreeNode *right;
    TreeNode *parent;
};

struct TreeBase {
    TreeNode *beginNode;
    TreeNode *endNode;
    size_t size;
};

__attribute__((noinline))
void ml_tree_deleter(void *self, TreeNode *nd) {
    while (nd) {
        ml_tree_deleter(self, nd->left);
        TreeNode *r = nd->right;
        operator_delete_raw(nd);
        nd = r;
    }
}

void ml_tree_insert_node_at(TreeBase *tree, TreeNode *parent, TreeNode **child, TreeNode *new_node) {
    new_node->left = nullptr;
    new_node->right = nullptr;
    new_node->parent = parent;
    *child = new_node;
    if (tree->beginNode->left)
        tree->beginNode = tree->beginNode->left;
    ml_rb_balance_after_insert(tree->endNode, new_node);
    tree->size = tree->size + 1;
}

struct AllocRes {
    void *ptr;
    size_t count;
};

[[noreturn]] __attribute__((noinline))
void ml_throw_bad_arr_new_len(void) {
    ml_throw_bad_array_new_length_impl();
}

AllocRes ml_alloc_at_least_const(void *alloc, size_t n) {
    (void)alloc;
    if (n > 0x1fffffffffffffffULL)
        ml_throw_bad_arr_new_len();
    return { operator_new_typed(n << 3, 0x00020c0093837f09ULL), n };
}

struct SmallVecConst {
    void **beg;
    void **end;
    void **cap;
    void *firstEl[1];
};

void ml_sv_const_push_back(SmallVecConst *sv, void *const *elt) {
    if (sv->end >= sv->cap)
        ml_sv_grow(sv, &sv->firstEl[0], 0, 8);
    *sv->end = *elt;
    sv->end = sv->end + 1;
}

struct TwineBuf {
    const char *lhs;
    const void *rhs;
    uint16_t kinds;
};

void *ml_get_ai_language_version(const void *mod) {
    TwineBuf t;
    t.lhs = "air.language_version";
    t.kinds = 0x103;
    void *nmd = ml_module_get_named_metadata(mod, &t);
    return ml_named_md_get_operand(nmd, 0);
}

void *ml_get_ai_version(const void *mod) {
    TwineBuf t;
    t.lhs = "air.version";
    t.kinds = 0x103;
    void *nmd = ml_module_get_named_metadata(mod, &t);
    return ml_named_md_get_operand(nmd, 0);
}

void *ml_get_ai_function(const void *fn) {
    void *r = ml_get_ai_func_by_kind("air.vertex", 10, fn);
    if (r)
        return r;
    r = ml_get_ai_func_by_kind("air.fragment", 12, fn);
    if (r)
        return r;
    return ml_get_ai_func_by_kind("air.kernel", 10, fn);
}

void *ml_get_ai_vertex_function(const void *fn) {
    return ml_get_ai_func_by_kind("air.vertex", 10, fn);
}

void *ml_get_ai_fragment_function(const void *fn) {
    return ml_get_ai_func_by_kind("air.fragment", 12, fn);
}

void *ml_get_ai_kernel_function(const void *fn) {
    return ml_get_ai_func_by_kind("air.kernel", 10, fn);
}

struct AIRInfoFinderBuf {
    void *beg0;
    void *end0;
    uint8_t pad[0x30];
    void *beg1;
    void *end1;
};

void ml_air_info_finder_reset(AIRInfoFinderBuf *self) {
    self->end0 = self->beg0;
    self->end1 = self->beg1;
}

__attribute__((noinline))
StringRefPair ml_ainode_get_string_operand(const void *node, uint32_t idx) {
    void *op = ml_mdnode_get_operand(node, idx);
    if (!op)
        return { nullptr, 0 };
    return ml_value_get_name(op);
}

bool ml_ai_compile_options_classof(const void *nmd) {
    StringRefPair name = ml_named_md_get_name(nmd);
    if (name.len != 19)
        return false;
    return __builtin_memcmp(name.data, "air.compile_options", 19) == 0;
}

struct StringSwitchBool {
    const char *str;
    size_t len;
    const bool *result;
};

StringSwitchBool *ml_string_switch_case9(StringSwitchBool *self, const char *s, const bool *val) {
    if (!self->result && self->len == 8 && __builtin_memcmp(s, self->str, 8) == 0)
        self->result = val;
    return self;
}

StringSwitchBool *ml_string_switch_case15(StringSwitchBool *self, const char *s, const bool *val) {
    if (!self->result && self->len == 14 && __builtin_memcmp(s, self->str, 14) == 0)
        self->result = val;
    return self;
}

[[noreturn]] void ml_aiversion_get_impl(void) {
    __builtin_trap();
}

struct ValueHeader {
    uint8_t pad0[8];
    uint8_t subclassId;
    uint8_t pad9[0x2b];
    uint32_t numOps;    /* +0x34 */
    uint32_t bitWidth;  /* +0x38 */
    uint32_t pad3c;
    uint64_t intVal;    /* +0x40 */
};

bool ml_aisourcefile_classof(const ValueHeader *v) {
    if (!v || v->subclassId != 0x11 || v->numOps != 1)
        return false;
    auto *op = (const ValueHeader *)ml_mdnode_get_operand(v, 0);
    if (!op)
        return false;
    return op->subclassId == 0x12;
}

void *ml_ainode_get_impl_uber(void *ctx, const void *arr, size_t len, uint32_t storage, bool distinct) {
    if (storage)
        return ml_mdnode_get_temporary(ctx, arr, len);
    if (distinct)
        return ml_mdnode_get_distinct(ctx, arr, len);
    return ml_mdnode_get(ctx, arr, len);
}

void ml_uber_fc_replace_required(ValueHeader *node, bool req) {
    uint32_t idx = (node->numOps == 4) ? 3 : 4;
    void *ctx = ml_mdnode_get_context(node);
    void *i1 = ml_type_get_int1(ctx);
    void *c = ml_const_int_get(i1, req, false);
    ml_mdnode_replace_operand(node, idx, c);
}

bool ml_aiarg_has_func_const(const void *arg) {
    StringRefPair name = ml_ainode_get_string_operand(arg, 1);
    if (name.len != 21)
        return true;
    return __builtin_memcmp(name.data, "air.function_constant", 21) != 0;
}

/* ==================== All 22 clang::metalfe::isAIR*Intrinsic ==================== */
#define DEF_IS_AIR_INTRINSIC(fn_name, base_id, count) \
bool fn_name(const void *fn) { \
    StringRefPair name = ml_value_get_name(fn); \
    if (name.len < 4 || __builtin_memcmp(name.data, "air.", 4) != 0) \
        return false; \
    return (uint32_t)(ml_get_air_intrinsic_id(fn) - (base_id)) < (count); \
}

DEF_IS_AIR_INTRINSIC(ml_isAIRAtomicIntrinsic, 0x02, 0x24)
DEF_IS_AIR_INTRINSIC(ml_isAIRClzIntrinsic, 0x26, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRCtzIntrinsic, 0x32, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRDfdxIntrinsic, 0x3e, 0x08)
DEF_IS_AIR_INTRINSIC(ml_isAIRDfdyIntrinsic, 0x46, 0x08)
DEF_IS_AIR_INTRINSIC(ml_isAIRFwidthIntrinsic, 0x4e, 0x08)
DEF_IS_AIR_INTRINSIC(ml_isAIRSampleTexture1DIntrinsic, 0x58, 0x06)
DEF_IS_AIR_INTRINSIC(ml_isAIRSampleTexture1DArrayIntrinsic, 0x5e, 0x06)
DEF_IS_AIR_INTRINSIC(ml_isAIRSampleTexture2DIntrinsic, 0x64, 0x06)
DEF_IS_AIR_INTRINSIC(ml_isAIRSampleTexture2DArrayIntrinsic, 0x6a, 0x06)
DEF_IS_AIR_INTRINSIC(ml_isAIRSampleTexture3DIntrinsic, 0x70, 0x06)
DEF_IS_AIR_INTRINSIC(ml_isAIRSampleTextureCubeIntrinsic, 0x76, 0x06)
DEF_IS_AIR_INTRINSIC(ml_isAIRWriteTexture1DIntrinsic, 0x82, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRWriteTexture1DArrayIntrinsic, 0x8e, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRWriteTexture2DIntrinsic, 0x9a, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRWriteTexture2DArrayIntrinsic, 0xa6, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRWriteTexture3DIntrinsic, 0xb2, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRWriteTextureCubeIntrinsic, 0xbe, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRWriteTextureCubeArrayIntrinsic, 0xca, 0x0c)
DEF_IS_AIR_INTRINSIC(ml_isAIRVStoreIntrinsic, 0xd7, 0x48)
DEF_IS_AIR_INTRINSIC(ml_isAIRVStoreHalfIntrinsic, 0x11f, 0x78)
DEF_IS_AIR_INTRINSIC(ml_isAIRVStoreAHalfIntrinsic, 0x197, 0x78)

__attribute__((noinline))
void *ml_basic_string_ctor_cstr(void *self, const char *s) {
    size_t len = strlen(s);
    char *dst = ml_string_init_len(self, len);
    memcpy(dst, s, len);
    dst[len] = '\0';
    return self;
}

struct BindInfo {
    uint32_t index;
    uint32_t pad4;
    const void *val;
};

__attribute__((noinline))
void *ml_bind_print(void *os, const BindInfo *b) {
    void *os1 = ml_raw_ostream_write_cstr(os, "[");
    void *os2 = ml_raw_ostream_write_u32(os1, b->index);
    void *os3 = ml_raw_ostream_write_cstr(os2, "] ");
    ml_value_print(b->val, os3, nullptr);
    return os3;
}

void ml_bind_dump(const BindInfo *b) {
    void *os = ml_llvm_dbgs();
    void *os2 = ml_bind_print(os, b);
    ml_raw_ostream_write_cstr(os2, "\n");
}

void ml_diag_dtor_d1(void) {}

[[noreturn]] void ml_throw_bad_function_call(void) {
    ml_throw_bad_function_call_impl("std::bad_function_call was thrown in -fno-exceptions mode");
}

void ml_diag_dtor_d0(void *p) {
    operator_delete_typed(p, 0x010e1c40f24691a2ULL);
}

void ml_func_dtor_d0(void *p) {
    operator_delete_typed(p, 0x000a1c40bd48d6d6ULL);
}

void ml_func_destroy(void) {}

void ml_func_invoke(const void *self, const void *diag) {
    void *const *pctx = *(void *const *const *)((const char *)self + 8);
    ml_diag_handler_invoke(*pctx, diag);
}

void ml_global_sub_i(void) {
    g_uberDiagKind = ml_get_next_diag_kind();
}

[[noreturn]] void ml_remove_unused_cold1(void) {
    __assert_rtn("MTLRemoveUnusedFunctionConstantsFromUsedList", "Metadata.cpp", 0xef, "assert");
}

[[noreturn]] void ml_remove_unused_cold2(void) {
    __assert_rtn("MTLRemoveUnusedFunctionConstantsFromUsedList", "Metadata.cpp", 0x61, "assert");
}
}

struct OptionalU32 {
    uint32_t val;
    bool hasVal;
    ~OptionalU32();
};

extern "C" {
OptionalU32 ml_uber_fc_get_index(const ValueHeader *node) {
    OptionalU32 out;
    if (node->numOps > 3) {
        auto *op = (const ValueHeader *)ml_mdnode_get_operand(node, 3);
        if (op->bitWidth == 0x20) {
            out.hasVal = true;
            out.val = (uint32_t)op->intVal;
            return out;
        }
    }
    out.hasVal = false;
    return out;
}

struct StdStringOut {
    uint64_t w[3];
    ~StdStringOut();
};

StdStringOut ml_to_string_air_id(uint32_t id) {
    StdStringOut out;
    ml_basic_string_ctor_cstr(&out, g_airIntrinsicNames[id - 2]);
    return out;
}
}
