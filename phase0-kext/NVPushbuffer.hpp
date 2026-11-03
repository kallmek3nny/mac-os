// SPDX-License-Identifier: MIT
// Pure Ampere pushbuffer encoder: AMPERE_CHANNEL_GPFIFO_A (C56F) method
// headers and GP entries, plus AMPERE_DMA_COPY_B (C7B5) linear-copy and
// constant-fill method streams. Writes caller-owned words only: no MMIO,
// no USERD/GP_PUT
// update, no doorbell, no submission. Binding the copy object to the chosen
// subchannel (host SET_OBJECT) belongs to the channel owner; out of scope.
#ifndef NV_PUSHBUFFER_HPP
#define NV_PUSHBUFFER_HPP

using NVPbU32 = unsigned int;
using NVPbU64 = unsigned long long;

// Sources, NVIDIA/open-gpu-kernel-modules:
//   C56F  src/common/sdk/nvidia/inc/class/clc56f.h
//   C7B5  src/common/sdk/nvidia/inc/class/clc7b5.h
//   UVM   kernel-open/nvidia-uvm/
// GA107 exposes both classes (g_gpu_class_list.c:1260-1266).

#define NV_PB_CLASS_AMPERE_CHANNEL_GPFIFO_A   0x0000C56Fu  // C56F:43
#define NV_PB_CLASS_AMPERE_DMA_COPY_B         0x0000C7B5u  // C7B5:33

// ---- Status codes. Stream failures are sticky: later pushes are no-ops.
#define NV_PB_NOT_ATTEMPTED                   0u
#define NV_PB_OK                              1u
#define NV_PB_NULL_OUTPUT                     2u
#define NV_PB_NULL_INPUT                      3u
#define NV_PB_CAPACITY                        4u
#define NV_PB_BAD_SUBCHANNEL                  5u
#define NV_PB_BAD_METHOD_ADDRESS              6u
#define NV_PB_BAD_COUNT                       7u
#define NV_PB_BAD_IMMEDIATE                   8u
#define NV_PB_ZERO_LENGTH                     9u
#define NV_PB_ZERO_ADDRESS                    10u
#define NV_PB_UNALIGNED                       11u
#define NV_PB_RANGE                           12u
#define NV_PB_BAD_ELEMENT_SIZE                13u
#define NV_PB_VALUE_RANGE                     14u
#define NV_PB_LIMIT                           15u

// ---- C56F method header (dma method formats)
#define NV_PB_SEC_OP_SHIFT                    29u          // C56F:300 SEC_OP 31:29
#define NV_PB_SEC_OP_INC_METHOD               1u           // C56F:302; INCR C56F:310-314
#define NV_PB_SEC_OP_NON_INC_METHOD           3u           // C56F:304; NONINCR C56F:317-321
#define NV_PB_SEC_OP_IMMD_DATA_METHOD         4u           // C56F:305; IMMD C56F:333-337
#define NV_PB_SEC_OP_ONE_INC                  5u           // C56F:306; ONEINCR C56F:324-328
#define NV_PB_SEC_OP_END_PB_SEGMENT           7u           // C56F:308; ENDSEG C56F:350-351
#define NV_PB_ADDRESS_MASK                    0xFFFu       // C56F:288 METHOD_ADDRESS 11:0
#define NV_PB_SUBCHANNEL_SHIFT                13u          // C56F:290 METHOD_SUBCHANNEL 15:13
#define NV_PB_SUBCHANNEL_MAX                  7u
#define NV_PB_COUNT_SHIFT                     16u          // C56F:298 METHOD_COUNT 28:16
#define NV_PB_COUNT_MAX                       0x1FFFu      // uvm_push_macros.h:114
#define NV_PB_IMMD_DATA_MAX                   0x1FFFu      // C56F:299 IMMD_DATA 28:16
// METHOD_ADDRESS carries the byte offset >> 2 (uvm_push_macros.h:121).
#define NV_PB_METHOD_BYTE_ADDR_MAX            (NV_PB_ADDRESS_MASK << 2)

// ---- C56F GP entry (C56F:266-279)
// ENTRY0: FETCH 0:0 UNCONDITIONAL=0 (:267-268), GET 31:2 = VA[31:2] (:270).
// ENTRY1: GET_HI 7:0 = VA[39:32] (:272), LEVEL 9:9 MAIN=0 (:273-274),
//         LENGTH 30:10 (:276), SYNC 31:31 WAIT=1 (:277-279).
#define NV_PB_GP_ENTRY_SIZE                   8u           // C56F:266
#define NV_PB_GP_VA_LIMIT                     0x10000000000ull  // 40-bit GET_HI:GET
#define NV_PB_GP_ENTRY1_GET_HI_MASK           0xFFu
#define NV_PB_GP_ENTRY1_LENGTH_SHIFT          10u
// LENGTH counts 32-bit words: UVM stores pushbuffer_length >> 2
// (uvm_turing_host.c:203, uvm_hopper_host.c:448).
#define NV_PB_GP_LENGTH_MAX                   0x1FFFFFu
#define NV_PB_GP_ENTRY1_SYNC_WAIT             0x80000000u

// ---- C7B5 methods
#define NV_PB_C7B5_LAUNCH_DMA                 0x0300u      // C7B5:84
#define NV_PB_C7B5_OFFSET_OUT_UPPER           0x0408u      // C7B5:165
#define NV_PB_C7B5_OFFSET_OUT_LOWER           0x040Cu      // C7B5:167 VALUE 31:0 (:168)
#define NV_PB_C7B5_OFFSET_UPPER_MASK          0x1FFFFu     // C7B5:166 UPPER 16:0
#define NV_PB_C7B5_DST_VA_LIMIT               0x2000000000000ull  // 17 + 32 = 49-bit VA
#define NV_PB_C7B5_LINE_LENGTH_IN             0x0418u      // C7B5:173 VALUE 31:0 (:174)
// SET_REMAP_CONST_B immediately precedes SET_REMAP_COMPONENTS: UVM pushes the
// pair as one contiguous NV_PUSH_2U (uvm_turing_ce.c:395-396), contiguity is
// asserted by uvm_push_macros.h:131.
#define NV_PB_C7B5_SET_REMAP_CONST_B          0x0704u      // C7B5:179
#define NV_PB_C7B5_SET_REMAP_COMPONENTS       0x0708u      // C7B5:181

// LAUNCH_DMA fields. SEMAPHORE_TYPE 4:3 and INTERRUPT_TYPE 6:5 stay 0 = NONE
// (C7B5:95-96, :102-103).
#define NV_PB_C7B5_LAUNCH_NON_PIPELINED       0x00000002u  // C7B5:85,88
#define NV_PB_C7B5_LAUNCH_FLUSH_ENABLE        0x00000004u  // C7B5:89,91
#define NV_PB_C7B5_LAUNCH_FLUSH_TYPE_SYS      0x00000000u  // C7B5:92-93
#define NV_PB_C7B5_LAUNCH_SRC_PITCH           0x00000080u  // C7B5:106,108
#define NV_PB_C7B5_LAUNCH_DST_PITCH           0x00000100u  // C7B5:109,111
#define NV_PB_C7B5_LAUNCH_MULTI_LINE_FALSE    0x00000000u  // C7B5:112-113
#define NV_PB_C7B5_LAUNCH_REMAP_ENABLE        0x00000400u  // C7B5:115,117
#define NV_PB_C7B5_LAUNCH_DST_VIRTUAL         0x00000000u  // C7B5:124-125
#define NV_PB_C7B5_LAUNCH_DISABLE_PLC         0x04000000u  // C7B5:154,156

// SET_REMAP_COMPONENTS fields
#define NV_PB_C7B5_REMAP_DST_X_CONST_B        0x00000005u  // C7B5:182,188
#define NV_PB_C7B5_REMAP_COMPONENT_SIZE_ONE   0x00000000u  // C7B5:214-215 17:16 ONE=0
#define NV_PB_C7B5_REMAP_COMPONENT_SIZE_FOUR  0x00030000u  // C7B5:214,218 17:16 FOUR=3
#define NV_PB_C7B5_REMAP_NUM_DST_ONE          0x00000000u  // C7B5:224-225 25:24 ONE=0

// UVM caps one memset launch at 0xFFFFFFFF elements (uvm_turing_ce.c:345)
// and advances dst by elements * element size (:387).
#define NV_PB_FILL_MAX_ELEMENTS               0xFFFFFFFFull
#define NV_PB_FILL_SETUP_WORDS                3u  // INC header + CONST_B + COMPONENTS
#define NV_PB_FILL_WORDS_PER_LAUNCH           7u  // OFFSET_OUT 1+2, LINE_LENGTH_IN 1+1, LAUNCH_DMA 1+1

static inline constexpr NVPbU32 nvPbHeader(NVPbU32 secOp, NVPbU32 subch,
                                           NVPbU32 byteAddr, NVPbU32 field)
{
    return ((secOp & 0x7u) << NV_PB_SEC_OP_SHIFT) |
           ((field & NV_PB_COUNT_MAX) << NV_PB_COUNT_SHIFT) |
           ((subch & NV_PB_SUBCHANNEL_MAX) << NV_PB_SUBCHANNEL_SHIFT) |
           ((byteAddr >> 2) & NV_PB_ADDRESS_MASK);
}

static inline constexpr NVPbU32 nvPbEndSegmentHeader()
{
    return NV_PB_SEC_OP_END_PB_SEGMENT << NV_PB_SEC_OP_SHIFT;
}

static inline constexpr NVPbU32 nvPbCheckMethod(NVPbU32 subch, NVPbU32 byteAddr)
{
    return subch > NV_PB_SUBCHANNEL_MAX ? NV_PB_BAD_SUBCHANNEL
         : ((byteAddr & 3u) != 0u || byteAddr > NV_PB_METHOD_BYTE_ADDR_MAX) ? NV_PB_BAD_METHOD_ADDRESS
         : NV_PB_OK;
}

struct NVPbStream {
    NVPbU32 *words;
    NVPbU32  capacity;
    NVPbU32  used;
    NVPbU32  status;
};

static inline NVPbU32 nvPbStreamInit(NVPbStream *s, NVPbU32 *words, NVPbU32 capacity)
{
    if (s == nullptr)
        return NV_PB_NULL_OUTPUT;
    s->words = words;
    s->capacity = (words == nullptr) ? 0u : capacity;
    s->used = 0u;
    s->status = (words == nullptr) ? NV_PB_NULL_OUTPUT : NV_PB_OK;
    return s->status;
}

static inline bool nvPbHasRoom(const NVPbStream *s, NVPbU64 need)
{
    return need <= (NVPbU64)(s->capacity - s->used);
}

static inline NVPbU32 nvPbFail(NVPbStream *s, NVPbU32 status)
{
    s->status = status;
    return status;
}

// INC / NON_INC / ONE_INC. All-or-nothing: a failed push writes no word.
static inline NVPbU32 nvPbPushMethods(NVPbStream *s, NVPbU32 secOp, NVPbU32 subch,
                                      NVPbU32 byteAddr, const NVPbU32 *data, NVPbU32 count)
{
    if (s == nullptr)
        return NV_PB_NULL_OUTPUT;
    if (s->status != NV_PB_OK)
        return s->status;
    const NVPbU32 st = nvPbCheckMethod(subch, byteAddr);
    if (st != NV_PB_OK)
        return nvPbFail(s, st);
    if (count == 0u || count > NV_PB_COUNT_MAX)
        return nvPbFail(s, NV_PB_BAD_COUNT);
    if (data == nullptr)
        return nvPbFail(s, NV_PB_NULL_INPUT);
    // Reject runs that would step past the 12-bit method window.
    if (secOp == NV_PB_SEC_OP_INC_METHOD &&
        (NVPbU64)byteAddr + 4ull * (count - 1u) > NV_PB_METHOD_BYTE_ADDR_MAX)
        return nvPbFail(s, NV_PB_BAD_METHOD_ADDRESS);
    if (secOp == NV_PB_SEC_OP_ONE_INC && count > 1u &&
        byteAddr + 4u > NV_PB_METHOD_BYTE_ADDR_MAX)
        return nvPbFail(s, NV_PB_BAD_METHOD_ADDRESS);
    if (!nvPbHasRoom(s, (NVPbU64)count + 1u))
        return nvPbFail(s, NV_PB_CAPACITY);
    NVPbU32 *w = s->words + s->used;
    w[0] = nvPbHeader(secOp, subch, byteAddr, count);
    for (NVPbU32 i = 0u; i < count; ++i)
        w[1u + i] = data[i];
    s->used += count + 1u;
    return NV_PB_OK;
}

static inline NVPbU32 nvPbPushInc(NVPbStream *s, NVPbU32 subch, NVPbU32 byteAddr,
                                  const NVPbU32 *data, NVPbU32 count)
{
    return nvPbPushMethods(s, NV_PB_SEC_OP_INC_METHOD, subch, byteAddr, data, count);
}

static inline NVPbU32 nvPbPushNonInc(NVPbStream *s, NVPbU32 subch, NVPbU32 byteAddr,
                                     const NVPbU32 *data, NVPbU32 count)
{
    return nvPbPushMethods(s, NV_PB_SEC_OP_NON_INC_METHOD, subch, byteAddr, data, count);
}

static inline NVPbU32 nvPbPushOneInc(NVPbStream *s, NVPbU32 subch, NVPbU32 byteAddr,
                                     const NVPbU32 *data, NVPbU32 count)
{
    return nvPbPushMethods(s, NV_PB_SEC_OP_ONE_INC, subch, byteAddr, data, count);
}

static inline NVPbU32 nvPbPushImmd(NVPbStream *s, NVPbU32 subch, NVPbU32 byteAddr, NVPbU32 value)
{
    if (s == nullptr)
        return NV_PB_NULL_OUTPUT;
    if (s->status != NV_PB_OK)
        return s->status;
    const NVPbU32 st = nvPbCheckMethod(subch, byteAddr);
    if (st != NV_PB_OK)
        return nvPbFail(s, st);
    if (value > NV_PB_IMMD_DATA_MAX)
        return nvPbFail(s, NV_PB_BAD_IMMEDIATE);
    if (!nvPbHasRoom(s, 1u))
        return nvPbFail(s, NV_PB_CAPACITY);
    s->words[s->used++] = nvPbHeader(NV_PB_SEC_OP_IMMD_DATA_METHOD, subch, byteAddr, value);
    return NV_PB_OK;
}

static inline NVPbU32 nvPbPushEndSegment(NVPbStream *s)
{
    if (s == nullptr)
        return NV_PB_NULL_OUTPUT;
    if (s->status != NV_PB_OK)
        return s->status;
    if (!nvPbHasRoom(s, 1u))
        return nvPbFail(s, NV_PB_CAPACITY);
    s->words[s->used++] = nvPbEndSegmentHeader();
    return NV_PB_OK;
}

struct NVPbGpEntry {
    NVPbU32 entry0;
    NVPbU32 entry1;
};

// One main-level, unconditional-fetch GP entry for lengthWords pushbuffer words
// at pbVa. LENGTH 0 would make a control entry (C56F:280-284), so it is rejected.
static inline NVPbU32 nvPbEncodeGpEntry(NVPbU64 pbVa, NVPbU32 lengthWords, bool syncWait,
                                        NVPbGpEntry *out)
{
    if (out == nullptr)
        return NV_PB_NULL_OUTPUT;
    out->entry0 = 0u;
    out->entry1 = 0u;
    if (pbVa == 0u)
        return NV_PB_ZERO_ADDRESS;
    if ((pbVa & 3u) != 0u)
        return NV_PB_UNALIGNED;
    if (lengthWords == 0u)
        return NV_PB_ZERO_LENGTH;
    if (lengthWords > NV_PB_GP_LENGTH_MAX || pbVa >= NV_PB_GP_VA_LIMIT ||
        NV_PB_GP_VA_LIMIT - pbVa < (NVPbU64)lengthWords * 4u)
        return NV_PB_RANGE;
    out->entry0 = (NVPbU32)(pbVa & 0xFFFFFFFCull);
    out->entry1 = ((NVPbU32)(pbVa >> 32) & NV_PB_GP_ENTRY1_GET_HI_MASK) |
                  (lengthWords << NV_PB_GP_ENTRY1_LENGTH_SHIFT) |
                  (syncWait ? NV_PB_GP_ENTRY1_SYNC_WAIT : 0u);
    return NV_PB_OK;
}

struct NVPbFillRequest {
    NVPbU64 dstVa;         // GPU VA in the channel's address space
    NVPbU64 elementCount;  // elements, not bytes
    NVPbU32 elementSize;   // 1 or 4 bytes (UVM memset_1 / memset_4)
    NVPbU32 value;         // must fit in one byte when elementSize is 1
    NVPbU32 ceSubchannel;  // subchannel already bound to AMPERE_DMA_COPY_B
};

static inline constexpr NVPbU64 nvPbFillLaunchCount(NVPbU64 elementCount)
{
    return elementCount / NV_PB_FILL_MAX_ELEMENTS +
           ((elementCount % NV_PB_FILL_MAX_ELEMENTS) != 0u ? 1u : 0u);
}

static inline constexpr NVPbU64 nvPbFillWordCount(NVPbU64 elementCount)
{
    return elementCount == 0u ? 0u
         : NV_PB_FILL_SETUP_WORDS + NV_PB_FILL_WORDS_PER_LAUNCH * nvPbFillLaunchCount(elementCount);
}

static inline NVPbU32 nvPbCheckFill(const NVPbFillRequest *r)
{
    if (r == nullptr)
        return NV_PB_NULL_INPUT;
    if (r->ceSubchannel > NV_PB_SUBCHANNEL_MAX)
        return NV_PB_BAD_SUBCHANNEL;
    if (r->elementSize != 1u && r->elementSize != 4u)
        return NV_PB_BAD_ELEMENT_SIZE;
    if (r->elementSize == 1u && r->value > 0xFFu)
        return NV_PB_VALUE_RANGE;
    if (r->elementCount == 0u)
        return NV_PB_ZERO_LENGTH;
    if (r->dstVa == 0u)
        return NV_PB_ZERO_ADDRESS;
    if ((r->dstVa % r->elementSize) != 0u)
        return NV_PB_UNALIGNED;
    if (r->dstVa >= NV_PB_C7B5_DST_VA_LIMIT)
        return NV_PB_RANGE;
    const NVPbU64 room = NV_PB_C7B5_DST_VA_LIMIT - r->dstVa;
    if (r->elementCount > room / r->elementSize)
        return NV_PB_RANGE;
    return NV_PB_OK;
}

// Emits UVM's memset_common shape (uvm_turing_ce.c:341-391) for C7B5:
//   INC SET_REMAP_CONST_B, SET_REMAP_COMPONENTS   (memset_1 :393-401)
//   per launch: INC OFFSET_OUT_UPPER/LOWER, INC LINE_LENGTH_IN, INC LAUNCH_DMA
// Every launch is NON_PIPELINED (no CE_NEXT_PIPELINED flag, :361-364); only the
// last launch flushes (:369-371), using a SYS flush as at UVM's default push end.
// DISABLE_PLC is set as UVM's C7B5 HAL does (uvm_ampere_ce.c:113-115).
// Destination is VIRTUAL only (no SET_DST_PHYS_MODE). Capacity for the whole
// stream is checked before any word is written.
static inline NVPbU32 nvPbEncodeFill(NVPbStream *s, const NVPbFillRequest *r, NVPbU32 *launchesOut)
{
    if (launchesOut != nullptr)
        *launchesOut = 0u;
    if (s == nullptr)
        return NV_PB_NULL_OUTPUT;
    if (s->status != NV_PB_OK)
        return s->status;
    const NVPbU32 st = nvPbCheckFill(r);
    if (st != NV_PB_OK)
        return nvPbFail(s, st);
    const NVPbU64 launches = nvPbFillLaunchCount(r->elementCount);
    if (!nvPbHasRoom(s, nvPbFillWordCount(r->elementCount)))
        return nvPbFail(s, NV_PB_CAPACITY);

    const NVPbU32 sub = r->ceSubchannel;
    const NVPbU32 remap[2] = {
        r->value,
        NV_PB_C7B5_REMAP_DST_X_CONST_B | NV_PB_C7B5_REMAP_NUM_DST_ONE |
            (r->elementSize == 4u ? NV_PB_C7B5_REMAP_COMPONENT_SIZE_FOUR
                                  : NV_PB_C7B5_REMAP_COMPONENT_SIZE_ONE),
    };
    nvPbPushInc(s, sub, NV_PB_C7B5_SET_REMAP_CONST_B, remap, 2u);

    const NVPbU32 launchBase = NV_PB_C7B5_LAUNCH_NON_PIPELINED |
                               NV_PB_C7B5_LAUNCH_SRC_PITCH |
                               NV_PB_C7B5_LAUNCH_DST_PITCH |
                               NV_PB_C7B5_LAUNCH_MULTI_LINE_FALSE |
                               NV_PB_C7B5_LAUNCH_REMAP_ENABLE |
                               NV_PB_C7B5_LAUNCH_DST_VIRTUAL |
                               NV_PB_C7B5_LAUNCH_DISABLE_PLC;
    NVPbU64 dst = r->dstVa;
    NVPbU64 left = r->elementCount;
    while (left != 0u) {
        const NVPbU64 chunk = left < NV_PB_FILL_MAX_ELEMENTS ? left : NV_PB_FILL_MAX_ELEMENTS;
        const NVPbU32 offset[2] = {
            (NVPbU32)(dst >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK,
            (NVPbU32)dst,
        };
        const NVPbU32 length = (NVPbU32)chunk;
        const NVPbU32 launch = launchBase |
            (chunk == left ? NV_PB_C7B5_LAUNCH_FLUSH_ENABLE | NV_PB_C7B5_LAUNCH_FLUSH_TYPE_SYS : 0u);
        nvPbPushInc(s, sub, NV_PB_C7B5_OFFSET_OUT_UPPER, offset, 2u);
        nvPbPushInc(s, sub, NV_PB_C7B5_LINE_LENGTH_IN, &length, 1u);
        nvPbPushInc(s, sub, NV_PB_C7B5_LAUNCH_DMA, &launch, 1u);
        dst += chunk * r->elementSize;
        left -= chunk;
    }
    if (s->status == NV_PB_OK && launchesOut != nullptr)
        *launchesOut = (NVPbU32)launches;
    return s->status;
}

// ---- C7B5 linear copy
// OFFSET_IN_UPPER/LOWER sit directly before OFFSET_OUT_UPPER/LOWER, so one INC
// of four words carries both addresses (C7B5:161-167). UVM programs the same
// four per launch through ce_hal->offset_in_out (uvm_turing_ce.c:289, defined
// at :146).
#define NV_PB_C7B5_OFFSET_IN_UPPER            0x0400u      // C7B5:161 UPPER 16:0 (:162)
#define NV_PB_C7B5_OFFSET_IN_LOWER            0x0404u      // C7B5:163 VALUE 31:0 (:164)
#define NV_PB_C7B5_SRC_VA_LIMIT               0x2000000000000ull  // 17 + 32 = 49-bit VA
#define NV_PB_C7B5_LAUNCH_PIPELINED           0x00000001u  // C7B5:85,87
#define NV_PB_C7B5_LAUNCH_REMAP_DISABLE       0x00000000u  // C7B5:115-116
#define NV_PB_C7B5_LAUNCH_SRC_VIRTUAL         0x00000000u  // C7B5:121-122

// UVM caps one memcopy launch at 0xFFFFFFFF bytes (uvm_turing_ce.c:252, :283),
// writes that byte count to LINE_LENGTH_IN (:291) and advances both addresses
// by it (:305-306).
#define NV_PB_COPY_MAX_BYTES                  0xFFFFFFFFull
#define NV_PB_COPY_WORDS_PER_LAUNCH           9u  // OFFSET_IN/OUT 1+4, LINE_LENGTH_IN 1+1, LAUNCH_DMA 1+1

struct NVPbCopyRequest {
    NVPbU64 srcVa;         // GPU VA in the channel's address space
    NVPbU64 dstVa;         // GPU VA in the channel's address space
    NVPbU64 byteCount;     // bytes; no alignment requirement
    NVPbU32 ceSubchannel;  // subchannel already bound to AMPERE_DMA_COPY_B
};

static inline constexpr NVPbU64 nvPbCopyLaunchCount(NVPbU64 byteCount)
{
    return byteCount / NV_PB_COPY_MAX_BYTES +
           ((byteCount % NV_PB_COPY_MAX_BYTES) != 0u ? 1u : 0u);
}

static inline constexpr NVPbU64 nvPbCopyWordCount(NVPbU64 byteCount)
{
    return NV_PB_COPY_WORDS_PER_LAUNCH * nvPbCopyLaunchCount(byteCount);
}

static inline NVPbU32 nvPbCheckCopy(const NVPbCopyRequest *r)
{
    if (r == nullptr)
        return NV_PB_NULL_INPUT;
    if (r->ceSubchannel > NV_PB_SUBCHANNEL_MAX)
        return NV_PB_BAD_SUBCHANNEL;
    if (r->byteCount == 0u)
        return NV_PB_ZERO_LENGTH;
    if (r->srcVa == 0u || r->dstVa == 0u)
        return NV_PB_ZERO_ADDRESS;
    if (r->srcVa >= NV_PB_C7B5_SRC_VA_LIMIT || r->dstVa >= NV_PB_C7B5_DST_VA_LIMIT)
        return NV_PB_RANGE;
    if (r->byteCount > NV_PB_C7B5_SRC_VA_LIMIT - r->srcVa ||
        r->byteCount > NV_PB_C7B5_DST_VA_LIMIT - r->dstVa)
        return NV_PB_RANGE;
    return NV_PB_OK;
}

// Emits the per-launch shape of UVM's uvm_hal_turing_ce_memcopy
// (uvm_turing_ce.c:248-309) with C7B5 method offsets:
//   per launch: INC OFFSET_IN_UPPER..OFFSET_OUT_LOWER (4 words, :289),
//               INC LINE_LENGTH_IN (:291), INC LAUNCH_DMA (:293-302)
// The first launch is NON_PIPELINED (no CE_NEXT_PIPELINED flag, :277-280) and
// later ones PIPELINED (:304); only the last launch flushes (:286-287), using a
// SYS flush as the fill does. PITCH layout on both sides, MULTI_LINE and REMAP
// off (:294-297). DISABLE_PLC is set as UVM's C7B5 HAL does
// (uvm_ampere_ce.c:113-115). C7B5 LAUNCH_DMA has no COPY_TYPE field
// (C7B5:84-160). Source and destination are VIRTUAL only (no
// SET_SRC/DST_PHYS_MODE). Overlapping ranges are not detected. Capacity for
// the whole stream is checked before any word is written.
static inline NVPbU32 nvPbEncodeCopy(NVPbStream *s, const NVPbCopyRequest *r, NVPbU32 *launchesOut)
{
    if (launchesOut != nullptr)
        *launchesOut = 0u;
    if (s == nullptr)
        return NV_PB_NULL_OUTPUT;
    if (s->status != NV_PB_OK)
        return s->status;
    const NVPbU32 st = nvPbCheckCopy(r);
    if (st != NV_PB_OK)
        return nvPbFail(s, st);
    const NVPbU64 launches = nvPbCopyLaunchCount(r->byteCount);
    if (!nvPbHasRoom(s, nvPbCopyWordCount(r->byteCount)))
        return nvPbFail(s, NV_PB_CAPACITY);

    const NVPbU32 sub = r->ceSubchannel;
    const NVPbU32 launchBase = NV_PB_C7B5_LAUNCH_SRC_PITCH |
                               NV_PB_C7B5_LAUNCH_DST_PITCH |
                               NV_PB_C7B5_LAUNCH_MULTI_LINE_FALSE |
                               NV_PB_C7B5_LAUNCH_REMAP_DISABLE |
                               NV_PB_C7B5_LAUNCH_SRC_VIRTUAL |
                               NV_PB_C7B5_LAUNCH_DST_VIRTUAL |
                               NV_PB_C7B5_LAUNCH_DISABLE_PLC;
    NVPbU32 transfer = NV_PB_C7B5_LAUNCH_NON_PIPELINED;
    NVPbU64 src = r->srcVa;
    NVPbU64 dst = r->dstVa;
    NVPbU64 left = r->byteCount;
    while (left != 0u) {
        const NVPbU64 chunk = left < NV_PB_COPY_MAX_BYTES ? left : NV_PB_COPY_MAX_BYTES;
        const NVPbU32 offsets[4] = {
            (NVPbU32)(src >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK,
            (NVPbU32)src,
            (NVPbU32)(dst >> 32) & NV_PB_C7B5_OFFSET_UPPER_MASK,
            (NVPbU32)dst,
        };
        const NVPbU32 length = (NVPbU32)chunk;
        const NVPbU32 launch = launchBase | transfer |
            (chunk == left ? NV_PB_C7B5_LAUNCH_FLUSH_ENABLE | NV_PB_C7B5_LAUNCH_FLUSH_TYPE_SYS : 0u);
        nvPbPushInc(s, sub, NV_PB_C7B5_OFFSET_IN_UPPER, offsets, 4u);
        nvPbPushInc(s, sub, NV_PB_C7B5_LINE_LENGTH_IN, &length, 1u);
        nvPbPushInc(s, sub, NV_PB_C7B5_LAUNCH_DMA, &launch, 1u);
        transfer = NV_PB_C7B5_LAUNCH_PIPELINED;
        src += chunk;
        dst += chunk;
        left -= chunk;
    }
    if (s->status == NV_PB_OK && launchesOut != nullptr)
        *launchesOut = (NVPbU32)launches;
    return s->status;
}

static_assert(NV_PB_C7B5_SET_REMAP_COMPONENTS - NV_PB_C7B5_SET_REMAP_CONST_B == 4u,
              "remap pair must be contiguous for one INC");
static_assert(NV_PB_C7B5_OFFSET_OUT_LOWER - NV_PB_C7B5_OFFSET_OUT_UPPER == 4u,
              "offset pair must be contiguous for one INC");
static_assert(NV_PB_C7B5_OFFSET_IN_LOWER - NV_PB_C7B5_OFFSET_IN_UPPER == 4u &&
              NV_PB_C7B5_OFFSET_OUT_UPPER - NV_PB_C7B5_OFFSET_IN_LOWER == 4u,
              "IN/OUT offset quad must be contiguous for one INC");
static_assert(NV_PB_METHOD_BYTE_ADDR_MAX == 0x3FFCu, "12-bit dword method address window");
static_assert(nvPbHeader(NV_PB_SEC_OP_INC_METHOD, 4u, NV_PB_C7B5_LAUNCH_DMA, 1u) == 0x200180C0u,
              "INC header layout");
static_assert(nvPbHeader(NV_PB_SEC_OP_IMMD_DATA_METHOD, 0u, 0u, NV_PB_IMMD_DATA_MAX) == 0x9FFF0000u,
              "IMMD header layout");
static_assert(nvPbEndSegmentHeader() == 0xE0000000u, "END_PB_SEGMENT header layout");
static_assert(nvPbFillWordCount(1u) == 10u, "one-launch fill is 10 words");
static_assert(nvPbFillWordCount(0x100000000ull) == 17u, "2^32 elements need two launches");
static_assert(nvPbCopyWordCount(1u) == 9u, "one-launch copy is 9 words");
static_assert(nvPbCopyWordCount(0x100000000ull) == 18u, "2^32 bytes need two launches");

#endif // NV_PUSHBUFFER_HPP
