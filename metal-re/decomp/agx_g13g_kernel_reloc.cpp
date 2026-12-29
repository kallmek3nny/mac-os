/* Instruction-matching C++ decompilation of 26B131-arm64e AGXG13G.kext &
 * IOGPUFamily.kext (XNU BTI-protected OSObject::getMetaClass(), __GLOBAL__D_a
 * static destructors, global hardware address getters, AGXArmFirmware::
 * {setDPEImaxReactCtrl, isRIARTTDisabled}).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
extern char gkr_meta[] __attribute__((visibility("hidden")));
extern uint64_t gkr_global_u64 __attribute__((visibility("hidden")));
extern uint32_t gkr_global_u32 __attribute__((visibility("hidden")));
void gkr_dtor(void *obj);

/* x82 (AGXG13G) + IOGPUFamily: OSObject::getMetaClass() (4 insns bti c!) */
void *gkr_get_metaclass(void) { return gkr_meta; }

/* x60 (AGXG13G) + IOGPUFamily: __GLOBAL__D_a static destructor (4 insns bti c!) */
void gkr_global_dtor(void) { gkr_dtor(gkr_meta); }

/* x9: AGXAccelerator::getUVWarnPhysicalAddress / global u64/u32 getters (4 insns bti c!) */
uint64_t gkr_get_global_u64(void) { return gkr_global_u64; }
uint32_t gkr_get_global_u32(void) { return gkr_global_u32; }

/* x3: AGXArmFirmware::isRIARTTDisabled (6 insns bti c RAW!) */
bool gkr_fw_is_ria_rtt_disabled(const char *self) {
    const char *p = *(const char *const *)(self + 0x348);
    return *(const uint32_t *)(p + 0xe34) != 0U;
}
}
