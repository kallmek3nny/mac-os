// Host simulation for engine-base selection in the shared Gen12 CSB waiter.
#include <cstdio>
#include "IntelGtCsb.hpp"

struct FakeCsb {
    IGU32 expectedBase;
    IGU32 pointerWord;
    IGU32 lower;
    IGU32 upper;
    IGU32 lastRead;
    IGU32 ackOffset;
    IGU32 ackWord;
    IGU32 sleeps;
    bool ackAccepted;
};

static IGU32 read32(void *context, IGU32 offset)
{
    FakeCsb *f = static_cast<FakeCsb *>(context);
    f->lastRead = offset;
    if (offset == f->expectedBase + IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0)
        return f->pointerWord;
    if (offset == f->expectedBase + IG_GTCSB_STATUS0_OFFSET_I915_0x370)
        return f->lower;
    if (offset == f->expectedBase + IG_GTCSB_STATUS0_OFFSET_I915_0x370 + 4u)
        return f->upper;
    return 0xFFFFFFFFu;
}

static bool ack(void *context, IGU32 offset, IGU32 word)
{
    FakeCsb *f = static_cast<FakeCsb *>(context);
    f->ackOffset = offset;
    f->ackWord = word;
    f->ackAccepted = offset == f->expectedBase + IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0 &&
                     word == igGtCsbReadPointerAckWord(0u);
    return f->ackAccepted;
}

static void sleep(void *context)
{
    ++static_cast<FakeCsb *>(context)->sleeps;
}

int main()
{
    FakeCsb fake = {
        IG_GT_RENDER_RING_BASE_I915_0x02000,
        0xFFFF0B00u, // read pointer 11, write pointer 0
        (IG_GTCSB_IDLE_CTX_ID_I915_0x7FF << IG_GTCSB_CTX_ID_SHIFT_I915_15),
        (1u << IG_GTCSB_CTX_ID_SHIFT_I915_15),
        0u, 0u, 0u, 0u, false
    };
    const IGGtCsbWaitIo io = { &fake, read32, ack, sleep };
    IGGtCsbWaitResult result = {};
    const IGU32 verdict = igGtCsbWaitEngine(
        &io, IG_GT_ENGINE_RENDER, 1u, 11u, &result);
    const bool ok = verdict == IG_GTCSB_WAIT_RETIRED && result.retired &&
                    result.ackAccepted && fake.ackAccepted &&
                    fake.ackOffset == fake.expectedBase + IG_GTCSB_CONTEXT_STATUS_PTR_I915_0x3A0;
    std::printf("RCS CSB host check: verdict=%u retired=%u ack=%u base=0x%X\n",
                verdict, result.retired, fake.ackAccepted, fake.expectedBase);
    return ok ? 0 : 1;
}
