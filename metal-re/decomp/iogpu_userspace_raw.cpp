/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * IOGPU.framework (Apple's user-space Metal-to-XNU GPU submission library:
 * _IOGPUMetalCommandBufferStorageEndSegment,
 * _IOGPUMetalCommandBufferStorageResumeSegment,
 * _IOGPUMetalCommandBufferStorageEndKernelCommands,
 * _IOGPUMetalCommandBufferStorageGetSegmentListLockedPeerIndex,
 * _IOGPUMetalCommandBufferStorageGetDebugBufferPointers,
 * -[IOGPUMTLEvent _encodeIOGPUKernelSignalEventCommandArgs:value:],
 * -[IOGPUMTLEvent _encodeIOGPUKernelWaitEventCommandArgs:value:timeout:],
 * -[IOGPUMTLEvent supportsRollback], _iogpumetal_atomic_add (ldadd),
 * _IOGPUResourceGetPrivate, _IOGPUResourceCreateAllocationIdentifierSet,
 * _IOGPUResourceGroupGetAllocationSize (ldar), and 55 pure-raw accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

struct IOGPUKernelCmdSlot { uint32_t startOff; uint32_t endOff; };

void ior_cb_end_kernel_cmds(char *s, char *curPtr) {
    char *base = *(char **)(s + 0x330);
    uint32_t rel = (uint32_t)(curPtr - *(char **)(s + 0x28));
    uint32_t idx = *(const uint32_t *)(s + 0x338);
    *(uint32_t *)(s + 0x33c) = idx + 1U;
    ((IOGPUKernelCmdSlot *)(base + 0x10))[idx].endOff = rel;
}

bool ior_cb_resume_segment(char *s) {
    char *segList = *(char **)(s + 0x78);
    if (!segList) return false;
    char *prevSeg = *(char **)(s + 0x350);
    if (!prevSeg) return false;
    void *prevEnd = *(void **)(s + 0x358);
    if (!prevEnd) return false;
    *(char **)(s + 0x80) = prevSeg;
    *(void **)(s + 0x88) = prevEnd;
    *(void **)(s + 0x350) = nullptr;
    *(void **)(s + 0x358) = nullptr;
    *(uint32_t *)(segList + 8) -= 1U;
    *(uint32_t *)(s + 0x348) -= 1U;
    *(uint64_t *)(prevSeg + 0x18) = 0ULL;
    *(uint32_t *)(prevSeg + 0xc) = 0U;
    return true;
}

struct SegPair { char *seg; char *cur; };
void ior_cb_end_segment(char *s) {
    uint32_t w2ac = *(const uint32_t *)(s + 0x2ac);
    uint32_t w2b0 = *(const uint32_t *)(s + 0x2b0);
    uint32_t len = *(const uint32_t *)(s + 0x30) - *(const uint32_t *)(s + 0x28);
    char *segList = *(char **)(s + 0x78);
    *(uint32_t *)(segList + 8) += 1U;
    *(uint32_t *)(s + 0x348) += 1U;
    char *base = *(char **)(s + 0x88);
    SegPair prev = *(const SegPair *)(s + 0x80);
    *(uint32_t *)(prev.seg + 0x18) = w2ac;
    *(uint32_t *)(prev.seg + 0x1c) = w2b0;
    *(uint32_t *)(prev.seg + 0xc) = len;
    char *nextSeg = base + ((uint64_t)w2b0 << 6);
    *(SegPair *)(s + 0x350) = prev;
    *(char **)(s + 0x80) = nextSeg;
    *(char **)(s + 0x88) = nextSeg + 0x20;
}

bool ior_cb_get_locked_peer_idx(const char *s, uint32_t *outIdx) {
    uint32_t v = *(const uint32_t *)(s + 0x360);
    if (v)
        *outIdx = v - 1U;
    return v != 0U;
}

void ior_cb_get_debug_buf_ptrs(const char *s, void **p0, void **p1) {
    if (p0) *p0 = *(void *const *)(s + 0x370);
    if (p1) *p1 = *(void *const *)(s + 0x378);
}

uint32_t ior_atomic_add(uint32_t *p, uint32_t delta) {
    return __atomic_add_fetch(p, delta, __ATOMIC_RELAXED);
}

uint32_t ior_encode_signal_event(const char *self, void *sel, char *args, uint64_t val) {
    (void)sel;
    *(uint32_t *)args = *(const uint32_t *)(self + 0x10);
    *(uint64_t *)(args + 8) = val;
    return 5U;
}

uint32_t ior_encode_wait_event(const char *self, void *sel, char *args, uint64_t val, uint32_t timeout) {
    (void)sel;
    uint32_t port = *(const uint32_t *)(self + 0x10);
    *(uint64_t *)(args + 8) = val;
    *(uint32_t *)args = port;
    *(uint32_t *)(args + 4) = timeout;
    return *(const uint8_t *)(self + 0x28) ? 6U : 10U;
}

uint32_t ior_event_supports_rollback(const char *self) {
    return *(const uint32_t *)(self + 0x20) & 1U;
}

void *ior_resource_get_private(char *res) {
    const char *shared = *(const char *const *)(res + 0x10);
    return *(const uint32_t *)(shared + 0x34) ? (res + 0x78) : nullptr;
}

void ior_resource_create_alloc_id_set(const char *res, uint64_t *id0, uint64_t *id1) {
    *id0 = *(const uint64_t *)(res + 0x58);
    *id1 = *(const uint64_t *)(res + 0x60);
}

uint64_t ior_resource_group_alloc_size(const char *grp) {
    const uint64_t *p = *(const uint64_t *const *)(grp + 0x48);
    return __atomic_load_n(p, __ATOMIC_SEQ_CST);
}

uint32_t ior_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t ior_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t ior_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t ior_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t ior_const_w0_30(void) { return (uint32_t)48LL; }
uint32_t ior_const_w0_4000(void) { return (uint32_t)16384LL; }
uint32_t ior_const_w0_6(void) { return (uint32_t)6LL; }
uint32_t ior_get_ldr_w0_10(const char *p) { return *(const uint32_t *)(p + 0x10); }
uint32_t ior_get_ldr_w0_18(const char *p) { return *(const uint32_t *)(p + 0x18); }
uint32_t ior_get_ldr_w0_1c(const char *p) { return *(const uint32_t *)(p + 0x1c); }
uint32_t ior_get_ldr_w0_20(const char *p) { return *(const uint32_t *)(p + 0x20); }
uint32_t ior_get_ldr_w0_24(const char *p) { return *(const uint32_t *)(p + 0x24); }
uint32_t ior_get_ldr_w0_2c(const char *p) { return *(const uint32_t *)(p + 0x2c); }
uint32_t ior_get_ldr_w0_30(const char *p) { return *(const uint32_t *)(p + 0x30); }
uint32_t ior_get_ldr_w0_34(const char *p) { return *(const uint32_t *)(p + 0x34); }
uint32_t ior_get_ldr_w0_48(const char *p) { return *(const uint32_t *)(p + 0x48); }
uint32_t ior_get_ldr_w0_80(const char *p) { return *(const uint32_t *)(p + 0x80); }
uint32_t ior_get_ldr_w0_84(const char *p) { return *(const uint32_t *)(p + 0x84); }
uint64_t ior_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t ior_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t ior_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t ior_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t ior_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t ior_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t ior_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t ior_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t ior_get_ldr_x0_68(const char *p) { return *(const uint64_t *)(p + 0x68); }
uint64_t ior_get_ldr_x0_70(const char *p) { return *(const uint64_t *)(p + 0x70); }
uint64_t ior_get_ldr_x0_88(const char *p) { return *(const uint64_t *)(p + 0x88); }
uint8_t ior_get_ldrb_w0_28(const char *p) { return *(const uint8_t *)(p + 0x28); }
void ior_set2_strb_w2_28(char *p, void *sel, uint8_t v) { (void)sel; *(uint8_t *)(p + 0x28) = v; }
}
