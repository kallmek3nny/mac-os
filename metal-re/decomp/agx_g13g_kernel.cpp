/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * AGXG13G.kext (Apple Silicon M1 XNU GPU kernel driver:
 * AGXArmFirmware::setPerformanceControllerTransferOutput,
 * AGX3DCommandDescriptor::loadFastRenderTargetData,
 * AGXDeviceUserClient kIOReturnUnsupported & KMD getters,
 * AGXAccelerator::getKernelGMMUTables/filterInterrupt/halGetProcessExitDefaultTimeout,
 * AGXChannel::{mark,unmark}CommandsSubmittedToAccelRing,
 * AGXCommandDescriptor::getDataMaster, IOGPUMemory::getWiredMemoryLength,
 * and BTI-protected kernel accessors).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

uint32_t gk_ret_unsupported(void) { return 0xe00002c7U; }

void gk_channel_mark_submitted(char *self) {
    self[0x3c] = 1;
}

void *gk_accel_get_kernel_gmmu(const char *self) {
    return *(void *const *)(self + 0x1acb8);
}

uint32_t gk_armfw_set_perf_transfer_output(char *self, uint32_t val) {
    if (val != 0) {
        if (val < 100U || val > *(const uint32_t *)(self + 0xb70) * 100U)
            return 0xe00002c2U;
    }
    char *fwShared = *(char **)(self + 0x280);
    *(uint32_t *)(fwShared + 0x10fb0) = val;
    *(uint32_t *)(self + 0x1ca0) = val;
    char *perfObj = *(char **)(self + 0x348);
    *(uint32_t *)(perfObj + 0xac) = val;
    return 0;
}

void gk_3d_load_fast_rt_data(char *dst, const char *src) {
    uint32_t w78 = *(const uint32_t *)(src + 0x78);
    uint32_t w7c = *(const uint32_t *)(src + 0x7c);
    *(uint32_t *)(dst + 0x878) = w78;
    *(uint64_t *)(dst + 0x868) = *(const uint64_t *)(src + 0x70);
    *(uint32_t *)(dst + 0x87c) = *(const uint32_t *)(src + 0x98);
    *(uint32_t *)(dst + 0x880) = w7c;
    *(uint32_t *)(dst + 0x888) = *(const uint32_t *)(src + 0x80);
    *(uint32_t *)(dst + 0x88c) = *(const uint32_t *)(src + 0x84);
    *(uint32_t *)(dst + 0x890) = *(const uint32_t *)(src + 0x88);
    *(uint32_t *)(dst + 0x894) = *(const uint32_t *)(src + 0x8c);
    *(uint32_t *)(dst + 0x898) = *(const uint32_t *)(src + 0x90);
    *(uint32_t *)(dst + 0x89c) = *(const uint32_t *)(src + 0x94);
}

char *gk_add_x0_240(char *p) { return p + 0x240; }
char *gk_add_x0_248(char *p) { return p + 0x248; }
char *gk_add_x0_27c(char *p) { return p + 0x27c; }
char *gk_add_x0_284(char *p) { return p + 0x284; }
char *gk_add_x0_288(char *p) { return p + 0x288; }
char *gk_add_x0_290(char *p) { return p + 0x290; }
char *gk_add_x0_364(char *p) { return p + 0x364; }
char *gk_add_x0_36c(char *p) { return p + 0x36c; }
uint32_t gk_const_w0_0(void) { return (uint32_t)0LL; }
uint32_t gk_const_w0_1(void) { return (uint32_t)1LL; }
uint32_t gk_const_w0_10(void) { return (uint32_t)16LL; }
uint32_t gk_const_w0_10000(void) { return (uint32_t)65536LL; }
uint32_t gk_const_w0_1f(void) { return (uint32_t)31LL; }
uint32_t gk_const_w0_2(void) { return (uint32_t)2LL; }
uint32_t gk_const_w0_20(void) { return (uint32_t)32LL; }
uint32_t gk_const_w0_28(void) { return (uint32_t)40LL; }
uint32_t gk_const_w0_3(void) { return (uint32_t)3LL; }
uint32_t gk_const_w0_32(void) { return (uint32_t)50LL; }
uint32_t gk_const_w0_4(void) { return (uint32_t)4LL; }
uint32_t gk_const_w0_40(void) { return (uint32_t)64LL; }
uint32_t gk_const_w0_7(void) { return (uint32_t)7LL; }
uint32_t gk_const_w0_80(void) { return (uint32_t)128LL; }
uint32_t gk_const_w0_8000(void) { return (uint32_t)32768LL; }
uint32_t gk_const_w0_a(void) { return (uint32_t)10LL; }
uint32_t gk_const_w0_bb8(void) { return (uint32_t)3000LL; }
uint32_t gk_const_w0_c(void) { return (uint32_t)12LL; }
uint32_t gk_const_w0_d00000(void) { return (uint32_t)13631488LL; }
uint32_t gk_const_w0_e(void) { return (uint32_t)14LL; }
uint32_t gk_const_w0_f(void) { return (uint32_t)15LL; }
uint32_t gk_const_w0_fa(void) { return (uint32_t)250LL; }
uint32_t gk_const_w0_ff(void) { return (uint32_t)255LL; }
uint32_t gk_const_w0_ff0000(void) { return (uint32_t)16711680LL; }
uint32_t gk_get_ldr_w0_1518(const char *p) { return *(const uint32_t *)(p + 0x1518); }
uint32_t gk_get_ldr_w0_1a84(const char *p) { return *(const uint32_t *)(p + 0x1a84); }
uint32_t gk_get_ldr_w0_274(const char *p) { return *(const uint32_t *)(p + 0x274); }
uint32_t gk_get_ldr_w0_278(const char *p) { return *(const uint32_t *)(p + 0x278); }
uint32_t gk_get_ldr_w0_360(const char *p) { return *(const uint32_t *)(p + 0x360); }
uint64_t gk_const_x0_0(void) { return (uint64_t)0LL; }
uint64_t gk_const_x0_ffffffc000(void) { return (uint64_t)1099511611392LL; }
uint64_t gk_get_ldr_x0_10(const char *p) { return *(const uint64_t *)(p + 0x10); }
uint64_t gk_get_ldr_x0_18(const char *p) { return *(const uint64_t *)(p + 0x18); }
uint64_t gk_get_ldr_x0_20(const char *p) { return *(const uint64_t *)(p + 0x20); }
uint64_t gk_get_ldr_x0_218(const char *p) { return *(const uint64_t *)(p + 0x218); }
uint64_t gk_get_ldr_x0_250(const char *p) { return *(const uint64_t *)(p + 0x250); }
uint64_t gk_get_ldr_x0_268(const char *p) { return *(const uint64_t *)(p + 0x268); }
uint64_t gk_get_ldr_x0_28(const char *p) { return *(const uint64_t *)(p + 0x28); }
uint64_t gk_get_ldr_x0_38(const char *p) { return *(const uint64_t *)(p + 0x38); }
uint64_t gk_get_ldr_x0_48(const char *p) { return *(const uint64_t *)(p + 0x48); }
uint64_t gk_get_ldr_x0_60(const char *p) { return *(const uint64_t *)(p + 0x60); }
uint64_t gk_get_ldr_x0_98(const char *p) { return *(const uint64_t *)(p + 0x98); }
uint64_t gk_id_x0(void *a, uint64_t b) { (void)a; return b; }
void gk_set_str_w1_1520(char *p, uint32_t v) { *(uint32_t *)(p + 0x1520) = v; }
void gk_set_str_w1_1524(char *p, uint32_t v) { *(uint32_t *)(p + 0x1524) = v; }
void gk_set_strb_w1_292(char *p, uint8_t v) { *(uint8_t *)(p + 0x292) = v; }
void gk_set_strb_w1_68(char *p, uint8_t v) { *(uint8_t *)(p + 0x68) = v; }
void gk_set_strb_w1_9(char *p, uint8_t v) { *(uint8_t *)(p + 0x9) = v; }
void gk_zero_strb_wzr_3c(char *p) { *(uint8_t *)(p + 0x3c) = 0; }

void gk_bti_noop(void) {}
uint32_t gk_uat_is_pte_valid(const void *self, uint64_t pte) { (void)self; return (uint32_t)(pte & 1ULL); }
uint32_t gk_fw_is_initialised(const uint8_t *self) { return self[0x290] & 1U; }
uint32_t gk_aon_ptd_expected(const uint8_t *self) { return (self[0x617] >> 1) & 1U; }
uint64_t gk_sysmem_flat_reserve(const void *self, uint64_t memSize) {
    (void)self;
    return (memSize >> 39) ? 0xc00000000ULL : 0ULL;
}
}
