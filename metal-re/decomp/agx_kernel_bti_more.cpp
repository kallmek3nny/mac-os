/* Instruction-matching XNU kernel C++ decompilation of 26B131-arm64e
 * AGXG13G.kext and IOGPUFamily.kext (-mgeneral-regs-only -mbranch-protection=bti):
 * OSObject/MetaClass deleting destructors (bti c; b ...), AGXAccelerator
 * large-offset field getters, AGXArmFirmware unaligned/pointer setters,
 * AGXFirmware power accessors, and ensureStatisticsUpdate forwarders.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
void kb_t0(void *a);
void kb_t1(void *a);

/* x269 in AGXG13G.kext + IOGPUFamily.kext: MetaClassD0Ev (2 insns: bti c; b ...) */
void kb_bti_tail(void *self) { kb_t0(self); }
/* AGXAccelerator::ensureStatisticsUpdate (3 insns: bti c; ldr x0, [x0, #off]; b ...) */
void kb_bti_ldr_tail_4f8(const char *self) { kb_t1(*(void *const *)(self + 0x4f8)); }
void kb_bti_ldr_tail_280(const char *self) { kb_t1(*(void *const *)(self + 0x280)); }
void kb_bti_ldr_tail_348(const char *self) { kb_t1(*(void *const *)(self + 0x348)); }
void kb_bti_ldr_tail_10(const char *self)  { kb_t1(*(void *const *)(self + 0x10)); }
void kb_bti_ldr_tail_18(const char *self)  { kb_t1(*(void *const *)(self + 0x18)); }
void kb_bti_ldr_tail_20(const char *self)  { kb_t1(*(void *const *)(self + 0x20)); }
void kb_bti_ldr_tail_28(const char *self)  { kb_t1(*(void *const *)(self + 0x28)); }
void kb_bti_ldr_tail_30(const char *self)  { kb_t1(*(void *const *)(self + 0x30)); }
void kb_bti_ldr_tail_38(const char *self)  { kb_t1(*(void *const *)(self + 0x38)); }
void kb_bti_ldr_tail_40(const char *self)  { kb_t1(*(void *const *)(self + 0x40)); }
void kb_bti_ldr_tail_48(const char *self)  { kb_t1(*(void *const *)(self + 0x48)); }
void kb_bti_ldr_tail_50(const char *self)  { kb_t1(*(void *const *)(self + 0x50)); }

/* AGXAccelerator large-offset pure RAW getters (5 insns: bti c; add x8, x0, #hi, lsl #12; add x8, x8, #lo; ldr w0/x0, [x8]; ret) */
uint32_t kb_raw_u32_10a60(const char *self) { return *(const uint32_t *)(self + 0x10a60); }
uint64_t kb_raw_u64_1acb8(const char *self) { return *(const uint64_t *)(self + 0x1acb8); }
/* AGXArmFirmware::setDPEImaxReactCtrl (6 insns pure RAW) */
uint32_t kb_raw_set_348_46c(const char *self, uint64_t v) {
    char *p = *(char *const *)(self + 0x348);
    *(uint64_t *)(p + 0x46c) = v;
    return 1U;
}
/* AGXFirmware::getGPUMaxPower (6 insns pure RAW) */
uint32_t kb_raw_get_280_10ef8(const char *self) {
    const char *p = *(const char *const *)(self + 0x280);
    return *(const uint32_t *)(p + 0x10ef8);
}
}
