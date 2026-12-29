/* Instruction-matching Objective-C++ decompilation of 26B131-arm64e MetalTools
 * and GPUToolsReplay (MTLGPUDebugAccelerationStructureCommandEncoder 25-insn
 * super+tracking wrappers, MTLToolsDevice::newAccelerationStructureWithSize:
 * resourceIndex: 27-insn factory, and _MTL4CommandQueue_addResidencySet 19-insn
 * retain-array-release wrapper).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct objc_super { void *receiver; void *super_class; };
extern void *mtr_cls __attribute__((visibility("hidden")));
extern const char *mtr_sel __attribute__((visibility("hidden")));

void *mtr_ms3(struct objc_super *sup, const char *sel, void *a2, void *a3, void *a4);
// Selector-specific stubs supply their own selector. Carry the unused x1
// through from the previous call instead of reading an uninitialized local.
// This models the register boundary, not the return type of an ObjC method.
struct StubRegisters { void *value; void *unused; };
StubRegisters mtr_begin_tracking(void *self);
StubRegisters mtr_base(void *self);
StubRegisters mtr_alloc(void *cls);
StubRegisters mtr_retain(void *object);
void mtr_release(void *object);
void mtr_track(void *self, void *, void *resource);
void mtr_end_tracking(void *self);
void mtr_update_residency(void *queue, void *, void **sets, uint32_t count);
void *mtr_create(void *device, void *, void *arg, void *index);
void *mtr_wrap(void *obj, void *, void *resource, void *owner);

/* x8 (25 insns): MTLGPUDebugAccelerationStructureCommandEncoder */
void mtr_gpu_dbg_accel_deser(void *self, void *cmd, void *a2, void *a3, void *a4) {
    (void)cmd;
    struct objc_super s = { self, mtr_cls };
    mtr_ms3(&s, mtr_sel, a2, a3, a4);
    auto tracking = mtr_begin_tracking(self);
    mtr_track(self, tracking.unused, a2);
    mtr_end_tracking(self);
}

/* x3 (27 insns): -[MTLToolsDevice newAccelerationStructureWithSize:resourceIndex:] */
void *mtr_tools_factory_2arg(void *self, void *cmd, void *a2, void *a3) {
    (void)cmd;
    auto base = mtr_base(self);
    void *inner = mtr_create(base.value, base.unused, a2, a3);
    auto obj = mtr_alloc(mtr_cls);
    void *wrapped = mtr_wrap(obj.value, obj.unused, inner, self);
    mtr_release(inner);
    return wrapped;
}

/* x4 (19 insns): _MTL4CommandQueue_addResidencySet */
void mtr_mtl4_add_residency(const char *q, void *rset) {
    auto result = mtr_retain(rset);
    void *retained = result.value;
    mtr_update_residency(*(void *const *)(q + 8), result.unused, &retained, 1U);
    mtr_release(retained);
}
}
