// Host-side check of the exact RCS0 MMIO write allowlist.
// Passing does not exercise the laptop's hardware.
#include <cstdio>
#include "IntelGtRegSemantics.hpp"

struct MockMmio {
    IGU32 offset;
    IGU32 value;
    IGU32 stores;
};

static bool store(void *context, IGU32 offset, IGU32 value)
{
    MockMmio *mmio = static_cast<MockMmio *>(context);
    mmio->offset = offset;
    mmio->value = value;
    ++mmio->stores;
    return true;
}

static IGU32 load(void *context, IGU32 offset)
{
    MockMmio *mmio = static_cast<MockMmio *>(context);
    return offset == mmio->offset ? mmio->value : 0xFFFFFFFFu;
}

static unsigned checks;
static unsigned failures;

static void check(const char *name, bool ok)
{
    ++checks;
    if (!ok) {
        ++failures;
        std::printf("FAIL %s\n", name);
    }
}

int main()
{
    const IGU32 rcsOffsets[] = {
        0x2080u, 0x23A0u, 0x229Cu, 0x209Cu,
        0x2510u, 0x2514u, 0x2518u, 0x251Cu, 0x2550u
    };
    const IGU32 rcsValues[] = {
        0xFFFE0000u, 0x00010001u, 0x00080008u, 0x01000000u,
        0u, 0u, 0u, 0u, 1u
    };
    const IGU32 rcsBaseRows[] = {
        IG_GTRS_BASE_RENDER, IG_GTRS_BASE_RENDER, IG_GTRS_BASE_RENDER,
        IG_GTRS_BASE_RENDER, IG_GTRS_BASE_RENDER, IG_GTRS_BASE_RENDER,
        IG_GTRS_BASE_RENDER, IG_GTRS_BASE_RENDER, IG_GTRS_BASE_RENDER
    };
    MockMmio mmio = { 0u, 0u, 0u };
    const IGGtRegWriteIo io = { &mmio, store, load };

    for (unsigned i = 0; i < sizeof(rcsOffsets) / sizeof(rcsOffsets[0]); ++i) {
        const IGGtRegSemantics *row = igGtRegSemanticsForMmio(rcsOffsets[i], 32u, 0x1000000u);
        check("RCS0 write is present in exact allowlist", row != nullptr);
        if (!row) continue;
        check("RCS0 row uses render base", row->base == rcsBaseRows[i]);
        IGGtRegWriteResult result = {};
        const IGU32 verdict = igGtRegWrite32(&io, 0x1000000u, rcsOffsets[i], rcsValues[i], &result);
        check("RCS0 write accepted under its declared semantics", igGtRegWriteAccepted(verdict));
        check("RCS0 write reached only the requested register", mmio.offset == rcsOffsets[i]);
    }

    const IGGtRegSemantics *bcs = igGtRegSemanticsForMmio(0x22080u, 32u, 0x1000000u);
    check("existing BCS0 row remains available", bcs && bcs->base == IG_GTRS_BASE_ENGINE);
    check("unlisted nearby render register is still refused",
          igGtRegSemanticsForMmio(0x2084u, 32u, 0x1000000u) == nullptr);
    check("unlisted engine base is still refused",
          igGtRegSemanticsForMmio(0x12080u, 32u, 0x1000000u) == nullptr);
    check("wrong-width render store is refused",
          igGtRegSemanticsForMmio(0x2080u, 64u, 0x1000000u) == nullptr);

    const IGU32 before = mmio.stores;
    IGGtRegWriteResult refused = {};
    const IGU32 refusedVerdict = igGtRegWrite32(&io, 0x1000000u, 0x2084u, 0u, &refused);
    check("refused render write has no store side effect",
          refusedVerdict == IG_GTRS_WRITE_BAD_LOCATION &&
          !refused.storeAttempted && mmio.stores == before);

    std::printf("RCS register policy checks: %u checks, %u failures\n", checks, failures);
    return failures == 0u ? 0 : 1;
}
