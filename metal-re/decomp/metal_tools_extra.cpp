/* Instruction-matching pure-raw C++ decompilation of 26B131-arm64e
 * MetalTools.framework (LegacySVMetalBuffer ctor, MTLCountersTraceCommandBuffer,
 * MTLLegacySVThreadgroupLengths::setThreadgroupLength,
 * GPUDebugRetainedReportingData & MTLToolsPerfCounterMailbox constructors).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

void mte_legacy_sv_buf_ctor(char *self, void *p, uint32_t sz) {
    *(void **)(self + 0) = p;
    *(uint32_t *)(self + 8) = sz;
}

void mte_counters_or8_58(char *self) {
    *(uint64_t *)(self + 0x58) |= 8ULL;
}

void mte_tg_set_len(char *self, uint32_t len, size_t idx) {
    self[0x17c] = 1;
    ((uint32_t *)self)[idx] = len;
}

void mte_mailbox_ctor(char *self) {
    __builtin_memset(self + 0x10, 0, 0x20);
}

void mte_gpudebug_report_ctor(char *self) {
    *(uint64_t *)(self + 0x08) = 0;
    *(uint64_t *)(self + 0x10) = 0;
    *(uint64_t *)(self + 0x18) = 0;
    __builtin_memset(self + 0x40, 0, 0x20);
    *(float *)(self + 0x60) = 1.0f;
}
}
