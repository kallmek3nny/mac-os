/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * AGXFirmwareKextG13GRTBuddy.kext (Apple Silicon M1 XNU RTKit GPU firmware buddy:
 * AGXFirmwareKextRTBuddy::isFirmwareStarted, setAccelAndFWPointersGlobal,
 * requestFirmwareBinary, getFirmwareTextSectionSize, getFirmwareTextSectionBaseOffset).
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {

bool rtb_is_firmware_started(const char *self) {
    if (!*(void *const *)(self + 0x128))
        return false;
    return *(void *const *)(self + 0x130) != nullptr;
}

void rtb_set_accel_and_fw_ptrs(char *self, void *fw, void *accel) {
    *(void **)(self + 0x170) = accel;
    *(void **)(self + 0x178) = fw;
}

uint64_t rtb_ret_u64_0(void) { return 0ULL; }
uint32_t rtb_ret_u32_0(void) { return 0U; }
uint32_t rtb_ret_u32_1(void) { return 1U; }
}
