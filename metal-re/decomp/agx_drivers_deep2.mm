/* Instruction-matching Objective-C++ decompilation shared across all 8
 * 26B131-arm64e Apple Silicon AGX GPU drivers (M1 G13G, M2 G14G, M3 G15G_B0,
 * M4 G16G_B0, A19 Pro G17P, M5 G17G, M6 G18G, A20 Pro G19P):
 * AGXBuffer::emitResourceInfoTraceEvent (20-insn), CommandQueue::setGPUPriority:
 * (19-insn), CommandBuffer::encodeWaitForEvent:value: (22-insn),
 * GenericBackendRia<1>::encodeDirectBVH (36-insn), and AGX::Compiler::compileProgram
 * fatal assertion traps (7-insn).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

struct StubPair { void *value; void *unused; };

extern "C" {
struct objc_super { void *receiver; void *super_class; };
extern void *agx2_cls __attribute__((visibility("hidden")));
extern const char *agx2_sel __attribute__((visibility("hidden")));
extern char agx2_str[] __attribute__((visibility("hidden")));

void *agx2_ms0(struct objc_super *sup, const char *sel);
void *agx2_ms1(struct objc_super *sup, const char *sel, void *a2);
void agx2_trace(void *self, void *cmd, const char *msg);
void *agx2_conv(void *self, void *cmd, void *arg);
void agx2_wait(void *ev, void *unused, void *out, uint64_t a3, uint32_t a4);
StubPair agx2_ms2_pair(struct objc_super *sup, const char *sel, void *a2, void *a3);
void agx2_fatal(const char *msg);

/* 20 insns: -[AGXBuffer emitResourceInfoTraceEvent] */
void agx2_emit_trace(void *self, void *cmd) {
    agx2_trace(self, cmd, agx2_str);
    struct objc_super s = { self, agx2_cls };
    agx2_ms0(&s, agx2_sel);
}

/* 19 insns: -[AGXG*FamilyCommandQueue setGPUPriority:] */
void *agx2_set_gpu_priority(void *self, void *cmd, void *prio) {
    void *mapped = agx2_conv(self, cmd, prio);
    struct objc_super s = { self, agx2_cls };
    return agx2_ms1(&s, agx2_sel, mapped);
}

/* 22 insns: -[AGXG*FamilyCommandBuffer encodeWaitForEvent:value:] */
struct WaitSlot16 { uint64_t a, b; };
void agx2_encode_wait_event(void *self, void *cmd, void *ev, void *val) {
    (void)cmd;
    struct objc_super s = { self, agx2_cls };
    WaitSlot16 slot;
    auto r = agx2_ms2_pair(&s, agx2_sel, ev, val);
    agx2_wait(ev, r.unused, &slot, 0ULL, 0U);
}

/* 7 insns: AGX::Compiler::compileProgram assertion trap (bl + brk #1) */
[[noreturn]] void agx2_fatal_trap(void) {
    agx2_fatal(agx2_str);
    __builtin_trap();
}
}
