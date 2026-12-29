/* Instruction-matching decompilation of 26B131-arm64e libComposeFilters-A.dylib
 * (Apple's Metal AIR image-filter shader composer: RsrcToKArgIndexMap,
 * llvm::raw_ostream, llvm::StringRef, llvm::Twine::isValid & constructors,
 * llvm::SmallVectorTemplateBase, llvm::IRBuilder::CreateLoad/CreateBr,
 * llvm::IRBuilderDefaultInserter::InsertHelper, llvm::GetElementPtrInst::getGEPReturnType,
 * libc++ RB-tree/vector/split_buffer helpers, and assertion cold handlers).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using int8_t = signed char;
using size_t = unsigned long;

extern "C" {
size_t strlen(const char *s);
void *memcpy(void *dst, const void *src, size_t n);
void *operator_new_typed(size_t sz, uint64_t type_id);
void operator_delete_raw(void *p);
[[noreturn]] void __assert_rtn(const char *func, const char *file, int line, const char *expr);
[[noreturn]] void cf_throw_bad_array_new_length_impl(void);
[[noreturn]] void cf_outlined_0(void);
[[noreturn]] void cf_outlined_1(void);
[[noreturn]] void cf_outlined_2(void);
[[noreturn]] void cf_rsrc_cold1(void);
[[noreturn]] void cf_strref_cold1(void);
[[noreturn]] void cf_twine_cstr_cold1(void);
[[noreturn]] void cf_twine_sr_cold1(void);
[[noreturn]] void cf_gep_cold1(void);

void *cf_raw_ostream_write(void *os, const char *p, size_t len);
uint32_t cf_map_lookup_u32(void *map_ptr, const uint32_t *key);
void *cf_user_new(size_t sz, unsigned uses);
void cf_loadinst_ctor(void *inst, void *ptr, void *name, uint32_t isVol, void *insBefore);
void cf_branchinst_ctor(void *inst, void *dest, void *insBefore);
void cf_sv_grow(void *sv, void *firstEl, size_t minSize, size_t tSize);
void cf_rb_balance_after_insert(void *root, void *node);
void cf_bb_add_node_to_list(void *ilist, void *inst);
void cf_value_set_name(void *val, const void *twine);
void *cf_gep_get_indexed_type(void *ty, const void *idx_ptr, size_t idx_len);
uint32_t cf_type_get_addrspace(void *ty);
void *cf_pointer_type_get(void *elemTy, uint32_t as);
void *cf_vector_type_get(void *elemTy, uint32_t numElems);
}

namespace std {
[[noreturn]] __attribute__((noinline))
void __throw_bad_array_new_length() __attribute__((abi_tag("nqn220106")));

[[noreturn]] __attribute__((noinline))
void __throw_bad_array_new_length() {
    cf_throw_bad_array_new_length_impl();
}
}

namespace llvm {

struct StringRef {
    const char *Data;
    size_t Length;
    __attribute__((noinline)) StringRef(const char *Str);
};

StringRef::StringRef(const char *Str) {
    Data = Str;
    if (!Str)
        cf_strref_cold1();
    Length = strlen(Str);
}

struct raw_ostream {
    void *vptr;
    char *OutBufStart;
    char *OutBufEnd;
    char *OutBufCur;

    raw_ostream &operator<<(const char *Str);
};

raw_ostream &raw_ostream::operator<<(const char *Str) {
    StringRef sr(Str);
    size_t len = sr.Length;
    if (OutBufCur + len > OutBufEnd)
        return *(raw_ostream *)cf_raw_ostream_write(this, sr.Data, len);
    memcpy(OutBufCur, sr.Data, len);
    OutBufCur += len;
    return *this;
}

class Twine {
public:
    const void *LHS;
    const void *RHS;
    uint8_t LHSKind;
    uint8_t RHSKind;

    __attribute__((noinline)) Twine(const char *Str);
    __attribute__((noinline)) Twine(const StringRef &Str);
    __attribute__((noinline)) bool isValid() const;
};

bool Twine::isValid() const {
    uint8_t lk = LHSKind;
    uint8_t rk = RHSKind;
    if (lk <= 1)
        return rk == 1;
    if (rk == 0)
        return false;
    if (rk == 1) {
        if (lk != 2)
            return true;
    } else if (lk != 2) {
        goto check_rhs;
    }
    {
        const Twine *lt = (const Twine *)LHS;
        if (lt->LHSKind == 0 || lt->RHSKind == 1)
            return false;
    }
check_rhs:
    if (rk == 2) {
        const Twine *rt = (const Twine *)RHS;
        if (rt->LHSKind == 0 || rt->RHSKind == 1)
            return false;
    }
    return true;
}

Twine::Twine(const char *Str) {
    RHSKind = 1;
    if (Str[0] != '\0') {
        LHS = Str;
        LHSKind = 3;
    } else {
        LHSKind = 1;
    }
    if (!isValid())
        cf_twine_cstr_cold1();
}

Twine::Twine(const StringRef &Str) {
    LHSKind = 5;
    RHSKind = 1;
    LHS = &Str;
    if (!isValid())
        cf_twine_sr_cold1();
}

struct Value {
    uint8_t pad0[0x10];
    void *VTy;
};

struct Type {
    uint8_t pad0[8];
    uint8_t SubclassID;
    uint8_t pad9[0x17];
    uint32_t NumElements;
};

struct Instruction {
    uint8_t pad0[0x38];
    Instruction *Prev;
    Instruction *Next;
    uint8_t pad48[8];
    uint64_t DebugLoc;
};

struct BasicBlock {
    uint8_t pad0[0x38];
    void *IListAnchor;
    Instruction *Head;
};

template <bool preserveNames>
struct IRBuilderDefaultInserter {
    __attribute__((noinline, visibility("default")))
    void InsertHelper(Instruction *I, const Twine &Name, BasicBlock *BB, Instruction *InsertPt) const;
};

template <>
void IRBuilderDefaultInserter<true>::InsertHelper(
    Instruction *I, const Twine &Name, BasicBlock *BB, Instruction *InsertPt) const {
    if (BB) {
        Instruction *prev = InsertPt->Prev;
        I->Prev = prev;
        I->Next = InsertPt;
        if (BB->Head == InsertPt) {
            BB->Head = I;
        } else {
            prev->Next = I;
        }
        InsertPt->Prev = I;
        cf_bb_add_node_to_list(&BB->IListAnchor, I);
    }
    cf_value_set_name(I, &Name);
}

struct ConstantFolder {};

template <bool preserveNames, typename T, typename Inserter>
struct IRBuilder : Inserter {
    uint32_t DebugLocLow;
    uint32_t DebugLocHigh;
    BasicBlock *BB;
    Instruction *InsertPt;

    Instruction *CreateLoad(Value *Ptr, const Twine &Name);
    Instruction *CreateBr(BasicBlock *Dest);
};

template <>
Instruction *IRBuilder<true, ConstantFolder, IRBuilderDefaultInserter<true>>::CreateLoad(
    Value *Ptr, const Twine &Name) {
    auto *I = (Instruction *)cf_user_new(0x58, 1);
    cf_loadinst_ctor(I, Ptr, nullptr, 0, nullptr);
    this->InsertHelper(I, Name, BB, InsertPt);
    if (DebugLocHigh)
        I->DebugLoc = *(uint64_t *)&DebugLocLow;
    return I;
}

template <>
Instruction *IRBuilder<true, ConstantFolder, IRBuilderDefaultInserter<true>>::CreateBr(
    BasicBlock *Dest) {
    auto *I = (Instruction *)cf_user_new(0x58, 1);
    cf_branchinst_ctor(I, Dest, nullptr);
    Twine empty("");
    this->InsertHelper(I, empty, BB, InsertPt);
    if (DebugLocHigh)
        I->DebugLoc = *(uint64_t *)&DebugLocLow;
    return I;
}

struct SmallVectorVal {
    Value **BeginX;
    Value **EndX;
    Value **CapacityX;
    Value *FirstEl[1];

    void push_back(Value *const &Elt);
};

void SmallVectorVal::push_back(Value *const &Elt) {
    if (EndX >= CapacityX)
        cf_sv_grow(this, &FirstEl[0], 0, 8);
    *EndX = Elt;
    EndX = EndX + 1;
}

struct GetElementPtrInst {
    static void *getGEPReturnType(Value *Ptr, const void *IdxPtr, size_t IdxLen);
};

void *GetElementPtrInst::getGEPReturnType(Value *Ptr, const void *IdxPtr, size_t IdxLen) {
    void *elemTy = cf_gep_get_indexed_type(Ptr->VTy, IdxPtr, IdxLen);
    if (!elemTy)
        cf_gep_cold1();
    uint32_t as = cf_type_get_addrspace(Ptr->VTy);
    void *ptrTy = cf_pointer_type_get(elemTy, as);
    Type *origTy = (Type *)Ptr->VTy;
    if (origTy->SubclassID == 0xf)
        return cf_vector_type_get(ptrTy, origTy->NumElements);
    return ptrTy;
}

} /* namespace llvm */

/* ==================== RsrcToKArgIndexMap & libc++ helpers ==================== */
struct MapVec {
    char *base;
};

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

struct SplitBufMap {
    char *first;
    char *begin;
    char *end;
    char *cap;
    ~SplitBufMap();
    __attribute__((noinline)) void destruct_at_end(char *new_end);
};

extern "C" {
uint32_t cf_rsrc_map_call(MapVec *self, uint32_t argType, uint32_t idx) {
    uint32_t key = idx;
    if (argType >= 6)
        cf_rsrc_cold1();
    if (argType == 4)
        key = 0;
    return cf_map_lookup_u32(self->base + (uint64_t)argType * 0x18ULL, &key);
}

struct AllocRes {
    void *ptr;
    size_t count;
};

AllocRes cf_alloc_at_least_map(void *alloc, size_t n) {
    (void)alloc;
    if (n >= 0x0aaaaaaaaaaaaaabULL)
        std::__throw_bad_array_new_length();
    return { operator_new_typed(n * 24, 0x01020c0062d53ee8ULL), n };
}

__attribute__((noinline, visibility("default")))
AllocRes cf_alloc_at_least_arg(void *alloc, size_t n) {
    (void)alloc;
    if (n > 0x1fffffffffffffffULL)
        std::__throw_bad_array_new_length();
    return { operator_new_typed(n << 3, 0x00020c0093837f09ULL), n };
}

AllocRes cf_alloc_at_least_carg(void *alloc, size_t n) {
    (void)alloc;
    if (n > 0x1fffffffffffffffULL)
        std::__throw_bad_array_new_length();
    return { operator_new_typed(n << 3, 0x00060c0044c4a2dfULL), n };
}

__attribute__((noinline))
void cf_tree_deleter_u32(void *self, TreeNode *nd) {
    while (nd) {
        cf_tree_deleter_u32(self, nd->left);
        TreeNode *r = nd->right;
        operator_delete_raw(nd);
        nd = r;
    }
}

struct StrPair {
    char *p0;
    size_t l0;
    int8_t tag0[8]; /* byte at +0x17 */
    char *p1;
    size_t l1;
    int8_t tag1[8]; /* byte at +0x2f */
};

__attribute__((noinline))
void cf_destroy_str_pair(StrPair *p) {
    if (p->tag1[7] < 0)
        operator_delete_raw(p->p1);
    if (p->tag0[7] < 0)
        operator_delete_raw(p->p0);
}

__attribute__((noinline))
void cf_tree_deleter_str(void *self, TreeNode *nd) {
    while (nd) {
        cf_tree_deleter_str(self, nd->left);
        TreeNode *r = nd->right;
        cf_destroy_str_pair((StrPair *)((char *)nd + 0x20));
        operator_delete_raw(nd);
        nd = r;
    }
}

void cf_tree_insert_node_at(TreeBase *tree, TreeNode *parent, TreeNode **child, TreeNode *new_node) {
    new_node->left = nullptr;
    new_node->right = nullptr;
    new_node->parent = parent;
    *child = new_node;
    if (tree->beginNode->left)
        tree->beginNode = tree->beginNode->left;
    cf_rb_balance_after_insert(tree->endNode, new_node);
    tree->size = tree->size + 1;
}

struct VecMap {
    char *beg;
    char *end;
    char *cap;
};

__attribute__((noinline))
void cf_vec_map_clear(VecMap *v) {
    char *b = v->beg;
    char *e = v->end;
    if (b != e) {
        do {
            TreeNode *root = *(TreeNode **)(e - 0x10);
            char *prev = e - 0x18;
            char *tmp = e - 0x10;
            cf_tree_deleter_u32(&tmp, root);
            e = prev;
        } while (e != b);
    }
    v->end = b;
}

void cf_vec_map_destroy(VecMap **pv) {
    VecMap *v = *pv;
    if (v->beg) {
        cf_vec_map_clear(v);
        operator_delete_raw((*pv)->beg);
    }
}

struct VecVal {
    void **beg;
    void **end;
    void **cap;
};

void cf_vec_val_vallocate(VecVal *v, size_t n) {
    if (n > 0x1fffffffffffffffULL)
        std::__throw_bad_array_new_length();
    AllocRes r = cf_alloc_at_least_arg(&v->cap, n);
    v->beg = (void **)r.ptr;
    v->end = (void **)r.ptr;
    v->cap = (void **)r.ptr + r.count;
}

[[noreturn]] void cf_cold_compose_1(void) { cf_outlined_1(); }
[[noreturn]] void cf_cold_create_gep_2(void) { cf_outlined_0(); }
[[noreturn]] void cf_cold_callinst_2(void) { cf_outlined_2(); }

#define CF_COLD_ASSERT(name, line) \
[[noreturn]] void name(void) { __assert_rtn(#name, "ComposeFilters.cpp", (line), "assert"); }

CF_COLD_ASSERT(cf_cold_strref_1, 0x4e)
CF_COLD_ASSERT(cf_cold_twine_cstr_1, 0x10f)
CF_COLD_ASSERT(cf_cold_twine_sr_1, 0x11d)
CF_COLD_ASSERT(cf_cold_gep_1, 0x2cc)
}

void SplitBufMap::destruct_at_end(char *new_end) {
    char *cur = end;
    if (new_end != cur) {
        do {
            TreeNode *root = *(TreeNode **)(cur - 0x10);
            char *tmp = cur - 0x10;
            end = cur - 0x18;
            cf_tree_deleter_u32(&tmp, root);
            cur = end;
        } while (new_end != cur);
    }
}

SplitBufMap::~SplitBufMap() {
    destruct_at_end(begin);
    if (first)
        operator_delete_raw(first);
}
