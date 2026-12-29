/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MTLCompiler-32023 (Apple's Metal 3 GPU shader compiler: MetalModulePass,
 * MTLBoundsCheck::checkAddressSpace, sizeOfSerializedCompilerBlocks,
 * MakeMDResolver<bool/uint32_t>, MTLCompilerObject::serializeLibraryReply &
 * MTLGenerateReflectionDataPass string-size accumulators, and DbgInfoIntrinsic).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct CompilerBlockNode {
    CompilerBlockNode *next;
    uint64_t pad08;
    uint64_t pad10;
    size_t blockLen; /* +0x18 */
};

struct CompilerBlockMap {
    uint64_t pad00;
    uint64_t pad08;
    CompilerBlockNode *first; /* +0x10 */
    size_t count;             /* +0x18 */
};

size_t mtlc_size_of_serialized_blocks(const CompilerBlockMap *m) {
    if (!m->count)
        return 0;
    size_t total = 8;
    for (const CompilerBlockNode *n = m->first; n; n = n->next)
        total += ((n->blockLen + 7ULL) & ~7ULL) + 0x10ULL;
    return total;
}

struct LLVMType {
    uint64_t pad00;
    uint32_t subAndData; /* +0x08: low byte=SubclassID, upper 24 bits=AddrSpace */
    uint32_t pad0c;
    LLVMType **contained; /* +0x10 */
};

struct LLVMValue {
    LLVMType *vty;
};

bool mtlc_bounds_check_addr_space(const LLVMValue *val) {
    LLVMType *ty = val->vty;
    uint32_t sub = ty->subAndData;
    if ((sub & 0xfeU) == 0x12U)
        sub = ty->contained[0]->subAndData;
    return ((sub >> 8) - 1U) < 2U;
}

struct APIntBox {
    uint64_t pad00[3];
    uint64_t *words;    /* +0x18 (inline storage or pointer if bitWidth > 64) */
    uint32_t bitWidth;  /* +0x20 */
};

struct ConstIntMD {
    uint8_t pad00[0x80];
    APIntBox *apInt;    /* +0x80 */
};

struct MDResolverFunc {
    void *vptr;
    void *outPtr;       /* +0x08 */
};

void mtlc_md_resolver_bool(const MDResolverFunc *self, ConstIntMD *const *pmd) {
    APIntBox *box = (*pmd)->apInt;
    const uint64_t *wp = &box->words[0];
    if (box->bitWidth >= 0x41U)
        wp = box->words;
    *(uint8_t *)self->outPtr = (*wp != 0);
}

void mtlc_md_resolver_u32(const MDResolverFunc *self, ConstIntMD *const *pmd) {
    APIntBox *box = (*pmd)->apInt;
    const uint64_t *wp = &box->words[0];
    if (box->bitWidth >= 0x41U)
        wp = box->words;
    *(uint32_t *)self->outPtr = (uint32_t)*wp;
}

struct StringRefView {
    const char *data;
    size_t len;
};

struct ByrefSize {
    void *isa;
    struct ByrefSize *forwarding;
    uint64_t pad10;
    size_t total; /* +0x18 */
};

struct StrAccBlock {
    uint8_t pad00[0x20];
    ByrefSize *byref;
};

void mtlc_acc_cstr_size_block(const StrAccBlock *blk, const StringRefView *s) {
    size_t n = s->len;
    if (!n || s->data[n - 1] != '\0')
        n += 1;
    blk->byref->forwarding->total += (uint32_t)n;
}

struct ModulePassInner {
    uint64_t pad00;
    uint32_t offsetWords; /* +0x08 */
};

struct MetalModulePass {
    uint8_t pad00[0x80];
    const void *entry; /* +0x80 */
};

const void *mtlc_get_entry_function(const MetalModulePass *self) {
    auto *p = (const ModulePassInner *)self->entry;
    if (!p)
        return nullptr;
    const MetalModulePass *const *base = (const MetalModulePass *const *)p;
    return base[-(long)(int)p->offsetWords]->entry;
}

bool mtlc_isa_dbg_info_intrinsic(const uint8_t *inst) {
    if (inst[0x10] != 0x54)
        return false;
    const uint8_t *callee = *(const uint8_t *const *)(inst - 0x20);
    if (!callee || callee[0x10] != 0)
        return false;
    if (*(const void *const *)(callee + 0x18) != *(const void *const *)(inst + 0x48))
        return false;
    if (!(callee[0x21] & 0x20))
        return false;
    uint32_t intrId = *(const uint32_t *)(callee + 0x24);
    return (intrId - 0x37U) < 4U;
}
}
