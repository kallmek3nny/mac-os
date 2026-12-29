/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * IOGPUFamily.kext (XNU GPU kernel driver:
 * IOGPUEventMachine::testAllStampsUnlocked / testAllStamps / testAllSubmittedStampsUnlocked,
 * IOGPUMemory MetaClass::alloc / replace_backing_bytes / getLength / getProtectionLevelMapMask,
 * IOGPUResource::getClientMapping, IOGPUDeviceUserClient::s_restricted (0xe00002e2),
 * IOGPUGLDrawableUserClient, IOGPUMultiMemoryDescriptor::getRetainCount,
 * IOGPUSurfaceMTLList::getCount, and BTI-protected XNU kernel accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

void iok_bti_noop(void) {}
uint32_t iok_ret_unsupported(void) { return 0xe00002c7U; }
uint32_t iok_ret_not_permitted(void) { return 0xe00002e2U; }

struct IOGPUStampSlot { uint64_t a; uint32_t stamp; uint32_t submitted; };

bool iok_em_test_all_stamps(const char *self) {
    int n = *(const int *)(self + 0x28);
    if (n < 1) return true;
    const IOGPUStampSlot *slots = (const IOGPUStampSlot *)(self + 0x40);
    const uint32_t *const *hw = *(const uint32_t *const *const *)(self + 0x20);
    for (int i = 0; i < n; ++i) {
        if ((int)(slots[i].stamp - *hw[i]) > 0)
            return false;
    }
    return true;
}

bool iok_em_test_all_submitted_stamps(const char *self) {
    int n = *(const int *)(self + 0x28);
    if (n < 1) return true;
    const IOGPUStampSlot *slots = (const IOGPUStampSlot *)(self + 0x40);
    const uint32_t *const *hw = *(const uint32_t *const *const *)(self + 0x20);
    for (int i = 0; i < n; ++i) {
        if ((int)(slots[i].submitted - *hw[i]) > 0)
            return false;
    }
    return true;
}

char *iok_add_x0_498(char *p) { return p + 0x498; }
uint32_t iok_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t iok_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t iok_const_w0_80(void) { return (uint32_t)128LL; }
uint32_t iok_get_ldr_w0_10(const char *p) { return *(const uint32_t *)(p + 0x10); }
uint32_t iok_get_ldr_w0_110(const char *p) { return *(const uint32_t *)(p + 0x110); }
uint32_t iok_get_ldr_w0_14(const char *p) { return *(const uint32_t *)(p + 0x14); }
uint32_t iok_get_ldr_w0_18(const char *p) { return *(const uint32_t *)(p + 0x18); }
uint32_t iok_get_ldr_w0_20(const char *p) { return *(const uint32_t *)(p + 0x20); }
uint32_t iok_get_ldr_w0_28(const char *p) { return *(const uint32_t *)(p + 0x28); }
uint32_t iok_get_ldr_w0_30(const char *p) { return *(const uint32_t *)(p + 0x30); }
uint32_t iok_get_ldr_w0_70(const char *p) { return *(const uint32_t *)(p + 0x70); }
uint32_t iok_get_ldr_w0_8(const char *p) { return *(const uint32_t *)(p + 0x8); }
uint32_t iok_get_ldr_w0_c(const char *p) { return *(const uint32_t *)(p + 0xc); }
uint32_t iok_get_ldr_w0_e4(const char *p) { return *(const uint32_t *)(p + 0xe4); }
uint64_t iok_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t iok_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t iok_get_ldr_x0_108(const char *p) { return *(const uint64_t *)(p + 0x108); }
uint64_t iok_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t iok_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t iok_get_ldr_x0_250(const char *p) { return *(const uint64_t *)(p + 0x250); }
uint64_t iok_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t iok_get_ldr_x0_30(const char *p) { return *(const uint64_t *)(p + 0x30); }
uint64_t iok_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t iok_get_ldr_x0_40(const char *p) { return *(const uint64_t *)(p + 0x40); }
uint64_t iok_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t iok_get_ldr_x0_480(const char *p) { return *(const uint64_t *)(p + 0x480); }
uint64_t iok_get_ldr_x0_50(const char *p) { return *(const uint64_t *)(p + 0x50); }
uint64_t iok_get_ldr_x0_58(const char *p) { return *(const uint64_t *)(p + 0x58); }
uint64_t iok_get_ldr_x0_88(const char *p) { return *(const uint64_t *)(p + 0x88); }
uint64_t iok_get_ldr_x0_90(const char *p) { return *(const uint64_t *)(p + 0x90); }
uint64_t iok_get_ldr_x0_d0(const char *p) { return *(const uint64_t *)(p + 0xd0); }
uint64_t iok_get_ldr_x0_f0(const char *p) { return *(const uint64_t *)(p + 0xf0); }
void iok_set_str_w1_10(char *p, uint32_t v) { *(uint32_t *)(p + 0x10) = v; }
void iok_set_str_w1_18(char *p, uint32_t v) { *(uint32_t *)(p + 0x18) = v; }
void iok_set_str_w1_20(char *p, uint32_t v) { *(uint32_t *)(p + 0x20) = v; }
void iok_set_str_w1_30(char *p, uint32_t v) { *(uint32_t *)(p + 0x30) = v; }
void iok_set_str_w1_420(char *p, uint32_t v) { *(uint32_t *)(p + 0x420) = v; }
void iok_set_str_x1_108(char *p, uint64_t v) { *(uint64_t *)(p + 0x108) = v; }
void iok_set_str_x1_558(char *p, uint64_t v) { *(uint64_t *)(p + 0x558) = v; }
void iok_set_str_x1_580(char *p, uint64_t v) { *(uint64_t *)(p + 0x580) = v; }
}
