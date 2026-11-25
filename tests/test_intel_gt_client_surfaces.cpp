// SPDX-License-Identifier: MIT
// Execute the production connection-lifetime policy against the real handle
// allocator and a journalled owner. These callbacks do not execute GPU work.
#include <cstdio>
#include <cstring>
#include "IntelGtClientSurfaces.hpp"

static int checks = 0;
static int failures = 0;

static void checkBool(bool ok, const char *what)
{
    ++checks;
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}

static void checkResult(IGGtClientSurfaceResult result,
                        IGGtClientSurfaceVerdict verdict, int ownerStatus,
                        const char *what)
{
    ++checks;
    if (result.verdict != verdict || result.ownerStatus != ownerStatus) {
        std::printf("FAIL: %s got=(%u,%d) want=(%u,%d)\n", what,
                    (unsigned)result.verdict, result.ownerStatus,
                    (unsigned)verdict, ownerStatus);
        ++failures;
    }
}

enum { OwnerNotReady = -101, OwnerNoMemory = -102,
       OwnerBadArgument = -103, OwnerIOError = -104 };

struct Owner {
    IGGtSurfaceHandleArena arena;
    unsigned allocations = 0, releases = 0, fills = 0, copies = 0;
    int allocationError = 0;
    bool ready = true;
    IGSurfaceU64 refused[2] = {};
    int releaseErrors[2] = {};
    IGSurfaceU64 released[64] = {};
    IGSurfaceU64 lastFill = 0, lastSource = 0, lastDestination = 0;

    Owner() { igGtSurfaceHandleArenaInit(&arena); }

    static int status(IGSurfaceU32 verdict)
    {
        if (verdict == IG_GTH_OK) return 0;
        if (verdict == IG_GTH_ERR_NO_SLOT || verdict == IG_GTH_ERR_NO_PAGES)
            return OwnerNoMemory;
        if (verdict == IG_GTH_ERR_CORRUPT) return OwnerIOError;
        return OwnerBadArgument;
    }

    int allocate(IGSurfaceU64 *out, unsigned width, unsigned pages)
    {
        ++allocations;
        if (!ready) return OwnerNotReady;
        if (allocationError) return allocationError;
        return status(igGtSurfaceHandleAllocate(&arena, width, pages, 4096u, out));
    }

    int release(IGSurfaceU64 handle)
    {
        if (releases < sizeof(released) / sizeof(released[0])) released[releases] = handle;
        ++releases;
        if (!ready) return OwnerNotReady;
        for (unsigned i = 0; i < 2u; ++i)
            if (refused[i] == handle && releaseErrors[i]) return releaseErrors[i];
        return status(igGtSurfaceHandleFree(&arena, handle));
    }

    bool live(IGSurfaceU64 handle) const
    {
        IGGtSurfaceHandleView view = {};
        return igGtSurfaceHandleResolve(&arena, handle, &view) == IG_GTH_OK;
    }

    int fill(IGSurfaceU64 handle)
    {
        ++fills;
        lastFill = handle;
        if (!ready) return OwnerNotReady;
        return live(handle) ? 0 : OwnerBadArgument;
    }

    int copy(IGSurfaceU64 source, IGSurfaceU64 destination)
    {
        ++copies;
        lastSource = source;
        lastDestination = destination;
        if (!ready) return OwnerNotReady;
        return source != destination && live(source) && live(destination) ? 0 : OwnerBadArgument;
    }
};

static IGGtClientSurfaceResult allocate(IGGtClientSurfaces &client, Owner &owner,
                                        IGSurfaceU64 *out, unsigned width = 1u,
                                        unsigned pages = 1u)
{
    return igGtClientSurfacesAllocate(&client, out, [&](IGSurfaceU64 *handle) {
        return owner.allocate(handle, width, pages);
    });
}

static IGSurfaceU64 allocateOne(IGGtClientSurfaces &client, Owner &owner)
{
    IGSurfaceU64 handle = 0;
    checkResult(allocate(client, owner, &handle), IG_GTCS_OK, 0, "allocate one handle");
    return handle;
}

static IGGtClientSurfaceResult release(IGGtClientSurfaces &client, Owner &owner,
                                      IGSurfaceU64 handle)
{
    return igGtClientSurfacesFree(&client, handle,
                                 [&](IGSurfaceU64 owned) { return owner.release(owned); });
}

static IGGtClientSurfaceResult fill(IGGtClientSurfaces &client, Owner &owner,
                                   IGSurfaceU64 handle)
{
    return igGtClientSurfacesFill(&client, handle, [&]() { return owner.fill(handle); });
}

static IGGtClientSurfaceResult copy(IGGtClientSurfaces &client, Owner &owner,
                                   IGSurfaceU64 source, IGSurfaceU64 destination)
{
    return igGtClientSurfacesCopy(&client, source, destination,
                                 [&]() { return owner.copy(source, destination); });
}

static IGGtClientSurfaceResult close(IGGtClientSurfaces &client, Owner &owner)
{
    return igGtClientSurfacesClose(&client,
                                  [&](IGSurfaceU64 handle) { return owner.release(handle); });
}

static void testInitAndArguments()
{
    IGGtClientSurfaces client;
    std::memset(&client, 0xa5, sizeof(client));
    igGtClientSurfacesInit(&client);
    checkBool(igGtClientSurfacesIsOpen(&client), "fresh connection accepts calls");
    checkBool(igGtClientSurfacesCount(&client) == 0, "init clears poisoned ownership");
    checkBool(!igGtClientSurfacesOwns(&client, 0), "zero is never owned");
    checkBool(!igGtClientSurfacesIsOpen(nullptr), "missing connection is not open");

    unsigned calls = 0;
    auto allocateCallback = [&](IGSurfaceU64 *) { ++calls; return 0; };
    auto releaseCallback = [&](IGSurfaceU64) { ++calls; return 0; };
    auto operation = [&]() { ++calls; return 0; };
    IGSurfaceU64 out = 0xfeedfaceull;
    checkResult(igGtClientSurfacesAllocate(nullptr, &out, allocateCallback),
                IG_GTCS_ERR_ARGUMENT, 0, "null connection rejected before allocation");
    checkResult(igGtClientSurfacesAllocate(&client, nullptr, allocateCallback),
                IG_GTCS_ERR_ARGUMENT, 0, "null output rejected before allocation");
    checkResult(igGtClientSurfacesFree(&client, 0, releaseCallback),
                IG_GTCS_ERR_ARGUMENT, 0, "zero free rejected before owner");
    checkResult(igGtClientSurfacesFill(&client, 0, operation),
                IG_GTCS_ERR_ARGUMENT, 0, "zero fill rejected before owner");
    checkResult(igGtClientSurfacesCopy(&client, 1, 0, operation),
                IG_GTCS_ERR_ARGUMENT, 0, "zero copy destination rejected before owner");
    checkResult(igGtClientSurfacesClose(nullptr, releaseCallback),
                IG_GTCS_ERR_ARGUMENT, 0, "null close rejected before owner");
    checkBool(calls == 0 && out == 0xfeedfaceull, "bad arguments have no callback or output effects");
}

static void testCrossClientAndReuse()
{
    Owner owner;
    IGGtClientSurfaces a = {}, b = {};
    const IGSurfaceU64 a1 = allocateOne(a, owner);
    const IGSurfaceU64 a2 = allocateOne(a, owner);
    const IGSurfaceU64 b1 = allocateOne(b, owner);

    checkResult(release(b, owner, a1), IG_GTCS_ERR_NOT_OWNED, 0, "foreign free rejected");
    checkResult(fill(b, owner, a1), IG_GTCS_ERR_NOT_OWNED, 0, "foreign fill rejected");
    checkResult(copy(a, owner, a1, b1), IG_GTCS_ERR_NOT_OWNED, 0, "foreign copy destination rejected");
    checkResult(copy(a, owner, b1, a2), IG_GTCS_ERR_NOT_OWNED, 0, "foreign copy source rejected");
    checkResult(copy(b, owner, a1, a2), IG_GTCS_ERR_NOT_OWNED, 0, "two foreign copy handles rejected");
    checkBool(owner.releases == 0 && owner.fills == 0 && owner.copies == 0,
              "cross-client rejection happens before any owner callback");

    checkResult(fill(a, owner, a1), IG_GTCS_OK, 0, "owned fill allowed");
    checkResult(copy(a, owner, a1, a2), IG_GTCS_OK, 0, "owned pair copy allowed");
    checkBool(owner.lastFill == a1 && owner.lastSource == a1 && owner.lastDestination == a2,
              "callbacks receive the exact owned generation-tagged handles");
    checkResult(copy(a, owner, a1, a1), IG_GTCS_ERR_OWNER, OwnerBadArgument,
                "same-handle copy retains the owner's policy and status");

    checkResult(close(a, owner), IG_GTCS_OK, 0, "close reclaims own live handles");
    checkBool(owner.releases == 2 && owner.released[0] == a1 && owner.released[1] == a2,
              "close visits exactly this connection's handles");
    checkBool(!owner.live(a1) && !owner.live(a2) && owner.live(b1),
              "close frees real arena slots without touching the other client");
    checkBool(!igGtClientSurfacesIsOpen(&a) && igGtClientSurfacesCount(&a) == 0,
              "closed connection has no owned handles");
    checkResult(fill(b, owner, b1), IG_GTCS_OK, 0, "other connection continues after close");

    const IGSurfaceU64 reused = allocateOne(b, owner);
    checkBool((reused & IG_GTH_HANDLE_SLOT_MASK_0xFF) == (a1 & IG_GTH_HANDLE_SLOT_MASK_0xFF) &&
              reused != a1, "other connection reuses the freed slot with a new generation");
    checkResult(fill(b, owner, a1), IG_GTCS_ERR_NOT_OWNED, 0, "old generation cannot alias reused slot");
    checkResult(fill(b, owner, reused), IG_GTCS_OK, 0, "new generation is usable by its owner");
    checkResult(close(a, owner), IG_GTCS_OK, 0, "repeated close is harmless after slot reuse");
    checkBool(owner.releases == 2 && owner.live(reused) && owner.live(b1),
              "repeated close never frees handles now owned by another connection");
}

static void testAllocationFailureAndCapacity()
{
    Owner owner;
    IGGtClientSurfaces a = {}, b = {};
    IGSurfaceU64 out = 0xfeedfaceull;
    owner.allocationError = OwnerNoMemory;
    checkResult(allocate(a, owner, &out), IG_GTCS_ERR_OWNER, OwnerNoMemory,
                "owner allocation failure is preserved");
    checkBool(out == 0xfeedfaceull && igGtClientSurfacesCount(&a) == 0,
              "failed allocation publishes and tracks nothing");
    owner.allocationError = 0;
    checkResult(allocate(a, owner, &out, 0), IG_GTCS_ERR_OWNER, OwnerBadArgument,
                "real allocator geometry failure is preserved");
    checkBool(out == 0xfeedfaceull && igGtClientSurfacesCount(&a) == 0,
              "invalid geometry consumes no bookkeeping slot");

    IGSurfaceU64 handles[IG_GTH_MAX_SLOTS_16] = {};
    for (unsigned i = 0; i < IG_GTH_MAX_SLOTS_16; ++i) handles[i] = allocateOne(a, owner);
    checkBool(igGtClientSurfacesCount(&a) == IG_GTH_MAX_SLOTS_16,
              "one connection can use the complete real table");
    const unsigned allocated = owner.allocations;
    checkResult(allocate(a, owner, &out), IG_GTCS_ERR_NO_SLOT, 0,
                "tracking capacity checked before another owner allocation");
    checkBool(owner.allocations == allocated && out == 0xfeedfaceull,
              "full tracking cannot orphan an owner allocation");
    checkResult(allocate(b, owner, &out), IG_GTCS_ERR_OWNER, OwnerNoMemory,
                "other connection sees actual shared-table exhaustion");
    checkBool(igGtClientSurfacesCount(&b) == 0 && out == 0xfeedfaceull,
              "shared-table failure leaves the other client empty");

    checkResult(release(a, owner, handles[3]), IG_GTCS_OK, 0, "free opens a real slot");
    const IGSurfaceU64 reused = allocateOne(b, owner);
    checkResult(release(a, owner, reused), IG_GTCS_ERR_NOT_OWNED, 0,
                "original client cannot free another client's reused slot");
    checkResult(close(a, owner), IG_GTCS_OK, 0, "close remaining full-table allocations");
    checkBool(owner.live(reused) && owner.releases == IG_GTH_MAX_SLOTS_16,
              "close skips the already-freed slot and preserves its new owner");

    Owner pagesOwner;
    IGGtClientSurfaces pages = {};
    checkResult(allocate(pages, pagesOwner, &out, 1u, IG_GTS_ARENA_LEAVES_448),
                IG_GTCS_OK, 0, "one handle can consume the real arena's pages");
    const IGSurfaceU64 entireArena = out;
    out = 0xfeedfaceull;
    checkResult(allocate(pages, pagesOwner, &out), IG_GTCS_ERR_OWNER, OwnerNoMemory,
                "page exhaustion is not confused with tracking capacity");
    checkBool(igGtClientSurfacesCount(&pages) == 1 && pagesOwner.live(entireArena) &&
              out == 0xfeedfaceull, "page exhaustion preserves the existing allocation");
}

static void testFailedFreeAndUnpublishedRollback()
{
    Owner owner;
    IGGtClientSurfaces client = {};
    const IGSurfaceU64 handle = allocateOne(client, owner);
    owner.ready = false;
    checkResult(release(client, owner, handle), IG_GTCS_ERR_OWNER, OwnerNotReady,
                "busy or quarantined owner refusal is preserved");
    checkBool(igGtClientSurfacesOwns(&client, handle) && owner.live(handle),
              "failed free keeps ownership and the real allocation");
    checkResult(fill(client, owner, handle), IG_GTCS_ERR_OWNER, OwnerNotReady,
                "failed free does not silently discard the handle");
    owner.ready = true;
    checkResult(release(client, owner, handle), IG_GTCS_OK, 0, "free can be retried after refusal");
    checkResult(release(client, owner, handle), IG_GTCS_ERR_NOT_OWNED, 0, "double free rejected locally");
    checkBool(owner.releases == 2 && !owner.live(handle), "double free never reaches owner");

    const IGSurfaceU64 unpublished = allocateOne(client, owner);
    checkResult(release(client, owner, unpublished), IG_GTCS_OK, 0,
                "failed response delivery can immediately roll back its allocation");
    checkBool(igGtClientSurfacesCount(&client) == 0 && !owner.live(unpublished),
              "successful unpublished rollback leaves nothing for close");
    const IGSurfaceU64 deferred = allocateOne(client, owner);
    owner.ready = false;
    checkResult(release(client, owner, deferred), IG_GTCS_ERR_OWNER, OwnerNotReady,
                "unpublished rollback may be refused by owner");
    owner.ready = true;
    checkResult(close(client, owner), IG_GTCS_OK, 0, "close retries a refused unpublished rollback");
    checkBool(!owner.live(deferred) && igGtClientSurfacesCount(&client) == 0,
              "failed response delivery cannot orphan an untracked allocation");
}

static void testCloseErrorsAndAdmission()
{
    Owner owner;
    IGGtClientSurfaces client = {}, other = {};
    const IGSurfaceU64 first = allocateOne(client, owner);
    const IGSurfaceU64 middle = allocateOne(client, owner);
    const IGSurfaceU64 last = allocateOne(client, owner);
    const IGSurfaceU64 foreign = allocateOne(other, owner);
    owner.refused[0] = first; owner.releaseErrors[0] = OwnerNotReady;
    owner.refused[1] = last; owner.releaseErrors[1] = OwnerIOError;

    const auto result = igGtClientSurfacesClose(&client, [&](IGSurfaceU64 handle) {
        checkBool(!igGtClientSurfacesIsOpen(&client), "close stops admission before releasing anything");
        return owner.release(handle);
    });
    checkResult(result, IG_GTCS_ERR_OWNER, OwnerNotReady, "close preserves the first cleanup error");
    checkBool(owner.releases == 3 && owner.released[0] == first &&
              owner.released[1] == middle && owner.released[2] == last,
              "close attempts every own handle once despite an early error");
    checkBool(igGtClientSurfacesCount(&client) == 2 && !owner.live(middle) && owner.live(foreign),
              "successful cleanup is removed, failures and foreign allocation survive");
    const unsigned allocations = owner.allocations, releases = owner.releases;
    IGSurfaceU64 out = 0xfeedfaceull;
    checkResult(allocate(client, owner, &out), IG_GTCS_ERR_CLOSED, 0, "allocation after failed close rejected");
    checkResult(release(client, owner, first), IG_GTCS_ERR_CLOSED, 0, "external free after close rejected");
    checkResult(fill(client, owner, first), IG_GTCS_ERR_CLOSED, 0, "fill after close rejected");
    checkResult(copy(client, owner, first, last), IG_GTCS_ERR_CLOSED, 0, "copy after close rejected");
    checkBool(owner.allocations == allocations && owner.releases == releases &&
              owner.fills == 0 && owner.copies == 0 && out == 0xfeedfaceull,
              "closed admission never invokes owner or publishes output");

    checkResult(close(client, owner), IG_GTCS_ERR_OWNER, OwnerNotReady,
                "repeated close retries failures in a bounded pass");
    checkBool(owner.releases == 5 && owner.released[3] == first && owner.released[4] == last,
              "successful releases are never repeated");
    owner.releaseErrors[0] = 0;
    checkResult(close(client, owner), IG_GTCS_ERR_OWNER, OwnerIOError,
                "later close reports the remaining owner's error");
    checkBool(owner.releases == 7 && igGtClientSurfacesCount(&client) == 1 && !owner.live(first),
              "retry can make partial progress");
    owner.releaseErrors[1] = 0;
    checkResult(close(client, owner), IG_GTCS_OK, 0, "final-free pass retries the final handle");
    checkResult(close(client, owner), IG_GTCS_OK, 0, "close after final-free pass is idempotent");
    checkBool(owner.releases == 8 && owner.released[7] == last && owner.live(foreign) &&
              igGtClientSurfacesCount(&client) == 0 && !igGtClientSurfacesIsOpen(&client),
              "cleanup completion never reopens connection or releases foreign handles");
}

static void testBrokenAllocationContract()
{
    Owner owner;
    IGGtClientSurfaces client = {};
    IGSurfaceU64 out = 0xfeedfaceull;
    checkResult(igGtClientSurfacesAllocate(&client, &out, [](IGSurfaceU64 *) { return 0; }),
                IG_GTCS_ERR_HANDLE, 0, "owner success without a handle cannot be published");
    const IGSurfaceU64 live = allocateOne(client, owner);
    checkResult(igGtClientSurfacesAllocate(&client, &out, [&](IGSurfaceU64 *handle) {
        *handle = live;
        return 0;
    }), IG_GTCS_ERR_HANDLE, 0, "owner duplicate success cannot be published twice");
    checkBool(out == 0xfeedfaceull && igGtClientSurfacesCount(&client) == 1 && owner.live(live),
              "invalid success preserves output and original live ownership");
    checkResult(close(client, owner), IG_GTCS_OK, 0, "duplicate success leaves one cleanup obligation");
    checkBool(owner.releases == 1, "duplicate success never leads to duplicate free");
}

static void testConnectionTypes()
{
    checkBool(IGGT_CLIENT_TYPE_LEGACY == 0u, "existing connection type zero stays legacy");
    checkBool(IGGT_CLIENT_TYPE_SCOPED == 1u, "connection type one opts into scoped lifetime");
    checkBool(igGtClientSurfacesTypeSupported(0u) && igGtClientSurfacesTypeSupported(1u),
              "both documented connection types are supported");
    checkBool(!igGtClientSurfacesTypeSupported(2u) && !igGtClientSurfacesTypeSupported(~0u),
              "unknown types cannot silently select a lifetime policy");

    IGGtClientSurfaces client = {};
    checkBool(!client.legacy, "zero-initialized helper defaults to scoped lifetime");
    checkBool(igGtClientSurfacesInit(&client, IGGT_CLIENT_TYPE_LEGACY) &&
              client.legacy && igGtClientSurfacesIsOpen(&client),
              "explicit type zero selects open legacy mode");
    checkBool(igGtClientSurfacesInit(&client, IGGT_CLIENT_TYPE_SCOPED) &&
              !client.legacy && igGtClientSurfacesIsOpen(&client),
              "explicit type one selects open scoped mode");
    checkBool(!igGtClientSurfacesInit(&client, 2u) && !igGtClientSurfacesIsOpen(&client),
              "invalid type initialization leaves admission closed");
    Owner owner;
    IGSurfaceU64 out = 0xfeedfaceull;
    checkResult(allocate(client, owner, &out), IG_GTCS_ERR_CLOSED, 0,
                "invalid type cannot reach the allocator");
    checkBool(owner.allocations == 0 && out == 0xfeedfaceull,
              "invalid type has no owner or output effects");
    checkBool(!igGtClientSurfacesInit(nullptr, IGGT_CLIENT_TYPE_LEGACY),
              "null initialization is refused");
}

static void testLegacyAcrossConnections()
{
    Owner owner;
    IGGtClientSurfaces allocator = {};
    igGtClientSurfacesInit(&allocator, IGGT_CLIENT_TYPE_LEGACY);
    const IGSurfaceU64 source = allocateOne(allocator, owner);
    const IGSurfaceU64 destination = allocateOne(allocator, owner);
    checkBool(igGtClientSurfacesCount(&allocator) == 0,
              "published legacy handles create no connection cleanup obligations");
    owner.ready = false;
    checkResult(close(allocator, owner), IG_GTCS_OK, 0,
                "legacy close does not attempt owner cleanup even when owner is unavailable");
    checkResult(close(allocator, owner), IG_GTCS_OK, 0, "repeated legacy close remains harmless");
    checkBool(owner.releases == 0 && owner.live(source) && owner.live(destination),
              "legacy allocations survive close and final-free cleanup passes");

    IGSurfaceU64 out = 0xfeedfaceull;
    checkResult(allocate(allocator, owner, &out), IG_GTCS_ERR_CLOSED, 0,
                "legacy allocation is still refused after close");
    checkResult(fill(allocator, owner, source), IG_GTCS_ERR_CLOSED, 0,
                "legacy fill is still refused after close");
    checkResult(copy(allocator, owner, source, destination), IG_GTCS_ERR_CLOSED, 0,
                "legacy copy is still refused after close");
    checkResult(release(allocator, owner, source), IG_GTCS_ERR_CLOSED, 0,
                "legacy free is still refused after close");
    checkBool(owner.allocations == 2 && owner.fills == 0 && owner.copies == 0 &&
              owner.releases == 0 && out == 0xfeedfaceull,
              "closed legacy connection has no callbacks or output effects");

    // Model the existing command-line workflow: every command opens a fresh
    // type-zero connection, uses a previously printed handle, then closes.
    owner.ready = true;
    IGGtClientSurfaces filler = {}, copier = {}, firstFree = {}, secondFree = {};
    igGtClientSurfacesInit(&filler, IGGT_CLIENT_TYPE_LEGACY);
    checkResult(fill(filler, owner, source), IG_GTCS_OK, 0,
                "later legacy invocation fills an earlier invocation's allocation");
    checkResult(close(filler, owner), IG_GTCS_OK, 0, "legacy fill invocation closes");
    igGtClientSurfacesInit(&copier, IGGT_CLIENT_TYPE_LEGACY);
    checkResult(copy(copier, owner, source, destination), IG_GTCS_OK, 0,
                "later legacy invocation copies two globally live handles");
    checkResult(close(copier, owner), IG_GTCS_OK, 0, "legacy copy invocation closes");
    igGtClientSurfacesInit(&firstFree, IGGT_CLIENT_TYPE_LEGACY);
    checkResult(release(firstFree, owner, source), IG_GTCS_OK, 0,
                "later legacy invocation explicitly frees a global handle");
    checkResult(close(firstFree, owner), IG_GTCS_OK, 0, "legacy free invocation closes");
    igGtClientSurfacesInit(&secondFree, IGGT_CLIENT_TYPE_LEGACY);
    checkResult(release(secondFree, owner, source), IG_GTCS_ERR_OWNER, OwnerBadArgument,
                "legacy double free preserves the owner's stale-handle refusal");
    checkResult(release(secondFree, owner, destination), IG_GTCS_OK, 0,
                "independent legacy invocation frees the second global handle");
    checkResult(close(secondFree, owner), IG_GTCS_OK, 0, "last legacy invocation closes");
    checkBool(owner.fills == 1 && owner.copies == 1 && owner.releases == 3 &&
              !owner.live(source) && !owner.live(destination),
              "legacy workflow performs only the requested owner operations");
}

static void testLegacyAllocatorCapacity()
{
    Owner owner;
    IGGtClientSurfaces allocator = {}, releaser = {};
    igGtClientSurfacesInit(&allocator, IGGT_CLIENT_TYPE_LEGACY);
    igGtClientSurfacesInit(&releaser, IGGT_CLIENT_TYPE_LEGACY);
    IGSurfaceU64 out = 0xfeedfaceull;
    owner.allocationError = OwnerNoMemory;
    checkResult(allocate(allocator, owner, &out), IG_GTCS_ERR_OWNER, OwnerNoMemory,
                "legacy allocator failure is passed through");
    checkBool(out == 0xfeedfaceull && igGtClientSurfacesCount(&allocator) == 0,
              "failed legacy allocation publishes no handle");
    owner.allocationError = 0;

    IGSurfaceU64 handles[IG_GTH_MAX_SLOTS_16] = {};
    for (unsigned i = 0; i < IG_GTH_MAX_SLOTS_16; ++i)
        handles[i] = allocateOne(allocator, owner);
    checkResult(allocate(allocator, owner, &out), IG_GTCS_ERR_OWNER, OwnerNoMemory,
                "legacy capacity is enforced by the real arena, not local tracking");
    checkBool(owner.allocations == IG_GTH_MAX_SLOTS_16 + 2u && out == 0xfeedfaceull &&
              igGtClientSurfacesCount(&allocator) == 0,
              "legacy mode invokes owner without accumulating local slots");
    checkResult(close(allocator, owner), IG_GTCS_OK, 0, "full-table legacy allocator closes");
    checkBool(owner.releases == 0, "closing a full legacy connection releases no global handles");
    for (unsigned i = 0; i < IG_GTH_MAX_SLOTS_16; ++i)
        checkResult(release(releaser, owner, handles[i]), IG_GTCS_OK, 0,
                    "new legacy connection can release each earlier global allocation");
    const IGSurfaceU64 reused = allocateOne(releaser, owner);
    checkBool(reused != handles[0] && owner.live(reused),
              "legacy release preserves generation-tagged slot reuse");
    checkResult(close(releaser, owner), IG_GTCS_OK, 0, "legacy replacement allocation survives close");
    checkBool(owner.releases == IG_GTH_MAX_SLOTS_16 && owner.live(reused),
              "legacy close never adds an implicit free");
}

static void testScopedAndLegacyInteraction()
{
    Owner owner;
    IGGtClientSurfaces scoped = {}, legacy = {};
    igGtClientSurfacesInit(&scoped, IGGT_CLIENT_TYPE_SCOPED);
    igGtClientSurfacesInit(&legacy, IGGT_CLIENT_TYPE_LEGACY);
    const IGSurfaceU64 global = allocateOne(legacy, owner);
    const IGSurfaceU64 local = allocateOne(scoped, owner);
    const IGSurfaceU64 local2 = allocateOne(scoped, owner);
    checkResult(fill(scoped, owner, global), IG_GTCS_ERR_NOT_OWNED, 0,
                "explicit scoped mode refuses a legacy allocation");
    checkResult(release(scoped, owner, global), IG_GTCS_ERR_NOT_OWNED, 0,
                "explicit scoped mode cannot free a legacy allocation");
    checkResult(copy(scoped, owner, local, global), IG_GTCS_ERR_NOT_OWNED, 0,
                "explicit scoped mode rejects a foreign copy destination");
    checkResult(copy(scoped, owner, global, local), IG_GTCS_ERR_NOT_OWNED, 0,
                "explicit scoped mode rejects a foreign copy source");
    checkResult(fill(legacy, owner, local), IG_GTCS_OK, 0,
                "legacy global privilege includes scoped handles, not an isolation boundary");
    checkResult(copy(legacy, owner, local, global), IG_GTCS_OK, 0,
                "legacy global copy remains supported across allocation modes");
    checkResult(release(legacy, owner, local), IG_GTCS_OK, 0,
                "legacy global free can invalidate a scoped handle");
    const IGSurfaceU64 replacement = allocateOne(legacy, owner);
    checkBool(replacement != local &&
              (replacement & IG_GTH_HANDLE_SLOT_MASK_0xFF) == (local & IG_GTH_HANDLE_SLOT_MASK_0xFF),
              "legacy reallocation uses the same slot with a new generation");
    checkResult(close(scoped, owner), IG_GTCS_ERR_OWNER, OwnerBadArgument,
                "scoped cleanup reports legacy interference as an owner stale-handle refusal");
    checkBool(owner.live(replacement) && owner.live(global) && !owner.live(local2),
              "scoped cleanup continues and cannot free a globally reused generation");
    checkBool(igGtClientSurfacesCount(&scoped) == 1 && igGtClientSurfacesOwns(&scoped, local),
              "unconfirmed scoped cleanup retains only the original stale token");
    checkResult(close(legacy, owner), IG_GTCS_OK, 0, "legacy close preserves both global allocations");
    checkBool(owner.live(replacement) && owner.live(global),
              "mixed-mode closes preserve legacy lifetime semantics");
}

int main()
{
    testInitAndArguments();
    testCrossClientAndReuse();
    testAllocationFailureAndCapacity();
    testFailedFreeAndUnpublishedRollback();
    testCloseErrorsAndAdmission();
    testBrokenAllocationContract();
    testConnectionTypes();
    testLegacyAcrossConnections();
    testLegacyAllocatorCapacity();
    testScopedAndLegacyInteraction();
    std::printf("\n%d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
