/* Instruction-matching C++ decompilation of outlined .cold TypeID / static
 * initialization guards (10i/11i/12i/15i), llvm::DenseMapBase::InsertIntoBucketImpl
 * (44i out-of-line lookup), and Z3 core_hashtable<obj_map>::expand_table (46i)
 * across 26B131-arm64e LLVM, MLIR, libairutility, and MetalPerformanceShadersGraph.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char cg_guard[8] __attribute__((visibility("hidden")));
void *cg_get_g(void);
int cg_acq(void *g);
void *cg_init(void);
void *cg_make(void);
void *cg_store(void *v);
void cg_rel(void *g);

/* 10i (-Os -fno-optimize-sibling-calls), 15i (-Os): indirect guard + init */
void cg_cold1_10(void) { if (cg_acq(cg_get_g())) cg_rel(cg_init()); }
/* 11i (-Os -fno-optimize-sibling-calls): indirect guard + make + store */
void cg_cold3_11(void) { if (cg_acq(cg_get_g())) cg_rel(cg_store(cg_make())); }
/* 12i (-Os -fno-optimize-sibling-calls): direct guard + make + store */
void cg_cold4_12(void) { if (cg_acq(cg_guard)) cg_rel(cg_store(cg_make())); }

/* 44i (-Os): llvm::DenseMapBase::InsertIntoBucketImpl (out-of-line lookup) */
struct DMB { uint64_t k; uint64_t v; };
struct DM { DMB *buckets; uint32_t num_entries; uint32_t num_tombstones; uint32_t num_buckets; };
void cg_dm_grow(DM *self, uint32_t at_least);
void cg_dm_lookup(DM *self, const void *key, DMB **out);

DMB *cg_dm_insert_44(DM *self, const void *key, DMB *bucket) {
    uint32_t new_num = self->num_entries + 1U;
    uint32_t nb = self->num_buckets;
    if (new_num * 4U >= nb * 3U) {
        cg_dm_grow(self, nb * 2U);
        DMB *found = nullptr;
        cg_dm_lookup(self, key, &found);
        bucket = found;
    } else if (nb - (new_num + self->num_tombstones) <= nb / 8U) {
        cg_dm_grow(self, nb);
        DMB *found = nullptr;
        cg_dm_lookup(self, key, &found);
        bucket = found;
    }
    ++self->num_entries;
    if (bucket->k != ~3ULL) --self->num_tombstones;
    return bucket;
}

/* 46i (-O2 -mllvm -disable-lsr): Z3 core_hashtable<obj_map>::expand_table */
struct Z3HT { char *data; uint32_t cap; uint32_t pad; uint32_t del; };
void *cg_z3_alloc(uint64_t sz);
void cg_z3_dealloc(void *p);
void cg_z3_move_tbl(char *src, uint32_t scap, char *dst, uint32_t dcap);

void cg_z3_ht_46(Z3HT *self) {
    uint32_t ncap = self->cap << 1;
    uint64_t bytes = (uint64_t)ncap << 4;
    char *nt = (char *)cg_z3_alloc(bytes);
    if (ncap) __builtin_memset(nt, 0, bytes);
    cg_z3_move_tbl(self->data, self->cap, nt, ncap);
    char *old = self->data;
    if (old) {
        uint32_t oc = self->cap;
        if (oc) {
            char *cur = old;
            do {
                char *v = *(char *const *)(cur + 8);
                if (v) cg_z3_dealloc(v - 8);
                cur += 0x10;
            } while (--oc);
        }
        cg_z3_dealloc(old);
    }
    self->data = nt;
    self->cap = ncap;
    self->del = 0U;
}
}
