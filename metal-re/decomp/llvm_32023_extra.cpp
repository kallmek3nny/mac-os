/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * libLLVM-32023.dylib (llvm::object::Slice, llvm::object::AIRBuildTableEntry,
 * llvm::object::MachOObjectFile::extrel_begin, llvm::RegionNodeBase,
 * llvm::RegionBase::getEntry, llvm::DomTreeNodeBase, llvm::DominatorTreeBase,
 * llvm::AnalysisManager::empty, llvm::PassManager::isEmpty,
 * llvm::ObjectSizeOffsetVisitor, llvm::agxapstrace::Disassembler, _LLVMIsInBounds).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct Pair64 { uint64_t a, b; };
Pair64 l3e_macho_extrel_begin(uint64_t self) { return { 0ULL, self }; }

void l3e_air_build_table_entry(char *self, const char *p1, uint64_t a2, uint32_t a3, uint64_t off, uint64_t sz) {
    *(const char **)(self + 0x00) = p1;
    *(uint64_t *)(self + 0x08) = a2;
    *(uint32_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x14) = a3;
    const char *base = *(const char *const *)(p1 + 0x10);
    *(const char **)(self + 0x40) = base + off;
    *(uint64_t *)(self + 0x48) = sz;
}

struct StrMove { uint64_t a, b, c; };
void l3e_archive_slice_ctor(char *self, void *arc, uint32_t a2, uint32_t a3, StrMove *name, uint32_t a5) {
    *(void **)(self + 0x00) = arc;
    *(uint32_t *)(self + 0x08) = a2;
    *(uint32_t *)(self + 0x0c) = a3;
    uint64_t s0 = name->a, s1 = name->b, s2 = name->c;
    *(uint64_t *)(self + 0x20) = s2;
    *(uint64_t *)(self + 0x10) = s0;
    *(uint64_t *)(self + 0x18) = s1;
    name->b = 0; name->c = 0; name->a = 0;
    *(uint32_t *)(self + 0x28) = a5;
}

bool l3e_am_empty(const char *self) { return *(const uint32_t *)(self + 0x38) == 0U; }
uint32_t l3e_llvm_is_in_bounds(const uint8_t *v) { return (v[0x11] >> 1) & 1U; }

void l3e_agx_apstrace_disasm_ctor(char *self, void *a1, void *a2, void *a3) {
    *(void **)(self + 0x00) = a1;
    *(void **)(self + 0x08) = a2;
    *(void **)(self + 0x10) = a3;
}

bool l3e_pm_is_empty(const uint64_t *self) { return self[0] == self[1]; }

struct SizeOff { uint64_t a0; uint32_t f0; uint32_t p0; uint64_t a1; uint32_t f1; uint32_t p1; };
SizeOff l3e_obj_size_unknown(void) {
    SizeOff r;
    r.f0 = 1; r.a0 = 0;
    r.f1 = 1; r.a1 = 0;
    return r;
}

void *l3e_region_get_entry(const uint64_t *self) { return (void *)(*self & ~7ULL); }

void l3e_region_node_ctor(uint64_t *self, uint64_t parent, uint64_t entry, uint32_t isSub) {
    self[0] = (entry & ~4ULL) | (isSub ? 4ULL : 0ULL);
    self[1] = parent;
}

struct DomChildren { uint64_t pad[3]; void **ptr; uint32_t count; };
void **l3e_domnode_end(const DomChildren *self)   { return self->ptr + self->count; }
void **l3e_domnode_back(const DomChildren *self)  { return self->ptr + self->count - 1; }
struct PtrPair { void **beg; void **end; };
PtrPair l3e_domnode_range(const DomChildren *self) { return { self->ptr, self->ptr + self->count }; }

bool l3e_ptr_nonnull_x1(const void *self, const void *p) { (void)self; return p != nullptr; }
}
