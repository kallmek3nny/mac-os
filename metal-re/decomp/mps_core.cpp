/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MPSCore.framework (Apple's Metal Performance Shaders core runtime:
 * MPSKernelDAG input/output graph accessors, MPSAutoTexture sub-texture init,
 * makeStrideBytes/makeStrideElements, MPSDAGKernelOp::DAGNodeId,
 * MPSGetEffectiveFeatureChannelsCount, MPSLibrary::RetainMPSKey atomic,
 * and MPSDevice storage mode queries).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct PtrVec {
    void **beg;
    void **end;
};

struct DAGCoreOp {
    uint64_t pad00;
    PtrVec *inputs;  /* +0x08 */
    uint64_t pad10;
    PtrVec *outputs; /* +0x18 */
};

struct DAGNodeWrap {
    DAGCoreOp *op;
};

struct MPSKernelDAG {
    uint8_t pad00[0x38];
    DAGNodeWrap **nodes; /* +0x38 */
};

void *mpsc_dag_get_input_at(const MPSKernelDAG *self, uint32_t idx) {
    PtrVec *v = self->nodes[0]->op->inputs;
    if (!v)
        return nullptr;
    if ((size_t)idx >= (size_t)(v->end - v->beg))
        return nullptr;
    return v->beg[idx];
}

void *mpsc_dag_get_output_at(const MPSKernelDAG *self, uint32_t idx) {
    PtrVec *v = self->nodes[0]->op->outputs;
    if (!v)
        return nullptr;
    if ((size_t)idx >= (size_t)(v->end - v->beg))
        return nullptr;
    return v->beg[idx];
}

size_t mpsc_dag_num_inputs(const MPSKernelDAG *self) {
    PtrVec *v = self->nodes[0]->op->inputs;
    return (size_t)((const char *)v->end - (const char *)v->beg) >> 3;
}

size_t mpsc_dag_num_outputs(const MPSKernelDAG *self) {
    PtrVec *v = self->nodes[0]->op->outputs;
    return (size_t)((const char *)v->end - (const char *)v->beg) >> 3;
}

struct MPSAutoTexture {
    uint8_t pad00[0x20];
    void *tex20;       /* +0x20 */
    void *parent;      /* +0x28 */
    uint32_t rangeLoc; /* +0x30 */
    uint32_t rangeLen; /* +0x34 */
    uint8_t flags38;   /* +0x38 */
    uint8_t flags39;   /* +0x39 */
};

void mpsc_auto_tex_init_sub(MPSAutoTexture *self, MPSAutoTexture *src, uint32_t loc, uint32_t len) {
    self->flags38 = (uint8_t)((src->flags38 & 1U) | 2U);
    self->parent = src;
    self->rangeLoc = loc;
    self->rangeLen = len;
    self->flags39 = src->flags39;
    self->tex20 = src->tex20;
}

struct Stride128 {
    uint8_t bytes[0x80];
};

struct TensorStrides {
    uint8_t pad00[0xd0];
    Stride128 strideBytes;    /* +0xd0 */
    Stride128 strideElements; /* +0x150 */
};

Stride128 makeStrideBytes(const TensorStrides *t) {
    return t->strideBytes;
}

Stride128 makeStrideElements(const TensorStrides *t) {
    return t->strideElements;
}

uint32_t mpsc_dag_op_node_id(const void *self, size_t passIdx) {
    uint32_t base = *(const uint32_t *)((const char *)self + 0x50);
    return (uint32_t)passIdx * 100000U + base + 1U;
}

size_t MPSGetEffectiveFeatureChannelsCount(size_t offset, size_t maxCount, size_t total) {
    if (total <= offset)
        return 0;
    size_t rem = total - offset;
    return (maxCount < rem) ? maxCount : rem;
}

void mpsc_lib_retain_key(void *lib, void *key) {
    (void)lib;
    if (key)
        __atomic_fetch_add((uint64_t *)((char *)key + 8), 1ULL, __ATOMIC_ACQ_REL);
}

uint32_t mpsc_dev_storage_mode(const uint8_t *self) {
    return (self[0x5c5] & 4U) == 0;
}

uint32_t mpsc_use_int64(void) { return 1; }
void *mpsc_dag_func_consts(void) { return nullptr; }
uint32_t mpsc_dev_temp_storage_mode(void) { return 2; }
}
