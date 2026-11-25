// SPDX-License-Identifier: MIT
// Opt-in connection-local ownership of the persistent arena's opaque handles.
//
// The caller serializes ALL access to this state, including the owner callbacks.
// Callbacks return zero on success and otherwise an uninterpreted owner status;
// they must not reenter or modify this state. Only the owner may reclaim pages.
// Scoped release failures remain tracked for a later close/final-free retry.
// Legacy clients retain privileged global access and global handle lifetimes,
// including access to scoped allocations. Scoping is not isolation from them.
// There is no allocation, GPU access or locking here.
#ifndef IntelGtClientSurfaces_hpp
#define IntelGtClientSurfaces_hpp

#include "IntelGtSurfaceHandles.hpp"
#include "IntelGtBlitABI.h"

enum IGGtClientSurfaceVerdict {
    IG_GTCS_OK,
    IG_GTCS_ERR_ARGUMENT,
    IG_GTCS_ERR_CLOSED,
    IG_GTCS_ERR_NOT_OWNED,
    IG_GTCS_ERR_NO_SLOT,
    IG_GTCS_ERR_OWNER,
    IG_GTCS_ERR_HANDLE
};

struct IGGtClientSurfaceResult {
    IGGtClientSurfaceVerdict verdict;
    int ownerStatus;
};

struct IGGtClientSurfaces {
    // A connection can own the entire real table. This is not a smaller quota.
    IGSurfaceU64 handles[IG_GTH_MAX_SLOTS_16];
    bool closed;
    // Zero-initialized helper state defaults to scoped. The IOKit shell always
    // initializes this explicitly from the requested IOServiceOpen type.
    bool legacy;
};

static inline bool igGtClientSurfacesTypeSupported(IGSurfaceU32 type)
{
    return type == IGGT_CLIENT_TYPE_LEGACY || type == IGGT_CLIENT_TYPE_SCOPED;
}

static inline bool igGtClientSurfacesInit(
    IGGtClientSurfaces *client, IGSurfaceU32 type = IGGT_CLIENT_TYPE_SCOPED)
{
    if (!client) return false;
    IGGtClientSurfaces clean = {};
    clean.legacy = type == IGGT_CLIENT_TYPE_LEGACY;
    clean.closed = !igGtClientSurfacesTypeSupported(type);
    *client = clean;
    return !client->closed;
}

static inline bool igGtClientSurfacesIsOpen(const IGGtClientSurfaces *client)
{
    return client && !client->closed;
}

static inline IGSurfaceU32 igGtClientSurfaceSlot(
    const IGGtClientSurfaces *client, IGSurfaceU64 handle)
{
    if (client && handle) {
        for (IGSurfaceU32 i = 0u; i < IG_GTH_MAX_SLOTS_16; ++i)
            if (client->handles[i] == handle) return i;
    }
    return IG_GTH_MAX_SLOTS_16;
}

// Bookkeeping query, including handles whose close-time release failed.
// It does not authorize an operation on a closed connection.
static inline bool igGtClientSurfacesOwns(
    const IGGtClientSurfaces *client, IGSurfaceU64 handle)
{
    return igGtClientSurfaceSlot(client, handle) != IG_GTH_MAX_SLOTS_16;
}

static inline IGSurfaceU32 igGtClientSurfacesCount(const IGGtClientSurfaces *client)
{
    IGSurfaceU32 count = 0u;
    if (client) {
        for (IGSurfaceU32 i = 0u; i < IG_GTH_MAX_SLOTS_16; ++i)
            if (client->handles[i]) ++count;
    }
    return count;
}

static inline IGGtClientSurfaceResult igGtClientSurfaceOwnerResult(int status)
{
    return {status == 0 ? IG_GTCS_OK : IG_GTCS_ERR_OWNER, status};
}

template <typename Allocate>
static inline IGGtClientSurfaceResult igGtClientSurfacesAllocate(
    IGGtClientSurfaces *client, IGSurfaceU64 *outHandle, Allocate allocate)
{
    if (!client || !outHandle) return {IG_GTCS_ERR_ARGUMENT, 0};
    if (client->closed) return {IG_GTCS_ERR_CLOSED, 0};

    IGSurfaceU32 slot = 0u;
    if (!client->legacy) {
        while (slot < IG_GTH_MAX_SLOTS_16 && client->handles[slot]) ++slot;
        if (slot == IG_GTH_MAX_SLOTS_16) return {IG_GTCS_ERR_NO_SLOT, 0};
    }

    // Secure scoped bookkeeping capacity BEFORE allocating. With the caller's
    // lock held across the callback, tracking a successful allocation cannot
    // fail for lack of memory/space. Legacy allocations have global lifetime;
    // their capacity and validity are entirely the owner's responsibility.
    IGSurfaceU64 handle = 0ull;
    const IGGtClientSurfaceResult result = igGtClientSurfaceOwnerResult(allocate(&handle));
    if (result.verdict != IG_GTCS_OK) return result;
    // The real allocator returns a fresh nonzero handle on success. If that
    // contract breaks, never publish zero or free an already-owned duplicate.
    if (!handle || (!client->legacy && igGtClientSurfacesOwns(client, handle)))
        return {IG_GTCS_ERR_HANDLE, 0};
    if (!client->legacy) client->handles[slot] = handle;
    *outHandle = handle;
    return result;
}

template <typename Release>
static inline IGGtClientSurfaceResult igGtClientSurfacesFree(
    IGGtClientSurfaces *client, IGSurfaceU64 handle, Release release)
{
    if (!client || !handle) return {IG_GTCS_ERR_ARGUMENT, 0};
    if (client->closed) return {IG_GTCS_ERR_CLOSED, 0};
    if (client->legacy) return igGtClientSurfaceOwnerResult(release(handle));
    const IGSurfaceU32 slot = igGtClientSurfaceSlot(client, handle);
    if (slot == IG_GTH_MAX_SLOTS_16) return {IG_GTCS_ERR_NOT_OWNED, 0};
    const IGGtClientSurfaceResult result = igGtClientSurfaceOwnerResult(release(handle));
    if (result.verdict == IG_GTCS_OK) client->handles[slot] = 0ull;
    return result;
}

template <typename Fill>
static inline IGGtClientSurfaceResult igGtClientSurfacesFill(
    const IGGtClientSurfaces *client, IGSurfaceU64 handle, Fill fill)
{
    if (!client || !handle) return {IG_GTCS_ERR_ARGUMENT, 0};
    if (client->closed) return {IG_GTCS_ERR_CLOSED, 0};
    if (!client->legacy && !igGtClientSurfacesOwns(client, handle))
        return {IG_GTCS_ERR_NOT_OWNED, 0};
    return igGtClientSurfaceOwnerResult(fill());
}

template <typename Copy>
static inline IGGtClientSurfaceResult igGtClientSurfacesCopy(
    const IGGtClientSurfaces *client, IGSurfaceU64 source, IGSurfaceU64 destination,
    Copy copy)
{
    if (!client || !source || !destination) return {IG_GTCS_ERR_ARGUMENT, 0};
    if (client->closed) return {IG_GTCS_ERR_CLOSED, 0};
    if (!client->legacy && (!igGtClientSurfacesOwns(client, source) ||
        !igGtClientSurfacesOwns(client, destination))) return {IG_GTCS_ERR_NOT_OWNED, 0};
    // Geometry, overlap and engine readiness remain the owner's decisions.
    return igGtClientSurfaceOwnerResult(copy());
}

template <typename Release>
static inline IGGtClientSurfaceResult igGtClientSurfacesClose(
    IGGtClientSurfaces *client, Release release)
{
    if (!client) return {IG_GTCS_ERR_ARGUMENT, 0};
    client->closed = true; // Even failed cleanup permanently closes admission.
    if (client->legacy) return {IG_GTCS_OK, 0}; // Global allocations outlive this connection.
    IGGtClientSurfaceResult firstError = {IG_GTCS_OK, 0};
    // One bounded pass; continue past an error so independent handles can be
    // reclaimed. Repeated close/free visits only the remaining tracked entries;
    // a legacy global free may have made one stale, which the owner will reject.
    for (IGSurfaceU32 i = 0u; i < IG_GTH_MAX_SLOTS_16; ++i) {
        if (!client->handles[i]) continue;
        const IGGtClientSurfaceResult result =
            igGtClientSurfaceOwnerResult(release(client->handles[i]));
        if (result.verdict == IG_GTCS_OK) client->handles[i] = 0ull;
        else if (firstError.verdict == IG_GTCS_OK) firstError = result;
    }
    return firstError;
}

#endif // IntelGtClientSurfaces_hpp
