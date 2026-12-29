/* Instruction-matching decompilation of 26B131-arm64e IOGPUFamily.kext IOGPUEventMachine methods. */

using uint8_t = unsigned char;
using int32_t = int;
using uint32_t = unsigned int;

union IOGPUEventEntry {
    uint32_t raw;
    struct {
        int32_t index : 8;
        uint32_t value : 24;
    };
};

struct IOGPUEvent {
    uint32_t active_mask;
    IOGPUEventEntry entries[15];
};

class IOGPUEventMachine {
public:
    uint8_t pad0[0x28];
    uint32_t numStamps;

    uint32_t getStampOffset(int stampIndex);
    uint32_t getNumStamps();
    bool stampIsIncremented(int stampIndex) const;
    bool eventHasStampIndex(const IOGPUEvent *event, int stampIndex) const;
    bool isStampIdxInEvent(IOGPUEvent *event, int stampIndex, uint32_t *outStamp) const;
    bool copyStampIdxInEvent(IOGPUEvent *src, IOGPUEvent *dst, int stampIndex);
};

uint32_t IOGPUEventMachine::getStampOffset(int stampIndex) {
    return (uint32_t)(4 * stampIndex);
}

uint32_t IOGPUEventMachine::getNumStamps() {
    return numStamps;
}

bool IOGPUEventMachine::stampIsIncremented(int) const {
    return false;
}

bool IOGPUEventMachine::eventHasStampIndex(const IOGPUEvent *event, int stampIndex) const {
    uint32_t mask = __atomic_load_n(&event->active_mask, __ATOMIC_RELAXED) | 0x8000u;
    uint32_t slot;
    while ((slot = __builtin_ctz(mask)) < 15u) {
        mask ^= (1u << slot);
        IOGPUEventEntry entry = event->entries[slot];
        int32_t idx = entry.index;
        if (idx != -1 && idx == stampIndex)
            break;
    }
    return slot < 15u;
}

bool IOGPUEventMachine::isStampIdxInEvent(IOGPUEvent *event, int stampIndex, uint32_t *outStamp) const {
    uint32_t mask = __atomic_load_n(&event->active_mask, __ATOMIC_RELAXED) | 0x8000u;
    uint32_t slot;
    while ((slot = __builtin_ctz(mask)) < 15u) {
        mask ^= (1u << slot);
        IOGPUEventEntry entry = event->entries[slot];
        int32_t idx = entry.index;
        if (idx != -1 && idx == stampIndex) {
            if (outStamp != nullptr)
                *outStamp = entry.raw & 0xffffff00u;
            break;
        }
    }
    return slot < 15u;
}

bool IOGPUEventMachine::copyStampIdxInEvent(IOGPUEvent *src, IOGPUEvent *dst, int stampIndex) {
    uint32_t dstMask = __atomic_load_n(&dst->active_mask, __ATOMIC_RELAXED);
    uint32_t mask = __atomic_load_n(&src->active_mask, __ATOMIC_RELAXED) | 0x8000u;
    uint32_t slot;
    while ((slot = __builtin_ctz(mask)) < 15u) {
        uint32_t bit = 1u << slot;
        mask ^= bit;
        IOGPUEventEntry entry = src->entries[slot];
        int32_t idx = entry.index;
        if (idx != -1 && idx == stampIndex) {
            __atomic_store_n(&dst->active_mask, dstMask | bit, __ATOMIC_RELAXED);
            dst->entries[slot] = entry;
            break;
        }
    }
    return slot < 15u;
}
