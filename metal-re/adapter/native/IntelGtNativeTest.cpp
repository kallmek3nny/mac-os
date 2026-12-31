// SPDX-License-Identifier: MIT
// Native Tiger Lake Metal service (child of IntelGtBringup).
// Implements Apple's IOAccelerator Device(5)/Shared(6)/Queue(8) protocol with
// zero-copy BootKC IOSurface support, GPU blits/clears, and in-kernel Gen11 ->
// Gen12p1 shader cache + root translator daemon (0x4947) for programmable
// Compute and 3D Render execution on physical Tiger Lake Stage 4 silicon.
#ifndef IGGT_NATIVE_HOST_TEST
#include "IntelGtBringup.hpp"
#include <IOKit/IOLib.h>
#include <IOKit/IOLocks.h>
#include <IOKit/IOWorkLoop.h>
#include <IOKit/IOTimerEventSource.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <kern/clock.h>
#include <kern/task.h>
#include <kern/task_ref.h>
#include <libkern/c++/OSBoolean.h>
#include <libkern/c++/OSDictionary.h>
#include <libkern/c++/OSNumber.h>
#include <libkern/c++/OSSerialize.h>
#include <pexpert/pexpert.h>
#include <sys/proc.h>

// Non-virtual external C++ symbols exported by com.apple.iokit.IOSurface in
// Tahoe 25G342 BootKernelExtensions.kc (verified via kc_symbols.py and machine-code inspection).
class IOSurface : public OSObject {
public:
    size_t getWidth() const;
    size_t getHeight() const;
    size_t getBytesPerRow() const;
    size_t getBytesPerElement() const;
    size_t getAllocSize() const;
    uint32_t getPlaneCount() const;
    size_t getPlaneWidth(uint32_t plane) const;
    size_t getPlaneHeight(uint32_t plane) const;
    size_t getPlaneBytesPerRow(uint32_t plane) const;
    size_t getPlaneBytesPerElement(uint32_t plane) const;
    size_t getPlaneBase(uint32_t plane) const;
    size_t getPlaneOffset(uint32_t plane) const;
    size_t getPlaneSize(uint32_t plane) const;
    IOMemoryDescriptor *getMemoryDescriptor() const;
};
class IOSurfaceRoot : public IOService {
public:
    static IOSurfaceRoot *root();
    IOSurface *lookupSurface(uint32_t surfaceID, task_t task);
};
#endif
#include "IntelGtExecution.hpp"
#include "IntelGtComputePlan.hpp"
#include "IntelGtRenderPlan.hpp"
#include "IntelGtTranslatorABI.h"
#if __has_include("IntelGtVerboseArt.hpp")
#include "IntelGtVerboseArt.hpp"
#endif

using namespace IntelGtConnection;

// Compute kernels write through these absolute VAs; if the arena layout moves without them, the GPU
// completes normally but its output lands outside the range executeCompute() reads back.
static_assert(U32(ComputePlan::ArenaDataVA)==IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET,
              "ComputePlan::ArenaDataVA must track IGGT_FULL_DATA_OFFSET");
static_assert(U32(ComputePlan::ArenaDataBytes)==IGGT_FULL_DATA_BYTES,
              "ComputePlan::ArenaDataBytes must track IGGT_FULL_DATA_BYTES");
static_assert(U32(ComputePlan::ArenaTextureBytes)==IGGT_FULL_LARGE_TEX_BYTES,"compute texture budget");

namespace {
struct Guard {
    IOLock *lock;
    explicit Guard(IOLock *l) : lock(l) { IOLockLock(l); }
    ~Guard() { IOLockUnlock(lock); }
};

struct ShaderCacheEntry {
    bool valid;
    bool isLarge;
    U64 hashLo, hashHi;
    U64 lastUsed;
    U32 stage, gen11Bytes, gen12Bytes, replyFlags;
    U32 poolOff;
};

struct ShaderCache {
    enum : U32 {
        Slots = 4096,
        HashBuckets = 8192,
        PoolBytes = 16u * 1024u * 1024u,
        LargeThreshold = 32768u,
        LargeSlots = 24u,
        LargeSlotBytes = IGGT_TRANS_MAX_SHADER_BYTES
    };
    U32 nextVictim;
    U32 poolCursor;
    U64 lruClock;
    U64 largeLastUsed[LargeSlots];
    short largeOwner[LargeSlots];
    short hashBuckets[HashBuckets];
    ShaderCacheEntry entries[Slots];
    unsigned char pool[PoolBytes];
    unsigned char largePool[LargeSlots * LargeSlotBytes];
};

static constexpr U32 IGGT_PATCH_VS_BASE = 0x7FB10000u; // Signaling NaN sentinel: VS buf VAs (slots 0..3)
static constexpr U32 IGGT_PATCH_PS_BASE = 0x7FA10000u; // Signaling NaN sentinel: PS buf VAs (slots 0..7)
static constexpr U32 IGGT_SCANOUT_CAPTURE_CLIENT_TYPE = 0x53434150u; // 'SCAP' admin-only BAR2 scanout capture
static constexpr U32 IGGT_SCANOUT_CAPTURE_BYTES = 2025u * Page;      // 1920 * 1080 * 4 = 8,294,400 bytes
struct ScanoutCaptureReply { U64 userAddress; U32 width, height, pitch, bytes; };
static_assert(sizeof(ScanoutCaptureReply) == 24u, "scanout capture reply layout");

inline void extractJobDynamicVas(const IgGtTranslateJob &job, U32 realVas[8], U32 &outBase, U32 &outCount) {
    for (U32 i = 0; i < 8u; ++i) realVas[i] = 0u;
    outBase = 0u;
    outCount = 0u;
    if (job.stage == IGGT_TRANS_STAGE_VS) {
        outBase = IGGT_PATCH_VS_BASE;
        outCount = 8u;
        realVas[0] = job.vsBufBaseVa;
        if (job.curbeDwords >= 16u) {
            for (U32 k = 0; k < 7u; ++k) realVas[1u + k] = job.curbe[k];
        } else if (job.curbeDwords >= 8u) {
            realVas[1] = job.curbe[0];
            realVas[2] = job.curbe[1];
            realVas[3] = job.curbe[2];
        }
    } else if (job.stage == IGGT_TRANS_STAGE_PS && !(job.reserved[0] & 16u)) {
        outBase = IGGT_PATCH_PS_BASE;
        outCount = 8u;
        if (job.curbeDwords >= 1u) realVas[0] = job.curbe[0];
        if (job.curbeDwords >= 2u) realVas[1] = job.curbe[1];
        if (job.curbeDwords >= 8u) {
            realVas[2] = job.curbe[2];
            realVas[3] = job.curbe[3];
        }
        if (job.curbeDwords >= 16u) {
            for (U32 k = 0; k < 4u; ++k) realVas[4u + k] = job.curbe[4u + k];
        }
    }
}

inline void applyJobSentinelVas(IgGtTranslateJob &job) {
    if (job.stage == IGGT_TRANS_STAGE_VS) {
        if (job.vsBufBaseVa) job.vsBufBaseVa = IGGT_PATCH_VS_BASE + 0u;
        if (job.curbeDwords >= 16u) {
            for (U32 k = 0; k < 7u; ++k)
                if (job.curbe[k]) job.curbe[k] = IGGT_PATCH_VS_BASE + 1u + k;
        } else if (job.curbeDwords >= 8u) {
            for (U32 k = 0; k < 3u; ++k)
                if (job.curbe[k]) job.curbe[k] = IGGT_PATCH_VS_BASE + 1u + k;
        }
    } else if (job.stage == IGGT_TRANS_STAGE_PS) {
        if (job.curbeDwords >= 1u && job.curbe[0]) job.curbe[0] = IGGT_PATCH_PS_BASE + 0u;
        if (job.curbeDwords >= 2u && job.curbe[1]) job.curbe[1] = IGGT_PATCH_PS_BASE + 1u;
        if (job.curbeDwords >= 8u) {
            if (job.curbe[2]) job.curbe[2] = IGGT_PATCH_PS_BASE + 2u;
            if (job.curbe[3]) job.curbe[3] = IGGT_PATCH_PS_BASE + 3u;
        }
        if (job.curbeDwords >= 16u) {
            for (U32 k = 0; k < 4u; ++k)
                if (job.curbe[4u + k]) job.curbe[4u + k] = IGGT_PATCH_PS_BASE + 4u + k;
        }
    }
}

inline U32 patchGen12SentinelVas(unsigned char *bin, U32 bytes, U32 patchBase, const U32 realVas[8], U32 patchCount) {
    if (!bin || !patchBase || !patchCount) return 0u;
    U32 patched = 0u;
    for (U32 off = 0u; off + 8u <= bytes; ) {
        const U32 dw0 = readWord(bin + off);
        if ((dw0 >> 29) & 1u) { off += 8u; continue; } // compacted 8B instruction
        if (off + 16u > bytes) break;
        if ((dw0 & 0x7Fu) == 0x61u) { // Gen12p1 mov
            const U32 dw3 = readWord(bin + off + 12u);
            if (dw3 >= patchBase && dw3 < patchBase + patchCount) {
                const U32 slot = dw3 - patchBase;
                if (realVas[slot]) {
                    __builtin_memcpy(bin + off + 12u, &realVas[slot], 4u);
                    ++patched;
                }
            }
        }
        off += 16u;
    }
    return patched;
}

// Fast 64-bit word-at-a-time 128-bit mixer (~10x faster than byte-by-byte FNV on 431 KiB uber-shaders).
inline void fnvMix(const void *data, size_t bytes, U64 &hLo, U64 &hHi) {
    const auto *p = static_cast<const unsigned char *>(data);
    size_t i = 0;
    for (; i + 8u <= bytes; i += 8u) {
        U64 w = 0;
        __builtin_memcpy(&w, p + i, 8u);
        hLo ^= w;
        hLo *= 0x9e3779b185ebca87ULL;
        hLo ^= hLo >> 33;
        hHi ^= w + 0x2545f4914f6cdd1dULL;
        hHi *= 0xc2b2ae3d27d4eb4fULL;
        hHi ^= hHi >> 29;
    }
    for (; i < bytes; ++i) {
        hLo ^= p[i];
        hLo *= 0x100000001b3ULL;
        hHi ^= U64(p[i]) + (i & 0xFFu);
        hHi *= 0x9e3779b97f4a7c15ULL;
        hHi ^= hHi >> 29;
    }
}

inline void hashTranslateJobExact(const IgGtTranslateJob &job, U64 &hLo, U64 &hHi) {
    hLo = 0xcbf29ce484222325ULL;
    hHi = 0x84222325cbf29ce4ULL;
    fnvMix(&job.stage, sizeof(job.stage), hLo, hHi);
    fnvMix(&job.gen11Bytes, sizeof(job.gen11Bytes), hLo, hHi);
    if (job.stage == IGGT_TRANS_STAGE_COMPUTE && job.reserved[1] != 0u) {
        // Wave 119: rawIndirect compute ignores curbe[], localR1/R2, groupCountY, threadsPerGroup!
        fnvMix(&job.simd16, sizeof(job.simd16), hLo, hHi);
        fnvMix(&job.reserved[1], sizeof(job.reserved[1]), hLo, hHi);
        if (job.gen11Bytes && job.gen11Bytes <= IGGT_TRANS_MAX_SHADER_BYTES)
            fnvMix(job.gen11, job.gen11Bytes, hLo, hHi);
        return;
    }
    fnvMix(&job.curbeDwords, sizeof(job.curbeDwords), hLo, hHi);
    fnvMix(&job.threadsPerGroup, sizeof(job.threadsPerGroup), hLo, hHi);
    fnvMix(&job.groupCountY, sizeof(job.groupCountY), hLo, hHi);
    fnvMix(&job.simd16, sizeof(job.simd16), hLo, hHi);
    fnvMix(job.localR1, sizeof(job.localR1), hLo, hHi);
    fnvMix(job.localR2, sizeof(job.localR2), hLo, hHi);
    if (job.curbeDwords && job.curbeDwords <= IGGT_TRANS_MAX_CURBE_DWORDS)
        fnvMix(job.curbe, job.curbeDwords * sizeof(U32), hLo, hHi);
    fnvMix(&job.constGrfs, sizeof(job.constGrfs), hLo, hHi);
    if (job.stage != IGGT_TRANS_STAGE_VS)
        fnvMix(&job.sbeAttrs, sizeof(job.sbeAttrs), hLo, hHi);
    fnvMix(&job.vsBufBaseVa, sizeof(job.vsBufBaseVa), hLo, hHi);
    fnvMix(&job.vsBufBti, sizeof(job.vsBufBti), hLo, hHi);
    fnvMix(&job.psTexBti, sizeof(job.psTexBti), hLo, hHi);
    U32 normRes[3] = {job.reserved[0], job.reserved[1], job.reserved[2]};
    // Strip safety-gate-only bits that never alter emitted Gen12p1 binary (allowA64 bit 1, psAllow16Samplers bit 5).
    if (job.stage == IGGT_TRANS_STAGE_VS) normRes[0] &= ~2u;
    else if (job.stage == IGGT_TRANS_STAGE_PS) normRes[0] &= ~(2u | 32u);
    fnvMix(normRes, sizeof(normRes), hLo, hHi);
    if (job.gen11Bytes && job.gen11Bytes <= IGGT_TRANS_MAX_SHADER_BYTES)
        fnvMix(job.gen11, job.gen11Bytes, hLo, hHi);
}

// VA-normalized cache hash for ShaderCache: replaces dynamic VS/PS buffer VAs with fixed sentinels
// and strips codegen-irrelevant fields so WindowServer / CoreImage / Liquid Glass hit ShaderCache in O(1)!
inline void hashTranslateJob(const IgGtTranslateJob &job, U64 &hLo, U64 &hHi) {
    hLo = 0xcbf29ce484222325ULL;
    hHi = 0x84222325cbf29ce4ULL;
    fnvMix(&job.stage, sizeof(job.stage), hLo, hHi);
    fnvMix(&job.gen11Bytes, sizeof(job.gen11Bytes), hLo, hHi);
    if (job.stage == IGGT_TRANS_STAGE_COMPUTE && job.reserved[1] != 0u) {
        // Wave 119: rawIndirect compute codegen depends ONLY on (stage, simd16, rawIndirect=1, gen11[]).
        fnvMix(&job.simd16, sizeof(job.simd16), hLo, hHi);
        fnvMix(&job.reserved[1], sizeof(job.reserved[1]), hLo, hHi);
        if (job.gen11Bytes && job.gen11Bytes <= IGGT_TRANS_MAX_SHADER_BYTES)
            fnvMix(job.gen11, job.gen11Bytes, hLo, hHi);
        return;
    }
    const bool psIdentity = (job.stage == IGGT_TRANS_STAGE_PS && (job.reserved[0] & 64u) != 0u);
    if (!psIdentity) {
        fnvMix(&job.curbeDwords, sizeof(job.curbeDwords), hLo, hHi);
        if (job.stage == IGGT_TRANS_STAGE_COMPUTE) {
            fnvMix(&job.threadsPerGroup, sizeof(job.threadsPerGroup), hLo, hHi);
            fnvMix(&job.groupCountY, sizeof(job.groupCountY), hLo, hHi);
            fnvMix(&job.simd16, sizeof(job.simd16), hLo, hHi);
            fnvMix(job.localR1, sizeof(job.localR1), hLo, hHi);
            fnvMix(job.localR2, sizeof(job.localR2), hLo, hHi);
        }
        if (job.curbeDwords && job.curbeDwords <= IGGT_TRANS_MAX_CURBE_DWORDS) {
            U32 normCurbe[IGGT_TRANS_MAX_CURBE_DWORDS];
            for (U32 i = 0; i < job.curbeDwords; ++i) normCurbe[i] = job.curbe[i];
            if (job.stage == IGGT_TRANS_STAGE_VS && job.curbeDwords >= 16u) {
                for (U32 k = 0; k < 7u; ++k)
                    if (normCurbe[k]) normCurbe[k] = IGGT_PATCH_VS_BASE + 1u + k;
            } else if (job.stage == IGGT_TRANS_STAGE_VS && job.curbeDwords >= 8u) {
                for (U32 k = 0; k < 3u; ++k)
                    if (normCurbe[k]) normCurbe[k] = IGGT_PATCH_VS_BASE + 1u + k;
            } else if (job.stage == IGGT_TRANS_STAGE_PS) {
                if (job.curbeDwords >= 1u && normCurbe[0]) normCurbe[0] = IGGT_PATCH_PS_BASE + 0u;
                if (job.curbeDwords >= 2u && normCurbe[1]) normCurbe[1] = IGGT_PATCH_PS_BASE + 1u;
                if (job.curbeDwords >= 8u) {
                    if (normCurbe[2]) normCurbe[2] = IGGT_PATCH_PS_BASE + 2u;
                    if (normCurbe[3]) normCurbe[3] = IGGT_PATCH_PS_BASE + 3u;
                }
                if (job.curbeDwords >= 16u) {
                    for (U32 k = 0; k < 4u; ++k)
                        if (normCurbe[4u + k]) normCurbe[4u + k] = IGGT_PATCH_PS_BASE + 4u + k;
                }
            }
            fnvMix(normCurbe, job.curbeDwords * sizeof(U32), hLo, hHi);
        }
    }
    // For !isHwVertexFetch VS, constGrfs=1..8 emits identical code; VS never reads sbeAttrs.
    const U32 normConstGrfs = (job.stage == IGGT_TRANS_STAGE_VS && !(job.reserved[0] & 1u) && job.constGrfs >= 1u && job.constGrfs <= 8u)
        ? 1u : job.constGrfs;
    fnvMix(&normConstGrfs, sizeof(normConstGrfs), hLo, hHi);
    if (job.stage == IGGT_TRANS_STAGE_PS) {
        const U32 attrStart = job.reserved[2] & 0xFFFFu;
        const U32 baseGrf = (job.reserved[0] & 4u) ? 7u : 4u;
        // When attrStart == 0 or attrStart == baseGrf, no PS prologue is emitted (sbeAttrs has 0 codegen effect).
        const U32 normSbe = (attrStart == 0u || attrStart == baseGrf) ? 0u : job.sbeAttrs;
        fnvMix(&normSbe, sizeof(normSbe), hLo, hHi);
    }
    const U32 normVsBase = (job.stage == IGGT_TRANS_STAGE_VS && job.vsBufBaseVa)
        ? (IGGT_PATCH_VS_BASE + 0u) : job.vsBufBaseVa;
    fnvMix(&normVsBase, sizeof(normVsBase), hLo, hHi);
    fnvMix(&job.vsBufBti, sizeof(job.vsBufBti), hLo, hHi);
    if (!psIdentity)
        fnvMix(&job.psTexBti, sizeof(job.psTexBti), hLo, hHi);
    U32 normRes[3] = {job.reserved[0], job.reserved[1], job.reserved[2]};
    if (job.stage == IGGT_TRANS_STAGE_VS) normRes[0] &= ~2u;
    else if (job.stage == IGGT_TRANS_STAGE_PS) normRes[0] &= ~(2u | 32u);
    fnvMix(normRes, sizeof(normRes), hLo, hHi);
    if (job.gen11Bytes && job.gen11Bytes <= IGGT_TRANS_MAX_SHADER_BYTES)
        fnvMix(job.gen11, job.gen11Bytes, hLo, hHi);
}

// Render and display have independent locks, but may access the same
// IOSurface descriptor. IOMemoryDescriptor::prepare is not thread safe.
// This lock covers CPU transfers only, never translation or a GPU wait.
struct SurfaceAccess {
    IOLock *lock=nullptr;
    IOMemoryDescriptor *wired[RenderPlan::MaxResident]={};
    bool contains(IOMemoryDescriptor *md) const {
        for (auto *p:wired) if (p==md) return true;
        return false;
    }
};

struct SurfaceTransfer {
    SurfaceAccess *access;
    IOMemoryDescriptor *temporary=nullptr;
    explicit SurfaceTransfer(SurfaceAccess *a) : access(a) {
        if (access) IOLockLock(access->lock);
    }
    SurfaceTransfer(const SurfaceTransfer &)=delete;
    SurfaceTransfer &operator=(const SurfaceTransfer &)=delete;
    bool begin(IOMemoryDescriptor *md,IOOptionBits dir) {
        if (access && access->contains(md)) return true;
        if (md->prepare(dir)!=kIOReturnSuccess) return false;
        temporary=md;
        direction=dir;
        return true;
    }
    ~SurfaceTransfer() {
        if (temporary) temporary->complete(direction);
        if (access) IOLockUnlock(access->lock);
    }
    IOOptionBits direction=0;
};

// Shared clients create and destroy large numbers of equally sized ordinary
// resources. Keep only the backing object after a successful user unmap.
// No mapping, external descriptor or buffer crosses a connection boundary.
struct BackingStats {
    U64 cached=0, created=0, reused=0, reusedBytes=0, unmapErrors=0, allocationTicks=0;
    U64 prepared=0, completed=0, prepareErrors=0, completeErrors=0;
};

struct BackingCache {
    enum : U32 { Slots=24, Limit=16u*1024u*1024u, GlobalLimit=64u*1024u*1024u };
    struct Entry { IOBufferMemoryDescriptor *buffer; U32 bytes; } entries[Slots]={};
    U32 count=0, bytes=0;
    BackingStats *stats=nullptr;

    IOBufferMemoryDescriptor *pop(U32 i) {
        const Entry e=entries[i];
        entries[i]=entries[--count];
        entries[count]={};
        bytes-=e.bytes; stats->cached-=e.bytes;
        return e.buffer;
    }
    void clear() { while (count) pop(count-1u)->release(); }
    void put(IOBufferMemoryDescriptor *buffer,U64 length) {
        if (!stats || !length || length>Limit-bytes || count>=Slots || stats->cached>GlobalLimit-length ||
            buffer->getLength()!=length) { buffer->release(); return; }
        entries[count++]={buffer,U32(length)};
        bytes+=U32(length); stats->cached+=length;
    }
    IOBufferMemoryDescriptor *take(U32 length) {
        for (U32 i=count;i>0u;--i) if (entries[i-1u].bytes==length) {
            ++stats->reused; stats->reusedBytes+=length;
            return pop(i-1u);
        }
        return nullptr;
    }
};

struct Mapping {
    Region region;
    IOBufferMemoryDescriptor *buffer;
    IOMemoryMap *mapping;
    IOSurface *surface;
    IOMemoryDescriptor *surfaceDesc;
    IOOptionBits surfaceDir;
    bool surfacePrepared;
    bool ownsDesc;
    bool isReadOnly;
    IOMemoryMap *surfaceUserMap;
    U64 surfacePlaneOffset;
    U32 surfacePlaneSize;
    SurfaceAccess *access;

    static bool mdIsPurged(IOMemoryDescriptor *md) {
        if (!md) return true;
        IOOptionBits oldState=0;
        return md->setPurgeable(kIOMemoryPurgeableKeepCurrent,&oldState)==kIOReturnSuccess &&
               oldState==kIOMemoryPurgeableEmpty;
    }

    BackingCache *recycle;
    BackingStats *preparedBacking;
    void close() {
        const U64 length=region.bytes;
        region={};
        if (surfaceUserMap) {
            // Never call unmap() on an IOSurface IOMemoryMap: release() drops our retain cleanly
            // without tearing down IOSurface's own user mapping (and openSurface also passes kIOMapUnique).
            surfaceUserMap->release();
            surfaceUserMap=nullptr;
        }
        if (surfacePrepared && surfaceDesc) {
            surfaceDesc->complete(surfaceDir ? surfaceDir : IOOptionBits(kIODirectionInOut));
            surfacePrepared=false;
        }
        if (ownsDesc && surfaceDesc) {
            surfaceDesc->release();
            ownsDesc=false;
        }
        surfaceDesc=nullptr;
        surfaceDir=0;
        isReadOnly=false;
        surfacePlaneOffset=0;
        surfacePlaneSize=0;
        access=nullptr;
        OSSafeReleaseNULL(surface);
        bool unmapped=false;
        if (mapping) {
            unmapped=mapping->unmap()==kIOReturnSuccess;
            mapping->release();
            mapping=nullptr;
            if (!unmapped && preparedBacking) ++preparedBacking->unmapErrors;
        }
        // Drop the client mapping before unwiring. Cached descriptors have
        // no active preparation and no user mapping. Failed opens also come
        // through here, including failures before a mapping was created.
        if (preparedBacking) {
            auto *stats=preparedBacking;
            preparedBacking=nullptr;
            if (buffer->complete(kIODirectionInOut)!=kIOReturnSuccess) {
                ++stats->completeErrors;
            } else {
                ++stats->completed;
                if (unmapped && recycle && recycle->stats==stats) {
                    recycle->put(buffer,length);
                    buffer=nullptr;
                }
            }
        }
        recycle=nullptr;
        OSSafeReleaseNULL(buffer);
    }
    bool open(task_t task, U32 length, bool readOnly=false,BackingCache *cache=nullptr) {
        if (!task || !length || (length&(Page-1)) || buffer || mapping || surface ||
            preparedBacking || (cache && !cache->stats)) return false;
        // Only ordinary Metal resources use the persistent VM object path.
        // XNU allocates a nonpageable shared descriptor via IOMallocAligned.
        // Keep lists, notifications and the actual GPU arena unchanged.
        const IOOptionBits options=kIODirectionInOut|kIOMemoryKernelUserShared|
            (cache ? IOOptionBits(kIOMemoryPageable) : 0u);
        if (cache) buffer=cache->take(length);
        if (!buffer) {
            buffer=IOBufferMemoryDescriptor::inTaskWithOptions(kernel_task,options,length,Page);
            if (!buffer && cache && cache->count) {
                cache->clear();
                buffer=IOBufferMemoryDescriptor::inTaskWithOptions(kernel_task,options,length,Page);
            }
            if (buffer && cache) ++cache->stats->created;
        }
        if (!buffer) return false;
        if (cache) {
            if (buffer->prepare(kIODirectionInOut)!=kIOReturnSuccess) {
                ++cache->stats->prepareErrors;
                close();
                return false;
            }
            preparedBacking=cache->stats;
            ++preparedBacking->prepared;
        }
        auto *base=static_cast<unsigned char *>(buffer->getBytesNoCopy());
        if (base && buffer->getLength()==length) {
            bzero(base,length);
            IOOptionBits mapOptions=kIOMapAnywhere;
            if (readOnly) mapOptions|=kIOMapReadOnly;
            mapping=buffer->createMappingInTask(task,0,mapOptions,0,length);
            if (mapping && mapping->getAddressTask()==task && mapping->getLength()==length &&
                mapping->getAddress() && !(mapping->getAddress()&(Page-1))) {
                region={base,mapping->getAddress(),length};
                return true;
            }
        }
        close();
        return false;
    }
    bool openSurface(task_t task, const SurfaceRequest &req, unsigned char *&dataPtr,
                     U64 &dataUser, U32 &actualBytes, U32 *outDiag=nullptr) {
        dataPtr=nullptr;
        if (outDiag) *outDiag=0u;
        if (!task || buffer || mapping || surface) { if (outDiag) *outDiag=1u; return false; }
        auto *root=IOSurfaceRoot::root();
        if (!root) { if (outDiag) *outDiag=2u; return false; }
        surface=root->lookupSurface(req.surfaceID,task);
        if (!surface) { if (outDiag) *outDiag=3u; return false; }
        const auto alloc=surface->getAllocSize();
        const auto planes=surface->getPlaneCount();
        const bool multiPlane=(planes>1u);
        if ((multiPlane && req.planeIndex>=planes) || (!multiPlane && req.planeIndex!=0u)) {
            if (outDiag) *outDiag=4u | ((planes & 0xFFu) << 8) | ((req.planeIndex & 0xFu) << 28);
            close();
            return false;
        }
        const auto w=multiPlane ? surface->getPlaneWidth(req.planeIndex) : surface->getWidth();
        const auto h=multiPlane ? surface->getPlaneHeight(req.planeIndex) : surface->getHeight();
        const auto pitch=multiPlane ? surface->getPlaneBytesPerRow(req.planeIndex) : surface->getBytesPerRow();
        const auto bpp=multiPlane ? surface->getPlaneBytesPerElement(req.planeIndex) : surface->getBytesPerElement();
        // Multi-plane IOSurface: getPlaneOffset(p) is plane p's byte offset within md (or getPlaneBase(p)-getPlaneBase(0)
        // when getPlaneOffset(p)==0 for p>0, e.g. Apple VideoToolbox P010 surfaces where plane 1 sets base=+17MB and offset=0!).
        const U64 pOffRaw=multiPlane ? U64(surface->getPlaneOffset(req.planeIndex)) : 0ull;
        const U64 pBase0 =multiPlane ? U64(surface->getPlaneBase(0u)) : 0ull;
        const U64 pBaseI =multiPlane ? U64(surface->getPlaneBase(req.planeIndex)) : 0ull;
        const U64 pBaseDelta=(multiPlane && pBaseI>=pBase0) ? (pBaseI-pBase0) : 0ull;
        // Apple VideoToolbox multi-plane IOSurfaces (e.g. 4K P010 with ExtendedPixelsOnLeft/Top=71)
        // set IOSurfacePlaneOffset to the absolute byte offset of active pixel (0,0) from md offset 0
        // (e.g. 0x8abc0 for plane 0, 0x11d4880 for plane 1), while IOSurfacePlaneBase points to the
        // start of the zero-padded extended region! Always prefer pOffRaw when non-zero; fall back
        // to pBaseI (<alloc) or pBaseDelta only when pOffRaw==0.
        const U64 planeOff=multiPlane
            ? ((pOffRaw!=0ull) ? pOffRaw : ((pBaseI<alloc) ? pBaseI : pBaseDelta))
            : U64(surface->getPlaneOffset(0u));
        const U64 planeSz=multiPlane ? U64(surface->getPlaneSize(req.planeIndex)) : U64(alloc);
        const U64 effectiveSpan=(planeSz>=req.allocBytes && planeOff<=alloc && planeSz<=alloc-planeOff)
            ? planeSz : U64(req.allocBytes);
        auto *md=surface->getMemoryDescriptor();
        const U64 mdLen=md ? U64(md->getLength()) : 0ull;
        const bool dimsCastOk=(req.width && req.height && req.height<=h && pitch==req.pitch && req.bpp &&
                               ((req.bpp==bpp && req.width<=w) || (U64(req.width)*req.bpp<=U64(w)*bpp)));
        if (dimsCastOk &&
            planeOff<=alloc && effectiveSpan<=alloc-planeOff &&
            alloc<=PoolBytes && md && mdLen>=alloc) {
            isReadOnly=false;
            surfaceUserMap=md->createMappingInTask(task,0,kIOMapAnywhere|kIOMapUnique,0,alloc);
            if (!surfaceUserMap) {
                surfaceUserMap=md->createMappingInTask(task,0,kIOMapAnywhere|kIOMapUnique|kIOMapReadOnly,0,alloc);
                isReadOnly=true;
            }
            if (surfaceUserMap && surfaceUserMap->getAddressTask()==task &&
                surfaceUserMap->getLength()==alloc && surfaceUserMap->getAddress() &&
                !(surfaceUserMap->getAddress()&(Page-1))) {
                buffer=IOBufferMemoryDescriptor::inTaskWithOptions(kernel_task,kIODirectionInOut|kIOMemoryKernelUserShared,
                                                                  Page,Page);
                auto *meta=buffer ? static_cast<unsigned char *>(buffer->getBytesNoCopy()) : nullptr;
                if (meta && buffer->getLength()==Page) {
                    bzero(meta,Page);
                    mapping=buffer->createMappingInTask(task,0,kIOMapAnywhere,0,Page);
                    if (mapping && mapping->getAddressTask()==task && mapping->getLength()==Page &&
                        mapping->getAddress() && !(mapping->getAddress()&(Page-1))) {
                        region={meta,mapping->getAddress(),Page};
                        dataPtr=nullptr;
                        dataUser=surfaceUserMap->getAddress()+planeOff;
                        surfacePlaneOffset=planeOff;
                        surfacePlaneSize=U32(effectiveSpan);
                        actualBytes=U32(effectiveSpan);
                        return true;
                    }
                }
            }
            if (outDiag) *outDiag=5u;
        } else if (outDiag) {
            const U32 bits=((w==req.width)?1u:0u) | ((h==req.height)?2u:0u) | ((pitch==req.pitch)?4u:0u) |
                           ((bpp==req.bpp)?8u:0u) | ((planeOff<=alloc)?16u:0u) | ((effectiveSpan<=alloc-planeOff)?32u:0u) |
                           ((md && mdLen>=alloc)?64u:0u);
            *outDiag=4u | ((planes & 0xFFu) << 8) | (bits << 16);
        }
        close();
        return false;
    }
    bool openUserPtr(task_t task, const UserPtrRequest &req, unsigned char *&dataPtr, U32 *outDiag=nullptr) {
        dataPtr=nullptr;
        if (outDiag) *outDiag=0u;
        if (!task || !req.userAddress || !req.allocBytes || buffer || mapping || surface || surfaceDesc) {
            if (outDiag) *outDiag=0x20000001u;
            return false;
        }
        IOOptionBits dir=req.isBuffer ? kIODirectionInOut : kIODirectionOut;
        auto *md=IOMemoryDescriptor::withAddressRange(req.userAddress,req.allocBytes,dir,task);
        if (!md) {
            if (outDiag) *outDiag=0x20000002u;
            return false;
        }
        IOReturn pkr=md->prepare(dir);
        if (pkr!=kIOReturnSuccess) {
            md->release();
            if (!req.isBuffer) {
                if (outDiag) *outDiag=0x20000003u | ((U32(pkr) & 0xFFFFu) << 8);
                return false;
            }
            dir=kIODirectionOut;
            md=IOMemoryDescriptor::withAddressRange(req.userAddress,req.allocBytes,dir,task);
            if (!md) {
                if (outDiag) *outDiag=0x20000004u;
                return false;
            }
            pkr=md->prepare(dir);
            if (pkr!=kIOReturnSuccess) {
                md->release();
                if (outDiag) *outDiag=0x20000005u | ((U32(pkr) & 0xFFFFu) << 8);
                return false;
            }
        }
        surfaceDesc=md;
        surfaceDir=dir;
        ownsDesc=true;
        surfacePrepared=true;
        isReadOnly=(dir==kIODirectionOut);
        buffer=IOBufferMemoryDescriptor::inTaskWithOptions(kernel_task,kIODirectionInOut|kIOMemoryKernelUserShared,
                                                          Page,Page);
        auto *meta=buffer ? static_cast<unsigned char *>(buffer->getBytesNoCopy()) : nullptr;
        if (meta && buffer->getLength()==Page) {
            bzero(meta,Page);
            mapping=buffer->createMappingInTask(task,0,kIOMapAnywhere,0,Page);
            if (mapping && mapping->getAddressTask()==task && mapping->getLength()==Page &&
                mapping->getAddress() && !(mapping->getAddress()&(Page-1))) {
                region={meta,mapping->getAddress(),Page};
                dataPtr=nullptr;
                return true;
            }
        }
        if (outDiag) *outDiag=0x20000006u;
        close();
        return false;
    }
    bool readExternalRows(U64 baseOff, U32 srcPitch, unsigned char *dst, U32 dstPitch,
                          U32 rowBytes, U32 rows) const {
        if (!rows || !rowBytes) return true;
        if (!dst || srcPitch<rowBytes || dstPitch<rowBytes) return false;
        const U64 needed=U64(rows-1u)*srcPitch+rowBytes;
        IOMemoryDescriptor *md=nullptr;
        SurfaceTransfer transfer(access);
        U64 physOff=baseOff;
        if (surface) {
            md=surface->getMemoryDescriptor();
            if (surfacePlaneSize && (baseOff>surfacePlaneSize || needed>surfacePlaneSize-baseOff)) return false;
            physOff=surfacePlaneOffset+baseOff;
            if (!md || physOff>md->getLength() || needed>md->getLength()-physOff || mdIsPurged(md)) return false;
            if (!transfer.begin(md,kIODirectionOut)) return false;
        } else if (surfaceDesc && surfacePrepared) {
            md=surfaceDesc;
            if (baseOff>md->getLength() || needed>md->getLength()-baseOff || mdIsPurged(md)) return false;
        } else {
            return false;
        }
        bool ok=true;
        if (rows==1u || (srcPitch==rowBytes && dstPitch==rowBytes)) {
            const U64 total=U64(rowBytes)*rows;
            ok=(md->readBytes(physOff,dst,total)==total);
        } else {
#ifndef IGGT_NATIVE_HOST_TEST
            // Wave 119: Single kernel map instead of 1080x per-row md->readBytes() VM walks!
            IOMemoryMap *kmap=(rows>=8u) ? md->createMappingInTask(kernel_task,0,kIOMapAnywhere|kIOMapReadOnly,physOff,needed) : nullptr;
            if (kmap && kmap->getVirtualAddress() && kmap->getLength()>=needed) {
                const auto *srcBase=reinterpret_cast<const unsigned char *>(kmap->getVirtualAddress());
                for (U32 y=0;y<rows;++y)
                    bcopy(srcBase+U64(y)*srcPitch,dst+U64(y)*dstPitch,rowBytes);
                kmap->release();
            } else {
                if (kmap) kmap->release();
                for (U32 y=0;y<rows;++y) {
                    if (md->readBytes(physOff+U64(y)*srcPitch,dst+U64(y)*dstPitch,rowBytes)!=rowBytes) {
                        ok=false;
                        break;
                    }
                }
            }
#else
            for (U32 y=0;y<rows;++y) {
                if (md->readBytes(physOff+U64(y)*srcPitch,dst+U64(y)*dstPitch,rowBytes)!=rowBytes) {
                    ok=false;
                    break;
                }
            }
#endif
        }
        return ok;
    }
    // Both plane offsets refer to the same IOSurface descriptor. Check
    // both views before the first read, then hold one preparation across
    // the two copies. No padding beyond either plane's last pixel is read.
    bool readPlanePair(U64 off,U32 bytes,unsigned char *dst,const Mapping &other,
                       U64 off2,U32 bytes2,unsigned char *dst2) const {
        if (!surface || surface!=other.surface || !access || access!=other.access ||
            !dst || !dst2 || !bytes || !bytes2 || off>surfacePlaneSize || bytes>surfacePlaneSize-off ||
            off2>other.surfacePlaneSize || bytes2>other.surfacePlaneSize-off2) return false;
        SurfaceTransfer transfer(access);
        auto *md=surface->getMemoryDescriptor();
        if (!md || mdIsPurged(md)) return false;
        const U64 len=md->getLength();
        if (surfacePlaneOffset>len || surfacePlaneSize>len-surfacePlaneOffset ||
            other.surfacePlaneOffset>len || other.surfacePlaneSize>len-other.surfacePlaneOffset) return false;
        const U64 a=surfacePlaneOffset+off,b=other.surfacePlaneOffset+off2;
        if (!(a+bytes<=b || b+bytes2<=a) || !transfer.begin(md,kIODirectionOut)) return false;
        return md->readBytes(a,dst,bytes)==bytes && md->readBytes(b,dst2,bytes2)==bytes2;
    }
    bool writeExternalRows(U64 baseOff, U32 dstPitch, const unsigned char *src, U32 srcPitch,
                           U32 rowBytes, U32 rows) const {
        if (isReadOnly) return false;
        if (!rows || !rowBytes) return true;
        if (!src || srcPitch<rowBytes || dstPitch<rowBytes) return false;
        const U64 needed=U64(rows-1u)*dstPitch+rowBytes;
        IOMemoryDescriptor *md=nullptr;
        SurfaceTransfer transfer(access);
        U64 physOff=baseOff;
        if (surface) {
            md=surface->getMemoryDescriptor();
            if (surfacePlaneSize && (baseOff>surfacePlaneSize || needed>surfacePlaneSize-baseOff)) return false;
            physOff=surfacePlaneOffset+baseOff;
            if (!md || physOff>md->getLength() || needed>md->getLength()-physOff || mdIsPurged(md)) return false;
            if (!transfer.begin(md,kIODirectionInOut)) return false;
        } else if (surfaceDesc && surfacePrepared) {
            md=surfaceDesc;
            if (baseOff>md->getLength() || needed>md->getLength()-baseOff || mdIsPurged(md)) return false;
        } else {
            return false;
        }
        bool ok=true;
        if (rows==1u || (srcPitch==rowBytes && dstPitch==rowBytes)) {
            const U64 total=U64(rowBytes)*rows;
            ok=(md->writeBytes(physOff,src,total)==total);
        } else {
#ifndef IGGT_NATIVE_HOST_TEST
            // Wave 119: Single kernel map instead of 1080x per-row md->writeBytes() VM walks!
            IOMemoryMap *kmap=(rows>=8u) ? md->createMappingInTask(kernel_task,0,kIOMapAnywhere,physOff,needed) : nullptr;
            if (kmap && kmap->getVirtualAddress() && kmap->getLength()>=needed) {
                auto *dstBase=reinterpret_cast<unsigned char *>(kmap->getVirtualAddress());
                for (U32 y=0;y<rows;++y)
                    bcopy(src+U64(y)*srcPitch,dstBase+U64(y)*dstPitch,rowBytes);
                kmap->release();
            } else {
                if (kmap) kmap->release();
                for (U32 y=0;y<rows;++y) {
                    if (md->writeBytes(physOff+U64(y)*dstPitch,src+U64(y)*srcPitch,rowBytes)!=rowBytes) {
                        ok=false;
                        break;
                    }
                }
            }
#else
            for (U32 y=0;y<rows;++y) {
                if (md->writeBytes(physOff+U64(y)*dstPitch,src+U64(y)*srcPitch,rowBytes)!=rowBytes) {
                    ok=false;
                    break;
                }
            }
#endif
        }
        return ok;
    }
    bool readExternalDownsampled(U64 baseOff, U32 srcPitch, U32 srcW, U32 srcH, U32 ds, U32 tbpp,
                                 unsigned char *dst, U32 dstPitch, U32 dstW, U32 dstH,
                                 unsigned char *rowScratch) const {
        if (!dst || !rowScratch || !ds || !tbpp || !srcW || !srcH || !dstW || !dstH) return false;
        const U32 srcRowBytes=srcW*tbpp;
        const U64 needed=U64(srcH-1u)*srcPitch+srcRowBytes;
        IOMemoryDescriptor *md=nullptr;
        SurfaceTransfer transfer(access);
        U64 physOff=baseOff;
        if (surface) {
            md=surface->getMemoryDescriptor();
            if (surfacePlaneSize && (baseOff>surfacePlaneSize || needed>surfacePlaneSize-baseOff)) return false;
            physOff=surfacePlaneOffset+baseOff;
            if (!md || physOff>md->getLength() || needed>md->getLength()-physOff || mdIsPurged(md)) return false;
            if (!transfer.begin(md,kIODirectionOut)) return false;
        } else if (surfaceDesc && surfacePrepared) {
            md=surfaceDesc;
            if (baseOff>md->getLength() || needed>md->getLength()-baseOff || mdIsPurged(md)) return false;
        } else {
            return false;
        }
        bool ok=true;
#ifndef IGGT_NATIVE_HOST_TEST
        IOMemoryMap *kmap=(dstH>=8u) ? md->createMappingInTask(kernel_task,0,kIOMapAnywhere|kIOMapReadOnly,physOff,needed) : nullptr;
        const unsigned char *mappedBase=(kmap && kmap->getVirtualAddress() && kmap->getLength()>=needed)
            ? reinterpret_cast<const unsigned char *>(kmap->getVirtualAddress()) : nullptr;
        if (kmap && !mappedBase) { kmap->release(); kmap=nullptr; }
#else
        const unsigned char *mappedBase=nullptr;
#endif
        for (U32 ty=0;ty<dstH;++ty) {
            const U32 sy=(ty*ds<srcH) ? (ty*ds) : (srcH-1u);
            const unsigned char *srcRow=nullptr;
            if (mappedBase) {
                srcRow=mappedBase+U64(sy)*srcPitch;
            } else {
                if (md->readBytes(physOff+U64(sy)*srcPitch,rowScratch,srcRowBytes)!=srcRowBytes) {
                    ok=false;
                    break;
                }
                srcRow=rowScratch;
            }
            unsigned char *dstRow=dst+U64(ty)*dstPitch;
            if (tbpp==4u) {
                const auto *s32=reinterpret_cast<const U32 *>(srcRow);
                auto *d32=reinterpret_cast<U32 *>(dstRow);
                for (U32 txp=0;txp<dstW;++txp) {
                    const U32 sx=(txp*ds<srcW) ? (txp*ds) : (srcW-1u);
                    d32[txp]=s32[sx];
                }
            } else if (tbpp==8u) {
                const auto *s64=reinterpret_cast<const U64 *>(srcRow);
                auto *d64=reinterpret_cast<U64 *>(dstRow);
                for (U32 txp=0;txp<dstW;++txp) {
                    const U32 sx=(txp*ds<srcW) ? (txp*ds) : (srcW-1u);
                    d64[txp]=s64[sx];
                }
            } else if (tbpp==2u) {
                const auto *s16=reinterpret_cast<const unsigned short *>(srcRow);
                auto *d16=reinterpret_cast<unsigned short *>(dstRow);
                for (U32 txp=0;txp<dstW;++txp) {
                    const U32 sx=(txp*ds<srcW) ? (txp*ds) : (srcW-1u);
                    d16[txp]=s16[sx];
                }
            } else if (tbpp==1u) {
                for (U32 txp=0;txp<dstW;++txp) {
                    const U32 sx=(txp*ds<srcW) ? (txp*ds) : (srcW-1u);
                    dstRow[txp]=srcRow[sx];
                }
            } else {
                for (U32 txp=0;txp<dstW;++txp) {
                    const U32 sx=(txp*ds<srcW) ? (txp*ds) : (srcW-1u);
                    bcopy(srcRow+U64(sx)*tbpp,dstRow+U64(txp)*tbpp,tbpp);
                }
            }
        }
#ifndef IGGT_NATIVE_HOST_TEST
        if (kmap) kmap->release();
#endif
        return ok;
    }
};

IOReturn status(Result result) {
    switch (result) {
        case Result::Success: return kIOReturnSuccess;
        case Result::Invalid: return kIOReturnBadArgument;
        case Result::Unsupported: return kIOReturnUnsupported;
        case Result::Unavailable: return kIOReturnNoResources;
    }
    return kIOReturnError;
}

bool number(IOService *service, const char *key, U32 expected) {
    auto *obj=service->copyProperty(key);
    auto *n=OSDynamicCast(OSNumber,obj);
    bool ok=n && n->unsigned64BitValue()==expected;
    OSSafeReleaseNULL(obj);
    return ok;
}
} // namespace

class IOAccelIntelGtUserClient;

class IntelGtNativeTest final : public IOService {
    OSDeclareDefaultStructors(IntelGtNativeTest)
    friend class IOAccelIntelGtUserClient;
    static constexpr U32 RenderCodeBufBytes = 4096u * 1024u;
    static constexpr U32 ExternalScratchBytes = 64u * 1024u;
    IOLock *gate=nullptr;
    IOLock *transGate=nullptr;
    IOLock *vblGate=nullptr;
    IOLock *presentGate=nullptr;
    SurfaceAccess surfaces;
#ifndef IGGT_NATIVE_HOST_TEST
    IOWorkLoop *vblWorkLoop=nullptr;
    IONotifier *accelNotify=nullptr;
    static bool onAccelPublished(void *target, void *, IOService *svc, IONotifier *) {
        auto *self=static_cast<IntelGtNativeTest *>(target);
        if (!self || self->isInactive() || !svc || svc->isInactive() || svc->getProvider()!=self) return true;
        // CoreDisplay::get_acceleration_flags() reads AccelCaps via IORegistryEntryGetProperty
        // directly from IntelGtNativeAccelerator (bit 0 -> 0x100 display accel, bit 1 -> 2D, bit 3 -> 0x400).
        svc->setProperty("AccelCaps",0x0000000bu,32);
        return true;
    }
#endif
    IntelGtBringup *gt=nullptr;
    Work *work=nullptr;
    ComputePlan *computePlan=nullptr;
    RenderPlan *renderPlan=nullptr;
    IgGtFullRenderRequest *renderReq=nullptr;
    IgGtFullRenderRequest *presentReq=nullptr;
    ShaderCache *shaderCache=nullptr;
    IgGtTranslateJob *scratchJob=nullptr;
    unsigned char *renderCodeBuf=nullptr;
    unsigned char *externalScratch=nullptr;
    IOAccelIntelGtUserClient *translator=nullptr;
    IgGtTranslatorMailbox *mailbox=nullptr;
    U32 translatorComputeBytes=IGGT_TRANS_LEGACY_COMPUTE_BYTES;
    U32 activeJobId=0, nextJobId=0, jobStatus=0, jobOutBytes=0, jobReplyFlags=0;
    unsigned char *jobOutBuf=nullptr;
    U32 jobOutCapacity=0;
    bool jobPending=false, jobInFlight=false, jobDone=false;
    int jobPendingEvent=0, jobDoneEvent=0, jobIdleEvent=0;
    U64 translatorStartupDeadline=0;
    U32 clients=0, pools=0, passes=0, submissions=0, notifications=0;
    U32 computeShaders=0, render3DPasses=0, cacheHits=0, cacheMisses=0, cachePatches=0;
    U32 allocFails=0, submitRejects=0, execFails=0;
    U64 mediaClientRefusals=0;
    U32 scaledTextures=0, clippedLoads=0, clippedTileLoads=0, skippedDraws=0;
    U64 avoidedTileBytes=0;
    U32 rebasedDraws=0, peakWalkers=0, peakShaderBytes=0, peakTranslationBytes=0;
    U32 recentMode=0, recentDraws=0, recentWalkers=0;
    U64 recentStart=0, recentEnd=0, externalTextureBytes=0, textureReadTicks=0, writebackTicks=0;
    U64 reusedSurfaceBytes=0;
    U64 renderedSampleBytes=0, attachmentLoadBytes=0, attachmentStoreBytes=0;
    U32 pooledColors=0, concurrentArenaUses=0;
    U32 residentPasses=0;
    U64 residentLoadSaved=0, residentStoreSaved=0, residentClippedBytes=0;
    U64 disjointSamples=0, uncertainSamples=0;
    U64 paddedReadBytes=0;
    U64 pairedPlaneReads=0,pairedPlaneBytes=0;
    U32 largeTexturePasses=0, largeComputePasses=0;
    U64 reusedTextureBytes=0, uploadedTextureBytes=0, renderTimeTicks=0, submitTimeTicks=0;
    U32 lastExecFailSite=0, lastExecFailDetail=0;
    U32 displayPipeFlips=0, displayPipePresented=0, displayPipeVbls=0;
    U32 displayPipeVblReqs=0, displayPipeTxReqs=0, displayPipeTxNotifies=0;
    U32 displayPipeSelMask=0, displayPipeRejects=0, displayPipeLastReject=0;
    struct PresentTime { U64 wait=0, copy=0, run=0; } displayTime;
    U64 displayPresentTicks=0, displayPresentFails=0;
    U32 vblPeriodUs=6937u;
    U32 rt1BootMode=1u;
    bool stencilBootEnabled=true;
#ifndef IGGT_NATIVE_HOST_TEST
    U32 rejectLogLen=0;
    char rejectLog[1024]={};
    // Caller must already hold service->gate (non-recursive IOLock).
    void appendRejectLog(const char *msg) {
        if (!msg || rejectLogLen>=sizeof(rejectLog)-2u) return;
        const size_t n=strlen(msg);
        const size_t avail=(sizeof(rejectLog)-1u)-rejectLogLen;
        const size_t cp=(n<avail) ? n : avail;
        if (cp) {
            bcopy(msg,rejectLog+rejectLogLen,cp);
            rejectLogLen+=U32(cp);
            rejectLog[rejectLogLen]='\0';
            setProperty("NativeRejectLog",rejectLog);
        }
    }
#endif
    U64 trace=0;
    U64 poolBytes=0; // Sum of Storage::used over every Shared client, guarded by gate
    BackingStats backing;
    U32 cachedScanW=0, cachedScanH=0;
    bool online=false;

    IOMemoryDescriptor *acquirePrivateArena(SInt32 &slot);
    bool translateShader(const IgGtTranslateJob &job, unsigned char *outBin, U32 capacity,
                         U32 &outBytes, U32 *outReplyFlags=nullptr);
    bool execute(const Storage<Mapping> &pool);
    bool executeCompute(const Storage<Mapping> &pool, bool runPostBlit=true, bool runPreBlit=true);
    bool executeRender(const Storage<Mapping> &pool);
    bool presentDisplayPipeSurface(task_t task,U32 surfaceID,U32 priorFlips,PresentTime &cost,U32 *outErr);
    void publishDisplayCountsLocked();
    void publishCounts();
public:
    bool start(IOService *provider) override;
    void stop(IOService *provider) override;
    void free() override;
    IOReturn newUserClient(task_t task, void *securityID, UInt32 type,
                           OSDictionary *properties, IOUserClient **handler) override;
#ifdef IGGT_NATIVE_HOST_TEST
    friend void testService(IntelGtNativeTest &);
#endif
};

class IOAccelIntelGtUserClient final : public IOUserClient {
    OSDeclareDefaultStructors(IOAccelIntelGtUserClient)
    IntelGtNativeTest *service=nullptr;
    task_t owner=nullptr;
    Client state={};
    Mapping consumer={}, producer={};
    Storage<Mapping> *storage=nullptr;
    BackingCache spares;
    IOAccelIntelGtUserClient *shared=nullptr;
    OSAsyncReference64 completion={};
    OSAsyncReference64 vblRef={}, txRef={};
    U64 vblCallback=0, vblRefcon=0;
    U32 pipeIndex=~0u, nextTxID=0;
    bool hasVblNotify=false, hasTxNotify=false;
#ifndef IGGT_NATIVE_HOST_TEST
    IOTimerEventSource *vblTimer=nullptr;
    static void onVblTimer(OSObject *target, IOTimerEventSource *);
#endif
    bool active=false;

    bool available() const { return active && service->online && owner==current_task(); }
    IOReturn submit(const Submission &request);
    IOReturn callShared(U32 selector, const IOExternalMethodArguments &args);
    IOReturn callTranslator(U32 selector, const IOExternalMethodArguments &args);
    IOReturn callScanoutCapture(U32 selector, const IOExternalMethodArguments &args);
    IOReturn callDisplayPipe(U32 selector, IOExternalMethodArguments &args);
    void fireVblNow();
    void closeResources();
public:
    bool initWithTask(task_t task, void *securityID, UInt32 type, OSDictionary *properties) override;
    bool start(IOService *provider) override;
    IOReturn connectClient(IOUserClient *client) override;
    IOReturn externalMethod(uint32_t selector, IOExternalMethodArguments *args,
                            IOExternalMethodDispatch *, OSObject *, void *) override;
    IOReturn clientClose() override;
    void free() override;
#ifdef IGGT_NATIVE_HOST_TEST
    friend void testService(IntelGtNativeTest &);
    void triggerVblForTest() { fireVblNow(); }
#endif
};

OSDefineMetaClassAndStructors(IntelGtNativeTest, IOService)
OSDefineMetaClassAndStructors(IOAccelIntelGtUserClient, IOUserClient)

bool IntelGtNativeTest::start(IOService *provider) {
    int trial=0;
    auto *driver=OSDynamicCast(IntelGtBringup,provider);
    if (!PE_parse_boot_argn("iggt-native-test",&trial,sizeof(trial)) || trial!=1 || !driver ||
        !driver->fullMetalMultiClientMode() || !driver->triangleClientMode() ||
        !number(driver,"GTBringupStage",4) || !number(driver,"GTBringupMcrVendorId",0x8086) ||
        !number(driver,"GTBringupMcrDeviceId",0x9a68) || !number(driver,"GTBringupMcrDssMask",1) ||
        !number(driver,"GTBringupMcrSliceEnable0",1) || !number(driver,"GTBringupMcrL3BankMask",15) ||
        driver->getProperty("GTBringupMcrSamplesStable")!=kOSBooleanTrue ||
        driver->getProperty("GTRcsFullArenaReady")!=kOSBooleanTrue ||
        driver->getProperty(IGGT_FULL_COMPUTE_CAPABILITY)!=kOSBooleanTrue ||
        driver->getProperty(IGGT_FULL_MULTI_CAPABILITY)!=kOSBooleanTrue) return false;
    gate=IOLockAlloc();
    transGate=IOLockAlloc();
    vblGate=IOLockAlloc();
    presentGate=IOLockAlloc();
    surfaces.lock=IOLockAlloc();
#ifndef IGGT_NATIVE_HOST_TEST
    vblWorkLoop=IOWorkLoop::workLoop();
#endif
    work=static_cast<Work *>(IOMallocZero(sizeof(Work)));
    computePlan=static_cast<ComputePlan *>(IOMallocZero(sizeof(ComputePlan)));
    renderPlan=static_cast<RenderPlan *>(IOMallocZero(sizeof(RenderPlan)));
    renderReq=static_cast<IgGtFullRenderRequest *>(IOMallocZero(sizeof(IgGtFullRenderRequest)));
    presentReq=static_cast<IgGtFullRenderRequest *>(IOMallocZero(sizeof(IgGtFullRenderRequest)));
    shaderCache=static_cast<ShaderCache *>(IOMallocZero(sizeof(ShaderCache)));
    scratchJob=static_cast<IgGtTranslateJob *>(IOMallocZero(sizeof(IgGtTranslateJob)));
    renderCodeBuf=static_cast<unsigned char *>(IOMallocZero(RenderCodeBufBytes));
    externalScratch=static_cast<unsigned char *>(IOMallocZero(ExternalScratchBytes));
    if (!gate || !transGate || !vblGate || !presentGate || !surfaces.lock
#ifndef IGGT_NATIVE_HOST_TEST
        || !vblWorkLoop
#endif
        || !work || !computePlan || !renderPlan || !renderReq || !presentReq ||
        !shaderCache || !scratchJob || !renderCodeBuf || !externalScratch || !IOService::start(provider)) return false;
    for (U32 bi=0u; bi<ShaderCache::HashBuckets; ++bi) shaderCache->hashBuckets[bi]=-1;
    for (U32 li=0u; li<ShaderCache::LargeSlots; ++li) shaderCache->largeOwner[li]=-1;
    driver->retain();
    gt=driver;
    trace=getRegistryEntryID()<<24;
    online=true;
    setProperty("IntelGtNativeTestABI",1u,32);
    setProperty("AccelCaps",0x0000000bu,32);
    setProperty("NativeBackendID",driver->getRegistryEntryID(),64);
    setProperty("NativeTranslatorConnected",kOSBooleanFalse);
#ifndef IGGT_NATIVE_HOST_TEST
#if __has_include("IntelGtVerboseArt.hpp")
    int verbose=0;
    if (PE_parse_boot_argn("-v",&verbose,sizeof(verbose))) {
        IOLog("%s",iggtVerboseArt);
        setProperty("NativeVerboseGreeting",kOSBooleanTrue);
    }
#endif
    {
        int agdcEn=0, wsEn=0, vblUs=0;
        U32 rt1Arg=1u, stencilArg=1u;
        PE_parse_boot_argn("iggt-agdc",&agdcEn,sizeof(agdcEn));
        PE_parse_boot_argn("iggt-ws-sandbox",&wsEn,sizeof(wsEn));
        PE_parse_boot_argn("iggt-rt1",&rt1Arg,sizeof(rt1Arg));
        PE_parse_boot_argn("iggt-stencil",&stencilArg,sizeof(stencilArg));
        if (PE_parse_boot_argn("iggt-vbl-us",&vblUs,sizeof(vblUs)) && vblUs>=4000 && vblUs<=33333)
            vblPeriodUs=U32(vblUs);
        rt1BootMode=rt1Arg;
        stencilBootEnabled=(stencilArg!=0u);
        setProperty("IntelGtAGDCRequested",(agdcEn==1) ? kOSBooleanTrue : kOSBooleanFalse);
        setProperty("IntelGtWsSandbox",(wsEn==1) ? kOSBooleanTrue : kOSBooleanFalse);
        setProperty("NativeDisplayPipeVblPeriodUs",vblPeriodUs,32);
        setProperty("NativeStencilEnabled",stencilBootEnabled ? kOSBooleanTrue : kOSBooleanFalse);
    }
    if (OSDictionary *dpCaps=OSDictionary::withCapacity(2)) {
        dpCaps->setObject("DisplayPipeSupported",kOSBooleanTrue);
        dpCaps->setObject("TransactionsSupported",kOSBooleanTrue);
        setProperty("IOAccelDisplayPipeCapabilities",dpCaps);
        dpCaps->release();
    }
    if (OSDictionary *accMatch=serviceMatching("IntelGtNativeAccelerator")) {
        accelNotify=addMatchingNotification(gIOPublishNotification,accMatch,onAccelPublished,this);
        accMatch->release();
    }
#endif
    publishCounts();
    {
        Guard guard(vblGate);
        setProperty("NativeDisplayPipeFlips",displayPipeFlips,32);
        setProperty("NativeDisplayPipePresented",displayPipePresented,32);
        publishDisplayCountsLocked();
    }
    registerService();
    return true;
}

void IntelGtNativeTest::publishCounts() {
    setProperty("NativeOpenClients",clients,32);
    setProperty("NativeStoragePools",pools,32);
    setProperty("NativeComputePasses",passes,32);
    setProperty("NativeSubmissions",submissions,32);
    setProperty("NativeNotifications",notifications,32);
    setProperty("NativeComputeShaders",computeShaders,32);
    setProperty("NativeRender3DPasses",render3DPasses,32);
    setProperty("NativeShaderCacheHits",cacheHits,32);
    setProperty("NativeShaderCacheMisses",cacheMisses,32);
    setProperty("NativeShaderCachePatches",cachePatches,32);
    setProperty("NativeAllocFails",allocFails,32);
    setProperty("NativePoolMB",U32(poolBytes>>20),32);
    setProperty("NativeBackingCachedBytes",backing.cached,64);
    setProperty("NativeBackingCreated",backing.created,64);
    setProperty("NativeBackingReused",backing.reused,64);
    setProperty("NativeBackingReusedBytes",backing.reusedBytes,64);
    setProperty("NativeBackingUnmapErrors",backing.unmapErrors,64);
    setProperty("NativeBackingPrepared",backing.prepared,64);
    setProperty("NativeBackingCompleted",backing.completed,64);
    setProperty("NativeBackingPrepareErrors",backing.prepareErrors,64);
    setProperty("NativeBackingCompleteErrors",backing.completeErrors,64);
    setProperty("NativeBackingAllocationTicks",backing.allocationTicks,64);
    setProperty("NativeSubmitRejects",submitRejects,32);
    setProperty("NativeMediaClientRefusals",mediaClientRefusals,64);
    setProperty("NativeExecFails",execFails,32);
    setProperty("NativeScaledTextures",scaledTextures,32);
    setProperty("NativeLargeTexturePasses",largeTexturePasses,32);
    setProperty("NativeLargeComputePasses",largeComputePasses,32);
    setProperty("NativeTextureReuseBytes",reusedTextureBytes,64);
    setProperty("NativeTextureUploadBytes",uploadedTextureBytes,64);
    setProperty("NativeRenderTicks",renderTimeTicks,64);
    setProperty("NativeSubmitTicks",submitTimeTicks,64);
    setProperty("NativeClippedLoads",clippedLoads,32);
    setProperty("NativeClippedTileLoads",clippedTileLoads,32);
    setProperty("NativeAvoidedTileBytes",avoidedTileBytes,64);
    setProperty("NativeRebasedDraws",rebasedDraws,32);
    setProperty("NativePeakWalkers",peakWalkers,32);
    setProperty("NativePeakShaderBytes",peakShaderBytes,32);
    setProperty("NativePeakTranslationBytes",peakTranslationBytes,32);
    setProperty("NativeRecentMode",recentMode,32);
    setProperty("NativeRecentDraws",recentDraws,32);
    setProperty("NativeRecentWalkers",recentWalkers,32);
    setProperty("NativeRecentStart",recentStart,64);
    setProperty("NativeRecentEnd",recentEnd,64);
    setProperty("NativeExternalTextureBytes",externalTextureBytes,64);
    setProperty("NativeReusedSurfaceBytes",reusedSurfaceBytes,64);
    setProperty("NativeRenderedSampleBytes",renderedSampleBytes,64);
    setProperty("NativeAttachmentLoadBytes",attachmentLoadBytes,64);
    setProperty("NativeAttachmentStoreBytes",attachmentStoreBytes,64);
    setProperty("NativePooledColors",pooledColors,32);
    setProperty("NativeConcurrentArenaUses",concurrentArenaUses,32);
    setProperty("NativeResidentPasses",residentPasses,32);
    setProperty("NativeResidentLoadSaved",residentLoadSaved,64);
    setProperty("NativeResidentStoreSaved",residentStoreSaved,64);
    setProperty("NativeResidentClippedBytes",residentClippedBytes,64);
    setProperty("NativeDisjointSamples",disjointSamples,64);
    setProperty("NativeUncertainSamples",uncertainSamples,64);
    setProperty("NativePaddedReadBytes",paddedReadBytes,64);
    setProperty("NativePairedPlaneReads",pairedPlaneReads,64);
    setProperty("NativePairedPlaneBytes",pairedPlaneBytes,64);
    setProperty("NativeTextureReadTicks",textureReadTicks,64);
    setProperty("NativeWritebackTicks",writebackTicks,64);
    setProperty("NativeTotalSkippedDraws",skippedDraws,32);
}

// The queue can hold gate across an entire GPU submission. Keep display
// notifications off that lock. All writers of these counters hold vblGate;
// a queue snapshot must never publish an older frame number over a new one.
void IntelGtNativeTest::publishDisplayCountsLocked() {
    setProperty("NativeDisplayPipeVbls",displayPipeVbls,32);
    setProperty("NativeDisplayPipeVblReqs",displayPipeVblReqs,32);
    setProperty("NativeDisplayPipeTxReqs",displayPipeTxReqs,32);
    setProperty("NativeDisplayPipeTxNotifies",displayPipeTxNotifies,32);
    setProperty("NativeDisplayPipeSelMask",displayPipeSelMask,32);
    setProperty("NativeDisplayPipeRejects",displayPipeRejects,32);
    setProperty("NativeDisplayPipeLastReject",displayPipeLastReject,32);
    // These cumulative timings cover successful presents only. Use the
    // matching sample count: the live frame count advances between updates.
    setProperty("NativeDisplayPipeWaitTicks",displayTime.wait,64);
    setProperty("NativeDisplayPipeCopyTicks",displayTime.copy,64);
    setProperty("NativeDisplayPipeRunTicks",displayTime.run,64);
    setProperty("NativeDisplayPipePresentTicks",displayPresentTicks,64);
    setProperty("NativeDisplayPipePresentFails",displayPresentFails,64);
    setProperty("NativeDisplayPipeTimed",displayPipePresented,32);
}

void IntelGtNativeTest::stop(IOService *provider) {
#ifndef IGGT_NATIVE_HOST_TEST
    if (accelNotify) {
        accelNotify->remove();
        accelNotify=nullptr;
    }
#endif
    if (gate) {
        Guard guard(gate);
        if (vblGate) {
            Guard vguard(vblGate);
            online=false;
        } else online=false;
        if (transGate) {
            Guard tguard(transGate);
            jobPending=false;
            jobDone=true;
            jobStatus=1u;
            IOLockWakeup(transGate,&jobPendingEvent,false);
            IOLockWakeup(transGate,&jobDoneEvent,false);
            IOLockWakeup(transGate,&jobIdleEvent,false);
            IOLockWakeup(transGate,&translatorStartupDeadline,false);
        }
    }
    IOService::stop(provider);
}

void IntelGtNativeTest::free() {
#ifndef IGGT_NATIVE_HOST_TEST
    OSSafeReleaseNULL(vblWorkLoop);
#endif
    OSSafeReleaseNULL(gt);
    if (externalScratch) IOFree(externalScratch,ExternalScratchBytes);
    if (renderCodeBuf) IOFree(renderCodeBuf,RenderCodeBufBytes);
    if (scratchJob) IOFree(scratchJob,sizeof(IgGtTranslateJob));
    if (shaderCache) IOFree(shaderCache,sizeof(ShaderCache));
    if (presentReq) IOFree(presentReq,sizeof(IgGtFullRenderRequest));
    if (renderReq) IOFree(renderReq,sizeof(IgGtFullRenderRequest));
    if (renderPlan) IOFree(renderPlan,sizeof(RenderPlan));
    if (computePlan) IOFree(computePlan,sizeof(ComputePlan));
    if (work) IOFree(work,sizeof(Work));
    if (presentGate) IOLockFree(presentGate);
    if (surfaces.lock) IOLockFree(surfaces.lock);
    if (vblGate) IOLockFree(vblGate);
    if (transGate) IOLockFree(transGate);
    if (gate) IOLockFree(gate);
    IOService::free();
}

inline bool windowServerClientAllowed(U32 type, bool isWindowServer, int wsSandbox, int agdcEn) {
    if (!isWindowServer) return true;
    if (wsSandbox==1) return true;
    return (type==DisplayPipe && agdcEn==1);
}

IOReturn IntelGtNativeTest::newUserClient(task_t task, void *securityID, UInt32 type,
                                         OSDictionary *properties, IOUserClient **handler) {
    if (!handler) return kIOReturnBadArgument;
    *handler=nullptr;
    if (!task || task!=current_task() || task==kernel_task) return kIOReturnNotPermitted;
    if (type==IGGT_TRANSLATOR_CLIENT_TYPE || type==IGGT_SCANOUT_CAPTURE_CLIENT_TYPE) {
        if (IOUserClient::clientHasPrivilege(securityID,kIOClientPrivilegeAdministrator)!=kIOReturnSuccess)
            return kIOReturnNotPrivileged;
    } else if (type!=DisplayPipe && type!=Device && type!=Shared && type!=Queue) {
        return kIOReturnUnsupported;
    }
    IOService *attachTarget=this;
    char pname[32]={};
    if (type==Device || type==Shared || type==Queue || type==DisplayPipe) {
        proc_selfname(pname,sizeof(pname));
        // 25G342 mediaanalysisd retries unsupported chained compute work
        // hundreds of times. Decline device discovery before creating any
        // client mappings so the caller can choose its non-Metal path. The
        // command validator still applies to every accepted connection.
        if (type!=DisplayPipe && !strncmp(pname,"mediaanalysisd",sizeof("mediaanalysisd"))) {
            Guard guard(gate);
            ++mediaClientRefusals;
            setProperty("NativeMediaClientRefusals",mediaClientRefusals,64);
            return kIOReturnUnsupported;
        }
    }
#ifndef IGGT_NATIVE_HOST_TEST
    if (type!=IGGT_TRANSLATOR_CLIENT_TYPE && type!=IGGT_SCANOUT_CAPTURE_CLIENT_TYPE) {
        int wsSandbox=0, agdcEn=0;
        PE_parse_boot_argn("iggt-ws-sandbox",&wsSandbox,sizeof(wsSandbox));
        PE_parse_boot_argn("iggt-agdc",&agdcEn,sizeof(agdcEn));
        const bool isWs=(strncmp(pname,"WindowServer",12)==0);
        if (!windowServerClientAllowed(type,isWs,wsSandbox,agdcEn)) return kIOReturnNotPermitted;
        if (OSIterator *it=getClientIterator()) {
            while (OSObject *obj=it->getNextObject()) {
                auto *child=OSDynamicCast(IOService,obj);
                if (child && !child->isInactive() && child->metaCast("IOAccelerator")) {
                    child->retain();
                    attachTarget=child;
                    break;
                }
            }
            it->release();
        }
    }
#endif
    auto *client=new IOAccelIntelGtUserClient;
    if (!client) {
        if (attachTarget!=this) attachTarget->release();
        return kIOReturnNoMemory;
    }
    if (!client->initWithTask(task,securityID,type,properties) || !client->attach(attachTarget)) {
        client->release();
        if (attachTarget!=this) attachTarget->release();
        return kIOReturnNoResources;
    }
    if (!client->start(attachTarget)) {
        client->detach(attachTarget);
        client->release();
        if (attachTarget!=this) attachTarget->release();
        return kIOReturnNotReady;
    }
    if (attachTarget!=this) attachTarget->release();
    *handler=client;
    return kIOReturnSuccess;
}

bool IOAccelIntelGtUserClient::initWithTask(task_t task, void *securityID, UInt32 type, OSDictionary *properties) {
    if (!IOUserClient::initWithTask(task,securityID,type,properties)) return false;
    task_reference(task);
    owner=task;
    state.type=type;
    state.bytes=(type==IGGT_TRANSLATOR_CLIENT_TYPE) ? IGGT_TRANS_MAILBOX_BYTES :
                (type==IGGT_SCANOUT_CAPTURE_CLIENT_TYPE) ? IGGT_SCANOUT_CAPTURE_BYTES : mappingBytes(type);
    return true;
}

bool IOAccelIntelGtUserClient::start(IOService *provider) {
    auto *test=OSDynamicCast(IntelGtNativeTest,provider);
#ifndef IGGT_NATIVE_HOST_TEST
    if (!test && provider && provider->metaCast("IOAccelerator"))
        test=OSDynamicCast(IntelGtNativeTest,provider->getProvider());
#endif
    if (!test || !test->gate || !test->transGate || !IOUserClient::start(provider)) return false;
    test->retain();
    service=test;
    if (state.type==DisplayPipe) {
        // Register outside the queue lock. Timer callbacks only take vblGate,
        // which stays a leaf throughout display-client startup and teardown.
#ifndef IGGT_NATIVE_HOST_TEST
        IOTimerEventSource *timer=IOTimerEventSource::timerEventSource(this,&IOAccelIntelGtUserClient::onVblTimer);
        if (!timer || !test->vblWorkLoop || test->vblWorkLoop->addEventSource(timer)!=kIOReturnSuccess) {
            OSSafeReleaseNULL(timer);
            return false;
        }
#endif
        bool ok=false;
        {
            Guard guard(test->gate);
            if (test->online && test->clients<1024) {
                {
                    Guard vguard(test->vblGate);
#ifndef IGGT_NATIVE_HOST_TEST
                    vblTimer=timer;
#endif
                    active=true;
                }
                ++test->clients;
                test->publishCounts();
                ok=true;
            }
        }
        if (!ok) {
#ifndef IGGT_NATIVE_HOST_TEST
            timer->cancelTimeout();
            test->vblWorkLoop->removeEventSource(timer);
            timer->release();
#endif
            return false;
        }
        setProperty("NativeClientType",state.type,32);
        return true;
    }
    Guard guard(test->gate);
    if (!test->online || test->clients>=1024) return false;
    if (state.type==IGGT_TRANSLATOR_CLIENT_TYPE) {
        Guard tguard(test->transGate);
        if (test->translator) return false;
        if (!consumer.open(owner,IGGT_TRANS_MAILBOX_BYTES,false)) return false;
        test->translator=this;
        test->translatorComputeBytes=IGGT_TRANS_LEGACY_COMPUTE_BYTES;
        test->setProperty("NativeTranslatorComputeBytes",test->translatorComputeBytes,32);
        test->mailbox=reinterpret_cast<IgGtTranslatorMailbox *>(consumer.region.cpu);
        IOLockWakeup(test->transGate,&test->translatorStartupDeadline,false);
        active=true;
        ++test->clients;
        test->setProperty("NativeTranslatorConnected",kOSBooleanTrue);
        test->publishCounts();
        setProperty("NativeClientType",state.type,32);
        return true;
    }
    if (state.type==IGGT_SCANOUT_CAPTURE_CLIENT_TYPE) {
        if (!consumer.open(owner,IGGT_SCANOUT_CAPTURE_BYTES,true)) return false;
        active=true;
        ++test->clients;
        test->publishCounts();
        setProperty("NativeClientType",state.type,32);
        return true;
    }
    if (state.type==Shared && test->pools>=256) return false;
    state.id=getRegistryEntryID();
    if (state.type!=Queue) {
        if (!consumer.open(owner,Page,true)) return false;
        state.userBase=consumer.region.user;
    }
    if (state.type==Shared) {
        storage=static_cast<Storage<Mapping> *>(IOMallocZero(sizeof(Storage<Mapping>)));
        spares.stats=&test->backing;
        if (!storage || !producer.open(owner,sizeof(SharedPages)-Page)) return false;
        state.producerBase=producer.region.user;
        auto *head=reinterpret_cast<U32 *>(consumer.region.cpu);
        head[0]=1;
        head[1]=Entries;
        *reinterpret_cast<U32 *>(producer.region.cpu)=1;
    }
    if (!ready(state)) return false;
    active=true;
    ++test->clients;
    if (storage) ++test->pools;
    test->publishCounts();
    setProperty("NativeClientType",state.type,32);
    return true;
}

void IOAccelIntelGtUserClient::closeResources() {
    if (!service) return;
    if (state.type==IGGT_TRANSLATOR_CLIENT_TYPE) {
        {
            Guard tguard(service->transGate);
            if (service->translator==this) {
                service->translator=nullptr;
                service->translatorComputeBytes=IGGT_TRANS_LEGACY_COMPUTE_BYTES;
                service->setProperty("NativeTranslatorComputeBytes",U64(0u),32);
                service->mailbox=nullptr;
                service->jobPending=false;
                service->jobInFlight=false;
                service->jobDone=true;
                service->jobStatus=1u;
                IOLockWakeup(service->transGate,&service->jobPendingEvent,false);
                IOLockWakeup(service->transGate,&service->jobDoneEvent,false);
                IOLockWakeup(service->transGate,&service->jobIdleEvent,false);
            }
        }
        {
            Guard guard(service->gate);
            if (active) {
                active=false;
                --service->clients;
                service->setProperty("NativeTranslatorConnected",kOSBooleanFalse);
                service->publishCounts();
            }
            consumer.close();
        }
        return;
    }
    if (state.type==IGGT_SCANOUT_CAPTURE_CLIENT_TYPE) {
        // A concurrent close must wait for the BAR copy and the capture
        // reply before unmapping the client buffer. Keep the two locks disjoint.
        bool wasActive;
        {
            Guard pguard(service->presentGate);
            wasActive=active;
            active=false;
            consumer.close();
        }
        if (wasActive) {
            Guard guard(service->gate);
            --service->clients;
            service->publishCounts();
        }
        return;
    }
    if (state.type==DisplayPipe) {
        bool wasActive=false;
#ifndef IGGT_NATIVE_HOST_TEST
        IOTimerEventSource *timer=nullptr;
#endif
        {
            Guard vguard(service->vblGate);
            wasActive=active;
            active=false;
#ifndef IGGT_NATIVE_HOST_TEST
            timer=vblTimer;
            vblTimer=nullptr;
#endif
        }
#ifndef IGGT_NATIVE_HOST_TEST
        if (timer) {
            timer->cancelTimeout();
            if (service->vblWorkLoop) service->vblWorkLoop->removeEventSource(timer);
            timer->release();
        }
#endif
        {
            Guard vguard(service->vblGate);
            if (hasVblNotify) {
                releaseAsyncReference64(vblRef);
                bzero(vblRef,sizeof(vblRef));
                hasVblNotify=false;
            }
            if (hasTxNotify) {
                releaseAsyncReference64(txRef);
                bzero(txRef,sizeof(txRef));
                hasTxNotify=false;
            }
        }
        if (wasActive) {
            Guard guard(service->gate);
            --service->clients;
            pipeIndex=~0u;
            service->publishCounts();
        }
        return;
    }
    IOAccelIntelGtUserClient *drop=nullptr;
    {
        Guard guard(service->gate);
        if (active) {
            active=false;
            --service->clients;
            if (storage) --service->pools;
            service->publishCounts();
        }
        if (state.registered) {
            releaseAsyncReference64(completion);
            bzero(completion,sizeof(completion));
            state.registered=false;
        }
        if (storage) {
            service->poolBytes-=storage->used;
            storage->reset();
            spares.clear();
            IOFree(storage,sizeof(Storage<Mapping>));
            storage=nullptr;
        }
        consumer.close();
        producer.close();
        drop=shared;
        shared=nullptr;
    }
    OSSafeReleaseNULL(drop);
}

IOReturn IOAccelIntelGtUserClient::clientClose() {
    closeResources();
    terminate();
    return kIOReturnSuccess;
}

void IOAccelIntelGtUserClient::free() {
    closeResources();
    OSSafeReleaseNULL(service);
    if (owner) task_deallocate(owner);
    IOUserClient::free();
}

IOReturn IOAccelIntelGtUserClient::connectClient(IOUserClient *client) {
    auto *other=OSDynamicCast(IOAccelIntelGtUserClient,client);
    if (!service || !other || other->service!=service || other->owner!=owner) return kIOReturnNotPermitted;
    if (state.type==IGGT_TRANSLATOR_CLIENT_TYPE || other->state.type==IGGT_TRANSLATOR_CLIENT_TYPE ||
        state.type==DisplayPipe || other->state.type==DisplayPipe)
        return kIOReturnUnsupported;
    Guard guard(service->gate);
    if (!available() || !other->available() || !other->storage || !connect(state,other->state))
        return kIOReturnBadArgument;
    other->retain();
    shared=other;
    return kIOReturnSuccess;
}

IOReturn IOAccelIntelGtUserClient::callTranslator(U32 selector, const IOExternalMethodArguments &args) {
    if (args.asyncWakePort || args.asyncReferenceCount || args.asyncReference || args.scalarInputCount)
        return kIOReturnBadArgument;
    Guard tguard(service->transGate);
    if (!active || !service->online || owner!=current_task() || service->translator!=this)
        return kIOReturnNotReady;
    if (selector==IGGT_TRANS_SEL_MAP_MAILBOX) {
        if (args.structureInputSize || !args.structureOutput || args.structureOutputSize!=sizeof(IgGtTranslatorMapReply))
            return kIOReturnBadArgument;
        IgGtTranslatorMapReply rep={consumer.region.user,consumer.region.bytes};
        bcopy(&rep,args.structureOutput,sizeof(rep));
        return kIOReturnSuccess;
    }
    if (selector==IGGT_TRANS_SEL_COMPUTE_LIMIT) {
        if (!args.structureInput || args.structureInputSize!=sizeof(U32) || args.structureOutputSize ||
            args.scalarOutputCount) return kIOReturnBadArgument;
        U32 bytes=0;
        bcopy(args.structureInput,&bytes,sizeof(bytes));
        if (bytes<service->translatorComputeBytes || bytes>IGGT_TRANS_MAX_SHADER_BYTES || (bytes&7u))
            return kIOReturnBadArgument;
        service->translatorComputeBytes=bytes;
        service->setProperty("NativeTranslatorComputeBytes",bytes,32);
        return kIOReturnSuccess;
    }
    if (selector==IGGT_TRANS_SEL_WAIT_JOB) {
        if (args.structureInputSize || !args.structureOutput || args.structureOutputSize!=sizeof(IgGtTranslatorWaitReply))
            return kIOReturnBadArgument;
        while (active && service->online && service->translator==this && !service->jobPending) {
            const int wr=IOLockSleep(service->transGate,&service->jobPendingEvent,THREAD_ABORTSAFE);
            if (wr!=THREAD_AWAKENED) return kIOReturnAborted;
        }
        if (!active || !service->online || service->translator!=this || !service->jobPending)
            return kIOReturnNotReady;
        service->jobPending=false;
        IgGtTranslatorWaitReply rep={service->activeJobId};
        bcopy(&rep,args.structureOutput,sizeof(rep));
        return kIOReturnSuccess;
    }
    if (selector==IGGT_TRANS_SEL_COMPLETE_JOB) {
        if (!args.structureInput || args.structureInputSize!=sizeof(IgGtTranslatorCompleteReq) || args.structureOutputSize)
            return kIOReturnBadArgument;
        IgGtTranslatorCompleteReq req={};
        bcopy(args.structureInput,&req,sizeof(req));
        if (!service->jobInFlight || req.jobId!=service->activeJobId || !service->mailbox)
            return kIOReturnBadArgument;
        const U32 outBytes=service->mailbox->reply.gen12Bytes;
        if (req.status==0u && service->mailbox->reply.status==0u &&
            service->mailbox->reply.jobId==req.jobId &&
            outBytes>=16u && outBytes<=IGGT_TRANS_MAX_SHADER_BYTES && !(outBytes&15u) &&
            outBytes<=service->jobOutCapacity && service->jobOutBuf) {
            bcopy(service->mailbox->reply.gen12,service->jobOutBuf,outBytes);
            service->jobOutBytes=outBytes;
            service->jobReplyFlags=service->mailbox->reply.reserved;
            service->jobStatus=0u;
        } else {
            service->jobOutBytes=0u;
            service->jobReplyFlags=0u;
            service->jobStatus=req.status ? req.status : 1u;
        }
        service->jobInFlight=false;
        service->jobDone=true;
        IOLockWakeup(service->transGate,&service->jobDoneEvent,false);
        return kIOReturnSuccess;
    }
    return kIOReturnUnsupported;
}

IOReturn IOAccelIntelGtUserClient::callScanoutCapture(U32 selector, const IOExternalMethodArguments &args) {
    if (selector!=0u || args.scalarInputCount || args.scalarOutputCount ||
        args.structureInputSize || !args.structureOutput ||
        args.structureOutputSize!=sizeof(ScanoutCaptureReply))
        return kIOReturnBadArgument;
    if (!service || !service->presentGate) return kIOReturnNotReady;
    Guard pguard(service->presentGate);
    if (!active || !service->online || owner!=current_task() || !service->gt ||
        !consumer.region.cpu || consumer.region.bytes<IGGT_SCANOUT_CAPTURE_BYTES)
        return kIOReturnNotReady;
    U32 w=1920u, h=1080u;
    if (service->gt->scanoutPlaneSize32(&w,&h)!=kIOReturnSuccess || !w || !h) { w=1920u; h=1080u; }
    if (w>IGGT_SCANOUT_CAPTURE_BYTES/4u) return kIOReturnBadArgument;
    U32 pitch=w*4u;
    U64 surfOff=0ull;
#ifndef IGGT_NATIVE_HOST_TEST
    if (OSObject *pObj=service->gt->copyProperty("GTScanoutBytesPerRow")) {
        if (auto *num=OSDynamicCast(OSNumber,pObj)) {
            const U32 gp=num->unsigned32BitValue();
            if (gp>=w*4u && gp<=16384u) pitch=gp;
        }
        pObj->release();
    }
    if (OSObject *sObj=service->gt->copyProperty("GTScanoutSurface")) {
        if (auto *num=OSDynamicCast(OSNumber,sObj)) surfOff=num->unsigned64BitValue();
        sObj->release();
    }
#endif
    const U64 need=U64(h)*pitch;
    if (!need || need>consumer.region.bytes) return kIOReturnBadArgument;
#ifndef IGGT_NATIVE_HOST_TEST
    auto *pci=OSDynamicCast(IOPCIDevice,service->gt->getProvider());
    IODeviceMemory *bar2=pci ? pci->getDeviceMemoryWithRegister(kIOPCIConfigBaseAddress2) : nullptr;
    if (!bar2 || surfOff>bar2->getLength() || need>bar2->getLength()-surfOff)
        return kIOReturnNotReady;
    IOMemoryMap *amap=bar2->createMappingInTask(kernel_task,0,
        kIOMapAnywhere|kIOMapInhibitCache|kIOMapReadOnly,surfOff,need);
    if (!amap || amap->getLength()<need || !amap->getVirtualAddress()) {
        if (amap) amap->release();
        return kIOReturnNoMemory;
    }
    __asm__ volatile("mfence" ::: "memory");
    bcopy(reinterpret_cast<const void *>(amap->getVirtualAddress()),consumer.region.cpu,need);
    amap->release();
#else
    (void)surfOff;
    bzero(consumer.region.cpu,need);
#endif
    ScanoutCaptureReply rep={consumer.region.user,w,h,pitch,U32(need)};
    bcopy(&rep,args.structureOutput,sizeof(rep));
    return kIOReturnSuccess;
}

IOReturn IOAccelIntelGtUserClient::callShared(U32 selector, const IOExternalMethodArguments &args) {
    auto open=[this,selector](Mapping &map, U32 bytes) {
        // Keep command lists independent of ordinary resource allocations.
        // Include cached descriptors in both wired-memory budgets.
        if (U64(storage->used)+spares.bytes+bytes>TestBudget ||
            service->poolBytes+service->backing.cached+bytes>AllPoolsBudget) spares.clear();
        if (service->poolBytes+service->backing.cached+bytes>AllPoolsBudget) return false;
        U64 start=0,end=0;
        clock_get_uptime(&start);
        const bool ok=map.open(owner,bytes,false,selector==0u ? &spares : nullptr);
        clock_get_uptime(&end);
        service->backing.allocationTicks+=end-start;
        return ok;
    };
    if (args.scalarInputCount) {
        if (selector==4) {
            if (args.scalarInputCount!=2 || !args.scalarInput || args.structureInputSize ||
                args.structureOutputSize || args.scalarOutputCount!=1 || !args.scalarOutput)
                return kIOReturnBadArgument;
            return status(storage->setPurgeable(args.scalarInput[0],args.scalarInput[1],args.scalarOutput[0]));
        }
        if (args.scalarInputCount!=1 || !args.scalarInput || args.structureInputSize || args.scalarOutputCount)
            return kIOReturnBadArgument;
        U64 value=args.scalarInput[0];
        if (selector==7) return status(storage->createList(value,args.structureOutput,args.structureOutputSize,open));
        if ((selector==1 || selector==8) && !args.structureOutputSize) {
            if (selector==1u && value && value<=storage->bufferCount) {
                auto &b=storage->buffers[value-1u];
                if (b.map.region.cpu && b.map.buffer && b.map.mapping && !b.isExternal &&
                    !b.map.surface && !b.map.surfaceDesc && !b.map.surfaceUserMap &&
                    b.map.mapping->getAddressTask()==owner && b.map.mapping->getLength()==b.map.region.bytes)
                    b.map.recycle=&spares;
            }
            return status(storage->remove(selector==8,value));
        }
        return kIOReturnUnsupported;
    }
    if (args.scalarOutputCount) return kIOReturnBadArgument;
    if (!selector) {
        Result res=Result::Invalid;
        if (args.structureInput && args.structureInputSize==IntelRequestBytes) {
            const U32 kind=readReqWord(args.structureInput,0);
            U32 surfDiag=0u;
            if (kind==IOSurfaceKind || kind==UserPtrBufferKind || kind==UserPtrKind) {
                if (U64(storage->used)+spares.bytes+Page>TestBudget ||
                    service->poolBytes+service->backing.cached+Page>AllPoolsBudget) spares.clear();
                if (service->poolBytes+service->backing.cached+Page>AllPoolsBudget) return kIOReturnNoResources;
            }
            if (kind==IOSurfaceKind) {
                auto openSurf=[this,&surfDiag](Mapping &map, SurfaceRequest &req, unsigned char *&dp, U64 &du, U32 &ab) {
                    if (!map.openSurface(owner,req,dp,du,ab,&surfDiag)) return false;
                    if (map.surface->getPlaneCount()>1u) req.surfaceBytes=U32(map.surfaceUserMap->getLength());
                    map.access=&service->surfaces;
                    return true;
                };
                res=storage->allocateSurface(args.structureInput,args.structureInputSize,args.structureOutput,
                                             args.structureOutputSize,++service->trace,openSurf);
                if (res!=Result::Success && !surfDiag) {
                    U64 ext=0, len=0;
                    bcopy(static_cast<const unsigned char *>(args.structureInput)+0x40,&ext,8);
                    bcopy(static_cast<const unsigned char *>(args.structureInput)+0x58,&len,8);
                    const U32 fmtMip=readReqWord(args.structureInput,0x080);
                    surfDiag=0x20000000u |
                             ((readReqWord(args.structureInput,0x00c) & 0xFu) << 24) |
                             ((fmtMip & 0xFu) << 20) |
                             (((fmtMip >> 16) & 0xFu) << 16) |
                             (((U32(ext >> 32)) & 0xFu) << 12) |
                             ((len ? 1u : 0u) << 8) |
                             (((ext & 0xFFFFFFFFull) ? 0u : 1u) << 7) |
                             ((res==Result::Unavailable ? 1u : 0u) << 6);
                }
            } else if (kind==UserPtrBufferKind || kind==UserPtrKind) {
                auto openUp=[this,&surfDiag](Mapping &map, const UserPtrRequest &req, unsigned char *&dp) {
                    return map.openUserPtr(owner,req,dp,&surfDiag);
                };
                res=storage->allocateUserPtr(args.structureInput,args.structureInputSize,args.structureOutput,
                                             args.structureOutputSize,++service->trace,openUp);
                if (res!=Result::Success && !surfDiag) {
                    U64 ext=0, len=0;
                    bcopy(static_cast<const unsigned char *>(args.structureInput)+0x40,&ext,8);
                    bcopy(static_cast<const unsigned char *>(args.structureInput)+0x58,&len,8);
                    surfDiag=0x10000000u | (readReqWord(args.structureInput,0x070) & 0xFFFFu) |
                             ((len ? 0u : 1u) << 16) | ((ext ? 0u : 1u) << 17) |
                             ((readReqWord(args.structureInput,0x00c) & 0xFu) << 20) |
                             ((res==Result::Unavailable ? 1u : 0u) << 24);
                }
            } else {
                res=storage->allocate(args.structureInput,args.structureInputSize,args.structureOutput,
                                      args.structureOutputSize,++service->trace,open);
            }
            if (res!=Result::Success) {
                ++service->allocFails;
                service->setProperty("NativeLastAllocFailKind",kind,32);
                service->setProperty("NativeLastAllocFailShape",readReqWord(args.structureInput,0x20),32);
                service->setProperty("NativeLastAllocFailOpt",readReqWord(args.structureInput,0x24),32);
                U64 rlen=0; bcopy(static_cast<const unsigned char *>(args.structureInput)+0x58,&rlen,8);
                service->setProperty("NativeLastAllocFailLen",rlen,64);
                service->setProperty("NativeLastAllocFailDims",readReqWord(args.structureInput,0x008),32);
                service->setProperty("NativeLastAllocFailPitch",readReqWord(args.structureInput,0x070),32);
                service->setProperty("NativeLastAllocFailFmt",readReqWord(args.structureInput,0x084),32);
                service->setProperty("NativeLastAllocFailTailFmt",readReqWord(args.structureInput,0xe80),32);
                service->setProperty("NativeLastAllocFailTailPitch",readReqWord(args.structureInput,0xe78),32);
                service->setProperty("NativeLastAllocFailSurfDiag",surfDiag,32);
#ifndef IGGT_NATIVE_HOST_TEST
                {
                    char pname[24]={};
                    proc_selfname(pname,sizeof(pname));
                    service->setProperty("NativeLastAllocFailProc",pname);
                    if (service->allocFails<=16u) {
                        char line[128]={};
                        snprintf(line,sizeof(line),"A#%u %s k=%#x s=%#x o=%#x d=%#x f=%#x tp=%#x dg=%#x|",
                                 service->allocFails,pname,kind,readReqWord(args.structureInput,0x20),
                                 readReqWord(args.structureInput,0x24),
                                 readReqWord(args.structureInput,0x008),readReqWord(args.structureInput,0x084),
                                 readReqWord(args.structureInput,0xe78),surfDiag);
                        service->appendRejectLog(line);
                    }
                }
#endif
                service->publishCounts();
            }
            return status(res);
        }
        return status(storage->allocate(args.structureInput,args.structureInputSize,args.structureOutput,
                                        args.structureOutputSize,++service->trace,open));
    }
    if (selector==0x101 && !args.structureInputSize)
        return status(reply(MemoryInfo{ScratchVA,PoolBytes},args.structureOutput,args.structureOutputSize));
    return status(call(state,selector,args.structureInput,args.structureInputSize,args.structureOutput,args.structureOutputSize));
}

#ifndef IGGT_NATIVE_HOST_TEST
void IOAccelIntelGtUserClient::onVblTimer(OSObject *target, IOTimerEventSource *) {
    if (auto *self=OSDynamicCast(IOAccelIntelGtUserClient,target)) self->fireVblNow();
}
#endif

// The x86_64 absolute timebase is nanoseconds. Keep notifications on one
// refresh timeline even when clients rearm partway through the interval.
static inline U64 nextDisplayTick(U64 now,U32 periodUs) {
    const U64 period=U64(periodUs ? periodUs : 6937u)*1000u;
    return now+(period-now%period);
}

void IOAccelIntelGtUserClient::fireVblNow() {
    if (!service || !service->vblGate) return;
    OSAsyncReference64 refCopy={};
    U64 cb=0, rc=0;
    {
        Guard vguard(service->vblGate);
        if (!active || !service->online || !hasVblNotify) return;
        bcopy(vblRef,refCopy,sizeof(refCopy));
        bzero(vblRef,sizeof(vblRef));
        cb=vblCallback;
        rc=vblRefcon;
        hasVblNotify=false;
    }
    U64 now=0;
    clock_get_uptime(&now);
    const U64 nextVbl=nextDisplayTick(now,service->vblPeriodUs);
    io_user_reference_t w[6]={
        cb, rc,
        U32(now), now>>32,
        U32(nextVbl), nextVbl>>32
    };
    sendAsyncResult64WithOptions(refCopy,kIOReturnSuccess,w,6,0);
    releaseAsyncReference64(refCopy);
    {
        Guard vguard(service->vblGate);
        const U32 vblCount=++service->displayPipeVbls;
        if (vblCount<=4u || (vblCount & 255u)==0u) service->publishDisplayCountsLocked();
    }
}

inline unsigned char f16BitsToUnorm8(U32 h) {
    const U32 sign=(h>>15)&1u;
    const U32 exp=(h>>10)&0x1Fu;
    const U32 mant=h&0x3FFu;
    if (sign || (exp==0u && mant==0u)) return 0u;
    if (exp==31u) return mant ? 0u : 255u;
    U32 f32Bits=0u;
    if (exp==0u) {
        U32 m=mant;
        int e=-14;
        while ((m&0x400u)==0u) { m<<=1; --e; }
        m&=0x3FFu;
        f32Bits=(U32(e+127)<<23)|(m<<13);
    } else {
        f32Bits=((exp+112u)<<23)|(mant<<13);
    }
    float v=0.0f;
    __builtin_memcpy(&v,&f32Bits,4u);
    return static_cast<unsigned char>(floatToUnorm8(v,false));
}

bool IntelGtNativeTest::presentDisplayPipeSurface(task_t task,U32 surfaceID,U32 priorFlips,PresentTime &cost,U32 *outErr) {
    auto perr=[&](U32 code) -> bool { if (outErr) *outErr=code; return false; };
    if (outErr) *outErr=0u;
    if (!task || !surfaceID) return perr(1u);
    auto *root=IOSurfaceRoot::root();
    if (!root) return perr(1u);
    IOSurface *surf=root->lookupSurface(surfaceID,task);
    if (!surf) return perr(2u);
    const U32 w=U32(surf->getWidth()), h=U32(surf->getHeight());
    const U32 pitch=U32(surf->getBytesPerRow()), bpp=U32(surf->getBytesPerElement());
    const U32 alloc=U32(surf->getAllocSize()), planes=surf->getPlaneCount();
    auto *md=surf->getMemoryDescriptor();
    // Wave 119: GPU-direct 1920x1080 RGBA16Float HDR present via Stage 4 presentOnlyHdrPool (0 CPU f16 loops!).
    const U32 dstArenaPitch=(w<=1920u && U64(w)*bpp<=IGGT_FULL_PITCH_BYTES)
        ? IGGT_FULL_PITCH_BYTES
        : U32((U64(w)*bpp+127u)&~127u);
    const U64 maxColorPool=(bpp==8u) ? IGGT_FULL_DATA_OFFSET : IGGT_FULL_COLOR_BYTES;
    if (!w || w>IGGT_FULL_MAX_WIDTH || !h || h>IGGT_FULL_MAX_HEIGHT ||
        (bpp!=4u && bpp!=8u) || planes>1u || pitch<w*bpp ||
        U64(h)*dstArenaPitch>maxColorPool ||
        U64(h)*pitch>alloc || !md || md->getLength()<alloc || Mapping::mdIsPurged(md)) {
        surf->release();
        return perr(0x30000000u | ((planes & 0xFu) << 24) | ((bpp & 0xFu) << 20) | (w & 0xFFFFu));
    }
    // Wave 119: Dedicated presentGate + presentReq so WindowServer DisplayPipe flips NEVER block on service->gate!
    U64 t0=0,t1=0;
    clock_get_uptime(&t0);
    Guard pguard(presentGate);
    clock_get_uptime(&t1);
    cost.wait=t1-t0;
    if (!online || !gt) { surf->release(); return perr(4u); }
    SInt32 slot=-1;
    IOMemoryDescriptor *arena=acquirePrivateArena(slot);
    if (!arena) { surf->release(); return perr(5u); }
    auto *buffer=OSDynamicCast(IOBufferMemoryDescriptor,arena);
    auto *base=buffer ? static_cast<unsigned char *>(buffer->getBytesNoCopy()) : nullptr;
    bool ok=(base!=nullptr && buffer->getLength()==IGGT_FULL_ARENA_BYTES);
    U32 failStage=ok ? 0u : 5u;
    clock_get_uptime(&t0);
    if (ok) {
        SurfaceTransfer transfer(&surfaces);
        if (transfer.begin(md,kIODirectionOut)) {
            const U32 rowBytes=w*bpp;
            const U64 needed=U64(h-1u)*pitch+rowBytes;
            if (pitch==dstArenaPitch) {
                ok=(md->readBytes(0,base+IGGT_FULL_COLOR_OFFSET,needed)==needed);
                if (!ok) failStage=6u;
            } else {
#ifndef IGGT_NATIVE_HOST_TEST
                IOMemoryMap *kmap=md->createMappingInTask(kernel_task,0,kIOMapAnywhere|kIOMapReadOnly,0,needed);
                if (kmap && kmap->getVirtualAddress() && kmap->getLength()>=needed) {
                    const auto *srcBase=reinterpret_cast<const unsigned char *>(kmap->getVirtualAddress());
                    for (U32 y=0;y<h;++y)
                        bcopy(srcBase+U64(y)*pitch,base+IGGT_FULL_COLOR_OFFSET+U64(y)*dstArenaPitch,rowBytes);
                    kmap->release();
                } else {
                    if (kmap) kmap->release();
                    for (U32 y=0;y<h;++y) {
                        if (md->readBytes(U64(y)*pitch,base+IGGT_FULL_COLOR_OFFSET+U64(y)*dstArenaPitch,rowBytes)!=rowBytes) {
                            ok=false;
                            failStage=6u;
                            break;
                        }
                    }
                }
#else
                for (U32 y=0;y<h;++y) {
                    if (md->readBytes(U64(y)*pitch,base+IGGT_FULL_COLOR_OFFSET+U64(y)*dstArenaPitch,rowBytes)!=rowBytes) {
                        ok=false;
                        failStage=6u;
                        break;
                    }
                }
#endif
            }
        } else {
            ok=false;
            failStage=6u;
        }
    }
    if (ok) {
        clock_get_uptime(&t1);
        cost.copy=t1-t0;
        if (priorFlips<4u && bpp==4u && w>16u && h>16u) {
            const auto *px=reinterpret_cast<const U32 *>(base+IGGT_FULL_COLOR_OFFSET);
            const U32 rowDw=dstArenaPitch/4u;
            const U32 p00=px[16u*rowDw+16u];
            const U32 pBar=px[12u*rowDw+(w/2u)];
            const U32 pCtr=px[(h/2u)*rowDw+(w/2u)];
            const U32 pBot=px[((h>40u)?(h-40u):0u)*rowDw+(w/2u)];
            const U32 pCal=px[((h>120u)?120u:0u)*rowDw+((w>100u)?100u:0u)];
            const U32 pDock=px[((h>8u)?(h-8u):0u)*rowDw+(w/2u)];
            U32 diffCnt=0u, nonBlack=0u, minX=w, maxX=0u, minY=h, maxY=0u, maxRgb=0u;
            U32 sampleNonBlackPix=0u, sampleNonBlackXY=0u;
            for (U32 sy=0u;sy<h;sy+=4u) {
                for (U32 sx=0u;sx<w;sx+=4u) {
                    const U32 c=px[sy*rowDw+sx];
                    const U32 r=(c>>16)&255u, g=(c>>8)&255u, b=c&255u;
                    if (r>8u || g>8u || b>8u) {
                        ++nonBlack;
                        if (sx<minX) minX=sx;
                        if (sx>maxX) maxX=sx;
                        if (sy<minY) minY=sy;
                        if (sy>maxY) maxY=sy;
                        const U32 lum=r+g+b;
                        if (lum>maxRgb) { maxRgb=lum; sampleNonBlackPix=c; sampleNonBlackXY=(sy<<16)|sx; }
                    }
                }
            }
            char grid[9u*17u+1u]={};
            U32 gp=0u;
            static const char kLum[]=" .:-=+*#%@";
            for (U32 gy=0u;gy<9u;++gy) {
                const U32 sy=(gy*(h-1u))/8u;
                for (U32 gx=0u;gx<16u;++gx) {
                    const U32 sx=(gx*(w-1u))/15u;
                    const U32 c=px[sy*rowDw+sx];
                    if (c!=p00) ++diffCnt;
                    const U32 r=(c>>16)&255u, g=(c>>8)&255u, b=c&255u;
                    const U32 luma=(r*3u+g*6u+b)/10u;
                    grid[gp++]=kLum[(luma*9u)/255u];
                }
                grid[gp++]='|';
            }
            grid[gp]=0;
            setProperty("NativeDisplayPipeSurfWH",U64(w)|(U64(h)<<16)|(U64(bpp)<<32)|(U64(pitch)<<40),64);
            setProperty("NativeDisplayPipePix00",p00,32);
            setProperty("NativeDisplayPipePixBar",pBar,32);
            setProperty("NativeDisplayPipePixCtr",pCtr,32);
            setProperty("NativeDisplayPipePixBot",pBot,32);
            setProperty("NativeDisplayPipePixCal",pCal,32);
            setProperty("NativeDisplayPipePixDock",pDock,32);
            setProperty("NativeDisplayPipePixDiff",diffCnt,32);
            setProperty("NativeDisplayPipeNonBlack",nonBlack,32);
            setProperty("NativeDisplayPipeBBox",U64(minX)|(U64(minY)<<16)|(U64(maxX)<<32)|(U64(maxY)<<48),64);
            setProperty("NativeDisplayPipeMaxPix",U64(sampleNonBlackPix)|(U64(sampleNonBlackXY)<<32),64);
#ifndef IGGT_NATIVE_HOST_TEST
            setProperty("NativeDisplayPipeGrid",grid);
#endif
        }
        U32 scanW=cachedScanW, scanH=cachedScanH;
        if (!scanW || !scanH) {
            if (gt->scanoutPlaneSize32(&scanW,&scanH)!=kIOReturnSuccess || !scanW || !scanH) {
                scanW=1920u; scanH=1080u;
            } else {
                cachedScanW=scanW; cachedScanH=scanH;
            }
        }
        const U32 dstW=(w<=scanW) ? w : scanW;
        const U32 dstH=(h<=scanH) ? h : scanH;
        // Zero only request header (~120 B) + trailing 36 B after draws[] (drawCount == 0 -> skips 104 KiB draws[]!).
        bzero(presentReq,offsetof(IgGtFullRenderRequest,draws));
        bzero(&presentReq->rt1Format,sizeof(IgGtFullRenderRequest)-offsetof(IgGtFullRenderRequest,rt1Format));
        presentReq->width=w;
        presentReq->height=h;
        presentReq->colorFormat=(bpp==8u) ? IGGT_SURF_FMT_RGBA16_FLOAT : IGGT_SURF_FMT_BGRA8_UNORM;
        presentReq->loadAction=IGGT_LOAD_ACTION_LOAD;
        presentReq->flags=IGGT_HIGHRES_FLAG_PRESENT_SCANOUT |
                          ((w!=dstW || h!=dstH) ? IGGT_HIGHRES_FLAG_PRESENT_LINEAR : 0u);
        presentReq->presentX=0u;
        presentReq->presentY=0u;
        presentReq->presentWidth=dstW;
        presentReq->presentHeight=dstH;
        presentReq->drawCount=0u;
        IgGtFullRenderResponse resp={};
        clock_get_uptime(&t0);
        ok=(gt->runFullRenderPass(*presentReq,resp,slot,true)==kIOReturnSuccess && resp.presented==1u);
        clock_get_uptime(&t1);
        cost.run=t1-t0;
#ifndef IGGT_NATIVE_HOST_TEST
        const bool doPProf=(priorFlips==100u || (priorFlips>0u && (priorFlips & 127u)==0u));
        if (doPProf && ok) {
            U64 pns=0;
            absolutetime_to_nanoseconds(cost.run,&pns);
            setProperty("NativeProfPresentRunUs",U32(pns/1000u),32);
        }
#endif
        if (!ok) failStage=7u;
    }
    gt->releaseClientArena(slot);
    arena->release();
    surf->release();
    if (!ok && outErr) *outErr=failStage;
    return ok;
}

IOReturn IOAccelIntelGtUserClient::callDisplayPipe(U32 selector, IOExternalMethodArguments &args) {
    U32 priorFlips=0;
    {
        Guard vguard(service->vblGate);
        if (!available()) return kIOReturnNotReady;
        if (selector<32u) service->displayPipeSelMask|=(1u<<selector);
        priorFlips=service->displayPipeFlips;
    }
    auto dpReject=[&](IOReturn kr, U32 tag) -> IOReturn {
        Guard vguard(service->vblGate);
        ++service->displayPipeRejects;
        service->displayPipeLastReject=((selector & 0xFFu)<<24) | ((tag & 0xFFu)<<16) | (args.structureInputSize & 0xFFFFu);
        service->publishDisplayCountsLocked();
        return kr;
    };
    if (selector==0) {
        if (args.scalarInputCount!=1 || !args.scalarInput || args.scalarOutputCount!=1 || !args.scalarOutput ||
            args.structureInputSize || args.structureOutputSize)
            return kIOReturnBadArgument;
        if (args.scalarInput[0]!=0u) return kIOReturnBadArgument;
        pipeIndex=0u;
        args.scalarOutput[0]=1u; // non-zero acceleratorID
        return kIOReturnSuccess;
    }
    if (selector==1) return kIOReturnUnsupported; // getDisplayModeScaler (verbatim IOAccelDisplayPipe default)
    if (selector==2) {
        if (args.scalarInputCount || args.scalarOutputCount || args.structureInputSize || args.structureInputDescriptor)
            return kIOReturnBadArgument;
        const U32 outCap=args.structureOutputDescriptor
            ? U32(args.structureOutputDescriptor->getLength())
            : args.structureOutputSize;
        if (!outCap || (!args.structureOutput && !args.structureOutputDescriptor))
            return kIOReturnBadArgument;
#ifndef IGGT_NATIVE_HOST_TEST
        OSDictionary *caps=OSDictionary::withCapacity(2);
        if (!caps) return kIOReturnNoMemory;
        caps->setObject("DisplayPipeSupported",kOSBooleanTrue);
        caps->setObject("TransactionsSupported",kOSBooleanTrue);
        OSSerialize *s=OSSerialize::withCapacity(outCap);
        if (!s) { caps->release(); return kIOReturnNoMemory; }
        IOReturn kr=kIOReturnUnsupported;
        if (caps->serialize(s)) {
            const U32 len=s->getLength();
            if (len<=outCap) {
                if (args.structureOutputDescriptor) {
                    auto *md=args.structureOutputDescriptor;
                    if (md->prepare(kIODirectionInOut)==kIOReturnSuccess) {
                        const bool wrote=(md->writeBytes(0,s->text(),len)==len);
                        md->complete(kIODirectionInOut);
                        if (wrote) {
                            args.structureOutputDescriptorSize=len;
                            kr=kIOReturnSuccess;
                        }
                    }
                } else {
                    bcopy(s->text(),args.structureOutput,len);
                    args.structureOutputSize=len;
                    kr=kIOReturnSuccess;
                }
            } else {
                kr=kIOReturnIPCError;
            }
        }
        s->release();
        caps->release();
        return kr;
#else
        static const char kXml[]="<dict><key>DisplayPipeSupported</key><true/><key>TransactionsSupported</key><true/></dict>";
        const U32 len=sizeof(kXml);
        if (len>outCap) return kIOReturnNoResources;
        if (args.structureOutputDescriptor) {
            auto *md=args.structureOutputDescriptor;
            if (md->prepare(kIODirectionInOut)!=kIOReturnSuccess) return kIOReturnIOError;
            const bool wrote=(md->writeBytes(0,kXml,len)==len);
            md->complete(kIODirectionInOut);
            if (!wrote) return kIOReturnIOError;
            args.structureOutputDescriptorSize=len;
            return kIOReturnSuccess;
        }
        bcopy(kXml,args.structureOutput,len);
        args.structureOutputSize=len;
        return kIOReturnSuccess;
#endif
    }
    if (selector==3) {
        if (!args.asyncWakePort || !args.asyncReference || args.asyncReferenceCount<1 ||
            !args.structureInput || args.structureInputSize!=0x18u || args.structureOutputSize ||
            args.scalarInputCount || args.scalarOutputCount)
            return dpReject(kIOReturnBadArgument, 1u);
        const auto *in=static_cast<const unsigned char *>(args.structureInput);
        U64 refcon=0, cb=0;
        bcopy(in+0,&refcon,8);
        bcopy(in+8,&cb,8);
        const U32 notifyType=readWord(in+16);
        const U32 copyCount=(args.asyncReferenceCount>=3u) ? 3u : args.asyncReferenceCount;
        if (notifyType==0u) {
#ifndef IGGT_NATIVE_HOST_TEST
            IOTimerEventSource *timer=nullptr;
#endif
            {
                Guard vguard(service->vblGate);
                if (!active) return kIOReturnNotReady;
                if (hasVblNotify) {
                    releaseAsyncReference64(vblRef);
                    bzero(vblRef,sizeof(vblRef));
                    hasVblNotify=false;
                }
                bzero(vblRef,sizeof(vblRef));
                bcopy(args.asyncReference,vblRef,copyCount*sizeof(vblRef[0]));
                vblRefcon=refcon;
                vblCallback=cb;
                hasVblNotify=true;
                ++service->displayPipeVblReqs;
#ifndef IGGT_NATIVE_HOST_TEST
                if (vblTimer) { timer=vblTimer; timer->retain(); }
#endif
            }
#ifndef IGGT_NATIVE_HOST_TEST
            if (timer) {
                U64 now=0;
                clock_get_uptime(&now);
                const U64 deadline=nextDisplayTick(now,service->vblPeriodUs);
                const IOReturn tkr=timer->setTimeoutUS(U32((deadline-now+999u)/1000u));
                timer->release();
                if (tkr!=kIOReturnSuccess) return dpReject(tkr, 2u);
            }
#endif
            return kIOReturnSuccess;
        }
        if (notifyType==1u) {
            Guard vguard(service->vblGate);
            if (!active) return kIOReturnNotReady;
            if (hasTxNotify) {
                releaseAsyncReference64(txRef);
                bzero(txRef,sizeof(txRef));
                hasTxNotify=false;
            }
            bzero(txRef,sizeof(txRef));
            bcopy(args.asyncReference,txRef,copyCount*sizeof(txRef[0]));
            hasTxNotify=true;
            ++service->displayPipeTxReqs;
            return kIOReturnSuccess;
        }
        return dpReject(kIOReturnBadArgument, 3u);
    }
    if (selector==4) {
        if (args.scalarInputCount || args.scalarOutputCount!=1 || !args.scalarOutput ||
            args.structureInputSize || args.structureOutputSize)
            return kIOReturnBadArgument;
        nextTxID=nextTxID ? (nextTxID+1u) : 1u;
        args.scalarOutput[0]=nextTxID;
        return kIOReturnSuccess;
    }
    if (selector==5 || selector==6 || selector==7 || selector==10 || selector==11)
        return kIOReturnSuccess; // gamma/CSC tables accepted
    if (selector==8) {
        if (args.scalarInputCount || args.scalarOutputCount || !args.structureInput ||
            args.structureInputSize!=0x118u || args.structureOutputSize)
            return kIOReturnBadArgument;
        U64 performTs=0;
        clock_get_uptime(&performTs);
        const auto *in=static_cast<const unsigned char *>(args.structureInput);
        U64 dirtyBits=0, notifyCookie=0;
        bcopy(in+0x00,&dirtyBits,8);
        const U32 txID=readWord(in+0x10);
        bcopy(in+0x100,&notifyCookie,8);
        U32 surfID=0u, presentErr=0u;
        const U32 p0Type=readWord(in+0x18), p0Surf=readWord(in+0x20);
        const U32 p1Type=readWord(in+0x58), p1Surf=readWord(in+0x60);
        if ((dirtyBits & 1u)!=0u && p0Type==1u && p0Surf!=0u) surfID=p0Surf;
        else if ((dirtyBits & 2u)!=0u && p1Type==1u && p1Surf!=0u) surfID=p1Surf;
        IntelGtNativeTest::PresentTime cost;
        const bool presented=surfID && service->presentDisplayPipeSurface(owner,surfID,priorFlips,cost,&presentErr);
        U64 done=0;
        clock_get_uptime(&done);
        {
            Guard vguard(service->vblGate);
            const U32 flipNow=++service->displayPipeFlips;
            if (presented) {
                ++service->displayPipePresented;
                service->displayTime.wait+=cost.wait;
                service->displayTime.copy+=cost.copy;
                service->displayTime.run+=cost.run;
                service->displayPresentTicks+=done-performTs;
            } else if (surfID) ++service->displayPresentFails;
            service->setProperty("NativeDisplayPipePresented",service->displayPipePresented,32);
            service->setProperty("NativeDisplayPipeFlips",flipNow,32);
            if (presentErr || flipNow<=16u || !(flipNow&127u)) {
                if (surfID) service->setProperty("NativeDisplayPipeLastSurfID",surfID,32);
                service->setProperty("NativeDisplayPipeLastDirty",U32(dirtyBits),32);
                service->setProperty("NativeDisplayPipeLastP0",((p0Type & 0xFu)<<28)|(p0Surf & 0x0FFFFFFFu),32);
                service->setProperty("NativeDisplayPipeLastP1",((p1Type & 0xFu)<<28)|(p1Surf & 0x0FFFFFFFu),32);
                if (presentErr) service->setProperty("NativeDisplayPipeLastPresentErr",presentErr,32);
            }
            if (presentErr || flipNow<=16u || !(flipNow&15u)) service->publishDisplayCountsLocked();
        }
        if (notifyCookie!=0u) {
            U64 now=0;
            clock_get_uptime(&now);
            const U32 periodUs=service->vblPeriodUs ? service->vblPeriodUs : 6937u;
            const U64 nextVbl=nextDisplayTick(now,periodUs);
            const U64 periodTicks=U64(periodUs)*1000u;
            io_user_reference_t w[11]={};
            w[0]=notifyCookie;
            w[1]=(U64(txID)<<32) | 0u; // status=0 (low32), txID (high32)
            w[2]=performTs;            // tx+0x168 performTimestamp
            w[3]=now;                  // tx+0x170 completeTimestamp
            w[4]=now;                  // tx+0x178 onGlassTimestamp (presentedTime)
            w[5]=nextVbl-periodTicks; // tx+0x180 prevRefresh
            w[6]=nextVbl;              // tx+0x188 nextFrameVMin
            w[7]=nextVbl;              // tx+0x190 nextFrameVMax
            w[8]=1u; // eventMask bit 0 (completed; required by IOAccelerator.framework trampoline)
            Guard vguard(service->vblGate);
            if (active && hasTxNotify) {
                if (sendAsyncResult64WithOptions(txRef,kIOReturnSuccess,w,11,0)==kIOReturnSuccess)
                    ++service->displayPipeTxNotifies;
            }
        }
        return kIOReturnSuccess;
    }
    if (selector==9) {
        if (args.scalarInputCount || args.scalarOutputCount || !args.structureInput ||
            args.structureInputSize!=0x0cu || args.structureOutputSize)
            return kIOReturnBadArgument;
        return kIOReturnSuccess;
    }
    if (selector==12) {
        if (args.scalarInputCount!=2 || args.scalarOutputCount || args.structureInputSize || args.structureOutputSize)
            return kIOReturnBadArgument;
        return kIOReturnSuccess;
    }
    return dpReject(kIOReturnUnsupported, 4u);
}

IOReturn IOAccelIntelGtUserClient::externalMethod(uint32_t selector, IOExternalMethodArguments *args,
                                            IOExternalMethodDispatch *, OSObject *, void *) {
    if (!service || !args || args->structureVariableOutputData)
        return kIOReturnBadArgument;
    if (state.type==DisplayPipe) return callDisplayPipe(selector,*args);
    if (args->structureInputDescriptor || args->structureOutputDescriptor || args->structureOutputDescriptorSize)
        return kIOReturnBadArgument;
    const bool allowScalarOut=(state.type==Shared && selector==4 && args->scalarOutputCount==1 && args->scalarOutput);
    if (args->scalarOutputCount && !allowScalarOut) return kIOReturnBadArgument;
    if (state.type==IGGT_TRANSLATOR_CLIENT_TYPE) return callTranslator(selector,*args);
    if (state.type==IGGT_SCANOUT_CAPTURE_CLIENT_TYPE) return callScanoutCapture(selector,*args);
    // Registration takes gate, then transGate. Wait outside gate, on a single
    // startup deadline shared by all queues; revalidate the client after waiting.
    if (state.type==Queue && selector==1 && args->structureInputSize>=sizeof(Submission)) {
        Guard tguard(service->transGate);
        if (!service->translator && service->online) {
            auto &until=service->translatorStartupDeadline;
            if (!until) clock_interval_to_deadline(1500,kMillisecondScale,&until);
            U64 now=0;
            clock_get_uptime(&now);
            if (now<until) IOLockSleepDeadline(service->transGate,&until,until,THREAD_ABORTSAFE);
        }
    }
    Guard guard(service->gate);
    if (!available()) return kIOReturnNotReady;
    if (state.type==Queue && (!shared || !shared->active || shared->state.id!=state.sharedID)) return kIOReturnNotReady;
    if (args->asyncWakePort || args->asyncReferenceCount || args->asyncReference) {
        if (!args->asyncWakePort || !args->asyncReference || args->structureInputSize ||
            args->structureOutputSize || args->scalarInputCount ||
            !registerCompletion(state,selector,args->asyncReferenceCount)) return kIOReturnBadArgument;
        bcopy(args->asyncReference,completion,3*sizeof(completion[0]));
        return kIOReturnSuccess;
    }
    if (state.type==Shared) {
        if ((selector==0 || selector==7) && service->poolBytes>=AllPoolsBudget) return kIOReturnNoResources;
        const U32 before=storage->used;
        const IOReturn kr=callShared(selector,*args);
        service->poolBytes=service->poolBytes-before+storage->used;
        return kr;
    }
    if (args->scalarInputCount) return kIOReturnUnsupported;
    if (state.type==Queue && selector==1) {
        if (!state.registered || !args->structureInput || args->structureOutputSize ||
            args->structureInputSize<sizeof(Submission) || ((args->structureInputSize-8u)%24u)!=0u)
            return kIOReturnBadArgument;
        const auto *raw=static_cast<const unsigned char *>(args->structureInput);
        const U32 flags=readWord(raw), count=readWord(raw+4);
        if (!count || count>16u || 8u+count*24u!=args->structureInputSize) return kIOReturnBadArgument;
        for (U32 i=0;i<count;++i) {
            Submission request={};
            request.flags=flags;
            request.count=1u;
            bcopy(raw+8u+i*24u,&request.commands,24u);
            const IOReturn kr=submit(request);
            if (kr!=kIOReturnSuccess) return kr;
        }
        return kIOReturnSuccess;
    }
    return status(call(state,selector,args->structureInput,args->structureInputSize,
                       args->structureOutput,args->structureOutputSize));
}

IOMemoryDescriptor *IntelGtNativeTest::acquirePrivateArena(SInt32 &slot) {
    slot=-1;
    IOMemoryDescriptor *arena=nullptr;
    // A closed/faulted backend also returns null. Never pin the command gate
    // for seconds when no slot can become available.
    constexpr U32 attempts=4u;
    for (U32 attempt=0u; attempt<attempts && !arena; ++attempt) {
        SInt32 firstSlot=-1;
        IOMemoryDescriptor *candidate=gt->acquireClientArena(&firstSlot);
        if (candidate && firstSlot==0) {
            // Slot 0 is the legacy arena already installed in the GT page table. Use
            // a non-legacy slot for the render and release slot 0 immediately. If all
            // other slots are busy, retry after returning slot 0 to the pool.
            IOMemoryDescriptor *legacy=candidate;
            SInt32 alternateSlot=-1;
            arena=gt->acquireClientArena(&alternateSlot);
            gt->releaseClientArena(0);
            legacy->release();
            if (arena) slot=alternateSlot;
        } else if (candidate) {
            arena=candidate;
            slot=firstSlot;
        }
        if (!arena && attempt+1u<attempts) {
#ifndef IGGT_NATIVE_HOST_TEST
            IOSleep(1u);
#endif
        }
    }
    if (arena && (slot<=0 || slot>=SInt32(IGGT_FULL_MAX_CLIENTS))) {
        gt->releaseClientArena(slot);
        arena->release();
        slot=-1;
        return nullptr;
    }
    return arena;
}

bool IntelGtNativeTest::translateShader(const IgGtTranslateJob &job, unsigned char *outBin, U32 capacity,
                                       U32 &outBytes, U32 *outReplyFlags) {
    outBytes=0;
    if (outReplyFlags) *outReplyFlags=0u;
    if (!outBin || capacity<16u || !job.gen11Bytes || job.gen11Bytes>IGGT_TRANS_MAX_SHADER_BYTES) return false;
    if (job.gen11Bytes>peakShaderBytes) peakShaderBytes=job.gen11Bytes;
    U32 realVas[8]={}, patchBase=0u, patchCount=0u;
    extractJobDynamicVas(job,realVas,patchBase,patchCount);
    U64 hLo=0, hHi=0;
    hashTranslateJob(job,hLo,hHi);

    Guard tguard(transGate);
    auto rebuildHashTable=[&]() {
        for (U32 bi=0u; bi<ShaderCache::HashBuckets; ++bi) shaderCache->hashBuckets[bi]=-1;
        for (U32 i=0u; i<ShaderCache::Slots; ++i) {
            const auto &e=shaderCache->entries[i];
            if (!e.valid) continue;
            U32 b=U32((e.hashLo ^ (e.hashHi >> 17)) & (ShaderCache::HashBuckets - 1u));
            for (U32 p=0u; p<ShaderCache::HashBuckets; ++p) {
                const U32 idx=(b + p) & (ShaderCache::HashBuckets - 1u);
                if (shaderCache->hashBuckets[idx] < 0) {
                    shaderCache->hashBuckets[idx]=static_cast<short>(i);
                    break;
                }
            }
        }
    };
    bool tooLarge=false;
    auto lookupCache=[&]() -> bool {
        const U32 bStart=U32((hLo ^ (hHi >> 17)) & (ShaderCache::HashBuckets - 1u));
        for (U32 p=0u; p<ShaderCache::HashBuckets; ++p) {
            const short sIdx=shaderCache->hashBuckets[(bStart + p) & (ShaderCache::HashBuckets - 1u)];
            if (sIdx < 0) return false;
            auto &e=shaderCache->entries[U32(sIdx)];
            if (e.valid && e.hashLo==hLo && e.hashHi==hHi && e.stage==job.stage && e.gen11Bytes==job.gen11Bytes) {
                if (e.gen12Bytes>capacity) { tooLarge=true; return false; }
                const unsigned char *srcBin=nullptr;
                if (e.isLarge) {
                    if (e.poolOff<ShaderCache::LargeSlots && e.gen12Bytes<=ShaderCache::LargeSlotBytes) {
                        srcBin=shaderCache->largePool + U64(e.poolOff) * ShaderCache::LargeSlotBytes;
                        shaderCache->largeLastUsed[e.poolOff]=++shaderCache->lruClock;
                        e.lastUsed=shaderCache->lruClock;
                    }
                } else if (e.poolOff<=ShaderCache::PoolBytes && e.gen12Bytes<=ShaderCache::PoolBytes-e.poolOff) {
                    srcBin=shaderCache->pool + e.poolOff;
                    e.lastUsed=++shaderCache->lruClock;
                }
                if (srcBin) {
                    bcopy(srcBin,outBin,e.gen12Bytes);
                    outBytes=e.gen12Bytes;
                    if (outReplyFlags) *outReplyFlags=e.replyFlags;
                    if (patchCount && patchGen12SentinelVas(outBin,outBytes,patchBase,realVas,patchCount))
                        ++cachePatches;
                    ++cacheHits;
                    return true;
                }
            }
        }
        return false;
    };
    if (lookupCache()) return true;
    if (tooLarge) return false;
    if (jobInFlight) {
        U64 waitDeadline=0;
        clock_interval_to_deadline(5000,kMillisecondScale,&waitDeadline);
        while (jobInFlight && online && translator) {
            const int wr=IOLockSleepDeadline(transGate,&jobIdleEvent,waitDeadline,THREAD_ABORTSAFE);
            if (wr!=THREAD_AWAKENED) break;
        }
        if (lookupCache()) return true;
        if (tooLarge) return false;
    }
    if (!translator || !mailbox || !online || jobInFlight) return false;
    // Older daemons accept the render mailbox size but copy compute inputs
    // into a much smaller array. Never publish a larger job to such a peer.
    if (job.stage==IGGT_TRANS_STAGE_COMPUTE && job.gen11Bytes>translatorComputeBytes) return false;
    const U32 id=++nextJobId ? nextJobId : ++nextJobId;
    const size_t jobHdr=offsetof(IgGtTranslateJob,gen11);
    bcopy(&job,&mailbox->job,jobHdr+job.gen11Bytes);
    applyJobSentinelVas(mailbox->job);
    mailbox->job.jobId=id;
    mailbox->reply.jobId=0;
    mailbox->reply.status=1u;
    mailbox->reply.gen12Bytes=0;
    mailbox->reply.reserved=0u;
    activeJobId=id;
    jobOutBuf=outBin;
    jobOutCapacity=capacity;
    jobOutBytes=0;
    jobReplyFlags=0u;
    jobStatus=1u;
    jobPending=true;
    jobInFlight=true;
    jobDone=false;
    IOLockWakeup(transGate,&jobPendingEvent,false);

    U64 deadline=0;
    clock_interval_to_deadline(5000,kMillisecondScale,&deadline);
    while (!jobDone && online && translator) {
        const int wr=IOLockSleepDeadline(transGate,&jobDoneEvent,deadline,THREAD_ABORTSAFE);
        if (wr!=THREAD_AWAKENED) break;
    }
    const bool ok=jobDone && jobStatus==0u && jobOutBytes>=16u && jobOutBytes<=IGGT_TRANS_MAX_SHADER_BYTES && jobOutBytes<=capacity;
    const U32 rFlags=jobReplyFlags;
    jobPending=false;
    jobInFlight=false;
    jobOutBuf=nullptr;
    jobOutCapacity=0u;
    if (!ok) {
        IOLockWakeup(transGate,&jobIdleEvent,false);
        return false;
    }

    outBytes=jobOutBytes;
    if (outBytes>peakTranslationBytes) peakTranslationBytes=outBytes;
    if (outReplyFlags) *outReplyFlags=rFlags;
    ++cacheMisses;
    const U32 alignedBytes=(outBytes+15u)&~15u;
    bool needRebuild=false;
    if (outBytes > ShaderCache::LargeThreshold && outBytes <= ShaderCache::LargeSlotBytes) {
        // Wave 119: Dedicated 24-slot true-LRU slab for >32 KiB shaders (431 KiB Liquid Glass uber-shader!)
        // so large shaders NEVER wipe out hot small WindowServer shaders in the 16 MiB ring pool!
        U32 lSlot=0u;
        U64 oldestL=~0ULL;
        for (U32 li=0u; li<ShaderCache::LargeSlots; ++li) {
            if (shaderCache->largeOwner[li] < 0) { lSlot=li; break; }
            if (shaderCache->largeLastUsed[li] < oldestL) { oldestL=shaderCache->largeLastUsed[li]; lSlot=li; }
        }
        if (shaderCache->largeOwner[lSlot] >= 0) {
            const U32 prevEnt=U32(shaderCache->largeOwner[lSlot]);
            if (prevEnt < ShaderCache::Slots && shaderCache->entries[prevEnt].valid) {
                shaderCache->entries[prevEnt].valid=false;
                needRebuild=true;
            }
            shaderCache->largeOwner[lSlot]=-1;
        }
        U32 victim=0u;
        U64 oldest=~0ULL;
        for (U32 i=0u; i<ShaderCache::Slots; ++i) {
            if (!shaderCache->entries[i].valid) { victim=i; break; }
            if (shaderCache->entries[i].lastUsed<oldest) { oldest=shaderCache->entries[i].lastUsed; victim=i; }
        }
        if (shaderCache->entries[victim].valid) {
            if (shaderCache->entries[victim].isLarge && shaderCache->entries[victim].poolOff < ShaderCache::LargeSlots)
                shaderCache->largeOwner[shaderCache->entries[victim].poolOff]=-1;
            needRebuild=true;
        }
        auto &slot=shaderCache->entries[victim];
        slot.valid=true;
        slot.isLarge=true;
        slot.hashLo=hLo;
        slot.hashHi=hHi;
        slot.lastUsed=++shaderCache->lruClock;
        slot.stage=job.stage;
        slot.gen11Bytes=job.gen11Bytes;
        slot.gen12Bytes=outBytes;
        slot.replyFlags=rFlags;
        slot.poolOff=lSlot;
        shaderCache->largeOwner[lSlot]=static_cast<short>(victim);
        shaderCache->largeLastUsed[lSlot]=slot.lastUsed;
        bcopy(outBin,shaderCache->largePool + U64(lSlot) * ShaderCache::LargeSlotBytes,outBytes);
        if (needRebuild) rebuildHashTable();
        else {
            const U32 bStart=U32((hLo ^ (hHi >> 17)) & (ShaderCache::HashBuckets - 1u));
            for (U32 p=0u; p<ShaderCache::HashBuckets; ++p) {
                const U32 idx=(bStart + p) & (ShaderCache::HashBuckets - 1u);
                if (shaderCache->hashBuckets[idx] < 0) { shaderCache->hashBuckets[idx]=static_cast<short>(victim); break; }
            }
        }
    } else if (alignedBytes<=ShaderCache::PoolBytes) {
        if (shaderCache->poolCursor>ShaderCache::PoolBytes-alignedBytes) shaderCache->poolCursor=0u;
        const U32 pStart=shaderCache->poolCursor;
        const U32 pEnd=pStart+alignedBytes;
        for (U32 i=0;i<ShaderCache::Slots;++i) {
            auto &e=shaderCache->entries[i];
            if (e.valid && !e.isLarge) {
                const U32 eEnd=e.poolOff+((e.gen12Bytes+15u)&~15u);
                if (e.poolOff<pEnd && pStart<eEnd) { e.valid=false; needRebuild=true; }
            }
        }
        U32 victim=0u;
        U64 oldest=~0ULL;
        for (U32 i=0;i<ShaderCache::Slots;++i) {
            if (!shaderCache->entries[i].valid) { victim=i; break; }
            if (shaderCache->entries[i].lastUsed<oldest) { oldest=shaderCache->entries[i].lastUsed; victim=i; }
        }
        if (shaderCache->entries[victim].valid) {
            if (shaderCache->entries[victim].isLarge && shaderCache->entries[victim].poolOff < ShaderCache::LargeSlots)
                shaderCache->largeOwner[shaderCache->entries[victim].poolOff]=-1;
            needRebuild=true;
        }
        auto &slot=shaderCache->entries[victim];
        slot.valid=true;
        slot.isLarge=false;
        slot.hashLo=hLo;
        slot.hashHi=hHi;
        slot.lastUsed=++shaderCache->lruClock;
        slot.stage=job.stage;
        slot.gen11Bytes=job.gen11Bytes;
        slot.gen12Bytes=outBytes;
        slot.replyFlags=rFlags;
        slot.poolOff=pStart;
        bcopy(outBin,shaderCache->pool+pStart,outBytes);
        shaderCache->poolCursor=pEnd;
        if (needRebuild) rebuildHashTable();
        else {
            const U32 bStart=U32((hLo ^ (hHi >> 17)) & (ShaderCache::HashBuckets - 1u));
            for (U32 p=0u; p<ShaderCache::HashBuckets; ++p) {
                const U32 idx=(bStart + p) & (ShaderCache::HashBuckets - 1u);
                if (shaderCache->hashBuckets[idx] < 0) { shaderCache->hashBuckets[idx]=static_cast<short>(victim); break; }
            }
        }
    }
    if (patchCount && patchGen12SentinelVas(outBin,outBytes,patchBase,realVas,patchCount))
        ++cachePatches;
    IOLockWakeup(transGate,&jobIdleEvent,false);
    return true;
}

bool IntelGtNativeTest::execute(const Storage<Mapping> &pool) {
    if (work->plan.isNoOp && !work->plan.count) return true;
    SInt32 slot=-1;
    IOMemoryDescriptor *arena=acquirePrivateArena(slot);
    if (!arena) return false;
    auto *buffer=OSDynamicCast(IOBufferMemoryDescriptor,arena);
    auto *base=buffer ? static_cast<unsigned char *>(buffer->getBytesNoCopy()) : nullptr;
    const bool ok=base &&
        work->runIO(pool,[&](const Transfer &op) {
            if (op.mipWidth) {
                return executeMipLevel(op,pool,base,buffer->getLength(),externalScratch,ExternalScratchBytes,
                    *renderReq,[&](const IgGtFullRenderRequest &request) {
                        IgGtFullRenderResponse response={};
                        if (gt->runFullRenderPass(request,response,slot,false)!=kIOReturnSuccess ||
                            response.width!=request.width || response.height!=request.height) return false;
                        ++render3DPasses;
                        return true;
                    });
            }
            return executeTransferIO(op,pool,base,buffer->getLength(),
                [&](const IgGtFullComputeRequest &request, IgGtFullComputeResponse &response) {
                    if (gt->runFullCompute(request,response,slot)!=kIOReturnSuccess) return false;
                    ++passes;
#ifndef IGGT_NATIVE_HOST_TEST
                    if (passes<=16u || (passes & 63u)==0u)
#endif
                    {
                        setProperty("NativeLastPass",response.passIndex,32);
                        setProperty("NativeLastFence",response.fenceValue,32);
                    }
                    return true;
                },externalScratch,ExternalScratchBytes);
        });
    gt->releaseClientArena(slot);
    arena->release();
    return ok;
}

bool IntelGtNativeTest::executeCompute(const Storage<Mapping> &pool, bool runPostBlit, bool runPreBlit) {
    const auto &plan=*computePlan;
    auto cfail=[&](U32 site, U32 detail=0u) -> bool {
        lastExecFailSite=site;
        lastExecFailDetail=detail;
        setProperty("NativeLastExecFailSite",site,32);
        setProperty("NativeLastExecFailDetail",detail,32);
        return false;
    };
    if (!plan.valid) return cfail(1u,plan.kernelBytes);
    if (runPreBlit && plan.hasPreBlit && plan.preBlit.count) {
        work->plan=plan.preBlit;
        if (!execute(pool)) return cfail(10u,plan.preBlit.count);
    }
    if (plan.isNoOp) {
        if (runPostBlit && plan.hasPostBlit && plan.postBlit.count) {
            work->plan=plan.postBlit;
            if (!execute(pool)) return cfail(9u,plan.postBlit.count);
        }
        return true;
    }
    static_assert(ComputePlan::MaxKernelBytes<=IGGT_TRANS_MAX_SHADER_BYTES,"compute input mailbox");
    static_assert(ComputePlan::MaxGroupsZ==IGGT_FULL_COMPUTE_MAX_GROUPS_Z,"compute grid depth policy");
    if (!plan.kernelBytes || plan.kernelBytes>sizeof(plan.kernel) ||
        (!plan.bindingCount && !plan.texOut.resID)) return cfail(1u,plan.kernelBytes);
    const U32 simd = plan.simdWidth ? plan.simdWidth : (plan.simd32 ? 32u : (plan.simd16 ? 16u : 8u));
    if (simd!=8u && simd!=16u && simd!=32u) return cfail(2u,simd);
    if (simd==8u && plan.groupCountY>1u && plan.threadsPerGroup>1u && !plan.useRawIndirect) return cfail(3u,plan.threadsPerGroup);
    const U32 dispatchZ=plan.groupCountZ ? plan.groupCountZ : 1u;
    const bool fold1d=(!plan.useRawIndirect && simd==8u && plan.groupCountY==1u && dispatchZ==1u &&
                       !plan.slmSizeEnc && !plan.barrierEnable && plan.threadsPerGroup>1u);
    const U32 dispatchY=fold1d ? plan.threadsPerGroup : plan.groupCountY;
    const U32 dispatchTpg=fold1d ? 1u : plan.threadsPerGroup;
    if (!plan.groupCountX || plan.groupCountX>4096u || !dispatchY || dispatchY>2048u ||
        !dispatchZ || dispatchZ>ComputePlan::MaxGroupsZ || U64(plan.groupCountX)*dispatchY*dispatchZ>4194304ull ||
        !dispatchTpg || dispatchTpg>128u || plan.slmSizeEnc>7u)
        return cfail(4u,(dispatchTpg<<16)|dispatchY);

    bzero(scratchJob,offsetof(IgGtTranslateJob,gen11));
    scratchJob->stage=IGGT_TRANS_STAGE_COMPUTE;
    scratchJob->gen11Bytes=plan.kernelBytes;
    scratchJob->curbeDwords=plan.curbeDwords;
    scratchJob->threadsPerGroup=plan.threadsPerGroup;
    scratchJob->groupCountY=plan.groupCountY;
    scratchJob->simd16=(simd==32u) ? 2u : ((simd==16u) ? 1u : 0u);
    scratchJob->reserved[0]=plan.hasLocalPayload ? 1u : 0u;
    scratchJob->reserved[1]=plan.useRawIndirect ? 1u : 0u;
    if (plan.hasLocalPayload) {
        bcopy(plan.localR1,scratchJob->localR1,sizeof(scratchJob->localR1));
        bcopy(plan.localR2,scratchJob->localR2,sizeof(scratchJob->localR2));
    }
    bcopy(plan.curbe,scratchJob->curbe,plan.curbeDwords*sizeof(U32));
    bcopy(plan.kernel,scratchJob->gen11,plan.kernelBytes);

    U32 gen12Bytes=0, compReplyFlags=0;
    constexpr U32 computeCapacity=IGGT_FULL_CODE_BYTES-IGGT_FULL_CUSTOM_CODE_MIN;
    static_assert(computeCapacity<=RenderCodeBufBytes,"compute scratch capacity");
    if (!translateShader(*scratchJob,renderCodeBuf,computeCapacity,gen12Bytes,&compReplyFlags)) return cfail(5u,plan.kernelBytes);

    SInt32 slot=-1;
    IOMemoryDescriptor *arena=acquirePrivateArena(slot);
    if (!arena) return false;
    auto *buffer=OSDynamicCast(IOBufferMemoryDescriptor,arena);
    auto *base=buffer ? static_cast<unsigned char *>(buffer->getBytesNoCopy()) : nullptr;
    bool ok=(base!=nullptr && buffer->getLength()==IGGT_FULL_ARENA_BYTES);
    U32 maxDataEnd=0;
    if (ok) {
        auto *data=base+IGGT_FULL_DATA_OFFSET;
        for (U32 b=0;b<plan.bindingCount;++b) {
            const auto &bi=plan.bindings[b];
            if (U64(bi.arenaOffset)+bi.copyBytes>IGGT_FULL_DATA_BYTES) { ok=false; break; }
            if (bi.isDriverUniform) {
                U32 dLen=0;
                const auto *src=pool.driverBytesOf(bi.resID,dLen);
                if (!src || bi.baseOffset>dLen || bi.copyBytes>dLen-bi.baseOffset) { ok=false; break; }
                bcopy(src+bi.baseOffset,data+bi.arenaOffset,bi.copyBytes);
            } else {
                if (!pool.readData(bi.resID,bi.baseOffset,data+bi.arenaOffset,bi.copyBytes,bi.isHeapBacking)) { ok=false; break; }
            }
            if (bi.arenaOffset+bi.copyBytes>maxDataEnd) maxDataEnd=bi.arenaOffset+bi.copyBytes;
        }
    }
    // Align texOut / texIn / texIn2 with the kernel's actual dc1 typed-write BTI mask (BTI 0..7 only)
    const bool allLowCompBti=(!computePlan->texOut.resID || computePlan->texOut.bti<8u) &&
                             (!computePlan->texIn.resID  || computePlan->texIn.bti<8u) &&
                             (!computePlan->texIn2.resID || computePlan->texIn2.bti<8u);
    if (allLowCompBti && computePlan->texOut.resID && (compReplyFlags & IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID)) {
        const U32 wMask=(compReplyFlags >> IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT) & 0xFFu;
        if (wMask && !(wMask & (1u << computePlan->texOut.bti))) {
            if (computePlan->texIn.resID && (wMask & (1u << computePlan->texIn.bti))) {
                const ComputeTexBinding tmp=computePlan->texOut;
                computePlan->texOut=computePlan->texIn; computePlan->texOut.writable=true;
                computePlan->texIn=tmp;                 computePlan->texIn.writable=false;
            } else if (computePlan->texIn2.resID && (wMask & (1u << computePlan->texIn2.bti))) {
                const ComputeTexBinding tmp=computePlan->texOut;
                computePlan->texOut=computePlan->texIn2; computePlan->texOut.writable=true;
                computePlan->texIn2=tmp;                 computePlan->texIn2.writable=false;
            }
        }
    }
    const bool hasTexOut=(plan.texOut.resID!=0u);
    const bool hasTexIn=(plan.texIn.resID!=0u);
    const bool hasTexIn2=(plan.texIn2.resID!=0u);
    const bool hasAnyTex=(hasTexOut || hasTexIn || hasTexIn2);
    U32 texOutPitch=0, texInOff=0, texInPitch=0, texIn2Off=0, texIn2Pitch=0;
    bool useTexTileY=false, useCompExtTex=false, useLargeTex=false;
    U32 compTexBaseOff=IGGT_FULL_TEX_OFFSET;
    if (ok && hasAnyTex) {
        const bool outCanTileY=!hasTexOut || (plan.texOut.isTileY && ((plan.texOut.pitch & 127u)==0u) && plan.texOut.pitch<=16384u);
        const bool inCanTileY=!hasTexIn || (plan.texIn.isTileY && ((plan.texIn.pitch & 127u)==0u) && plan.texIn.pitch<=16384u);
        const bool in2CanTileY=!hasTexIn2 || (plan.texIn2.isTileY && ((plan.texIn2.pitch & 127u)==0u) && plan.texIn2.pitch<=16384u);
        useTexTileY=((hasTexOut && plan.texOut.isTileY) || (hasTexIn && plan.texIn.isTileY) || (hasTexIn2 && plan.texIn2.isTileY)) &&
                    outCanTileY && inCanTileY && in2CanTileY;
        const U32 estOutP=hasTexOut ? (useTexTileY ? plan.texOut.pitch : ((plan.texOut.width*plan.texOut.bpp+63u)&~63u)) : 0u;
        const U32 estOutR=hasTexOut ? (useTexTileY ? ((plan.texOut.height+31u)&~31u) : plan.texOut.height) : 0u;
        const U64 estOutB=U64(estOutP)*estOutR;
        const U64 estInOff=hasTexOut ? ((estOutB+4095u)&~4095ull) : 0ull;
        const U32 estInP=hasTexIn ? (useTexTileY ? plan.texIn.pitch : ((plan.texIn.width*plan.texIn.bpp+63u)&~63u)) : 0u;
        const U32 estInR=hasTexIn ? (useTexTileY ? ((plan.texIn.height+31u)&~31u) : plan.texIn.height) : 0u;
        const U64 estInB=U64(estInP)*estInR;
        const U64 estIn2Off=hasTexIn ? ((estInOff+estInB+4095u)&~4095ull) : estInOff;
        const U32 estIn2P=hasTexIn2 ? (useTexTileY ? plan.texIn2.pitch : ((plan.texIn2.width*plan.texIn2.bpp+63u)&~63u)) : 0u;
        const U32 estIn2R=hasTexIn2 ? (useTexTileY ? ((plan.texIn2.height+31u)&~31u) : plan.texIn2.height) : 0u;
        const U64 estIn2B=U64(estIn2P)*estIn2R;
        useCompExtTex=(hasTexOut && (plan.texOut.width>IGGT_FULL_MAX_TEX_DIM || plan.texOut.height>IGGT_FULL_MAX_TEX_DIM || estOutP>8192u)) ||
                      (hasTexIn  && (plan.texIn.width>IGGT_FULL_MAX_TEX_DIM  || plan.texIn.height>IGGT_FULL_MAX_TEX_DIM  || estInP>8192u)) ||
                      (hasTexIn2 && (plan.texIn2.width>IGGT_FULL_MAX_TEX_DIM || plan.texIn2.height>IGGT_FULL_MAX_TEX_DIM || estIn2P>8192u)) ||
                      (estIn2Off+estIn2B>IGGT_FULL_TEX_BYTES);
        useLargeTex=estIn2Off+estIn2B>IGGT_FULL_COMPUTE_TEX_EXT_BYTES;
        if (useLargeTex) ++largeComputePasses;
        compTexBaseOff=useLargeTex ? IGGT_FULL_LARGE_TEX_OFFSET :
                       useCompExtTex ? IGGT_FULL_COMPUTE_TEX_EXT_OFFSET : IGGT_FULL_TEX_OFFSET;
        const U32 compTexCap=useLargeTex ? IGGT_FULL_LARGE_TEX_BYTES :
                             useCompExtTex ? IGGT_FULL_COMPUTE_TEX_EXT_BYTES : IGGT_FULL_TEX_BYTES;
        const U32 compMaxPitch=useCompExtTex ? 32768u : 8192u;
        auto uploadCompTex=[&](const ComputeTexBinding &tb, U32 dstOff, U32 dstPitch, U64 totalB) -> bool {
            U32 rawLen=0u;
            const bool hasBacking=tb.isHeapBacking ? (pool.driverBytesOf(tb.resID,rawLen)!=nullptr && rawLen>0u)
                                                   : (pool.sizeOf(tb.resID)!=0u);
            if (!hasBacking || dstPitch>compMaxPitch || dstOff>compTexCap || totalB>compTexCap-dstOff)
                return false;
            if (useTexTileY)
                return pool.readData(tb.resID,tb.baseOffset,base+compTexBaseOff+dstOff,U32(totalB),tb.isHeapBacking);
            if (tb.isTileY)
                return pool.readTileYToLinear(tb.resID,tb.baseOffset,tb.pitch,base+compTexBaseOff+dstOff,dstPitch,
                                              tb.width,tb.height,tb.bpp,externalScratch,ExternalScratchBytes,tb.isHeapBacking);
            return pool.readRows(tb.resID,tb.baseOffset,tb.pitch,base+compTexBaseOff+dstOff,dstPitch,tb.width*tb.bpp,tb.height,tb.isHeapBacking);
        };
        if (hasTexOut) {
            texOutPitch=estOutP;
            ok=uploadCompTex(plan.texOut,0u,texOutPitch,estOutB);
            texInOff=U32(estInOff);
        }
        if (ok && hasTexIn) {
            texInPitch=estInP;
            ok=uploadCompTex(plan.texIn,texInOff,texInPitch,estInB);
        }
        texIn2Off=U32(estIn2Off);
        if (ok && hasTexIn2) {
            texIn2Pitch=estIn2P;
            ok=uploadCompTex(plan.texIn2,texIn2Off,texIn2Pitch,estIn2B);
        }
    }
    if (ok) {
        bcopy(renderCodeBuf,base+IGGT_FULL_CODE_OFFSET+IGGT_FULL_CUSTOM_CODE_MIN,gen12Bytes);
        const U32 tailAvail=IGGT_FULL_CODE_BYTES-IGGT_FULL_CUSTOM_CODE_MIN-gen12Bytes;
        const U32 tailPad=(tailAvail>=128u) ? 128u : tailAvail;
        if (tailPad) bzero(base+IGGT_FULL_CODE_OFFSET+IGGT_FULL_CUSTOM_CODE_MIN+gen12Bytes,tailPad);
        IgGtFullComputeRequest req={};
        req.csCodeOffset=IGGT_FULL_CUSTOM_CODE_MIN;
        req.csCodeBytes=gen12Bytes;
        req.inBufOffset=0;
        req.inBufBytes=(maxDataEnd+63u)&~63u;
        if (!req.inBufBytes) req.inBufBytes=64u;
        if (req.inBufBytes>IGGT_FULL_DATA_BYTES) req.inBufBytes=IGGT_FULL_DATA_BYTES;
        req.outBufOffset=0;
        req.outBufBytes=req.inBufBytes;
        req.groupCountX=plan.groupCountX;
        req.groupCountY=dispatchY;
        req.groupCountZ=dispatchZ;
        req.threadsPerGroup=dispatchTpg;
        req.slmSizeEnc=plan.slmSizeEnc;
        req.barrierEnable=plan.barrierEnable ? 1u : 0u;
        req.rightExecMask=plan.rightExecMask;
        req.bottomExecMask=plan.bottomExecMask;
        req.flags=IGGT_FULL_FLAG_FLUSH_CODE |
                  ((simd==16u) ? IGGT_FULL_COMPUTE_SIMD16 : 0u) |
                  ((simd==32u) ? IGGT_FULL_COMPUTE_SIMD32 : 0u) |
                  (hasAnyTex ? IGGT_FULL_COMPUTE_BIND_TEX : 0u) |
                  (useTexTileY ? IGGT_FULL_COMPUTE_TEX_TILEY : 0u) |
                  (useCompExtTex ? IGGT_FULL_COMPUTE_TEX_EXTENDED : 0u) |
                  (useLargeTex ? IGGT_FULL_COMPUTE_LARGE_TEX : 0u) |
                  (plan.useRawIndirect ? IGGT_FULL_COMPUTE_RAW_INDIRECT : 0u) |
                  (plan.samplerUnorm ? IGGT_FULL_COMPUTE_SAMPLER_UNORM : 0u) |
                  (plan.samplerNearest ? IGGT_FULL_COMPUTE_SAMPLER_NEAREST : 0u) |
                  ((plan.samplerBorder || plan.samplerAddrMode==4u) ? IGGT_FULL_COMPUTE_SAMPLER_BORDER :
                   (plan.samplerAddrMode==0u ? IGGT_FULL_COMPUTE_SAMPLER_WRAP :
                    (plan.samplerAddrMode==1u ? IGGT_FULL_COMPUTE_SAMPLER_MIRROR : 0u)));
        if (plan.useRawIndirect) {
            if (!plan.indirectBytes || plan.indirectBytes>ComputePlan::MaxIndirectBytes) {
                ok=false;
            } else {
                bcopy(plan.indirectData,base+IGGT_FULL_UNI_OFFSET,plan.indirectBytes);
                req.indirectDataBytes=plan.indirectBytes;
                req.curbeReadRegs=plan.iddCurbeReadRegs;
                req.crossThreadRegs=plan.iddCrossThreadRegs;
            }
        }
        auto toStage4Fmt=[](U32 genFmt) -> U32 {
            return (genFmt==GenFmtRGBA32Float) ? IGGT_SURF_FMT_RGBA32_FLOAT : genFmt;
        };
        U32 texOutBti=plan.texOut.bti;
        U32 texInBti=plan.texIn.bti;
        U32 texIn2Bti=plan.texIn2.bti;
        if (allLowCompBti && hasAnyTex && (compReplyFlags & IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID)) {
            const U32 wMask=(compReplyFlags >> IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT) & 0xFFu;
            const U32 rMask=(compReplyFlags >> IGGT_TRANS_REPLY_COMP_TEX_READ_SHIFT) & 0xFFu;
            const U32 minBti=plan.useRawIndirect ? 0u : 2u;
            auto singleBit=[&](U32 m, U32 &outBit) -> bool {
                if (!m || (m & (m - 1u))!=0u) return false;
                U32 bit=0u;
                while (((m >> bit) & 1u)==0u) ++bit;
                if (bit<minBti || bit>7u) return false;
                outBit=bit;
                return true;
            };
            U32 usedMask=0u;
            if (hasTexOut) {
                U32 exactW=0u;
                if (singleBit(wMask,exactW)) texOutBti=exactW;
                usedMask|=(1u<<texOutBti);
            }
            if (hasTexIn && !hasTexIn2) {
                U32 exactR=0u;
                const U32 availR=rMask & ~usedMask;
                if (singleBit(availR,exactR)) texInBti=exactR;
                else if (!hasTexOut && singleBit(rMask,exactR)) texInBti=exactR;
            } else if (hasTexIn && hasTexIn2) {
                const U32 availR=rMask & ~usedMask;
                const bool in1Ok=((availR & (1u<<texInBti))!=0u) && (texInBti>=minBti);
                const bool in2Ok=((availR & (1u<<texIn2Bti))!=0u) && (texIn2Bti>=minBti) && (texIn2Bti!=texInBti);
                if (!in1Ok || !in2Ok) {
                    U32 bits[8]={}, cnt=0u;
                    for (U32 b=minBti; b<8u; ++b) if (availR & (1u<<b)) bits[cnt++]=b;
                    if (cnt==2u) {
                        if (plan.texIn.bti<=plan.texIn2.bti) { texInBti=bits[0]; texIn2Bti=bits[1]; }
                        else                                 { texInBti=bits[1]; texIn2Bti=bits[0]; }
                    } else {
                        U32 rem=availR;
                        if (in1Ok) rem&=~(1u<<texInBti);
                        if (in2Ok) rem&=~(1u<<texIn2Bti);
                        U32 fixBit=0u;
                        if (!in1Ok && in2Ok && singleBit(rem,fixBit)) texInBti=fixBit;
                        else if (in1Ok && !in2Ok && singleBit(rem,fixBit)) texIn2Bti=fixBit;
                    }
                }
            }
        }
        if (hasTexOut) {
            req.texOffset=0u;
            req.texWidth=plan.texOut.width;
            req.texHeight=plan.texOut.height;
            req.texPitchBytes=texOutPitch;
            req.texFormat=toStage4Fmt(plan.texOut.genFormat);
            req.texBti=texOutBti;
        }
        if (hasTexIn) {
            req.texInOffset=texInOff;
            req.texInWidth=plan.texIn.width;
            req.texInHeight=plan.texIn.height;
            req.texInPitchBytes=texInPitch;
            req.texInFormat=toStage4Fmt(plan.texIn.genFormat);
            req.texInBti=texInBti;
        }
        if (hasTexIn2) {
            req.texIn2Offset=texIn2Off;
            req.texIn2Width=plan.texIn2.width;
            req.texIn2Height=plan.texIn2.height;
            req.texIn2PitchBytes=texIn2Pitch;
            req.texIn2Format=toStage4Fmt(plan.texIn2.genFormat);
            req.texIn2Bti=texIn2Bti;
        }
        IgGtFullComputeResponse resp={};
        ok=(ok && gt->runFullCompute(req,resp,slot)==kIOReturnSuccess &&
            resp.groupsExecuted==req.groupCountX*req.groupCountY*dispatchZ && resp.passIndex && resp.fenceValue);
        if (ok) {
            const auto *data=base+IGGT_FULL_DATA_OFFSET;
            for (U32 b=0;b<plan.bindingCount;++b) {
                const auto &bi=plan.bindings[b];
                if (bi.writable && !bi.isDriverUniform) {
                    if (!pool.writeData(bi.resID,bi.baseOffset,data+bi.arenaOffset,bi.copyBytes,bi.isHeapBacking)) { ok=false; break; }
                }
            }
            auto writebackCompTex=[&](const ComputeTexBinding &tb, U32 srcOff, U32 srcPitch) -> bool {
                if (useTexTileY) {
                    const U32 outRows=(tb.height+31u)&~31u;
                    return pool.writeData(tb.resID,tb.baseOffset,base+compTexBaseOff+srcOff,srcPitch*outRows,tb.isHeapBacking);
                }
                if (tb.isTileY)
                    return pool.writeLinearToTileY(tb.resID,tb.baseOffset,tb.pitch,base+compTexBaseOff+srcOff,srcPitch,
                                                   tb.width,tb.height,tb.bpp,externalScratch,ExternalScratchBytes,tb.isHeapBacking);
                return pool.writeRows(tb.resID,tb.baseOffset,tb.pitch,base+compTexBaseOff+srcOff,srcPitch,tb.width*tb.bpp,tb.height,tb.isHeapBacking);
            };
            if (ok && hasTexOut && plan.texOut.writable) ok=writebackCompTex(plan.texOut,0u,texOutPitch);
            if (ok && hasTexIn && plan.texIn.writable) ok=writebackCompTex(plan.texIn,texInOff,texInPitch);
            if (ok && hasTexIn2 && plan.texIn2.writable) ok=writebackCompTex(plan.texIn2,texIn2Off,texIn2Pitch);
            if (ok) {
                ++passes;
                ++computeShaders;
#ifndef IGGT_NATIVE_HOST_TEST
                if (computeShaders<=16u || (computeShaders & 63u)==0u)
#endif
                {
                    setProperty("NativeLastPass",resp.passIndex,32);
                    setProperty("NativeLastFence",resp.fenceValue,32);
                    if (hasAnyTex || plan.lastTexHint) {
                        const U32 tinfo=((hasTexOut ? 1u : 0u) << 24) | ((texOutBti & 0xFFu) << 16) |
                                        ((hasTexIn ? 1u : 0u) << 8) | (texInBti & 0xFFu);
                        setProperty("NativeLastCompTexInfo",tinfo,32);
                        setProperty("NativeLastCompTexAcc",plan.lastTexAcc,32);
                        setProperty("NativeLastCompTexHint",plan.lastTexHint,32);
                    }
                }
            }
        }
    }
    gt->releaseClientArena(slot);
    arena->release();
    if (ok && runPostBlit && plan.hasPostBlit && plan.postBlit.count) {
        work->plan=plan.postBlit;
        ok=execute(pool);
        if (!ok) return cfail(9u,plan.postBlit.count);
    }
    if (!ok && !lastExecFailSite) return cfail(8u,plan.kernelBytes);
    return ok;
}

// Plan the entire draw before copying anything. Indices refer to this chunk's
// byte images, so multiple views/samplers of the same image pay for it once.
// When a later draw runs out of room, retry it in an empty continuation pass.
static bool planDrawTextures(RenderPlan &plan, const RenderDrawPlan &draw, U32 capacity,
                             U32 &count, U32 &cursor,const Storage<Mapping> *pool=nullptr) {
    if (!draw.psTexID) return !draw.psExtraTexCount;
    if (draw.psExtraTexCount>15u) return false;
    const U32 start=count;
    const bool large=capacity==IGGT_FULL_LARGE_TEX_BYTES || capacity==IGGT_FULL_HIGH_TEX_BYTES;
    U32 end=count;
    auto *images=plan.execStagedTex;
    RenderDrawPlan::ExtraTex first={draw.psTexID,draw.psTexOffset,draw.psTexWidth,draw.psTexHeight,
        draw.psTexPitch,draw.psTexBpp,draw.psTexGenFormat,draw.psTexBti,draw.psTexIsTileY,
        draw.samplerFilter,draw.samplerAddrMode,draw.samplerFlags,draw.psTexSurfMeta,draw.psTexQPitch,draw.psTexIsHeapBacking};
    for (U32 i=0;i<=draw.psExtraTexCount;++i) {
        const auto &s=i ? draw.psExtraTex[i-1u] : first;
        const U32 bpp=s.bpp ? s.bpp : 4u;
        if (!s.id || !s.width || !s.height || s.width>MaxTextureDim || s.height>MaxTextureDim ||
            s.pitch>MaxTexturePitch || U64(s.width)*bpp>s.pitch || (s.isTileY && (s.pitch&127u))) return false;
        const U32 shape=IGGT_SAMPLER_FLAG_3D|IGGT_SAMPLER_FLAG_1D_ARRAY;
        const bool exact=(s.samplerFlags&(shape|IGGT_SAMPLER_FLAG_NON_NORM)) || (s.surfMeta&0xffu);
        U32 k=0;
        for (;k<end;++k) {
            const auto &t=images[k].src;
            bool same=s.id==t.id;
            if (!same && pool && k<plan.residentCount && s.id && t.id && s.id<=pool->bufferCount && t.id<=pool->bufferCount) {
                const auto &a=pool->buffers[s.id-1u].map;
                const auto &b=pool->buffers[t.id-1u].map;
                same=a.surface && a.surface==b.surface && a.surfacePlaneOffset==b.surfacePlaneOffset &&
                     a.surfacePlaneSize==b.surfacePlaneSize;
            }
            if (same && s.offset==t.offset && s.width==t.width && s.height==t.height &&
                s.pitch==t.pitch && bpp==t.bpp && s.isTileY==t.isTileY && s.isHeapBacking==t.isHeapBacking &&
                s.surfMeta==t.surfMeta && s.qpitch==t.qpitch && !((s.samplerFlags^t.samplerFlags)&shape)) break;
        }
        if (k==end) {
            if (end==RenderPlan::MaxStagedTex) return false;
            auto &img=images[end++];
            img.src=s; img.src.bpp=bpp; img.scale=1u; img.exact=exact; img.rendered=false;
        } else if (exact) {
            if (images[k].scale!=1u) return false;
            images[k].exact=true;
        }
        plan.execTexIndices[i]=k;
    }
    bool preserveStride=large;
    for (;;) {
        U64 next=cursor,largest=0;
        U32 reduce=end;
        bool fits=true;
        for (U32 k=start;k<end;++k) {
            auto &img=images[k];
            const auto &s=img.src;
            const bool arr=(s.samplerFlags&IGGT_SAMPLER_FLAG_1D_ARRAY)!=0u;
            const bool vol=(s.samplerFlags&IGGT_SAMPLER_FLAG_3D)!=0u;
            img.width=(s.width+img.scale-1u)/img.scale;
            img.height=(s.height+img.scale-1u)/img.scale;
            img.tileY=s.isTileY && !arr && img.scale==1u;
            img.pitch=img.tileY ? s.pitch : ((img.width*s.bpp+63u)&~63u);
            // Gen12 can sample an aligned padded linear image directly. The
            // source stride is part of the validated view; avoid compacting
            // each row only to have the sampler step over it again.
            if (preserveStride && !s.isTileY && img.scale==1u && !vol && !arr &&
                !(s.pitch&63u) && s.pitch>img.pitch && s.pitch-img.pitch<=img.pitch/4u &&
                U64(s.pitch)*s.height>=524288u) img.pitch=s.pitch;
            img.rows=planSurfTotalRows(img.height,s.surfMeta,s.qpitch,img.tileY,vol);
            if (!img.rows) return false;
            if (img.tileY) next=(next+4095u)&~4095ull;
            img.offset=U32(next);
            const U64 bytes=U64(img.pitch)*img.rows;
            next+=bytes;
            const bool badShape=img.width>((large || arr) ? MaxTextureDim : IGGT_FULL_EXT_TEX_DIM) ||
                                img.height>(large ? MaxTextureDim : IGGT_FULL_EXT_TEX_DIM) ||
                                img.pitch>((large || arr) ? MaxTexturePitch : 16384u);
            if (badShape) fits=false;
            if (!img.exact && img.scale<32u && (badShape || bytes>largest)) {
                largest=badShape ? ~U64(0) : bytes; reduce=k;
            }
        }
        if (fits && next<=capacity) { count=end; cursor=U32(next); return true; }
        if (preserveStride) { preserveStride=false; continue; }
        // Retain the bounded normalized 2D fallback only for a draw that cannot
        // fit on its own. Never discard mip levels, slices or pixel coordinates.
        if (!large || start || reduce==end) return false;
        images[reduce].scale*=2u;
    }
}

// Use the same linear layout for both the single upload and the paired
// transfer. A padded final row ends at its last active byte.
static U32 planeReadSpan(const RenderPlan::StagedTex &img) {
    const auto &s=img.src;
    if (img.scale!=1u || img.tileY || s.isTileY || img.pitch!=s.pitch || !img.pitch ||
        !img.rows || img.rows!=s.height || img.width!=s.width || !img.width || !s.bpp ||
        (s.samplerFlags&(IGGT_SAMPLER_FLAG_1D_ARRAY|IGGT_SAMPLER_FLAG_3D))) return 0u;
    const U64 active=U64(img.width)*s.bpp,span=U64(img.pitch)*img.rows;
    if (active>img.pitch || span<524288u || span>IGGT_FULL_LARGE_TEX_BYTES) return 0u;
    return U32(span-img.pitch+active);
}

// Look ahead for an exact, single-level 2D view. A miss only costs a normal
// upload. Resource IDs and byte offsets are scoped to this gated submission.
#ifndef _MSC_VER
__attribute__((noinline))
#endif
static bool planSampledOutput(RenderPlan &plan,const RenderDrawPlan &rt,U32 next,U32 used,U32 limit) {
    if (next>=plan.drawCount || !rt.targetBpp || !rt.targetWidth || !rt.targetHeight ||
        (rt.targetIsTileY && (rt.targetSurfMeta&0x000f000fu))) return false;
    const U32 pitch=rt.targetIsTileY ? rt.targetPitch : ((rt.targetWidth*rt.targetBpp+127u)&~127u);
    const U32 rows=rt.targetIsTileY ? ((rt.targetHeight+31u)&~31u) : rt.targetHeight;
    const U32 off=used ? ((used+4095u)&~4095u) : 4096u;
    if (used>limit || off>=limit || !pitch || (pitch&127u) || pitch>16384u ||
        U64(rows)*pitch>limit-off || U64(rows)*pitch<16384u) return false;
    auto match=[&](const RenderDrawPlan::ExtraTex &s) {
        if (s.id!=rt.targetID || s.offset!=rt.targetOffset || s.width!=rt.targetWidth || s.height!=rt.targetHeight ||
            s.pitch!=rt.targetPitch || s.bpp!=rt.targetBpp || s.isTileY!=rt.targetIsTileY ||
            s.isHeapBacking!=rt.targetIsHeapBacking || s.qpitch || (s.surfMeta&0xffu) ||
            (s.samplerFlags&(IGGT_SAMPLER_FLAG_1D_ARRAY|IGGT_SAMPLER_FLAG_3D))) return false;
        plan.execOutput={s,1u,off,s.width,s.height,pitch,rows,s.isTileY,true,true};
        return true;
    };
    for (U32 d=next;d<plan.drawCount && d-next<128u;++d) {
        const auto &q=plan.draws[d];
        if (q.targetID==rt.targetID || (q.hasRt1 && q.rt1ID==rt.targetID) || q.psHasUav) break;
        if (q.psTexID==rt.targetID && match({q.psTexID,q.psTexOffset,q.psTexWidth,q.psTexHeight,
            q.psTexPitch,q.psTexBpp,q.psTexGenFormat,q.psTexBti,q.psTexIsTileY,q.samplerFilter,
            q.samplerAddrMode,q.samplerFlags,q.psTexSurfMeta,q.psTexQPitch,q.psTexIsHeapBacking})) return true;
        for (U32 n=0;n<q.psExtraTexCount && n<15u;++n) if (match(q.psExtraTex[n])) return true;
    }
    return false;
}

// A read-only user pointer can name memory from an IOSurface, even at a
// different virtual address. Only avoid an owner barrier when both objects
// are wired and their entire page sets are disjoint. Never map those pages
// into the GPU. The table is temporary scratch, cleared before any transfers.
struct ResidentPageCheck {
    enum : U32 { Slots=8192u, ScratchBytes=Slots*sizeof(U64), MaxBytes=16u*1024u*1024u };
    U64 *table;
    SurfaceAccess &access;
    U32 checked=0u, uncertain=0u, budget=32768u;
    bool tried=false, ready=false;
    ResidentPageCheck(unsigned char *scratch,SurfaceAccess &a) : table(reinterpret_cast<U64 *>(scratch)),access(a) {}
    ResidentPageCheck(const ResidentPageCheck &)=delete;
    ResidentPageCheck &operator=(const ResidentPageCheck &)=delete;
    void release(U32 slot) {
        if (access.wired[slot]) {
            Guard guard(access.lock);
            access.wired[slot]->complete(kIODirectionInOut);
            access.wired[slot]=nullptr;
        }
    }
    ~ResidentPageCheck() { for (U32 i=0;i<RenderPlan::MaxResident;++i) release(i); }
    bool pages(IOMemoryDescriptor *md,U64 offset,U64 length,bool insert) {
        if (!md || !length || length>MaxBytes || offset>md->getLength() || length>md->getLength()-offset) return false;
        while (length) {
            IOByteCount span=0;
            const U64 addr=md->getPhysicalSegment(offset,&span,kIOMemoryMapperNone);
            if (!addr || !span) return false;
            if (span>length) span=length;
            if (addr>~U64(0)-(span-1u)) return false;
            const U64 last=(addr+span-1u)/Page;
            for (U64 page=addr/Page;page<=last;++page) {
                if (!budget) return false;
                --budget;
                U32 idx=U32((page*0x9e3779b97f4a7c15ull)>>51);
                U32 n=0;
                for (;n<32u;++n,idx=(idx+1u)&(Slots-1u)) {
                    if (!table[idx]) { if (insert) table[idx]=page+1u; break; }
                    if (table[idx]==page+1u) { if (!insert) return false; break; }
                }
                if (n==32u) return false;
            }
            offset+=span; length-=span;
        }
        return true;
    }
    bool disjoint(U32 slot,const Mapping &owner,const Mapping &reader) {
        if (!table || !budget || slot>=RenderPlan::MaxResident || !owner.surface || owner.access!=&access || !owner.surfacePlaneSize ||
            reader.surface || !reader.surfacePrepared || !reader.surfaceDesc || !reader.isReadOnly ||
            reader.surfaceDir!=kIODirectionOut || reader.surfaceDesc->getLength()>MaxBytes) return false;
        auto *md=owner.surface->getMemoryDescriptor();
        if (!md || md==reader.surfaceDesc) return false;
        if (!tried) {
            tried=true;
            Guard guard(access.lock);
            if (access.contains(md) || md->getLength()>MaxBytes || md->prepare(kIODirectionInOut)!=kIOReturnSuccess) return false;
            access.wired[slot]=md;
            bzero(table,ScratchBytes);
            ready=pages(md,owner.surfacePlaneOffset,owner.surfacePlaneSize,true);
        }
        return ready && access.wired[slot]==md && pages(reader.surfaceDesc,0u,reader.surfaceDesc->getLength(),false);
    }
};

// Prove the full lifetime before delaying any owner write. Only accept a
// single linear view with no byte-buffer aliases, feedback or side effects.
// The backing is still loaded on first use and stored at its last writer.
#ifndef _MSC_VER
__attribute__((noinline))
#endif
static bool residentLifetime(const Storage<Mapping> &pool,RenderPlan &plan,U32 first,U32 &last,U32 &reason,
                             ResidentPageCheck *proof) {
    const auto &rt=plan.draws[first];
    const U32 id=rt.targetID;
    const auto &backing=pool.buffers[id-1u];
    auto alias=[&](U32 other) {
        if (!other || other>pool.bufferCount || !backing.isExternal) return false;
        const auto &b=pool.buffers[other-1u];
        if (!b.isExternal) return false;
        if (!b.map.surface) return true;
        return b.map.surface==backing.map.surface || b.map.surface->getMemoryDescriptor()==backing.map.surface->getMemoryDescriptor();
    };
    auto buf=[&](U32 other) { return other && (other==id || alias(other)); };
    last=first;
    const auto bit=static_cast<unsigned char>(1u<<plan.residentCount);
    U32 previousWriter=~0u;
    for (U32 i=first;i<plan.drawCount;++i) plan.residentStores[i]&=~bit;
    bool repeated=false;
    reason=1u;
    for (U32 i=0;i<plan.drawCount;++i) {
        const auto &q=plan.draws[i];
        reason=2u;
        if (q.psHasUav || (q.hasRt1 && buf(q.rt1ID))) return false;
        reason=3u;
        if (q.targetID==id) {
            if (i<first || q.targetIsTileY || q.targetIsHeapBacking || q.targetOffset!=rt.targetOffset ||
                q.targetWidth!=rt.targetWidth || q.targetHeight!=rt.targetHeight || q.targetPitch!=rt.targetPitch ||
                q.targetBpp!=rt.targetBpp || q.targetGenFormat!=rt.targetGenFormat) return false;
            if (q.passStart && i>first) repeated=true;
        } else if (alias(q.targetID)) { reason=4u; return false; }
        reason=5u;
        auto image=[&](U32 resource,U32 off,U32 w,U32 h,U32 pitch,U32 bpp,bool tile,bool heap,U32 meta,U32 qp,U32 flags) {
            if (resource!=id && !alias(resource)) return true;
            if (i<first) return true; // original backing, no prior writer
            const auto &s=pool.buffers[resource-1u].map;
            const bool sameView=resource==id || (s.surface && s.surface==backing.map.surface &&
                s.surfacePlaneOffset==backing.map.surfacePlaneOffset && s.surfacePlaneSize==backing.map.surfacePlaneSize);
            if (q.targetID==id || !sameView) {
                // Stage a pre-pass snapshot through the owner only when the
                // sampler itself aliases the writer or a view is ambiguous.
                if (previousWriter!=~0u && !(plan.residentStores[previousWriter]&bit)) {
                    if (proof && resource!=id && !pool.buffers[resource-1u].externalData &&
                        proof->disjoint(plan.residentCount,backing.map,s)) {
                        ++proof->checked;
                        return true;
                    }
                    if (proof) ++proof->uncertain;
                    plan.residentStores[previousWriter]|=bit;
                }
                return true;
            }
            return off==rt.targetOffset && w==rt.targetWidth && h==rt.targetHeight &&
                   pitch==rt.targetPitch && bpp==rt.targetBpp && !tile && !heap && !meta && !qp &&
                   !(flags&(IGGT_SAMPLER_FLAG_1D_ARRAY|IGGT_SAMPLER_FLAG_3D));
        };
        if (!image(q.psTexID,q.psTexOffset,q.psTexWidth,q.psTexHeight,q.psTexPitch,q.psTexBpp,q.psTexIsTileY,
                   q.psTexIsHeapBacking,q.psTexSurfMeta,q.psTexQPitch,q.samplerFlags) || q.psExtraTexCount>15u) return false;
        for (U32 k=0;k<q.psExtraTexCount;++k) {
            const auto &s=q.psExtraTex[k];
            if (!image(s.id,s.offset,s.width,s.height,s.pitch,s.bpp,s.isTileY,s.isHeapBacking,s.surfMeta,s.qpitch,s.samplerFlags)) return false;
        }
        reason=6u;
        if (buf(q.vsBufID) || (q.isIndexed && buf(q.ibID)) || (q.isHwVertexFetch && buf(q.hwVbID))) return false;
        for (U32 k=0;k<q.vsExtraBufCount && k<7u;++k) if (buf(q.vsExtraBufID[k])) return false;
        for (U32 k=0;k<q.hwVbCount && k<RenderDrawPlan::MaxHwElems;++k) if (buf(q.hwVbs[k].id)) return false;
        for (U32 k=0;k<RenderDrawPlan::MaxPsBufs;++k) if (buf(q.psBufID[k])) return false;
        for (U32 k=0;k<RenderDrawPlan::MaxA64Bufs;++k)
            if ((k<q.psA64Count && buf(q.psA64BufID[k])) || (k<q.vsA64Count && buf(q.vsA64BufID[k]))) return false;
        if (q.targetID==id && (i+1u==plan.drawCount || plan.draws[i+1u].passStart)) previousWriter=last=i;
    }
    plan.residentStores[last]|=bit;
    reason=repeated ? 0u : 7u;
    return repeated;
}

#ifndef _MSC_VER
__attribute__((noinline))
#endif
static void planResidentColors(const Storage<Mapping> &pool,RenderPlan &plan,ResidentPageCheck *proof=nullptr) {
    plan.residentCount=plan.residentEnd=0;
    plan.residentReasons=0u;
    if (plan.resolveCount || plan.drawCount<3u || plan.drawCount>RenderPlan::MaxDraws) return;
    U32 checked[12]={},tried=0;
    for (U32 i=0;i<plan.drawCount && tried<12u && plan.residentCount<RenderPlan::MaxResident;++i) {
        const auto &rt=plan.draws[i];
        if (!rt.passStart || !rt.targetID || rt.targetID>pool.bufferCount || rt.targetIsTileY || rt.targetIsHeapBacking ||
            !rt.targetBpp || rt.targetWidth>4096u || !rt.targetHeight || rt.targetHeight>4096u ||
            U64(rt.targetWidth)*rt.targetBpp>16384u || rt.targetPitch<rt.targetWidth*rt.targetBpp) continue;
        const U32 pitch=(rt.targetWidth*rt.targetBpp+127u)&~127u;
        const U32 bytes=pitch*rt.targetHeight;
        if (bytes<512u*1024u || bytes>32u*1024u*1024u-plan.residentEnd) continue;
        bool seen=false;
        for (U32 k=0;k<tried;++k) if (checked[k]==rt.targetID) seen=true;
        if (seen) continue;
        checked[tried++]=rt.targetID;
        const auto &b=pool.buffers[rt.targetID-1u];
        if (!b.transferable || b.map.isReadOnly || U64(rt.targetOffset)+U64(rt.targetPitch)*rt.targetHeight>b.length) {
            plan.residentReasons|=1u<<8; continue;
        }
        if (b.isExternal) {
            if (!b.isIOSurface || !b.map.surface || b.externalData) { plan.residentReasons|=1u<<9; continue; }
            auto *md=b.map.surface->getMemoryDescriptor(); IOOptionBits state=0;
            if (!md || md->setPurgeable(kIOMemoryPurgeableKeepCurrent,&state)!=kIOReturnSuccess || state!=kIOMemoryPurgeableNonVolatile) {
                plan.residentReasons|=1u<<10; continue;
            }
        }
        U32 last=0, reason=0;
        if (proof) proof->tried=proof->ready=false;
        const bool eligible=residentLifetime(pool,plan,i,last,reason,proof);
        if (proof && proof->tried) {
            bzero(proof->table,ResidentPageCheck::ScratchBytes);
            if (!eligible || !proof->ready) proof->release(plan.residentCount);
        }
        if (!eligible) { plan.residentReasons|=1u<<reason; continue; }
        plan.resident[plan.residentCount++]={rt.targetID,i,last,plan.residentEnd,pitch,bytes,{}};
        plan.residentEnd+=(bytes+4095u)&~4095u;
    }
    if (!plan.residentCount) return;
    // Keep the ordinary path if a draw would have to scale or lose bindings
    // just to make space for an optimization. A nonzero count disables scaling.
    plan.execStagedTex[0]={};
    for (U32 i=0;i<plan.drawCount;++i) {
        U32 count=1u,cursor=plan.residentEnd;
        if (!planDrawTextures(plan,plan.draws[i],IGGT_FULL_HIGH_TEX_BYTES,count,cursor)) {
            plan.residentReasons|=1u<<11; plan.residentCount=plan.residentEnd=0; return;
        }
    }
    for (U32 k=0;k<plan.residentCount;++k) {
        const auto &c=plan.resident[k]; const auto &rt=plan.draws[c.firstDraw];
        // A zero ID keeps the reserved pages out of the sampler lookup. All
        // real texture handles are nonzero, so such reads use their own copy.
        plan.execStagedTex[k]={{0u,rt.targetOffset,rt.targetWidth,rt.targetHeight,rt.targetPitch,rt.targetBpp,
                                rt.targetGenFormat,0u,false,0u,0u,0u},1u,c.offset,rt.targetWidth,rt.targetHeight,
                               c.pitch,rt.targetHeight,false,true,true};
        plan.execLastSamplePass[k]=~0u;
    }
}

bool IntelGtNativeTest::executeRender(const Storage<Mapping> &pool) {
    auto &plan=*renderPlan;
    auto rfail=[&](U32 site, U32 detail=0u) -> bool {
        lastExecFailSite=site;
        lastExecFailDetail=detail;
        setProperty("NativeLastExecFailSite",site,32);
        setProperty("NativeLastExecFailDetail",detail,32);
        return false;
    };
    if (!plan.valid || plan.drawCount>RenderPlan::MaxDraws) return rfail(1u,plan.drawCount);
    rebasedDraws+=plan.rebasedDraws;
    auto execResolveOp=[&](const RenderPlan::MsaaResolveOp &op) -> bool {
        if (op.srcIsTileY && op.dstIsTileY && op.srcPitch==op.dstPitch) {
            const U64 totalBytes=U64((op.height+31u)&~31u)*op.srcPitch;
            for (U64 off=0; off<totalBytes; ) {
                const U32 chunk=(totalBytes-off>ExternalScratchBytes) ? ExternalScratchBytes : U32(totalBytes-off);
                if (!pool.readData(op.srcID,U64(op.srcOffset)+off,externalScratch,chunk,op.srcIsHeapBacking) ||
                    !pool.writeData(op.dstID,U64(op.dstOffset)+off,externalScratch,chunk,op.dstIsHeapBacking))
                    return false;
                off+=chunk;
            }
            return true;
        }
        const U32 rowBytes=op.width*op.bpp;
        if (!rowBytes || rowBytes+4096u>ExternalScratchBytes) return false;
        for (U32 y=0; y<op.height; ++y) {
            const bool rok=op.srcIsTileY
                ? pool.readTileYRect(op.srcID,op.srcOffset,op.srcPitch,0u,y,
                                     externalScratch,rowBytes,rowBytes,1u,
                                     externalScratch+rowBytes,ExternalScratchBytes-rowBytes,
                                     op.srcIsHeapBacking)
                : pool.readData(op.srcID,U64(op.srcOffset)+U64(y)*op.srcPitch,
                                externalScratch,rowBytes,op.srcIsHeapBacking);
            if (!rok) return false;
            const bool wok=op.dstIsTileY
                ? pool.writeTileYRect(op.dstID,op.dstOffset,op.dstPitch,0u,y,
                                      externalScratch,rowBytes,rowBytes,1u,
                                      externalScratch+rowBytes,ExternalScratchBytes-rowBytes,
                                      op.dstIsHeapBacking)
                : pool.writeData(op.dstID,U64(op.dstOffset)+U64(y)*op.dstPitch,
                                 externalScratch,rowBytes,op.dstIsHeapBacking);
            if (!wok) return false;
        }
        return true;
    };
    if (plan.hasPreBlit && plan.preBlit.count) {
        work->plan=plan.preBlit;
        if (!execute(pool)) return rfail(17u,plan.preBlit.count);
    }
    if (!plan.drawCount) {
        if (plan.isNoOp) {
            for (U32 ri=0; ri<plan.resolveCount; ++ri)
                if (!execResolveOp(plan.resolves[ri])) return rfail(19u,ri);
            if (plan.hasPostBlit && plan.postBlit.count) {
                work->plan=plan.postBlit;
                if (!execute(pool)) return rfail(18u,plan.postBlit.count);
            }
            return true;
        }
        if (!plan.clearOnly || !plan.targetID || !plan.width || !plan.height || !plan.pitch)
            return rfail(1u,0u);
        const U32 nClearOps = (plan.clearOnlyCount > 0u && plan.clearOnlyCount <= 4u) ? plan.clearOnlyCount : 1u;
        for (U32 coi = 0u; coi < nClearOps; ++coi) {
            RenderPlan::ClearOnlyOp co = {};
            if (plan.clearOnlyCount > 0u) {
                co = plan.clearOnlyOps[coi];
            } else {
                co.targetID = plan.targetID; co.targetOffset = plan.targetOffset;
                co.targetSurfMeta = plan.targetSurfMeta;
                co.width = plan.width; co.height = plan.height;
                co.pitch = plan.pitch; co.bpp = plan.bpp; co.genFormat = plan.genFormat;
                co.targetIsTileY = plan.targetIsTileY; co.targetIsHeapBacking = plan.targetIsHeapBacking;
                co.clearBgra = plan.clearBgra;
                bcopy(plan.clearRgbaBits, co.clearRgbaBits, 16u);
            }
            const bool metaOk = co.targetIsTileY && ((co.targetSurfMeta & 0x80000000u) != 0u);
            const U32 coLod = metaOk ? (co.targetSurfMeta & 0xFu) : 0u;
            const U32 coMipsM1 = metaOk ? ((co.targetSurfMeta >> 16) & 0xFu) : 0u;
            const U32 coValign = metaOk ? ((co.targetSurfMeta >> 14) & 3u) : 1u;
            if (co.targetIsTileY && (coLod > 0u || coMipsM1 > 0u)) {
                // Wave 135: Mipmapped TileY clear-only pass -> execute 0-draw GPU clear on exact target LOD
                // so clearing mip 1 NEVER clobbers mip 0!
                const U32 totMips = (coMipsM1 + 1u > coLod + 1u) ? (coMipsM1 + 1u) : (coLod + 1u);
                const U32 totRows = planTileYMipTotalRows(co.height, totMips, coValign);
                const U32 totBytes = U32(U64(totRows) * co.pitch);
                if (!totBytes || totBytes > IGGT_FULL_TEX_OFFSET) return rfail(1u, totBytes);
                SInt32 cSlot = -1;
                IOMemoryDescriptor *cArena = acquirePrivateArena(cSlot);
                if (!cArena) return rfail(8u, 0u);
                auto *cBuf = OSDynamicCast(IOBufferMemoryDescriptor, cArena);
                auto *cBase = cBuf ? static_cast<unsigned char *>(cBuf->getBytesNoCopy()) : nullptr;
                bool gok = (cBase != nullptr && cBuf->getLength() == IGGT_FULL_ARENA_BYTES);
                if (gok) {
                    gok = pool.readData(co.targetID, co.targetOffset, cBase + IGGT_FULL_COLOR_OFFSET,
                                        totBytes, co.targetIsHeapBacking);
                }
                if (gok) {
                    bzero(renderReq, offsetof(IgGtFullRenderRequest, draws));
                    bzero(&renderReq->rt1Format, sizeof(IgGtFullRenderRequest) - offsetof(IgGtFullRenderRequest, rt1Format));
                    const U32 coBpp = co.bpp ? co.bpp : 4u;
                    const bool isF32 = (co.genFormat == GenFmtRGBA32Float && coBpp == 16u);
                    renderReq->width = co.width;
                    renderReq->height = co.height;
                    renderReq->colorFormat = isF32 ? IGGT_SURF_FMT_RGBA32_FLOAT : co.genFormat;
                    renderReq->loadAction = IGGT_LOAD_ACTION_CLEAR;
                    renderReq->clearColor = co.clearBgra;
                    bcopy(co.clearRgbaBits, renderReq->clearColorRgbaBits, 16u);
                    renderReq->rtPitchBytes = co.pitch;
                    renderReq->rtSurfMeta = co.targetSurfMeta;
                    renderReq->flags = IGGT_FULL_FLAG_GPU_CLEAR | IGGT_FULL_FLAG_CLEAR_F32 |
                                       IGGT_FULL_FLAG_RT_TILEY | IGGT_FULL_FLAG_READBACK_COLOR;
                    renderReq->drawCount = 0u;
                    IgGtFullRenderResponse cResp = {};
                    const IOReturn ckr = gt->runFullRenderPass(*renderReq, cResp, cSlot, false);
                    gok = (ckr == kIOReturnSuccess && cResp.width == co.width && cResp.height == co.height);
                    if (gok) {
                        gok = pool.writeData(co.targetID, co.targetOffset, cBase + IGGT_FULL_COLOR_OFFSET,
                                             totBytes, co.targetIsHeapBacking);
                    }
                }
                gt->releaseClientArena(cSlot);
                cArena->release();
                if (!gok) return rfail(16u, co.targetID);
                continue;
            }
            const U32 bpp=co.bpp ? co.bpp : 4u;
            const U32 rowBytes=co.width*bpp;
            if (rowBytes>ExternalScratchBytes || rowBytes>co.pitch) return rfail(1u,rowBytes);
            float rgba[4]={0.0f,0.0f,0.0f,0.0f};
            bcopy(co.clearRgbaBits,rgba,16u);
            if (co.genFormat==GenFmtRGBA16Float) {
                unsigned short px[4]={
                    static_cast<unsigned short>(f32BitsToF16(co.clearRgbaBits[0])),
                    static_cast<unsigned short>(f32BitsToF16(co.clearRgbaBits[1])),
                    static_cast<unsigned short>(f32BitsToF16(co.clearRgbaBits[2])),
                    static_cast<unsigned short>(f32BitsToF16(co.clearRgbaBits[3])),
                };
                for (U32 x=0;x<co.width;++x) bcopy(px,externalScratch+U64(x)*8u,8u);
            } else if (co.genFormat==GenFmtRGBA16Unorm) {
                unsigned short px[4]={
                    static_cast<unsigned short>(floatToUnormN(rgba[0],65535u)),
                    static_cast<unsigned short>(floatToUnormN(rgba[1],65535u)),
                    static_cast<unsigned short>(floatToUnormN(rgba[2],65535u)),
                    static_cast<unsigned short>(floatToUnormN(rgba[3],65535u)),
                };
                for (U32 x=0;x<co.width;++x) bcopy(px,externalScratch+U64(x)*8u,8u);
            } else if (co.genFormat==GenFmtRG32Float || co.genFormat==GenFmtRG32Uint || co.genFormat==GenFmtRG32Sint) {
                for (U32 x=0;x<co.width;++x) bcopy(co.clearRgbaBits,externalScratch+U64(x)*8u,8u);
            } else if ((co.genFormat==GenFmtRGBA32Float && bpp==16u) ||
                       co.genFormat==GenFmtRGBA32Uint || co.genFormat==GenFmtRGBA32Sint) {
                for (U32 x=0;x<co.width;++x) bcopy(co.clearRgbaBits,externalScratch+U64(x)*16u,16u);
            } else {
                U32 fillDw=co.clearBgra;
                packUniformClearDword(rgba[0],rgba[1],rgba[2],rgba[3],
                                      co.clearRgbaBits[0],co.clearRgbaBits[1],
                                      co.clearRgbaBits[2],co.clearRgbaBits[3],
                                      co.genFormat,fillDw);
                for (U32 off=0;off<rowBytes;off+=4u) {
                    const U32 n=(rowBytes-off>=4u) ? 4u : (rowBytes-off);
                    bcopy(&fillDw,externalScratch+off,n);
                }
            }
            bool cok=true;
            if (co.targetIsTileY) {
                const U32 alignedH=(co.height+31u)&~31u;
                if (packedTileLayer(pool.metaOf(co.targetID),co.targetOffset)) {
                    for (U32 y=0;y<co.height && cok;++y)
                        cok=pool.writeTileYRect(co.targetID,0,co.pitch,0u,co.targetOffset/co.pitch+y,
                                                externalScratch,rowBytes,rowBytes,1u,nullptr,0u);
                } else if ((bpp==1u || bpp==2u || bpp==4u || bpp==8u || bpp==16u) &&
                    co.pitch<=ExternalScratchBytes && (co.pitch%16u)==0u) {
                    unsigned char ow[16]={};
                    if (bpp==16u) {
                        bcopy(externalScratch,ow,16u);
                    } else if (bpp==8u) {
                        bcopy(externalScratch,ow,8u);
                        bcopy(externalScratch,ow+8u,8u);
                    } else {
                        const U32 unit=(rowBytes>=4u) ? 4u : bpp;
                        for (U32 k=0u;k<16u;k+=unit) bcopy(externalScratch,ow+k,unit);
                    }
                    for (U32 off=0u;off<co.pitch;off+=16u) bcopy(ow,externalScratch+off,16u);
                    const U32 batchRows=(ExternalScratchBytes/co.pitch>0u) ? (ExternalScratchBytes/co.pitch) : 1u;
                    for (U32 br=1u;br<batchRows;++br) bcopy(externalScratch,externalScratch+U64(br)*co.pitch,co.pitch);
                    for (U32 y=0;y<alignedH && cok;y+=batchRows) {
                        const U32 nr=(alignedH-y<batchRows) ? (alignedH-y) : batchRows;
                        cok=pool.writeData(co.targetID,U64(co.targetOffset)+U64(y)*co.pitch,
                                           externalScratch,nr*co.pitch,co.targetIsHeapBacking);
                    }
                } else {
                    for (U32 y=0;y<co.height && cok;++y)
                        cok=pool.writeTileYRect(co.targetID,co.targetOffset,co.pitch,0u,y,
                                                externalScratch,rowBytes,rowBytes,1u,
                                                externalScratch+rowBytes,ExternalScratchBytes-rowBytes,
                                                co.targetIsHeapBacking);
                }
            } else if (co.pitch==rowBytes && rowBytes<=ExternalScratchBytes) {
                const U32 batchRows=(ExternalScratchBytes/rowBytes>0u) ? (ExternalScratchBytes/rowBytes) : 1u;
                for (U32 br=1u;br<batchRows;++br) bcopy(externalScratch,externalScratch+U64(br)*rowBytes,rowBytes);
                for (U32 y=0;y<co.height && cok;y+=batchRows) {
                    const U32 nr=(co.height-y<batchRows) ? (co.height-y) : batchRows;
                    cok=pool.writeData(co.targetID,U64(co.targetOffset)+U64(y)*co.pitch,
                                       externalScratch,nr*rowBytes,co.targetIsHeapBacking);
                }
            } else if (rowBytes<=ExternalScratchBytes) {
                const U32 batchRows=(ExternalScratchBytes/rowBytes>0u) ? (ExternalScratchBytes/rowBytes) : 1u;
                for (U32 br=1u;br<batchRows;++br) bcopy(externalScratch,externalScratch+U64(br)*rowBytes,rowBytes);
                for (U32 y=0;y<co.height && cok;y+=batchRows) {
                    const U32 nr=(co.height-y<batchRows) ? (co.height-y) : batchRows;
                    cok=pool.writeRows(co.targetID,U64(co.targetOffset)+U64(y)*co.pitch,co.pitch,
                                       externalScratch,rowBytes,rowBytes,nr,co.targetIsHeapBacking);
                }
            } else {
                for (U32 y=0;y<co.height && cok;++y)
                    cok=pool.writeData(co.targetID,U64(co.targetOffset)+U64(y)*co.pitch,
                                       externalScratch,rowBytes,co.targetIsHeapBacking);
            }
            if (!cok) return rfail(16u,co.targetID);
        }
        for (U32 ri=0; ri<plan.resolveCount; ++ri)
            if (!execResolveOp(plan.resolves[ri])) return rfail(19u,ri);
        if (plan.hasPostBlit && plan.postBlit.count) {
            work->plan=plan.postBlit;
            if (!execute(pool)) return rfail(18u,plan.postBlit.count);
        }
        return true;
    }

    constexpr U32 VsBufArenaStart=0x100000u;
    // The final eight vertex records are reserved for backend clear/present quads.
    constexpr U32 dataEnd=IGGT_FULL_MAX_VERTICES*32u;
    auto *vsBufArenaOffs=plan.execVsBufOffs;
    auto *vsExtraBufArenaOffs=plan.execVsExtraBufOffs;
    auto *vsA64ArenaOffs=plan.execVsA64Offs;
    auto *psA64ArenaOffs=plan.execPsA64Offs;
    auto *psBufArenaOffs=plan.execPsBufOffs;
    auto *vsCodeOffs=plan.execVsCodeOffs;
    auto *vsCodeLens=plan.execVsCodeLens;
    auto *psCodeOffs=plan.execPsCodeOffs;
    auto *psCodeLens=plan.execPsCodeLens;
    auto *psReplyFlags=plan.execPsReplyFlags;
    const U32 zeroDraws=(plan.drawCount<=RenderPlan::MaxDraws) ? plan.drawCount : RenderPlan::MaxDraws;
    bzero(vsBufArenaOffs,zeroDraws*sizeof(vsBufArenaOffs[0]));
    bzero(vsExtraBufArenaOffs,zeroDraws*sizeof(vsExtraBufArenaOffs[0]));
    bzero(vsA64ArenaOffs,zeroDraws*sizeof(vsA64ArenaOffs[0]));
    bzero(psA64ArenaOffs,zeroDraws*sizeof(psA64ArenaOffs[0]));
    bzero(psBufArenaOffs,zeroDraws*sizeof(psBufArenaOffs[0]));
    bzero(vsCodeOffs,zeroDraws*sizeof(vsCodeOffs[0]));
    bzero(vsCodeLens,zeroDraws*sizeof(vsCodeLens[0]));
    bzero(psCodeOffs,zeroDraws*sizeof(psCodeOffs[0]));
    bzero(psCodeLens,zeroDraws*sizeof(psCodeLens[0]));
    bzero(psReplyFlags,zeroDraws*sizeof(psReplyFlags[0]));
    U32 localCodeCursor=0;

    // Validate both ordinary and driver-owned views before deriving a pointer.
    // External memory can have a valid length but require readData per access.
    auto bufferView=[&](U32 id,U32 offset,U32 bytes,const unsigned char *&ptr) -> bool {
        U32 length=pool.sizeOf(id);
        const auto *data=length ? pool.bytesOf(id) : pool.driverBytesOf(id,length);
        if (!length || offset>length || bytes>length-offset) return false;
        ptr=data ? data+offset : nullptr;
        return true;
    };
    // Helper: inspect indexed TRISTRIP(5), TRIFAN(6), or LINESTRIP(3) for Metal primitive restart
    // (0xFFFF U16 / 0xFFFFFFFF U32) and compute exact unrolled primitive count across restart-delimited runs.
    auto inspectStrip=[&](const RenderDrawPlan &s, bool &hasRestart, U32 &stripPrims) -> bool {
        hasRestart=false;
        stripPrims=0u;
        if (s.topology!=5u && s.topology!=6u && s.topology!=3u) return true;
        const U32 minRun=(s.topology==3u) ? 2u : 3u;
        if (!s.isIndexed) {
            stripPrims=(s.vertexCount>=minRun) ? (s.vertexCount-(minRun-1u)) : 0u;
            return true;
        }
        const U32 idxSz=(s.ibFormat==2u) ? 4u : 2u;
        const U32 restartVal=(idxSz==4u) ? 0xFFFFFFFFu : 0xFFFFu;
        const unsigned char *ibPtr=nullptr;
        if (!bufferView(s.ibID,s.ibOffset,s.ibBytes,ibPtr)) return false;
        U32 runLen=0u;
        for (U32 vi=0u;vi<s.vertexCount;++vi) {
            const U64 byteOff=(U64(s.vertexStart)+vi)*idxSz;
            if (byteOff+idxSz>s.ibBytes) return false;
            U32 rawIdx=0u;
            if (idxSz==2u) {
                unsigned short v16=0u;
                if (ibPtr) bcopy(ibPtr+byteOff,&v16,2);
                else if (!pool.readData(s.ibID,U64(s.ibOffset)+byteOff,&v16,2,true)) return false;
                rawIdx=v16;
            } else {
                if (ibPtr) bcopy(ibPtr+byteOff,&rawIdx,4);
                else if (!pool.readData(s.ibID,U64(s.ibOffset)+byteOff,&rawIdx,4,true)) return false;
            }
            if (rawIdx==restartVal) { hasRestart=true; runLen=0u; }
            else { ++runLen; if (runLen>=minRun) ++stripPrims; }
        }
        return true;
    };

    // Pre-assign per-pass VS/PS buffer offsets & translate all unique VS/PS shaders BEFORE acquiring the GPU arena.
    auto *stagedA64=plan.execStagedA64;
    U32 stagedA64Cnt=0;
    auto *stagedCode=plan.execStagedCode;
    U32 stagedCodeCnt=0;
    auto *vsCodeIdx=plan.execVsCodeIdx;
    auto *psCodeIdx=plan.execPsCodeIdx;
    auto allocA64Arena=[&](U32 bid, U32 boff, U32 blen, U32 &vsCursor, U32 &outOff, bool exactSlice=false) -> bool {
        if (!bid || !blen) return false;
        for (U32 k=0;k<stagedA64Cnt;++k) {
            const auto &s=stagedA64[k];
            if (s.bid==bid && boff>=s.boff && (boff-s.boff)<=s.blen && blen<=s.blen-(boff-s.boff)) {
                outOff=s.arenaOff+(boff-s.boff);
                return true;
            }
        }
        // For explicit BTI constant/uniform slices (psBuf / vsBuf) <= 16 KiB inside a large ring,
        // stage exact [boff, boff+blen) at baseOff so the GPU VA stays stable across ring offsets
        // and ShaderCache avoids redundant 20 KiB Liquid Glass shader recompilations!
        // For larger buffers or raw A64 pointer pools, reserve [0..fullSz) or a 64 KiB aligned window.
        U32 stageOff=boff, stageLen=blen;
        U32 fullSz=pool.sizeOf(bid);
        if (!fullSz) pool.driverBytesOf(bid,fullSz);
        if (boff>fullSz || blen>fullSz-boff) return false;
        if (!exactSlice) {
            if (boff>0u && fullSz<=131072u && vsCursor+fullSz<=dataEnd) {
                stageOff=0u;
                stageLen=fullSz;
            } else if (fullSz>131072u && blen<=262144u) {
                const U32 wStart=boff & ~65535u;
                const U32 wEnd=(boff+blen+65535u) & ~65535u;
                const U32 clampedEnd=(wEnd<=fullSz) ? wEnd : fullSz;
                if (clampedEnd>=boff+blen && (clampedEnd-wStart)<=262144u &&
                    vsCursor+(clampedEnd-wStart)<=dataEnd) {
                    stageOff=wStart;
                    stageLen=clampedEnd-wStart;
                }
            }
        }
        if (stageLen>dataEnd || vsCursor>dataEnd-stageLen) return false;
        const U32 baseOff=vsCursor;
        vsCursor=(vsCursor+stageLen+63u)&~63u;
        if (stagedA64Cnt<128u) stagedA64[stagedA64Cnt++]={bid,stageOff,stageLen,baseOff};
        outOff=baseOff+(boff-stageOff);
        return true;
    };
    auto translateDedup=[&](const IgGtTranslateJob &job, U32 &outCodeIdx, U32 &outOff, U32 &outLen, U32 &outFlags) -> bool {
        U64 hLo=0, hHi=0;
        if (job.stage==IGGT_TRANS_STAGE_PS && (job.reserved[0] & 16u)) hashTranslateJob(job,hLo,hHi);
        else hashTranslateJobExact(job,hLo,hHi);
        for (U32 k=0;k<stagedCodeCnt;++k) {
            const auto &sc=stagedCode[k];
            if (sc.stage==job.stage && sc.hLo==hLo && sc.hHi==hHi) {
                outCodeIdx=k; outOff=sc.localOff; outLen=sc.len; outFlags=sc.rFlags;
                return true;
            }
        }
        U32 len=0, rf=0;
        // The input length does not bound the translated binary. Both a cache
        // hit and a daemon reply must fit the actual remaining output slice.
        if (localCodeCursor>=RenderCodeBufBytes ||
            !translateShader(job,renderCodeBuf+localCodeCursor,RenderCodeBufBytes-localCodeCursor,len,&rf)) return false;
        outOff=localCodeCursor; outLen=len; outFlags=rf;
        localCodeCursor=(localCodeCursor+len+63u)&~63u;
        if (stagedCodeCnt<512u) {
            outCodeIdx=stagedCodeCnt;
            stagedCode[stagedCodeCnt++]={hLo,hHi,job.stage,outOff,0u,outLen,outFlags};
        } else {
            outCodeIdx=~0u;
        }
        return true;
    };
    U32 vsBufCursor=VsBufArenaStart;
    U32 vertexLimit=VsBufArenaStart;
    U32 drawsInChunk=0u;
    for (U32 d=0;d<plan.drawCount;++d) {
        plan.execChunkBreak[d]=false;
        const auto &src=plan.draws[d];
        if (src.hwElemCount>RenderDrawPlan::MaxHwElems || src.hwVbCount>RenderDrawPlan::MaxHwElems)
            return rfail(2u,d);
        plan.execAttributeVertices[d]=0u;
        if (src.passStart || drawsInChunk>=IGGT_FULL_MAX_DRAWS || vertexLimit!=VsBufArenaStart) {
            if (!src.passStart)
                plan.execChunkBreak[d]=true; // Wave 119: prevent DATA arena aliasing if chunk 0 splits before draw 64!
            vertexLimit=vsBufCursor=VsBufArenaStart;
            stagedA64Cnt=0;
            drawsInChunk=0u;
        }
    retryDrawBufs:
        auto trySplitChunk=[&]() -> bool {
            if (!drawsInChunk) {
                // A single draw can need more than half the DATA region for
                // attributes/uniforms. Reserve just its emitted vertices, then
                // isolate this draw so no following allocation can overlap it.
                if (vertexLimit!=VsBufArenaStart) return false;
                bool restart=false; U32 prims=0;
                if (!inspectStrip(src,restart,prims)) return false;
                const U32 n=src.instanceCount ? src.instanceCount : 1u;
                const bool strip=src.topology==3u || src.topology==5u || src.topology==6u;
                const U64 count=U64(n)*(strip && (n>1u || restart) ? U64(prims)*(src.topology==3u ? 2u : 3u) : src.vertexCount);
                if (!count || count>=VsBufArenaStart/32u) return false;
                const U32 smaller=(U32(count)*32u+63u)&~63u;
                if (smaller>=VsBufArenaStart) return false;
                vertexLimit=smaller;
            }
            plan.execChunkBreak[d]=true;
            vsBufCursor=vertexLimit;
            stagedA64Cnt=0;
            drawsInChunk=0u;
            return true;
        };
        U32 vsBufVa=0;
        const U32 e0Grfs=src.hwElemMask ? (src.hwElemMask & 0xFu) : 4u;
        const U32 e1Grfs=src.hwElemMask ? ((src.hwElemMask >> 4) & 0xFu) : 4u;
        const bool needHwA64=(src.isHwVertexFetch &&
                              (src.hwElemCount>=3u ||
                               (src.hwElemCount==2u && (src.vsConstGrfs==0u || src.vsConstGrfs>2u || e0Grfs!=4u || e1Grfs==5u)) ||
                               (src.hwElemCount==1u && (src.vsConstGrfs==0u || src.vsConstGrfs>2u || e0Grfs==5u))));
        U32 vsExtraBufVa[7]={};
        U32 vsExtraBufBtiArr[7]={};
        U32 vsExtraCnt=0u;
        if (needHwA64) {
            bool hasRestart=false; U32 stripPrims=0u;
            if (!inspectStrip(src,hasRestart,stripPrims)) return rfail(2u,d);
            const U32 instCnt=src.instanceCount ? src.instanceCount : 1u;
            const bool unroll=((src.topology==5u || src.topology==6u || src.topology==3u) && (instCnt>1u || hasRestart));
            const U32 vertsPerPrim=(src.topology==3u) ? 2u : 3u;
            const U32 perInstVerts=unroll ? (stripPrims*vertsPerPrim) : src.vertexCount;
            const U32 recBytes=(src.hwElemCount>4u) ? 128u : 64u;
            const U64 totalVerts64=U64(perInstVerts)*instCnt;
            const U32 vDiag=((src.topology & 0xFu)<<28) | ((src.hwElemCount & 0xFu)<<24) | (U32(totalVerts64) & 0xFFFFFFu);
            if (!totalVerts64 || totalVerts64>IGGT_FULL_MAX_VERTICES) return rfail(3u,vDiag);
            if (totalVerts64*U64(recBytes)>U64(dataEnd-vsBufCursor)) {
                if (trySplitChunk()) goto retryDrawBufs;
                return rfail(3u,vDiag);
            }
            const U32 unpackedBytes=U32(totalVerts64*U64(recBytes));
            plan.execAttributeVertices[d]=U32(totalVerts64);
            vsBufArenaOffs[d]=vsBufCursor;
            vsBufVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+vsBufCursor;
            vsBufCursor=(vsBufCursor+unpackedBytes+63u)&~63u;
            // Wave 131: When needHwA64==true, vsBufVa holds the unpacked HW vertex buffer for
            // L_IGGT_VS_HW_A64_PROLOGUE, while any VS storage/uniform BTI buffers (src.vsBufID +
            // src.vsExtraBuf[0..5], e.g. Apple Maps VectorKit BTI 1 color palette!) MUST ALSO be
            // staged into vsExtraBufArenaOffs[d][0..6] and passed via curbe[] so VS BTI reads
            // never alias the unpacked vertex buffer!
            if (src.vsBufID && src.vsBufBytes) {
                U32 vsBufLen=pool.sizeOf(src.vsBufID);
                if (!vsBufLen) pool.driverBytesOf(src.vsBufID,vsBufLen);
                if (!vsBufLen) return rfail(4u,src.vsBufBytes);
                if (!allocA64Arena(src.vsBufID,src.vsBufOffset,src.vsBufBytes,vsBufCursor,vsExtraBufArenaOffs[d][0],true)) {
                    if (trySplitChunk()) goto retryDrawBufs;
                    return rfail(4u,src.vsBufBytes);
                }
                vsExtraBufVa[0]=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+vsExtraBufArenaOffs[d][0];
                vsExtraBufBtiArr[0]=src.vsBufBti;
                vsExtraCnt=1u;
            }
            for (U32 ev=0u;ev<src.vsExtraBufCount && vsExtraCnt<7u;++ev) {
                if (src.vsExtraBufID[ev] && src.vsExtraBufBytes[ev]) {
                    if (!allocA64Arena(src.vsExtraBufID[ev],src.vsExtraBufOffset[ev],src.vsExtraBufBytes[ev],
                                       vsBufCursor,vsExtraBufArenaOffs[d][vsExtraCnt],true)) {
                        if (trySplitChunk()) goto retryDrawBufs;
                        return rfail(4u,src.vsExtraBufBytes[ev]);
                    }
                    vsExtraBufVa[vsExtraCnt]=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+vsExtraBufArenaOffs[d][vsExtraCnt];
                    vsExtraBufBtiArr[vsExtraCnt]=src.vsExtraBufBti[ev];
                    ++vsExtraCnt;
                }
            }
        } else {
            if (src.vsBufID && src.vsBufBytes) {
                U32 vsBufLen=pool.sizeOf(src.vsBufID);
                if (!vsBufLen) pool.driverBytesOf(src.vsBufID,vsBufLen);
                if (!vsBufLen) return rfail(4u,src.vsBufBytes);
                if (!allocA64Arena(src.vsBufID,src.vsBufOffset,src.vsBufBytes,vsBufCursor,vsBufArenaOffs[d],true)) {
                    if (trySplitChunk()) goto retryDrawBufs;
                    return rfail(4u,src.vsBufBytes);
                }
                vsBufVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+vsBufArenaOffs[d];
            }
            for (U32 ev=0u;ev<src.vsExtraBufCount && ev<7u;++ev) {
                if (src.vsExtraBufID[ev] && src.vsExtraBufBytes[ev]) {
                    if (!allocA64Arena(src.vsExtraBufID[ev],src.vsExtraBufOffset[ev],src.vsExtraBufBytes[ev],
                                       vsBufCursor,vsExtraBufArenaOffs[d][ev],true)) {
                        if (trySplitChunk()) goto retryDrawBufs;
                        return rfail(4u,src.vsExtraBufBytes[ev]);
                    }
                    vsExtraBufVa[ev]=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+vsExtraBufArenaOffs[d][ev];
                    vsExtraBufBtiArr[ev]=src.vsExtraBufBti[ev];
                    vsExtraCnt=ev+1u;
                }
            }
        }
        for (U32 ai=0;ai<src.vsA64Count && ai<RenderDrawPlan::MaxA64Bufs;++ai) {
            if (!allocA64Arena(src.vsA64BufID[ai],src.vsA64BufOff[ai],src.vsA64BufBytes[ai],
                               vsBufCursor,vsA64ArenaOffs[d][ai])) {
                if (trySplitChunk()) goto retryDrawBufs;
                return rfail(5u,src.vsA64BufBytes[ai]);
            }
        }
        for (U32 ai=0;ai<src.psA64Count && ai<RenderDrawPlan::MaxA64Bufs;++ai) {
            if (!allocA64Arena(src.psA64BufID[ai],src.psA64BufOff[ai],src.psA64BufBytes[ai],
                               vsBufCursor,psA64ArenaOffs[d][ai])) {
                if (trySplitChunk()) goto retryDrawBufs;
                return rfail(6u,src.psA64BufBytes[ai]);
            }
        }
        U32 psBufVa[RenderDrawPlan::MaxPsBufs]={};
        bool anyPsBti=false;
        for (U32 pb=0;pb<RenderDrawPlan::MaxPsBufs;++pb) {
            if (src.psBufBti[pb]) anyPsBti=true;
            if (src.psBufID[pb] && src.psBufBytes[pb]) {
                if (!allocA64Arena(src.psBufID[pb],src.psBufOffset[pb],src.psBufBytes[pb],
                                   vsBufCursor,psBufArenaOffs[d][pb],true)) {
                    if (trySplitChunk()) goto retryDrawBufs;
                    return rfail(7u,src.psBufBytes[pb]);
                }
                psBufVa[pb]=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+psBufArenaOffs[d][pb];
            }
        }
        plan.execVertexLimit[d]=vertexLimit;
        ++drawsInChunk;
        // Translate VS (deduplicated within submission)
        bzero(scratchJob,offsetof(IgGtTranslateJob,gen11));
        scratchJob->stage=IGGT_TRANS_STAGE_VS;
        scratchJob->gen11Bytes=src.vsBytes;
        scratchJob->constGrfs=src.vsConstGrfs;
        scratchJob->sbeAttrs=0u; // VS never consumes sbeAttrs (avoids spurious ShaderCache splits!)
        scratchJob->vsBufBaseVa=vsBufVa;
        scratchJob->vsBufBti=(needHwA64 && vsExtraCnt) ? 0xFFFFFFFFu : src.vsBufBti;
        scratchJob->reserved[0]=(src.isHwVertexFetch ? 1u : 0u) | (src.vsA64Count ? 2u : 0u);
        scratchJob->reserved[1]=src.hwElemCount;
        scratchJob->reserved[2]=src.hwElemMask;
        if (vsExtraCnt) {
            if (vsExtraCnt > 3u) {
                scratchJob->curbeDwords=16u;
                for (U32 ev=0u;ev<vsExtraCnt && ev<7u;++ev) {
                    scratchJob->curbe[ev]=vsExtraBufVa[ev];
                    scratchJob->curbe[8u+ev]=vsExtraBufBtiArr[ev];
                }
            } else {
                scratchJob->curbeDwords=8u;
                for (U32 ev=0u;ev<vsExtraCnt && ev<3u;++ev) {
                    scratchJob->curbe[ev]=vsExtraBufVa[ev];
                    scratchJob->curbe[4u+ev]=vsExtraBufBtiArr[ev];
                }
            }
        }
        const unsigned char *vsPtr=src.vsBigOff ? (plan.bigShaderPool+(src.vsBigOff-1u)) : src.vs;
        bcopy(vsPtr,scratchJob->gen11,src.vsBytes);
        U32 vsFlagsUnused=0;
        if (!translateDedup(*scratchJob,vsCodeIdx[d],vsCodeOffs[d],vsCodeLens[d],vsFlagsUnused))
            return rfail(8u,src.vsBytes);
        if (src.noPs) { psCodeIdx[d]=~0u; continue; }

        // Translate PS (pack up to 4 Apple texture BTIs into scratchJob->psTexBti; deduplicated within submission)
        bzero(scratchJob,offsetof(IgGtTranslateJob,gen11));
        scratchJob->stage=IGGT_TRANS_STAGE_PS;
        scratchJob->gen11Bytes=src.psBytes;
        scratchJob->constGrfs=src.psConstGrfs;
        scratchJob->sbeAttrs=src.sbeAttrs;
        U32 packedTexBti=(src.psTexBti & 0xFFu);
        for (U32 et=0;et<src.psExtraTexCount && et<3u;++et)
            packedTexBti |= ((src.psExtraTex[et].bti & 0xFFu) << ((et + 1u) * 8u));
        U32 packedExtraTexBti=0u;
        for (U32 et=3u;et<src.psExtraTexCount && et<5u;++et)
            packedExtraTexBti |= ((src.psExtraTex[et].bti & 0xFFu) << ((et - 3u) * 8u));
        const bool rt1Allowed=rt1BootMode==1u;
        const bool rt1Active = (rt1Allowed && !src.hasDepth && src.hasRt1);
        bool hasHighBti = (src.psTexBti >= 32u);
        for (U32 et = 0u; et < src.psExtraTexCount && et < 15u; ++et)
            if (src.psExtraTex[et].bti >= 32u) hasHighBti = true;
        for (U32 pb = 0u; pb < RenderDrawPlan::MaxPsBufs && pb < 8u; ++pb)
            if (src.psBufID[pb] && src.psBufBytes[pb] && src.psBufBti[pb] >= 32u) hasHighBti = true;
        const bool wantNativePsBti = (src.psBytes > 32768u) || hasHighBti || src.hasVsTex || (src.psExtraTexCount > 5u);
        const bool want16Samplers  = (src.psSamplerRawCount > 4u);
        auto checkCanIdentityBti = [&]() -> bool {
            if (src.psTexID && (!src.psTexBti || src.psTexBti >= 63u || (rt1Active && src.psTexBti == 2u)))
                return false;
            for (U32 et = 0u; et < src.psExtraTexCount && et < 15u; ++et) {
                const U32 eb = src.psExtraTex[et].bti;
                if (!eb || eb >= 63u || (rt1Active && eb == 2u)) return false;
            }
            for (U32 pb = 0u; pb < RenderDrawPlan::MaxPsBufs && pb < 8u; ++pb) {
                if (src.psBufID[pb] && src.psBufBytes[pb]) {
                    const U32 bb = src.psBufBti[pb];
                    if (!bb || bb >= 63u || (rt1Active && bb == 2u)) return false;
                }
            }
            return true;
        };
        bool canIdentityBti = wantNativePsBti && checkCanIdentityBti();
        scratchJob->psTexBti = canIdentityBti ? 0u : packedTexBti;
        scratchJob->reserved[0]=(src.psA64Count ? 2u : 0u) | (src.psSimd16 ? 4u : 0u) |
                                (rt1Active ? 8u : 0u) |
                                (wantNativePsBti ? 16u : 0u) | (want16Samplers ? 32u : 0u) |
                                (canIdentityBti ? 64u : 0u);
        scratchJob->reserved[2]=canIdentityBti ? (src.psAttrStartGrf & 0xFFFFu)
                                               : ((src.psAttrStartGrf & 0xFFFFu) | (packedExtraTexBti << 16u));
        bool anyExtraPsBti=false;
        for (U32 pb=4u;pb<RenderDrawPlan::MaxPsBufs && pb<8u;++pb)
            if (src.psBufBti[pb] || psBufVa[pb]) anyExtraPsBti=true;
        if (canIdentityBti) {
            scratchJob->curbeDwords=0u;
        } else {
            scratchJob->curbeDwords=anyExtraPsBti ? 16u : (anyPsBti ? 8u : 2u);
            scratchJob->curbe[0]=psBufVa[0];
            scratchJob->curbe[1]=psBufVa[1];
            if (anyExtraPsBti) {
                for (U32 pb=0u;pb<RenderDrawPlan::MaxPsBufs && pb<8u;++pb) {
                    scratchJob->curbe[pb]=psBufVa[pb];
                    scratchJob->curbe[8u+pb]=src.psBufBti[pb];
                }
            } else if (anyPsBti) {
                scratchJob->curbe[2]=psBufVa[2];
                scratchJob->curbe[3]=psBufVa[3];
                scratchJob->curbe[4]=src.psBufBti[0];
                scratchJob->curbe[5]=src.psBufBti[1];
                scratchJob->curbe[6]=src.psBufBti[2];
                scratchJob->curbe[7]=src.psBufBti[3];
            }
        }
        const unsigned char *psPtr=src.psBigOff ? (plan.bigShaderPool+(src.psBigOff-1u)) : src.ps;
        bcopy(psPtr,scratchJob->gen11,src.psBytes);
        bool usedNativeBti = wantNativePsBti;
        if (!translateDedup(*scratchJob,psCodeIdx[d],psCodeOffs[d],psCodeLens[d],psReplyFlags[d])) {
            bool retryOk = false;
            if (!wantNativePsBti) {
                const bool retryId = checkCanIdentityBti();
                if (retryId) {
                    scratchJob->psTexBti = 0u;
                    scratchJob->curbeDwords = 0u;
                    scratchJob->reserved[2] = (src.psAttrStartGrf & 0xFFFFu);
                }
                scratchJob->reserved[0] |= 16u | 32u | (retryId ? 64u : 0u);
                if (translateDedup(*scratchJob,psCodeIdx[d],psCodeOffs[d],psCodeLens[d],psReplyFlags[d])) {
                    usedNativeBti = true;
                    canIdentityBti = retryId;
                    retryOk = true;
                }
            } else if (!want16Samplers) {
                scratchJob->reserved[0] |= 32u;
                if (translateDedup(*scratchJob,psCodeIdx[d],psCodeOffs[d],psCodeLens[d],psReplyFlags[d]))
                    retryOk = true;
            }
            if (!retryOk) {
                if (src.missingTexDiag) setProperty("NativeLastMissingTexDiag",src.missingTexDiag,32);
                return rfail(9u,src.psBytes);
            }
        }
        if (usedNativeBti) psReplyFlags[d] |= 0x00000010u;
        if (canIdentityBti) psReplyFlags[d] |= 0x00000020u;
    }

    SInt32 slot=-1;
    IOMemoryDescriptor *arena=acquirePrivateArena(slot);
    if (!arena) return rfail(10u,0u);
    if (slot>1) ++concurrentArenaUses;
    auto *buffer=OSDynamicCast(IOBufferMemoryDescriptor,arena);
    auto *base=buffer ? static_cast<unsigned char *>(buffer->getBytesNoCopy()) : nullptr;
    bool ok=(base!=nullptr && buffer->getLength()==IGGT_FULL_ARENA_BYTES);

    // Execute one Stage 4 render pass per consecutive pass group [pStart .. groupEnd),
    // chunking groups with > IGGT_FULL_MAX_DRAWS draws into continuation passes that
    // preserve COLOR_OFFSET and DEPTH_OFFSET in-arena across chunks.
    U32 groupEnd=0u;
    bool groupPassDepth=false;
    bool groupPassStencil=false;
    U32 copyX=0u, copyY=0u, copyW=0u, copyH=0u;
    U32 nextResolve=0u;
    // Only the high texture window survives a change of attachments. Keep
    // immutable images across passes in this one command buffer and slot.
    // Never carry any entry across submissions, resolves or UAV writes.
    bool reuseImages=false;
    if (!plan.resolveCount) {
        for (U32 i=1;i<plan.drawCount;++i) if (plan.draws[i].passStart) { reuseImages=true; break; }
    }
    static_assert(ExternalScratchBytes>=ResidentPageCheck::ScratchBytes,"resident alias scratch");
    ResidentPageCheck proof(externalScratch,surfaces);
    planResidentColors(pool,plan,&proof);
    disjointSamples+=proof.checked;
    uncertainSamples+=proof.uncertain;
    U32 retainedCount=plan.residentCount,retainedEnd=plan.residentEnd;
#ifndef IGGT_NATIVE_HOST_TEST
    U32 timingCount=0;
    U32 inputCount=0;
#endif
    // The only reusable external object is a *copy* of an IOSurface in the
    // current submission. Do not retain any CPU mapping. A volatile, empty or
    // unqueryable descriptor must go back through the normal guarded path.
    auto stableSurface=[&](U32 id) {
        if (!id || id>pool.bufferCount) return false;
        const auto &b=pool.buffers[id-1u];
        if (!b.isIOSurface || !b.map.surface || b.externalData) return false;
        auto *md=b.map.surface->getMemoryDescriptor();
        IOOptionBits state=0;
        return md && md->setPurgeable(kIOMemoryPurgeableKeepCurrent,&state)==kIOReturnSuccess &&
               state==kIOMemoryPurgeableNonVolatile;
    };
    while (ok && nextResolve<plan.resolveCount && plan.resolves[nextResolve].afterDrawCount==0u) {
        if (!execResolveOp(plan.resolves[nextResolve])) { ok=false; rfail(19u,nextResolve); }
        ++nextResolve;
    }
    for (U32 pStart=0;pStart<plan.drawCount && ok; ) {
#ifndef IGGT_NATIVE_HOST_TEST
        U64 stageStart=0; clock_get_uptime(&stageStart);
#endif
        const bool isCont=(pStart<groupEnd);
        if (!isCont) {
            groupEnd=pStart+1u;
            while (groupEnd<plan.drawCount && !plan.draws[groupEnd].passStart) ++groupEnd;
            groupPassDepth=false;
            groupPassStencil=false;
            const auto &rt=plan.draws[pStart];
            // A tiled LOAD may use whole 4 KiB tiles covering the union. Keep
            // the complete allocation for mip chains, clears and feedback.
            bool clipped=!rt.doClear && (!rt.targetIsTileY || !(rt.targetSurfMeta&0x000f000fu));
            U32 left=rt.targetWidth, top=rt.targetHeight, right=0, bottom=0;
            for (U32 d=pStart;d<groupEnd;++d) {
                // Compute one inclusive-scissor union for the entire group,
                // including chunks that haven't been submitted yet.
                const auto &draw=plan.draws[d];
                if (!draw.scissorEnable || draw.doClear || draw.psHasUav ||
                    (psReplyFlags[d]&IGGT_TRANS_REPLY_FLAG_RT_READ) ||
                    draw.scissorMaxX>=rt.targetWidth || draw.scissorMaxY>=rt.targetHeight ||
                    draw.scissorMinX>draw.scissorMaxX || draw.scissorMinY>draw.scissorMaxY) clipped=false;
                if (clipped) {
                    if (draw.scissorMinX<left) left=draw.scissorMinX;
                    if (draw.scissorMinY<top) top=draw.scissorMinY;
                    if (draw.scissorMaxX+1u>right) right=draw.scissorMaxX+1u;
                    if (draw.scissorMaxY+1u>bottom) bottom=draw.scissorMaxY+1u;
                }
                if (plan.draws[d].hasDepth || plan.draws[d].depthTestEnable || plan.draws[d].depthWriteEnable)
                    groupPassDepth=true;
                if (plan.draws[d].hasStencil || (plan.draws[d].stencilDw1 & 0x0Cu)!=0u)
                    groupPassStencil=true;
            }
            copyX=clipped ? left : 0u; copyY=clipped ? top : 0u;
            copyW=clipped ? right-left : rt.targetWidth; copyH=clipped ? bottom-top : rt.targetHeight;
            if (copyW<rt.targetWidth || copyH<rt.targetHeight) ++clippedLoads;
        }
        U32 pEnd=(groupEnd-pStart>IGGT_FULL_MAX_DRAWS) ? (pStart+IGGT_FULL_MAX_DRAWS) : groupEnd;
        U32 surfRecords=0u;
        for (U32 cd=pStart; cd<pEnd; ++cd) {
            if (cd!=pStart && plan.execChunkBreak[cd]) { pEnd=cd; break; }
            // At most one 64-entry binding table plus one 64-byte state for
            // each high texture and native buffer. Cache hits can only lower it.
            const auto &draw=plan.draws[cd];
            U32 need=4u+(draw.psExtraTexCount>5u ? draw.psExtraTexCount-5u : 0u);
            if (psReplyFlags[cd]&0x10u) {
                for (U32 pb=0;pb<RenderDrawPlan::MaxPsBufs;++pb)
                    if (draw.psBufID[pb] && draw.psBufBytes[pb]) ++need;
            }
            if (draw.psExtraTexCount>15u) { rfail(14u,draw.psExtraTexCount); ok=false; break; }
            if (need>IGGT_FULL_SURF_BUDGET-surfRecords) { pEnd=cd; break; }
            surfRecords+=need;
        }
        if (!ok) break;
        bool isLastChunk=(pEnd==groupEnd);
        const auto &first=plan.draws[pStart];
        RenderPlan::Resident *resident=nullptr;
        U32 residentBit=0u;
        for (U32 k=0;k<plan.residentCount;++k) {
            auto &c=plan.resident[k];
            const bool writing=first.targetID==c.id;
            if (writing) { resident=&c; residentBit=1u<<k; }
            // Reserve the image unconditionally but expose it to samplers
            // only after its first writer and never while it is the target.
            plan.execStagedTex[k].src.id=(!writing && pStart>c.firstDraw) ? c.id : 0u;
        }
        U32 rtBackingLen=pool.sizeOf(first.targetID);
        if (!rtBackingLen && first.targetIsHeapBacking) pool.driverBytesOf(first.targetID,rtBackingLen);
        if (!rtBackingLen) { ok=false; break; }

        const U32 chunkDrawCap=(pEnd > pStart) ? (pEnd - pStart) : 0u;
        bzero(renderReq,offsetof(IgGtFullRenderRequest,draws)+chunkDrawCap*sizeof(IgGtFullDrawCmd));
        bzero(&renderReq->rt1Format,sizeof(IgGtFullRenderRequest)-offsetof(IgGtFullRenderRequest,rt1Format));
        const bool passDepth=groupPassDepth;
        const bool rt1ExecAllowed=rt1BootMode==1u;
        const bool passRt1=(rt1ExecAllowed && !passDepth && first.hasRt1);
        const U32 rt1Bpp=passRt1 ? (first.rt1Bpp ? first.rt1Bpp : 4u) : 0u;
        const bool isRt1Rgba32f=(passRt1 && first.rt1GenFormat==GenFmtRGBA32Float && rt1Bpp==16u);
        const U32 rt1Fmt=passRt1 ? (isRt1Rgba32f ? IGGT_SURF_FMT_RGBA32_FLOAT : first.rt1GenFormat) : 0u;
        const bool rt1TileY=(passRt1 && first.rt1IsTileY);
        const U32 rt1SurfMeta=rt1TileY ? (first.rt1SurfMeta ? first.rt1SurfMeta : 0x80005100u) : 0u;
        const U32 rt1Lod=rt1TileY ? (rt1SurfMeta & 0xFu) : 0u;
        const U32 rt1MipsM1=rt1TileY ? ((rt1SurfMeta >> 16) & 0xFu) : 0u;
        const U32 rt1Valign=rt1TileY ? ((rt1SurfMeta >> 14) & 3u) : 1u;
        const U32 rt1TotalMips=(rt1MipsM1+1u > rt1Lod+1u) ? (rt1MipsM1+1u) : (rt1Lod+1u);
        const U32 rt1TotalRows=passRt1 ? (rt1TileY ? planTileYMipTotalRows(first.targetHeight,rt1TotalMips,rt1Valign) : first.targetHeight) : 0u;
        const U32 rt1ArenaPitch=passRt1 ? (rt1TileY ? first.rt1Pitch : U32((U64(first.targetWidth)*rt1Bpp+127u)&~127u)) : 0u;
        const U32 rt1TotalBytes=passRt1 ? U32(U64(rt1TotalRows)*rt1ArenaPitch) : 0u;
        const U32 rt1ArenaBytes=passRt1 ? ((rt1TotalBytes+4095u)&~4095u) : 0u;

        const U32 rtBpp=first.targetBpp ? first.targetBpp : 4u;
        const bool rtTileY=first.targetIsTileY;
        const bool packedRt=rtTileY && packedTileLayer(pool.metaOf(first.targetID),first.targetOffset);
        const bool packedRt1=rt1TileY && packedTileLayer(pool.metaOf(first.rt1ID),first.rt1Offset);
        const U32 rtSurfMeta=rtTileY ? (first.targetSurfMeta ? first.targetSurfMeta : 0x80005100u) : 0u;
        const U32 rtLod=rtTileY ? (rtSurfMeta & 0xFu) : 0u;
        const U32 rtMipsM1=rtTileY ? ((rtSurfMeta >> 16) & 0xFu) : 0u;
        const U32 rtValign=rtTileY ? ((rtSurfMeta >> 14) & 3u) : 1u;
        const U32 rtTotalMips=(rtMipsM1+1u > rtLod+1u) ? (rtMipsM1+1u) : (rtLod+1u);
        const U32 rtTotalRows=rtTileY ? planTileYMipTotalRows(first.targetHeight,rtTotalMips,rtValign) : first.targetHeight;
        U32 rtArenaPitch=rtTileY
            ? first.targetPitch
            : ((first.targetWidth<=1920u && U64(first.targetWidth)*rtBpp<=IGGT_FULL_PITCH_BYTES)
                ? IGGT_FULL_PITCH_BYTES
                : U32((U64(first.targetWidth)*rtBpp+127u)&~127u));
        const U32 rtTotalBytes=U32(U64(rtTotalRows)*rtArenaPitch);
        U32 copyRowBytes=copyW*rtBpp,copyRows=copyH;
        U32 resourcePitch=first.targetPitch,arenaPitch=rtArenaPitch;
        U64 resourceOffset=first.targetOffset+U64(copyY)*resourcePitch+copyX*rtBpp;
        U32 arenaOffset=IGGT_FULL_COLOR_OFFSET+copyY*arenaPitch+copyX*rtBpp;
        if (rtTileY) {
            const bool partial=!packedRt && (copyW<first.targetWidth || copyH<first.targetHeight);
            if (partial) {
                const U32 left=(copyX*rtBpp)&~127u;
                const U32 right=((copyX+copyW)*rtBpp+127u)&~127u;
                const U32 top=copyY&~31u, bottom=(copyY+copyH+31u)&~31u;
                if (left>=right || right>rtArenaPitch || top>=bottom || bottom>rtTotalRows) {
                    rfail(11u,first.targetID); ok=false; break;
                }
                const U32 tileOffset=top*rtArenaPitch+left*32u;
                resourceOffset=U64(first.targetOffset)+tileOffset;
                arenaOffset=IGGT_FULL_COLOR_OFFSET+tileOffset;
                resourcePitch=arenaPitch=rtArenaPitch*32u;
                copyRowBytes=(right-left)*32u; copyRows=(bottom-top)/32u;
                if (!isCont) {
                    ++clippedTileLoads;
                    avoidedTileBytes+=2ull*(rtTotalBytes-U64(copyRows)*copyRowBytes);
                }
            } else {
                resourceOffset=first.targetOffset; arenaOffset=IGGT_FULL_COLOR_OFFSET;
                resourcePitch=arenaPitch=copyRowBytes=rtTotalBytes; copyRows=1u;
            }
        }
        const U32 colorArenaEnd=(rtTotalBytes+4095u)&~4095u;
        const U32 depthPitch=first.targetWidth<=1920u ? IGGT_FULL_PITCH_BYTES : ((first.targetWidth*4u+127u)&~127u);
        const U32 depthBytes=passDepth ? depthPitch*((first.targetHeight+31u)&~31u) : rt1ArenaBytes;
        const bool passStencil=stencilBootEnabled && groupPassStencil;
        const U32 sBytes=passStencil ? ((first.targetWidth+127u)&~127u)*((first.targetHeight+31u)&~31u) : 0u;
        const bool hasAux=passDepth || passRt1;
        const U32 lowEnd=hasAux ? IGGT_FULL_DEPTH_OFFSET+depthBytes : colorArenaEnd;
        const bool highAux=(hasAux && (first.targetHeight>IGGT_FULL_MAX_HEIGHT || depthBytes>IGGT_FULL_DEPTH_BYTES)) ||
                           colorArenaEnd>(hasAux ? IGGT_FULL_COLOR_BYTES : IGGT_FULL_TEX_OFFSET) ||
                           U64(lowEnd)+sBytes>IGGT_FULL_DATA_OFFSET;
        if (highAux && (first.targetWidth>IGGT_FULL_MAX_WIDTH || first.targetHeight>IGGT_FULL_MAX_TALL_HEIGHT ||
                        colorArenaEnd>IGGT_FULL_DATA_OFFSET || depthBytes>IGGT_FULL_HIGH_AUX_BYTES ||
                        sBytes>IGGT_FULL_HIGH_STENCIL_BYTES)) { rfail(11u,first.targetID); ok=false; break; }
        const U32 auxOffset=igGtFullAuxOffset(highAux ? IGGT_FULL_FLAG_HIGH_AUX : 0u);
        const U32 stencilOff=highAux ? IGGT_FULL_HIGH_STENCIL_OFFSET : lowEnd;
        U32 texArenaOff=highAux ? IGGT_FULL_LARGE_TEX_OFFSET : lowEnd+sBytes;
        U32 texArenaCap=highAux ? IGGT_FULL_HIGH_TEX_BYTES : IGGT_FULL_DATA_OFFSET-texArenaOff;
        // A single draw may need several full-resolution surfaces at once.
        // Choose a disjoint backing region before copying any of its inputs.
        U32 probeCount=0,probeCursor=0;
        if (highAux) {
            // A previous pass could have stored sampled images in the pages
            // now occupied by depth or stencil. Evict before loading RT1.
            if (retainedEnd>texArenaCap) { retainedCount=plan.residentCount; retainedEnd=plan.residentEnd; }
            ++largeTexturePasses;
        } else if (reuseImages || (first.psTexID && !planDrawTextures(plan,first,texArenaCap,probeCount,probeCursor))) {
            texArenaOff=IGGT_FULL_LARGE_TEX_OFFSET;
            texArenaCap=IGGT_FULL_LARGE_TEX_BYTES;
            ++largeTexturePasses;
        }
        const bool isRtRgba32f=(first.targetGenFormat==GenFmtRGBA32Float && rtBpp==16u);
        const bool doClear=(!isCont && first.doClear);
        const bool doClearRt1=(passRt1 && !isCont && first.doClearRt1);
        renderReq->width=first.targetWidth;
        renderReq->height=first.targetHeight;
        renderReq->colorFormat=isRtRgba32f ? IGGT_SURF_FMT_RGBA32_FLOAT : first.targetGenFormat;
        renderReq->loadAction=doClear ? IGGT_LOAD_ACTION_CLEAR : IGGT_LOAD_ACTION_LOAD;
        // Use CLEAR_F32 for HDR/float/10-bit/16-bit/sRGB targets where 8-bit clearBgra loses
        // precision; keep centered clearBgra for linear BGRA8/RGBA8 UNORM so half-integer floats
        // like 0.1f (25.5/255) never round down -1 LSB across VS->SBE quad interpolation.
        const bool useClearF32=(doClear && first.hasClearRgba &&
                                (isRtRgba32f ||
                                 (first.targetGenFormat!=0u &&
                                  first.targetGenFormat!=GenFmtBGRA8Unorm &&
                                  first.targetGenFormat!=GenFmtRGBA8Unorm)));
        renderReq->clearColor=first.clearBgra;
        if (useClearF32)
            bcopy(first.clearRgbaBits,renderReq->clearColorRgbaBits,16u);
        renderReq->clearDepthBits=first.clearDepthBits;
        if (rtTileY) {
            renderReq->rtPitchBytes=rtArenaPitch;
            renderReq->rtSurfMeta=rtSurfMeta;
        }
        if (passRt1) {
            renderReq->rt1Format=rt1Fmt;
            if (doClearRt1) bcopy(first.clearRt1RgbaBits,renderReq->clearRt1RgbaBits,16u);
            if (rt1TileY) {
                renderReq->rt1PitchBytes=rt1ArenaPitch;
                renderReq->rt1SurfMeta=rt1SurfMeta;
            }
        }
        if (passStencil) renderReq->stencilOffset=stencilOff;
        renderReq->texBaseOffset=texArenaOff;
        renderReq->texPoolBytesOverride=texArenaCap;
        renderReq->flags=(doClear ? IGGT_FULL_FLAG_GPU_CLEAR : 0u) |
                         (highAux ? IGGT_FULL_FLAG_HIGH_AUX : 0u) |
                         (useClearF32 ? IGGT_FULL_FLAG_CLEAR_F32 : 0u) |
                         (passDepth ? IGGT_RENDER_FLAG_DEPTH_ENABLE : 0u) |
                         (passRt1 ? (IGGT_FULL_FLAG_RT1_ENABLE | IGGT_FULL_FLAG_READBACK_RT1) : 0u) |
                         (doClearRt1 ? IGGT_FULL_FLAG_RT1_CLEAR : 0u) |
                         (passStencil ? IGGT_FULL_FLAG_STENCIL_ENABLE : 0u) |
                         (rtTileY ? IGGT_FULL_FLAG_RT_TILEY : 0u) |
                         (rt1TileY ? IGGT_FULL_FLAG_RT1_TILEY : 0u) |
                         IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_FLUSH_CODE;
        // Defer the color LOAD until all sampled images and any chunk split
        // have been determined. The backing is unchanged during staging.
        if (passRt1 && !isCont && (!doClearRt1 || (rt1TileY && (rt1TotalMips > 1u || rt1Lod > 0u)))) {
            if (packedRt1) {
                if (!pool.transferLayer(first.rt1ID,first.rt1Offset,base+auxOffset,rt1TotalBytes,false)) {
                    rfail(11u,first.rt1ID); ok=false; break;
                }
            } else if (rt1TileY) {
                if (!pool.readData(first.rt1ID,first.rt1Offset,
                                   base+auxOffset,rt1TotalBytes,first.rt1IsHeapBacking)) { rfail(11u,first.rt1ID); ok=false; break; }
            } else {
                if (!pool.readRows(first.rt1ID,first.rt1Offset,first.rt1Pitch,
                                   base+auxOffset,rt1ArenaPitch,
                                   first.targetWidth*rt1Bpp,first.targetHeight,first.rt1IsHeapBacking)) { rfail(11u,first.rt1ID); ok=false; break; }
            }
        }
        U32 codeCursor=IGGT_FULL_CUSTOM_CODE_MIN;
        for (U32 k=0;k<stagedCodeCnt;++k) stagedCode[k].arenaOff=0u;
        U32 texCursor=retainedEnd;
        auto *stagedTex=plan.execStagedTex;
        U32 stagedTexCnt=retainedCount;
        bool hasUav=false;
        auto *copiedData=plan.execCopiedData;
        U32 copiedDataCnt=0;
        U32 vertCursor=0;
        U32 maxVsBufEnd=plan.execVertexLimit[pStart];
        auto *verts=reinterpret_cast<U32 *>(base+IGGT_FULL_DATA_OFFSET);
        renderReq->drawCount=pEnd-pStart;

        auto dataAlreadyCopied=[&](U32 arenaOff, U32 len) -> bool {
            for (U32 k=0;k<copiedDataCnt;++k) {
                const auto &cs=copiedData[k];
                if (arenaOff>=cs.arenaOff && (arenaOff-cs.arenaOff)<=cs.len &&
                    len<=cs.len-(arenaOff-cs.arenaOff))
                    return true;
            }
            if (copiedDataCnt<128u) copiedData[copiedDataCnt++]={arenaOff,len};
            return false;
        };

        auto stageArenaCode=[&](U32 codeIdx, U32 localOff, U32 len, U32 &outArenaOff) -> bool {
            if (codeIdx<stagedCodeCnt && stagedCode[codeIdx].arenaOff) {
                outArenaOff=stagedCode[codeIdx].arenaOff;
                return true;
            }
            const U32 aligned=(len+63u)&~63u;
            if (codeCursor+aligned>IGGT_FULL_CODE_BYTES) return false;
            outArenaOff=codeCursor;
            bcopy(renderCodeBuf+localOff,base+IGGT_FULL_CODE_OFFSET+outArenaOff,len);
            codeCursor+=aligned;
            if (codeIdx<stagedCodeCnt) stagedCode[codeIdx].arenaOff=outArenaOff;
            return true;
        };

        for (U32 d=pStart;d<pEnd && ok;++d) {
            const auto &src=plan.draws[d];
            const U32 localIdx=d-pStart;
            U32 savedTexCursor=texCursor, savedStagedTexCnt=stagedTexCnt;
            bool fits=planDrawTextures(plan,src,texArenaCap,stagedTexCnt,texCursor,&pool);
            if (!fits && d==pStart && retainedCount) {
                // No draws have been emitted yet. Evict everything in one
                // step, so cached images never displace a required binding.
                savedTexCursor=texCursor=retainedEnd=plan.residentEnd;
                savedStagedTexCnt=stagedTexCnt=retainedCount=plan.residentCount;
                fits=planDrawTextures(plan,src,texArenaCap,stagedTexCnt,texCursor,&pool);
            }
            if (!fits) {
                if (d>pStart) {
                    pEnd=d; isLastChunk=false; renderReq->drawCount=pEnd-pStart;
                    break;
                }
                setProperty("NativeLastStageTexDiag",texArenaCap,32);
                setProperty("NativeLastStageTexCount",src.psExtraTexCount+1u,32);
                setProperty("NativeLastStageTexPitch",src.psTexPitch,32);
                setProperty("NativeLastStageTexFlags",src.samplerFlags,32);
#ifndef IGGT_NATIVE_HOST_TEST
                U32 shapes[15][4]={};
                for (U32 i=0;i<src.psExtraTexCount && i<15u;++i) {
                    const auto &s=src.psExtraTex[i];
                    shapes[i][0]=(s.width<<16)|s.height; shapes[i][1]=(s.pitch<<8)|s.bpp;
                    shapes[i][2]=s.surfMeta; shapes[i][3]=s.samplerFlags;
                }
                setProperty("NativeLastStageTexLayout",shapes,sizeof(shapes));
#endif
                rfail(14u,(src.psTexWidth<<16)|src.psTexHeight); ok=false; break;
            }
            U32 vsOff=0u, psOff=0u;
            const U32 instCnt=src.instanceCount ? src.instanceCount : 1u;
            bool hasRestart=false; U32 stripPrims=0u;
            if (!inspectStrip(src,hasRestart,stripPrims)) { ok=false; break; }
            const bool unrollStrip=((src.topology==5u || src.topology==6u || src.topology==3u) && (instCnt>1u || hasRestart));
            const U32 vertsPerPrim=(src.topology==3u) ? 2u : 3u;
            const U32 perInstVerts=unrollStrip ? (stripPrims*vertsPerPrim) : src.vertexCount;
            const U64 emitted64=U64(perInstVerts)*instCnt;
            const U32 emittedVerts=(emitted64<=IGGT_FULL_MAX_VERTICES) ? U32(emitted64) : 0u;
            const U32 outTopo=unrollStrip ? ((src.topology==3u) ? 2u : 4u) : src.topology;
            if (!emittedVerts) { rfail(12u,(emittedVerts<<16)|(codeCursor>>4)); ok=false; break; }
            const U32 savedCodeCursor=codeCursor;
            const bool vsWasUnstaged=(vsCodeIdx[d]<stagedCodeCnt && stagedCode[vsCodeIdx[d]].arenaOff==0u);
            const bool psWasUnstaged=(psCodeIdx[d]<stagedCodeCnt && stagedCode[psCodeIdx[d]].arenaOff==0u);
            const bool fitCodeVert=
                (vertCursor<=IGGT_FULL_MAX_VERTICES && emittedVerts<=IGGT_FULL_MAX_VERTICES-vertCursor &&
                 (vertCursor+emittedVerts)*32u<=plan.execVertexLimit[d] &&
                 stageArenaCode(vsCodeIdx[d],vsCodeOffs[d],vsCodeLens[d],vsOff) &&
                 (src.noPs || stageArenaCode(psCodeIdx[d],psCodeOffs[d],psCodeLens[d],psOff)));
            if (!fitCodeVert) {
                if (d>pStart) {
                    codeCursor=savedCodeCursor;
                    texCursor=savedTexCursor;
                    stagedTexCnt=savedStagedTexCnt;
                    if (vsWasUnstaged && vsCodeIdx[d]<stagedCodeCnt) stagedCode[vsCodeIdx[d]].arenaOff=0u;
                    if (psWasUnstaged && psCodeIdx[d]<stagedCodeCnt) stagedCode[psCodeIdx[d]].arenaOff=0u;
                    pEnd=d; isLastChunk=false; renderReq->drawCount=pEnd-pStart;
                    break;
                }
                rfail(12u,(emittedVerts<<16)|(codeCursor>>4)); ok=false; break;
            }

            const unsigned char *ibPtr=nullptr;
            const U32 restartVal=(src.ibFormat==2u) ? 0xFFFFFFFFu : 0xFFFFu;
            if (src.isIndexed) {
                if (!bufferView(src.ibID,src.ibOffset,src.ibBytes,ibPtr)) { ok=false; break; }
            }
            auto fetchRawIndex=[&](U32 vi, U32 &outRaw) -> bool {
                if (!src.isIndexed) {
                    if (vi>~0u-src.vertexStart) return false;
                    outRaw=src.vertexStart+vi; return true;
                }
                const U32 idxSz=(src.ibFormat==2u) ? 4u : 2u;
                const U64 byteOff=(U64(src.vertexStart)+vi)*idxSz;
                if (byteOff+idxSz>src.ibBytes) return false;
                if (idxSz==2u) {
                    unsigned short v16=0;
                    if (ibPtr) bcopy(ibPtr+byteOff,&v16,2);
                    else if (!pool.readData(src.ibID,U64(src.ibOffset)+byteOff,&v16,2,true)) return false;
                    outRaw=v16;
                } else {
                    if (ibPtr) bcopy(ibPtr+byteOff,&outRaw,4);
                    else if (!pool.readData(src.ibID,U64(src.ibOffset)+byteOff,&outRaw,4,true)) return false;
                }
                return true;
            };
            auto applyBaseVertex=[&](U32 rawIdx, U32 &outIdx) -> bool {
                if (!src.isIndexed) { outIdx=rawIdx; return true; }
                const long long signedIdx=static_cast<long long>(rawIdx)+src.baseVertex;
                if (signedIdx<0 || signedIdx>0xffffffffLL) return false;
                outIdx=static_cast<U32>(signedIdx);
                return true;
            };

            const U32 e0Grfs=src.hwElemMask ? (src.hwElemMask & 0xFu) : 4u;
            const U32 e1Grfs=src.hwElemMask ? ((src.hwElemMask >> 4) & 0xFu) : 4u;
            const bool useA64=(src.isHwVertexFetch &&
                               (src.hwElemCount>=3u ||
                                (src.hwElemCount==2u && (src.vsConstGrfs==0u || src.vsConstGrfs>2u || e0Grfs!=4u || e1Grfs==5u)) ||
                                (src.hwElemCount==1u && (src.vsConstGrfs==0u || src.vsConstGrfs>2u || e0Grfs==5u))));
            // Restart indices are in shared memory and may have changed since
            // sizing. Never expand beyond the per-draw reservation.
            if (useA64 && emittedVerts!=plan.execAttributeVertices[d]) { ok=false; break; }
            auto *a64Out=useA64
                ? reinterpret_cast<U32 *>(base+IGGT_FULL_DATA_OFFSET+vsBufArenaOffs[d])
                : nullptr;
            HwVertexBuf activeVbs[RenderDrawPlan::MaxHwElems]={};
            const unsigned char *vbPtrs[RenderDrawPlan::MaxHwElems]={};
            U32 activeVbCount=0u;
            if (src.isHwVertexFetch) {
                activeVbCount=(src.hwVbCount>=1u && src.hwVbCount<=RenderDrawPlan::MaxHwElems) ? src.hwVbCount : 1u;
                if (src.hwVbCount>=1u && src.hwVbCount<=RenderDrawPlan::MaxHwElems) {
                    bcopy(src.hwVbs,activeVbs,activeVbCount*sizeof(HwVertexBuf));
                } else {
                    activeVbs[0]={src.hwVbID,src.hwVbOffset,src.hwVbBytes,src.hwVbStride};
                }
                for (U32 vbi=0u;vbi<activeVbCount;++vbi) {
                    const auto &vb=activeVbs[vbi];
                    if (!bufferView(vb.id,vb.offset,vb.bytes,vbPtrs[vbi])) { ok=false; break; }
                }
                if (!ok) break;
            }
            auto unpackElemFromVb=[&](U32 idx, U32 inst, const HwVertexElem &el, U32 outBits[4]) -> bool {
                if (el.isSynthetic) {
                    for (U32 k=0u;k<4u;++k) {
                        const U32 cc=(el.compCtrl >> ((3u - k) * 4u)) & 7u;
                        if (cc==3u) outBits[k]=0x3f800000u;
                        else if (cc==4u) outBits[k]=1u;
                        else if (cc==5u) outBits[k]=idx;
                        else if (cc==6u) outBits[k]=inst;
                        else outBits[k]=0u;
                    }
                    return true;
                }
                const U32 vs=(el.vbSlot<activeVbCount) ? el.vbSlot : 0u;
                const auto &vb=activeVbs[vs];
                const U64 fetchIdx=el.perInstance
                    ? U64(src.startInstance)+(el.stepRate ? inst/el.stepRate : 0u)
                    : idx;
                if (!vb.stride || fetchIdx>=vb.bytes/vb.stride) return false;
                auto *vtxLocal=plan.execVtxLocal;
                const unsigned char *vtx=nullptr;
                if (vbPtrs[vs]) {
                    vtx=vbPtrs[vs]+U64(fetchIdx)*vb.stride;
                } else {
                    if (vb.stride>sizeof(plan.execVtxLocal) ||
                        !pool.readData(vb.id,U64(vb.offset)+U64(fetchIdx)*vb.stride,vtxLocal,vb.stride))
                        return false;
                    vtx=vtxLocal;
                }
                return unpackHwElement(vtx,vb.stride,el,outBits);
            };
            auto applySgvs=[&](U32 *elemsFlat, U32 maxElems, U32 idx, U32 inst) {
                if (src.sgvsVertEn && src.sgvsVertElem<maxElems)
                    elemsFlat[src.sgvsVertElem*4u + (src.sgvsVertComp & 3u)]=idx;
                if (src.sgvsInstEn && src.sgvsInstElem<maxElems)
                    elemsFlat[src.sgvsInstElem*4u + (src.sgvsInstComp & 3u)]=inst;
                if (src.sgvsBaseVertEn && src.sgvsBaseVertElem<maxElems)
                    elemsFlat[src.sgvsBaseVertElem*4u + (src.sgvsBaseVertComp & 3u)]=static_cast<U32>(src.baseVertex);
                if (src.sgvsBaseInstEn && src.sgvsBaseInstElem<maxElems)
                    elemsFlat[src.sgvsBaseInstElem*4u + (src.sgvsBaseInstComp & 3u)]=src.startInstance;
            };
            auto emitOneVertex=[&](U32 outV, U32 idx, U32 inst) -> bool {
                if (outV>=emittedVerts) return false;
                if (!src.isHwVertexFetch) {
                    bzero(verts+(vertCursor+outV)*8u,32);
                    verts[(vertCursor+outV)*8u+0u]=idx;
                    verts[(vertCursor+outV)*8u+1u]=inst;
                    verts[(vertCursor+outV)*8u+2u]=src.startInstance;
                    return true;
                }
                if (!useA64) {
                    U32 packed[8]={};
                    if (!unpackElemFromVb(idx,inst,src.hwElems[0],packed) ||
                        (src.hwElemCount>=2u && !unpackElemFromVb(idx,inst,src.hwElems[1],packed+4u))) return false;
                    applySgvs(packed,2u,idx,inst);
                    if (src.hasVfCompPacking) {
                        for (U32 ei=0u;ei<src.hwElemCount && ei<2u;++ei) {
                            const U32 pBits=(src.vfCompPacking0 >> (ei*4u)) & 0xFu;
                            if (pBits!=0xFu) {
                                U32 tmp[4]={}; U32 okK=0u;
                                for (U32 k=0u;k<4u;++k) if (pBits & (1u<<k)) tmp[okK++]=packed[ei*4u+k];
                                bcopy(tmp,packed+ei*4u,16u);
                            }
                        }
                    }
                    bcopy(packed,verts+(vertCursor+outV)*8u,32);
                    return true;
                }
                bzero(verts+(vertCursor+outV)*8u,32);
                verts[(vertCursor+outV)*8u]=outV;
                const U32 recBytes=(src.hwElemCount>4u) ? 128u : 64u;
                U32 *rec=a64Out+U64(outV)*(recBytes/4u);
                bzero(rec,recBytes);
                for (U32 ei=0u;ei<src.hwElemCount;++ei) {
                    U32 el[4]={};
                    if (!unpackElemFromVb(idx,inst,src.hwElems[ei],el)) return false;
                    bcopy(el,rec+ei*4u,16);
                }
                applySgvs(rec,recBytes/16u,idx,inst);
                if (src.hasVfCompPacking) {
                    for (U32 ei=0u;ei<src.hwElemCount && ei<8u;++ei) {
                        const U32 pBits=(src.vfCompPacking0 >> (ei*4u)) & 0xFu;
                        if (pBits!=0xFu) {
                            U32 tmp[4]={}; U32 okK=0u;
                            for (U32 k=0u;k<4u;++k) if (pBits & (1u<<k)) tmp[okK++]=rec[ei*4u+k];
                            bcopy(tmp,rec+ei*4u,16u);
                        }
                    }
                }
                return true;
            };

            U32 outV=0u;
            for (U32 inst=0u;inst<instCnt && ok;++inst) {
                const U32 effInst=src.instSliceBase+inst;
                if (unrollStrip && src.topology==3u) {
                    U32 prev1=0u, runLen=0u;
                    for (U32 vi=0u;vi<src.vertexCount && ok;++vi) {
                        U32 rawIdx=0u, curIdx=0u;
                        if (!fetchRawIndex(vi,rawIdx)) { ok=false; break; }
                        if (src.isIndexed && rawIdx==restartVal) { runLen=0u; continue; }
                        if (!applyBaseVertex(rawIdx,curIdx)) { ok=false; break; }
                        if (runLen==0u) { prev1=curIdx; runLen=1u; }
                        else {
                            if (!emitOneVertex(outV++,prev1,effInst) || !emitOneVertex(outV++,curIdx,effInst)) { ok=false; break; }
                            prev1=curIdx;
                            ++runLen;
                        }
                    }
                } else if (unrollStrip && src.topology==6u) {
                    U32 anchor=0u, prev1=0u, runLen=0u;
                    for (U32 vi=0u;vi<src.vertexCount && ok;++vi) {
                        U32 rawIdx=0u, curIdx=0u;
                        if (!fetchRawIndex(vi,rawIdx)) { ok=false; break; }
                        if (src.isIndexed && rawIdx==restartVal) { runLen=0u; continue; }
                        if (!applyBaseVertex(rawIdx,curIdx)) { ok=false; break; }
                        if (runLen==0u) { anchor=curIdx; runLen=1u; }
                        else if (runLen==1u) { prev1=curIdx; runLen=2u; }
                        else {
                            if (!emitOneVertex(outV++,anchor,effInst) || !emitOneVertex(outV++,prev1,effInst) ||
                                !emitOneVertex(outV++,curIdx,effInst)) { ok=false; break; }
                            prev1=curIdx;
                            ++runLen;
                        }
                    }
                } else if (unrollStrip) {
                    U32 prev2=0u, prev1=0u, runLen=0u;
                    for (U32 vi=0u;vi<src.vertexCount && ok;++vi) {
                        U32 rawIdx=0u, curIdx=0u;
                        if (!fetchRawIndex(vi,rawIdx)) { ok=false; break; }
                        if (src.isIndexed && rawIdx==restartVal) { runLen=0u; continue; }
                        if (!applyBaseVertex(rawIdx,curIdx)) { ok=false; break; }
                        if (runLen==0u) { prev2=curIdx; runLen=1u; }
                        else if (runLen==1u) { prev1=curIdx; runLen=2u; }
                        else {
                            const bool odd=((runLen & 1u)!=0u);
                            const U32 tri[3]={prev2, odd ? curIdx : prev1, odd ? prev1 : curIdx};
                            for (U32 c=0u;c<3u;++c) {
                                if (!emitOneVertex(outV++,tri[c],effInst)) { ok=false; break; }
                            }
                            prev2=prev1;
                            prev1=curIdx;
                            ++runLen;
                        }
                    }
                } else {
                    for (U32 vi=0u;vi<src.vertexCount;++vi) {
                        U32 rawIdx=0u, idx=0u;
                        if (!fetchRawIndex(vi,rawIdx) || !applyBaseVertex(rawIdx,idx) ||
                            !emitOneVertex(outV++,idx,effInst)) { ok=false; break; }
                    }
                }
            }
            if (!ok || outV!=emittedVerts) { ok=false; break; }
            auto copyA64Buf=[&](U32 bid, U32 boff, U32 arenaOff, U32 blen) -> bool {
                if (dataAlreadyCopied(arenaOff,blen)) return true;
                U32 dLen=0;
                const auto *dSrc=pool.driverBytesOf(bid,dLen);
                if (dSrc) {
                    if (boff>dLen || blen>dLen-boff) return false;
                    bcopy(dSrc+boff,base+IGGT_FULL_DATA_OFFSET+arenaOff,blen);
                    return true;
                }
                return pool.readData(bid,boff,base+IGGT_FULL_DATA_OFFSET+arenaOff,blen);
            };
            // Wave 119+131: Copy VS storage buffers into DATA arena for BOTH !useA64 and useA64 draws!
            if (src.isHwVertexFetch && useA64) {
                const U32 recBytes=(src.hwElemCount>4u) ? 128u : 64u;
                const U32 endOff=vsBufArenaOffs[d]+emittedVerts*recBytes;
                if (endOff>maxVsBufEnd) maxVsBufEnd=endOff;
                U32 copySlot=0u;
                if (src.vsBufID && src.vsBufBytes) {
                    if (!copyA64Buf(src.vsBufID,src.vsBufOffset,vsExtraBufArenaOffs[d][0],src.vsBufBytes)) { ok=false; break; }
                    const U32 bEnd=vsExtraBufArenaOffs[d][0]+src.vsBufBytes;
                    if (bEnd>maxVsBufEnd) maxVsBufEnd=bEnd;
                    copySlot=1u;
                }
                for (U32 ev=0u;ev<src.vsExtraBufCount && copySlot<7u;++ev) {
                    if (src.vsExtraBufID[ev] && src.vsExtraBufBytes[ev]) {
                        if (!copyA64Buf(src.vsExtraBufID[ev],src.vsExtraBufOffset[ev],
                                        vsExtraBufArenaOffs[d][copySlot],src.vsExtraBufBytes[ev])) { ok=false; break; }
                        const U32 bEnd=vsExtraBufArenaOffs[d][copySlot]+src.vsExtraBufBytes[ev];
                        if (bEnd>maxVsBufEnd) maxVsBufEnd=bEnd;
                        ++copySlot;
                    }
                }
                if (!ok) break;
            } else {
                if (src.vsBufID && src.vsBufBytes) {
                    if (!copyA64Buf(src.vsBufID,src.vsBufOffset,vsBufArenaOffs[d],src.vsBufBytes)) { ok=false; break; }
                    const U32 endOff=vsBufArenaOffs[d]+src.vsBufBytes;
                    if (endOff>maxVsBufEnd) maxVsBufEnd=endOff;
                }
                for (U32 ev=0u;ev<src.vsExtraBufCount && ev<7u;++ev) {
                    if (src.vsExtraBufID[ev] && src.vsExtraBufBytes[ev]) {
                        if (!copyA64Buf(src.vsExtraBufID[ev],src.vsExtraBufOffset[ev],
                                        vsExtraBufArenaOffs[d][ev],src.vsExtraBufBytes[ev])) { ok=false; break; }
                        const U32 endOff=vsExtraBufArenaOffs[d][ev]+src.vsExtraBufBytes[ev];
                        if (endOff>maxVsBufEnd) maxVsBufEnd=endOff;
                    }
                }
                if (!ok) break;
            }
            for (U32 ai=0;ai<src.vsA64Count && ai<RenderDrawPlan::MaxA64Bufs;++ai) {
                if (!copyA64Buf(src.vsA64BufID[ai],src.vsA64BufOff[ai],vsA64ArenaOffs[d][ai],src.vsA64BufBytes[ai])) {
                    ok=false; break;
                }
                const U32 endOff=vsA64ArenaOffs[d][ai]+src.vsA64BufBytes[ai];
                if (endOff>maxVsBufEnd) maxVsBufEnd=endOff;
            }
            if (!ok) break;
            for (U32 ai=0;ai<src.psA64Count && ai<RenderDrawPlan::MaxA64Bufs;++ai) {
                if (!copyA64Buf(src.psA64BufID[ai],src.psA64BufOff[ai],psA64ArenaOffs[d][ai],src.psA64BufBytes[ai])) {
                    ok=false; break;
                }
                const U32 endOff=psA64ArenaOffs[d][ai]+src.psA64BufBytes[ai];
                if (endOff>maxVsBufEnd) maxVsBufEnd=endOff;
            }
            if (!ok) break;
            for (U32 pb=0;pb<RenderDrawPlan::MaxPsBufs;++pb) {
                if (src.psBufID[pb] && src.psBufBytes[pb]) {
                    if (!copyA64Buf(src.psBufID[pb],src.psBufOffset[pb],psBufArenaOffs[d][pb],src.psBufBytes[pb])) {
                        rfail(13u,src.psBufID[pb]); ok=false; break;
                    }
                    const U32 endOff=psBufArenaOffs[d][pb]+src.psBufBytes[pb];
                    if (endOff>maxVsBufEnd) maxVsBufEnd=endOff;
                }
            }
            if (!ok) break;

            auto &dst=renderReq->draws[localIdx];
            dst.vertexStart=vertCursor;
            dst.vertexCount=emittedVerts;
            dst.topology=outTopo;
            dst.cullMode=src.cullMode;
            dst.frontWinding=src.frontWinding;
            dst.fillMode=src.fillMode;
            dst.depthTestEnable=src.depthTestEnable ? 1u : 0u;
            dst.depthWriteEnable=src.depthWriteEnable ? 1u : 0u;
            dst.depthCompareOp=src.depthCompareOp;
            dst.depthClamp=src.depthClamp ? 1u : 0u;
            dst.depthBiasBits=src.depthBiasBits;
            dst.depthSlopeBiasBits=src.depthSlopeBiasBits;
            dst.depthBiasClampBits=src.depthBiasClampBits;
            dst.blendEnable=src.blendEnable ? 1u : 0u;
            dst.srcColorFactor=src.srcColorFactor;
            dst.dstColorFactor=src.dstColorFactor;
            dst.colorBlendOp=src.colorBlendOp;
            dst.srcAlphaFactor=src.srcAlphaFactor;
            dst.dstAlphaFactor=src.dstAlphaFactor;
            dst.alphaBlendOp=src.alphaBlendOp;
            dst.colorWriteDisableMask=src.colorWriteDisableMask;
            if (passRt1) {
                dst.rt1BlendEnable=src.rt1BlendEnable ? 1u : 0u;
                dst.rt1SrcColorFactor=src.rt1SrcColorFactor;
                dst.rt1DstColorFactor=src.rt1DstColorFactor;
                dst.rt1ColorBlendOp=src.rt1ColorBlendOp;
                dst.rt1SrcAlphaFactor=src.rt1SrcAlphaFactor;
                dst.rt1DstAlphaFactor=src.rt1DstAlphaFactor;
                dst.rt1AlphaBlendOp=src.rt1AlphaBlendOp;
                dst.rt1ColorWriteDisableMask=src.rt1ColorWriteDisableMask;
            }
            if (passStencil) {
                dst.stencilDw1=src.stencilDw1;
                dst.stencilDw2=src.stencilDw2;
                dst.stencilDw3=src.stencilDw3;
            }
            bcopy(src.blendConstRgbaBits,dst.blendConstRgbaBits,16u);
            dst.customViewport=src.customViewport ? 1u : 0u;
            dst.vpOriginX=src.vpOriginX;
            dst.vpOriginY=src.vpOriginY;
            dst.vpWidth=src.vpWidth;
            dst.vpHeight=src.vpHeight;
            dst.vpMinDepthBits=src.vpMinDepthBits;
            dst.vpMaxDepthBits=src.vpMaxDepthBits;
            dst.vpScaleZBits=src.vpScaleZBits;
            dst.vpTransZBits=src.vpTransZBits;
            dst.vpScaleXBits=src.vpScaleXBits;
            dst.vpScaleYBits=src.vpScaleYBits;
            dst.vpTransXBits=src.vpTransXBits;
            dst.vpTransYBits=src.vpTransYBits;
            dst.scissorEnable=src.scissorEnable ? 1u : 0u;
            dst.scissorMinX=src.scissorMinX;
            dst.scissorMinY=src.scissorMinY;
            dst.scissorMaxX=src.scissorMaxX;
            dst.scissorMaxY=src.scissorMaxY;
            const bool drawPsSimd16 = ((psReplyFlags[d] & IGGT_TRANS_REPLY_FLAG_PS_FORCE_SIMD8) != 0u) ? false
                                    : (((psReplyFlags[d] & IGGT_TRANS_REPLY_FLAG_PS_FORCE_SIMD16) != 0u) ? true : src.psSimd16);
            dst.drawFlags=IGGT_FULL_DRAW_CUSTOM_VS | (src.noPs ? IGGT_FULL_DRAW_NO_PS : IGGT_FULL_DRAW_CUSTOM_PS) |
                          ((psReplyFlags[d] & IGGT_TRANS_REPLY_FLAG_RT_READ) ? IGGT_FULL_DRAW_RT_READ : 0u) |
                          (drawPsSimd16 ? IGGT_FULL_DRAW_PS_SIMD16 : 0u) |
                          (src.psKillsPixel ? IGGT_FULL_DRAW_PS_KILLS : 0u) |
                          (src.psHasUav ? IGGT_FULL_DRAW_PS_HAS_UAV : 0u) |
                          ((src.customViewport && src.vpRawMatrix) ? IGGT_FULL_DRAW_RAW_VIEWPORT : 0u) |
                          ((psReplyFlags[d] & 0x00000010u) ? IGGT_FULL_DRAW_PS_NATIVE_BTI : 0u);
            // The arena's stencil memory is shared between clients and Apple's stencil texture is not
            // loaded into it, so a pass that does not clear starts from 0 instead of leftover values.
            if (passStencil && (src.doClearStencil || (localIdx==0u && !isCont)))
                dst.drawFlags|=IGGT_FULL_DRAW_CLEAR_STENCIL |
                               (src.doClearStencil ? ((src.clearStencil & 0xFFu)<<IGGT_FULL_DRAW_CLEAR_STENCIL_SHIFT) : 0u);
            dst.sbePointSpriteMask=src.sbePointSpriteMask;
            dst.sbeConstInterpMask=src.sbeConstInterpMask;
            dst.psComputedDepthMode=(src.hasDepth ? (src.psComputedDepthMode & 3u) : 0u);
            U32 drawScratchExp = src.psScratchEnc;
            if ((psReplyFlags[d] & IGGT_TRANS_REPLY_FLAG_PS_SCRATCH) && drawScratchExp < 2u)
                drawScratchExp = 2u;
            if (drawScratchExp > 4u) drawScratchExp = 4u;
            dst.psScratchExp = drawScratchExp;
            if (psReplyFlags[d] & 0x00000010u) {
                const bool useIdBti = (psReplyFlags[d] & 0x00000020u) != 0u;
                for (U32 pb=0u;pb<RenderDrawPlan::MaxPsBufs && pb<8u;++pb) {
                    if (src.psBufID[pb] && src.psBufBytes[pb]) {
                        const U32 bOff = psBufArenaOffs[d][pb];
                        const U32 maxLen = (bOff < IGGT_FULL_DATA_BYTES) ? (IGGT_FULL_DATA_BYTES - bOff) : 0u;
                        const U32 bLen = (src.psBufBytes[pb] <= maxLen) ? src.psBufBytes[pb] : maxLen;
                        if (bLen >= 4u) {
                            dst.psBufs[pb].gpuVa = IGGT_FULL_ARENA_BASE_VA + IGGT_FULL_DATA_OFFSET + bOff;
                            dst.psBufs[pb].bytes = bLen;
                            if (useIdBti) dst.psBufBti[pb] = src.psBufBti[pb];
                        }
                    }
                }
                if (useIdBti) {
                    if (src.psTexID) dst.texBti = src.psTexBti;
                    for (U32 et = 0u; et < src.psExtraTexCount && et < 15u; ++et)
                        dst.extraTexBti[et] = src.psExtraTex[et].bti;
                }
            }
            if (src.psSamplerRawCount > 0u && src.psSamplerRawCount <= 16u) {
                dst.psSamplerRawCount = src.psSamplerRawCount;
                bcopy(src.psSamplerRaw, dst.psSamplerRaw, src.psSamplerRawCount * 4u * sizeof(U32));
            }
            dst.vsCodeOffset=vsOff;
            dst.vsCodeBytes=vsCodeLens[d];
            dst.psCodeOffset=psOff;
            dst.psCodeBytes=psCodeLens[d];
            if (src.vsConstGrfs) {
                auto *vsConstRebased=plan.execVsConstRebased;
                bcopy(src.vsConstBits,vsConstRebased,sizeof(plan.execVsConstRebased));
                for (U32 ai=0;ai<src.vsA64Count && ai<RenderDrawPlan::MaxA64Bufs;++ai) {
                    const U32 q=src.vsA64ConstQ[ai];
                    if (q*2u+1u>=256u) continue;
                    const U64 origVa=U64(vsConstRebased[q*2u]) | (U64(vsConstRebased[q*2u+1u])<<32);
                    const U64 baseClientVa=pool.vaOf(src.vsA64BufID[ai])+src.vsA64BufOff[ai];
                    const U32 relOff=(origVa>=baseClientVa) ? U32(origVa-baseClientVa) : 0u;
                    const U32 newVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+vsA64ArenaOffs[d][ai]+relOff;
                    vsConstRebased[q*2u]=newVa;
                    vsConstRebased[q*2u+1u]=0u;
                }
                bcopy(vsConstRebased,dst.vsMvpBits,64);
                dst.vsConstGrfs=src.vsConstGrfs;
                if (src.vsConstGrfs>2u) {
                    bcopy(vsConstRebased+16,dst.vsParamsBits,64);
                    dst.drawFlags|=IGGT_FULL_DRAW_VS_EXTRA_UNIFORMS;
                }
                if (src.vsConstGrfs>4u) {
                    bcopy(vsConstRebased+32,dst.vsParamsExtBits,sizeof(dst.vsParamsExtBits));
                }
            }
            dst.sbeAttrs=src.sbeAttrs;
            if (src.psConstGrfs) {
                auto *psConstRebased=plan.execPsConstRebased;
                bcopy(src.psConstBits,psConstRebased,sizeof(plan.execPsConstRebased));
                for (U32 ai=0;ai<src.psA64Count && ai<RenderDrawPlan::MaxA64Bufs;++ai) {
                    const U32 q=src.psA64ConstQ[ai];
                    if (q*2u+1u>=128u) continue;
                    const U64 origVa=U64(psConstRebased[q*2u]) | (U64(psConstRebased[q*2u+1u])<<32);
                    const U64 baseClientVa=pool.vaOf(src.psA64BufID[ai])+src.psA64BufOff[ai];
                    const U32 relOff=(origVa>=baseClientVa) ? U32(origVa-baseClientVa) : 0u;
                    const U32 newVa=IGGT_FULL_ARENA_BASE_VA+IGGT_FULL_DATA_OFFSET+psA64ArenaOffs[d][ai]+relOff;
                    psConstRebased[q*2u]=newVa;
                    psConstRebased[q*2u+1u]=0u;
                }
                bcopy(psConstRebased,dst.psParamsBits,64);
                dst.drawFlags|=IGGT_FULL_DRAW_PS_PUSH_CONSTANTS;
                dst.psConstGrfs=src.psConstGrfs;
                if (src.psConstGrfs>2u) {
                    bcopy(psConstRebased+16,dst.psParamsExtraBits,64);
                    dst.drawFlags|=IGGT_FULL_DRAW_PS_EXTRA_CONSTANTS;
                }
                if (src.psConstGrfs>4u) {
                    bcopy(psConstRebased+32,dst.psParamsExtBits,sizeof(dst.psParamsExtBits));
                }
            }
            hasUav|=src.psHasUav;
            U64 readStart=0;
            if (savedStagedTexCnt<stagedTexCnt) clock_get_uptime(&readStart);
            bool pairedNext=false;
            for (U32 k=savedStagedTexCnt;k<stagedTexCnt;++k) {
                const auto &img=stagedTex[k];
                plan.execLastSamplePass[k]=pStart;
                const auto &s=img.src;
                auto *pixels=base+texArenaOff+img.offset;
#ifndef IGGT_NATIVE_HOST_TEST
                U64 inputStart=0;
                if (img.pitch*img.rows>=524288u && inputCount<RenderPlan::MaxTimings) clock_get_uptime(&inputStart);
#endif
                const U32 span=planeReadSpan(img);
                if (pairedNext) {
                    // The preceding copy populated this slot. Keep per-view
                    // accounting and sampler lifetime identical to two reads.
                    pairedNext=false;
                } else if (span) {
                    if (k+1u<stagedTexCnt && pool.isExternal(s.id)) {
                        const auto &next=stagedTex[k+1u]; const auto &t=next.src;
                        const U32 otherSpan=planeReadSpan(next);
                        if (otherSpan && pool.isExternal(t.id)) {
                            const auto &a=pool.buffers[s.id-1u]; const auto &b=pool.buffers[t.id-1u];
                            if (a.isIOSurface && b.isIOSurface && !a.externalData && !b.externalData &&
                                a.map.surface && a.map.surface==b.map.surface &&
                                a.map.surfacePlaneOffset!=b.map.surfacePlaneOffset &&
                                U64(s.offset)+span<=a.length && U64(t.offset)+otherSpan<=b.length) {
                                ok=a.map.readPlanePair(s.offset,span,pixels,b.map,t.offset,otherSpan,
                                                       base+texArenaOff+next.offset);
                                if (ok) {
                                    pairedNext=true; ++pairedPlaneReads;
                                    pairedPlaneBytes+=U64(span)+otherSpan;
                                }
                            }
                        }
                    }
                    if (ok && !pairedNext) ok=pool.readData(s.id,s.offset,pixels,span,s.isHeapBacking);
                } else if (img.tileY) {
                    const bool packed=!(s.samplerFlags&IGGT_SAMPLER_FLAG_3D) && packedTileLayer(pool.metaOf(s.id),s.offset);
                    ok=packed ? pool.transferLayer(s.id,s.offset,pixels,img.pitch*img.rows,false)
                              : pool.readData(s.id,s.offset,pixels,img.pitch*img.rows,s.isHeapBacking);
                } else if (img.scale==1u) {
                    ok=s.isTileY ? pool.readTileYToLinear(s.id,s.offset,s.pitch,pixels,img.pitch,img.width,img.height,s.bpp,
                                                          externalScratch,ExternalScratchBytes,s.isHeapBacking)
                                 : pool.readRows(s.id,s.offset,s.pitch,pixels,img.pitch,img.width*s.bpp,img.rows,s.isHeapBacking);
                } else {
                    ++scaledTextures;
                    ok=s.isTileY ? pool.readTileYDownsampled(s.id,s.offset,s.pitch,s.width,s.height,img.scale,s.bpp,
                                          pixels,img.pitch,img.width,img.height,externalScratch,ExternalScratchBytes,s.isHeapBacking)
                                 : pool.readDownsampledRows(s.id,s.offset,s.pitch,s.width,s.height,img.scale,s.bpp,
                                          pixels,img.pitch,img.width,img.height,externalScratch,ExternalScratchBytes,s.isHeapBacking);
                }
                if (!ok) { rfail(14u,(s.width<<16)|s.height); break; }
                if (span && s.pitch>img.width*s.bpp) paddedReadBytes+=span;
                if (pool.isExternal(s.id)) externalTextureBytes+=U64(img.pitch)*img.rows;
#ifndef IGGT_NATIVE_HOST_TEST
                if (inputStart) {
                    U64 inputEnd=0; clock_get_uptime(&inputEnd);
                    const auto &b=pool.buffers[s.id-1u];
                    plan.inputs[inputCount++]={timingCount,d-pStart,s.width,s.height,s.pitch,img.pitch,s.bpp,
                        b.map.surface ? 1u : (b.isExternal ? 2u : 0u),U32((inputEnd-inputStart)/1000u),s.genFormat};
                }
#endif
            }
            if (readStart) {
                U64 readEnd=0; clock_get_uptime(&readEnd);
                textureReadTicks+=readEnd-readStart;
            }
            if (!ok) break;
            auto bindImage=[&](auto &target,U32 index,U32 format,U32 filter,U32 addr,U32 flags) {
                const U32 k=plan.execTexIndices[index];
                const auto &img=stagedTex[k];
                if (plan.execLastSamplePass[k]!=pStart) {
                    reusedTextureBytes+=U64(img.pitch)*img.rows;
                    if (img.rendered) renderedSampleBytes+=U64(img.pitch)*img.rows;
                    if (pool.isExternal(img.src.id)) reusedSurfaceBytes+=U64(img.pitch)*img.rows;
                    plan.execLastSamplePass[k]=pStart;
                }
                target.texOffset=img.offset; target.texWidth=img.width; target.texHeight=img.height;
                target.texPitchBytes=img.pitch;
                target.texFormat=(format==GenFmtRGBA32Float && img.src.bpp==16u) ? IGGT_SURF_FMT_RGBA32_FLOAT : format;
                target.texSurfMeta=img.tileY && !img.src.surfMeta ? 0x80005100u : img.src.surfMeta;
                target.texQPitch=img.src.qpitch;
                target.samplerFilter=filter; target.samplerAddrMode=addr;
                target.samplerFlags=(flags&~IGGT_SAMPLER_FLAG_TILEY)|(img.tileY ? IGGT_SAMPLER_FLAG_TILEY : 0u);
            };
            if (src.psTexID) {
                dst.drawFlags|=IGGT_FULL_DRAW_USE_TEX;
                bindImage(dst,0u,src.psTexGenFormat,src.samplerFilter,src.samplerAddrMode,src.samplerFlags);
            }
            for (U32 et=0;et<src.psExtraTexCount;++et) {
                const auto &ex=src.psExtraTex[et];
                dst.extraTex[et].enabled=1u;
                bindImage(dst.extraTex[et],et+1u,ex.genFormat,ex.samplerFilter,ex.samplerAddrMode,ex.samplerFlags);
            }
            for (U32 et=src.psExtraTexCount;et<3u;++et) {
                const auto &ex=src.psExtraTex[et];
                if ((ex.samplerFlags & IGGT_SAMPLER_FLAG_OVERRIDE)!=0u) {
                    auto &dex=dst.extraTex[et];
                    dex.samplerFilter=ex.samplerFilter;
                    dex.samplerAddrMode=ex.samplerAddrMode;
                    dex.samplerFlags=ex.samplerFlags;
                }
            }
            if (!ok) break;
            vertCursor+=emittedVerts;
        }
        renderReq->flushVertBytes=(maxVsBufEnd>plan.execVertexLimit[pStart])
            ? ((maxVsBufEnd+31u)&~31u)
            : (((vertCursor*32u)+31u)&~31u);
        if (texCursor>retainedEnd) {
            renderReq->flags|=IGGT_FULL_FLAG_FLUSH_TEX;
            renderReq->flushTexOffset=retainedEnd;
            renderReq->flushTexBytes=texCursor-retainedEnd;
            uploadedTextureBytes+=renderReq->flushTexBytes;
        }
        // A single, complete pass can produce the next sampler's image
        // directly. Keep writeback for the owner, and use the ordinary low
        // target for partial LOADs, continuations and feedback paths.
        const bool outputInPool=ok && !resident && reuseImages && !isCont && isLastChunk && !hasUav &&
            !passRt1 && copyW==first.targetWidth && copyH==first.targetHeight &&
            stagedTexCnt<RenderPlan::MaxStagedTex &&
            planSampledOutput(plan,first,pEnd,texCursor,texArenaCap) &&
            (!pool.isExternal(first.targetID) || stableSurface(first.targetID));
        if (outputInPool) {
            const auto &out=plan.execOutput;
            renderReq->flags|=IGGT_FULL_FLAG_POOL_COLOR;
            renderReq->texPoolBytesOverride=out.offset;
            renderReq->rtPitchBytes=rtArenaPitch=out.pitch;
            arenaOffset=igGtFullColorOffset(renderReq);
            if (!rtTileY) arenaPitch=out.pitch;
        }
        const bool storeColor=isLastChunk && (!resident || resident->lastDraw<pEnd ||
                                               (plan.residentStores[pEnd-1u]&residentBit));
        bool loadColor=!isCont && (!first.doClear || (rtTileY && (rtTotalMips>1u || rtLod>0u)));
        if (resident) {
            if (texArenaOff!=IGGT_FULL_LARGE_TEX_OFFSET || resident->offset+resident->bytes>texArenaCap ||
                (pool.isExternal(first.targetID) && !stableSurface(first.targetID))) { ok=false; rfail(11u,first.targetID); break; }
            renderReq->flags|=IGGT_FULL_FLAG_POOL_COLOR|IGGT_FULL_FLAG_RESIDENT_COLOR;
            renderReq->residentColorOffset=resident->offset;
            renderReq->rtPitchBytes=rtArenaPitch=arenaPitch=resident->pitch;
            arenaOffset=igGtFullColorOffset(renderReq);
            resourceOffset=first.targetOffset;
            if (loadColor && pStart!=resident->firstDraw) {
                loadColor=false; residentLoadSaved+=U64(copyRowBytes)*copyRows;
            }
            if (isLastChunk && !storeColor) residentStoreSaved+=U64(copyRowBytes)*copyRows;
            copyRowBytes=first.targetWidth*rtBpp; copyRows=first.targetHeight;
            ++residentPasses;
        }
        if (ok && loadColor) {
            const bool loaded=packedRt ? pool.transferLayer(first.targetID,first.targetOffset,base+arenaOffset,rtTotalBytes,false)
                : pool.readRows(first.targetID,resourceOffset,resourcePitch,base+arenaOffset,arenaPitch,
                                copyRowBytes,copyRows,first.targetIsHeapBacking);
            if (!loaded) { rfail(11u,first.targetID); ok=false; break; }
            attachmentLoadBytes+=U64(copyRowBytes)*copyRows;
        }
        // Keep a complete image for later samplers, but return only the
        // pixels touched since the last owner barrier. copyX..copyH already
        // cover every continuation, and expand to the full target on clears,
        // missing scissors, UAVs or render-target feedback.
        if (resident && isLastChunk) {
            auto &dirty=resident->dirty;
            dirty.include(copyX,copyY,copyW,copyH);
            if (storeColor) {
                if (dirty.left>=dirty.right || dirty.top>=dirty.bottom || dirty.right>first.targetWidth ||
                    dirty.bottom>first.targetHeight) { ok=false; rfail(11u,first.targetID); break; }
                resourceOffset+=U64(dirty.top)*resourcePitch+dirty.left*rtBpp;
                arenaOffset+=dirty.top*arenaPitch+dirty.left*rtBpp;
                copyRowBytes=(dirty.right-dirty.left)*rtBpp;
                copyRows=dirty.bottom-dirty.top;
            }
        }
        if (ok && codeCursor<IGGT_FULL_CODE_BYTES) {
            const U32 tailAvail=IGGT_FULL_CODE_BYTES-codeCursor;
            const U32 tailPad=(tailAvail>=128u) ? 128u : tailAvail;
            bzero(base+IGGT_FULL_CODE_OFFSET+codeCursor,tailPad);
        }
        renderReq->flushCodeOffset=IGGT_FULL_CUSTOM_CODE_MIN;
        renderReq->flushCodeBytes=codeCursor-IGGT_FULL_CUSTOM_CODE_MIN;
        // Skip intermediate-chunk RT readback flushes (CPU only reads back on isLastChunk!).
        if (!isLastChunk)
            renderReq->flags &= ~(IGGT_FULL_FLAG_READBACK_COLOR | IGGT_FULL_FLAG_READBACK_RT1);
        IgGtFullRenderResponse resp={};
        if (ok) {
#ifndef IGGT_NATIVE_HOST_TEST
            U64 rt0=0, rt1=0, rt2=0;
            const bool doRProf=(render3DPasses==100u);
            clock_get_uptime(&rt0);
#endif
            const IOReturn rkr=gt->runFullRenderPass(*renderReq,resp,slot,false);
#ifndef IGGT_NATIVE_HOST_TEST
            clock_get_uptime(&rt1);
            renderTimeTicks+=rt1-rt0;
#endif
            ok=(rkr==kIOReturnSuccess &&
                resp.width==first.targetWidth && resp.height==first.targetHeight);
            if (!ok) {
                setProperty("NativeLastFailRenderFlags",renderReq->flags,32);
                setProperty("NativeLastFailRenderDraws",renderReq->drawCount,32);
                setProperty("NativeLastFailRenderWH",(renderReq->width<<16)|renderReq->height,32);
                setProperty("NativeLastFailRenderRt1Fmt",renderReq->rt1Format,32);
                setProperty("NativeLastFailPsBytes",(first.psBytes<<16)|(first.vsBytes&0xFFFFu),32);
                setProperty("NativeLastFailDraw0Flags",renderReq->draws[0].drawFlags,32);
                rfail(15u,U32(rkr));
            } else {
                if (isLastChunk) {
                    if (storeColor) ok=packedRt ? pool.transferLayer(first.targetID,first.targetOffset,base+arenaOffset,rtTotalBytes,true)
                        : pool.writeRows(first.targetID,resourceOffset,resourcePitch,base+arenaOffset,arenaPitch,
                                         copyRowBytes,copyRows,first.targetIsHeapBacking);
                    if (!ok) rfail(16u,first.targetID);
                    else if (storeColor) {
                        attachmentStoreBytes+=U64(copyRowBytes)*copyRows;
                        if (resident) {
                            residentClippedBytes+=U64(first.targetWidth)*rtBpp*first.targetHeight-U64(copyRowBytes)*copyRows;
                            resident->dirty={};
                        }
                    }
                    if (ok && passRt1) {
                        if (packedRt1) {
                            ok=pool.transferLayer(first.rt1ID,first.rt1Offset,base+auxOffset,rt1TotalBytes,true);
                        } else if (rt1TileY) {
                            ok=pool.writeData(first.rt1ID,first.rt1Offset,
                                              base+auxOffset,rt1TotalBytes,first.rt1IsHeapBacking);
                        } else {
                            ok=pool.writeRows(first.rt1ID,first.rt1Offset,first.rt1Pitch,
                                              base+auxOffset,rt1ArenaPitch,
                                              first.targetWidth*rt1Bpp,first.targetHeight,first.rt1IsHeapBacking);
                        }
                        if (!ok) rfail(16u,first.rt1ID);
                    }
                    while (ok && nextResolve<plan.resolveCount && plan.resolves[nextResolve].afterDrawCount<=pEnd) {
                        if (!execResolveOp(plan.resolves[nextResolve])) { ok=false; rfail(19u,nextResolve); }
                        ++nextResolve;
                    }
                }
#ifndef IGGT_NATIVE_HOST_TEST
                clock_get_uptime(&rt2);
                writebackTicks+=rt2-rt1;
                if (timingCount<RenderPlan::MaxTimings) {
                    const auto &owner=pool.buffers[first.targetID-1u];
                    plan.stores[timingCount]={residentBit,!storeColor ? 0u : !resident ? 1u : resident->lastDraw<pEnd ? 2u : 3u,
                        owner.map.surface ? 1u : owner.isExternal ? 2u : 0u,copyX,copyY,copyW,copyH,copyRowBytes,copyRows};
                    plan.timings[timingCount++]={first.targetWidth,first.targetHeight,renderReq->flags,
                        renderReq->drawCount,renderReq->flushTexBytes,loadColor ?
                            (resident ? first.targetWidth*rtBpp*first.targetHeight : copyRowBytes*copyRows) : 0u,
                        storeColor ? copyRowBytes*copyRows : 0u,U32((rt0-stageStart)/1000u),
                        U32((rt1-rt0)/1000u),U32((rt2-rt1)/1000u)};
                }
                if (doRProf) {
                    U64 nsRun=0, nsWb=0;
                    absolutetime_to_nanoseconds(rt1-rt0,&nsRun);
                    absolutetime_to_nanoseconds(rt2-rt1,&nsWb);
                    setProperty("NativeProfRunUs",nsRun/1000u,32);
                    setProperty("NativeProfWbUs",nsWb/1000u,32);
                    setProperty("NativeProfRtWH",(first.targetWidth<<16)|first.targetHeight,32);
                }
#endif
                if (ok) {
                    if (!outputInPool && !resident && render3DPasses<16u &&
                        (first.psBytes==272u || (pEnd>pStart && plan.draws[pEnd-1u].psBytes==272u))) {
                        const U32 idx272=(first.psBytes==272u) ? pStart : (pEnd-1u);
                        const auto &d272=plan.draws[idx272];
                        const auto &dr272=renderReq->draws[idx272-pStart];
                        const auto *cpx=reinterpret_cast<const U32 *>(base+IGGT_FULL_COLOR_OFFSET);
                        const U32 rdw=rtArenaPitch/4u;
                        setProperty("Native272PsConst0",U64(d272.psConstBits[0])|(U64(d272.psConstBits[8])<<32),64);
                        setProperty("Native272PsInfo",U64(d272.psConstGrfs)|(U64(d272.psAttrStartGrf)<<8)|
                                    (U64(d272.psTexBti)<<16)|(U64(d272.psExtraTexCount ? d272.psExtraTex[0].bti : 0u)<<24)|
                                    (U64(d272.psTexWidth)<<32)|(U64(d272.psExtraTexCount ? d272.psExtraTex[0].width : 0u)<<48),64);
                        setProperty("Native272OutCtr",cpx[(first.targetHeight/2u)*rdw+(first.targetWidth/2u)],32);
                        setProperty("Native272Out00",cpx[16u*rdw+16u],32);
                        setProperty("Native272DrawMeta",U64(d272.vsBytes)|(U64(d272.vertexCount)<<16)|
                                    (U64(d272.topology)<<24)|(U64(d272.isHwVertexFetch?1u:0u)<<28)|
                                    (U64(d272.customViewport?1u:0u)<<29)|(U64(d272.scissorEnable?1u:0u)<<30)|
                                    (U64(d272.scissorMaxX)<<32)|(U64(d272.scissorMaxY)<<48),64);
                        setProperty("Native272SampFlags",U64(dr272.samplerFlags)|(U64(dr272.extraTex[0].samplerFlags)<<16)|
                                    (U64(dr272.texWidth)<<32)|(U64(dr272.extraTex[0].texWidth)<<48),64);
                        // Sample SOURCE texture (extraTex[0] = 1920x1080 intermediate RT!) + LUT[0] & LUT[8192] & LUT[16383]!
                        if (dr272.extraTex[0].enabled && dr272.extraTex[0].texWidth>=32u && dr272.extraTex[0].texHeight>=32u) {
                            const auto *spx=reinterpret_cast<const U32 *>(base+texArenaOff+dr272.extraTex[0].texOffset);
                            const U32 srdw=dr272.extraTex[0].texPitchBytes/4u;
                            U32 sNonBlk=0u;
                            for (U32 sy=0u;sy<dr272.extraTex[0].texHeight;sy+=8u)
                                for (U32 sx=0u;sx<dr272.extraTex[0].texWidth;sx+=8u) {
                                    const U32 sc=spx[sy*srdw+sx];
                                    if (((sc>>16)&255u)>8u || ((sc>>8)&255u)>8u || (sc&255u)>8u) ++sNonBlk;
                                }
                            setProperty("Native272Src00",spx[16u*srdw+16u],32);
                            setProperty("Native272SrcCtr",spx[(dr272.extraTex[0].texHeight/2u)*srdw+(dr272.extraTex[0].texWidth/2u)],32);
                            setProperty("Native272SrcNonBlk",sNonBlk,32);
                        }
                        if (dr272.texWidth>=16384u && dr272.texHeight>=3u) {
                            const auto *lut0=reinterpret_cast<const U32 *>(base+texArenaOff+dr272.texOffset);
                            const U32 lPitchDw=dr272.texPitchBytes/4u;
                            setProperty("Native272LutS0",U64(lut0[8192u])|(U64(lut0[16383u])<<32),64);
                            setProperty("Native272LutS1",U64(lut0[lPitchDw+8192u])|(U64(lut0[lPitchDw+16383u])<<32),64);
                            setProperty("Native272LutS2",U64(lut0[2u*lPitchDw+8192u])|(U64(lut0[2u*lPitchDw+16383u])<<32),64);
                        }
                    }
                    if (!outputInPool && !resident && render3DPasses<16u && first.targetWidth==1920u && first.targetHeight==1080u) {
                        const auto *cpx=reinterpret_cast<const U32 *>(base+IGGT_FULL_COLOR_OFFSET);
                        const U32 rdw=rtArenaPitch/4u;
                        const U32 p0=cpx[16u*rdw+16u];
                        U32 dc=0u;
                        for (U32 gy=0u;gy<9u;++gy)
                            for (U32 gx=0u;gx<16u;++gx)
                                if (cpx[((gy*1079u)/8u)*rdw+((gx*1919u)/15u)]!=p0) ++dc;
                        setProperty("Native1080RtInfo",U64(first.targetGenFormat)|(U64(pEnd-pStart)<<16)|
                                    (U64(first.doClear ? 1u : 0u)<<24)|(U64(first.targetID)<<32)|(U64(first.psBytes)<<48),64);
                        setProperty("Native1080RtCtr",cpx[540u*rdw+960u],32);
                        setProperty("Native1080Rt00",p0,32);
                        setProperty("Native1080RtDiff",dc,32);
                    }
                    ++passes;
                    ++render3DPasses;
#ifndef IGGT_NATIVE_HOST_TEST
                    if (render3DPasses<=16u || (render3DPasses & 63u)==0u)
#endif
                    {
                        setProperty("NativeLastPass",resp.passIndex,32);
                        setProperty("NativeLastFence",resp.fenceValue,32);
                    }
                }
            }
        }
        retainedCount=plan.residentCount; retainedEnd=plan.residentEnd;
        if (reuseImages && ok && !hasUav && pEnd<plan.drawCount) {
            // A write to any external target can alias other surface handles.
            // In that case discard every external snapshot. No image crosses
            // a submission, a resolve or a UAV write.
            const bool externalWrite=pool.isExternal(first.targetID) || (passRt1 && pool.isExternal(first.rt1ID));
            for (U32 k=plan.residentCount;k<stagedTexCnt;++k) {
                const auto &img=stagedTex[k];
                const U32 id=img.src.id;
                if (id==first.targetID || (passRt1 && id==first.rt1ID) || img.scale!=1u) continue;
                if (pool.isExternal(id) && (externalWrite || plan.execLastSamplePass[k]!=pStart || !stableSurface(id))) continue;
                retainedEnd=img.offset+img.pitch*img.rows;
                if (retainedCount!=k) {
                    stagedTex[retainedCount]=img;
                    plan.execLastSamplePass[retainedCount]=plan.execLastSamplePass[k];
                }
                ++retainedCount;
            }
            if (outputInPool && (!externalWrite || stableSurface(first.targetID))) {
                const auto &out=plan.execOutput;
                stagedTex[retainedCount]=out;
                plan.execLastSamplePass[retainedCount++]=pStart;
                retainedEnd=out.offset+out.pitch*out.rows;
                ++pooledColors;
            }
        }
        pStart=pEnd;
    }
#ifndef IGGT_NATIVE_HOST_TEST
    if (ok && timingCount>=12u) {
        setProperty("NativePassTimings",plan.timings,timingCount*sizeof(plan.timings[0]));
        setProperty("NativeStoreTimings",plan.stores,timingCount*sizeof(plan.stores[0]));
        setProperty("NativeResidentReasons",plan.residentReasons,32);
        setProperty("NativeInputCount",inputCount,32);
        if (inputCount) setProperty("NativeInputTimings",plan.inputs,inputCount*sizeof(plan.inputs[0]));
    }
#endif
    gt->releaseClientArena(slot);
    arena->release();
    while (ok && nextResolve<plan.resolveCount) {
        if (!execResolveOp(plan.resolves[nextResolve])) { ok=false; rfail(19u,nextResolve); }
        ++nextResolve;
    }
    if (ok && plan.hasPostBlit && plan.postBlit.count) {
        work->plan=plan.postBlit;
        if (!execute(pool)) return rfail(18u,plan.postBlit.count);
    }
    return ok;
}

struct MixedCbSlice {
    enum Kind : unsigned char { SliceRender = 0, SliceCompute = 1, SliceBlit = 2 };
    unsigned short start;
    unsigned short end;
    Kind kind;
};

#ifndef _MSC_VER
__attribute__((noinline))
#endif
static bool buildMixedSlices(const Submission &request, const Storage<Mapping> &pool,
                             MixedCbSlice slices[128], U32 &outCount) {
    outCount = 0u;
    const auto *listReg = pool.list(request.segments);
    const auto *cmdReg  = pool.list(request.commands);
    if (!listReg || !cmdReg || listReg->bytes < 40u || cmdReg->bytes < 68u) return false;
    const U32 segOff = (listReg->bytes >= 64u && readWord(listReg->cpu + 12u) == 0x40000001u) ? 24u : 0u;
    if (listReg->bytes - segOff < 40u) return false;
    const unsigned char *outer = listReg->cpu + segOff;
    const U32 segBytes = U32(listReg->bytes - segOff);
    const U32 nSub = readWord(outer + 8u);
    const U32 totalSegBytes = readWord(outer + 12u) & 0x0FFFFFFFu;
    if (nSub < 2u || !validSubsegmentCount(nSub,totalSegBytes) || totalSegBytes > segBytes) return false;
    U32 curSubOff = 16u;
    bool sawRender = false, sawOther = false;
    for (U32 sub = 0u; sub < nSub; ++sub) {
        if (curSubOff + 24u > totalSegBytes) return false;
        const unsigned char *sHdr = outer + curSubOff;
        const U32 cmdStart = readWord(sHdr + 8u), cmdEnd = readWord(sHdr + 12u);
        const U32 groupCount = readWord(sHdr + 20u);
        const U32 subBytes = 24u + groupCount * 88u;
        if (!groupCount || groupCount > MaxResources || curSubOff + subBytes > totalSegBytes ||
            U64(cmdStart) + 4u > cmdEnd || cmdEnd > cmdReg->bytes || (cmdStart % 4u))
            return false;
        const U32 tok = readWord(cmdReg->cpu + cmdStart);
        MixedCbSlice::Kind kind = MixedCbSlice::SliceRender;
        if (tok == 0x40000u) {
            kind = MixedCbSlice::SliceCompute;
        } else if (tok == 0x30000u || tok == 0x30001u || tok == 0x30002u || tok == 0x30003u) {
            kind = MixedCbSlice::SliceBlit;
        } else if (tok == 0x10000u && cmdStart + 32u <= cmdEnd) {
            const U32 tok1 = readWord(cmdReg->cpu + cmdStart + 28u);
            if (tok1 == 0x30001u || tok1 == 0x30002u || tok1 == 0x30003u ||
                (tok1 == 0x10003u && cmdStart + 64u <= cmdEnd && readWord(cmdReg->cpu + cmdStart + 60u) == 0x30001u))
                kind = MixedCbSlice::SliceBlit;
        }
        if (kind == MixedCbSlice::SliceRender) sawRender = true;
        else sawOther = true;
        if (kind != MixedCbSlice::SliceCompute && outCount > 0u && slices[outCount - 1u].kind == kind) {
            slices[outCount - 1u].end = static_cast<unsigned short>(sub + 1u);
        } else {
            if (outCount >= 128u) return false;
            slices[outCount++] = {static_cast<unsigned short>(sub), static_cast<unsigned short>(sub + 1u), kind};
        }
        curSubOff += subBytes;
    }
    return sawRender && sawOther && outCount >= 2u;
}

IOReturn IOAccelIntelGtUserClient::submit(const Submission &request) {
    service->lastExecFailSite=service->lastExecFailDetail=0;
    enum { ModeNone, ModeBlit, ModeCompute, ModeRender, ModeMixed } mode=ModeNone;
    U32 computeWalkers=1u;
    MixedCbSlice mixedSlices[128];
    U32 mixedSliceCount=0u;
    if (service->work->prepare(request,*shared->storage)) mode=ModeBlit;
    else if (planCompute(request,*shared->storage,*service->computePlan,0u)) {
        computeWalkers=service->computePlan->totalWalkers;
        bool allValid=true;
        if (computeWalkers>1u) {
            // Fail-closed: validate walkers 1..N-1 before executing walker 0 on hardware.
            for (U32 w=computeWalkers-1u; w>=1u; --w) {
                if (!selectComputeWalker(request,*shared->storage,*service->computePlan,w)) {
                    allValid=false;
                    break;
                }
            }
            if (allValid) allValid=selectComputeWalker(request,*shared->storage,*service->computePlan,0u);
        }
        if (allValid) mode=ModeCompute;
    }
    if (mode==ModeNone && planRender(request,*shared->storage,*service->renderPlan)) mode=ModeRender;
    if (mode==ModeNone &&
        ((service->renderPlan->rejectReason==2u && service->renderPlan->rejectDetail==0x40000u) ||
         (service->renderPlan->rejectReason==28u && (service->renderPlan->rejectDetail & 0xFF000u)==0x31000u)) &&
        buildMixedSlices(request,*shared->storage,mixedSlices,mixedSliceCount)) {
        // Fail-closed preflight of all mixed render + compute + blit slices before touching GPU!
        bool allSlicesOk=true;
        for (U32 si=0u; si<mixedSliceCount && allSlicesOk; ++si) {
            const auto &sl=mixedSlices[si];
            if (sl.kind == MixedCbSlice::SliceCompute) {
                if (!planCompute(request,*shared->storage,*service->computePlan,0u,sl.start,sl.end)) {
                    allSlicesOk=false;
                } else {
                    const U32 tw=service->computePlan->totalWalkers;
                    for (U32 w=1u; w<tw && allSlicesOk; ++w)
                        if (!selectComputeWalker(request,*shared->storage,*service->computePlan,w))
                            allSlicesOk=false;
                }
            } else if (sl.kind == MixedCbSlice::SliceBlit) {
                if (!service->work->prepare(request,*shared->storage,sl.start,sl.end))
                    allSlicesOk=false;
            } else {
                if (!planRender(request,*shared->storage,*service->renderPlan,sl.start,sl.end))
                    allSlicesOk=false;
            }
        }
        if (allSlicesOk) mode=ModeMixed;
    }
    if (mode==ModeNone) {
        ++service->submitRejects;
        service->setProperty("NativeLastRejectFlags",request.flags,32);
        service->setProperty("NativeLastRejectCmd",request.commands,32);
        service->setProperty("NativeLastRejectSeg",request.segments,32);
        U32 rFirstTok=0u, rNSub=0u;
        const auto *rList=shared->storage->list(request.segments);
        const auto *rCmd=shared->storage->list(request.commands);
        if (rList && rList->bytes>=40u) {
            const U32 sOff=(rList->bytes>=64u && readWord(rList->cpu+12)==0x40000001u) ? 24u : 0u;
            if (sOff+40u<=rList->bytes) {
                rNSub=readWord(rList->cpu+sOff+8u);
                const U32 cStart=readWord(rList->cpu+sOff+24u);
                if (rCmd && U64(cStart)+4u<=rCmd->bytes) rFirstTok=readWord(rCmd->cpu+cStart);
            }
        }
        service->setProperty("NativeLastRejectFirstTok",rFirstTok,32);
        service->setProperty("NativeLastRejectNSub",rNSub,32);
        auto &diag=service->computePlan->dispatchReject;
        if (diag.check!=ComputeDispatchReject::None) {
            service->setProperty("NativeDispatchReject",&diag,U32(sizeof(diag)));
            service->setProperty("NativeDispatchRejectIndex",service->submitRejects,32);
        }
        if (rFirstTok==0x40000u) {
            service->setProperty("NativeLastRejectReason",service->computePlan->rejectReason,32);
            service->setProperty("NativeLastRejectDetail",service->computePlan->rejectDetail,32);
        } else {
            service->setProperty("NativeLastRejectReason",service->renderPlan->rejectReason,32);
            service->setProperty("NativeLastRejectDetail",service->renderPlan->rejectDetail,32);
            if (service->renderPlan->badTok30001)
                service->setProperty("NativeLastTok30001",service->renderPlan->badTok30001,32);
            if (service->renderPlan->badSubInfo)
                service->setProperty("NativeLastRejectSubInfo",service->renderPlan->badSubInfo,32);
#ifndef IGGT_NATIVE_HOST_TEST
            if (service->renderPlan->badSubCmdLen)
                service->setProperty("NativeLastRejectCmdDump",service->renderPlan->badSubCmdDump,service->renderPlan->badSubCmdLen);
#endif
            if (service->renderPlan->badPsMeta || service->renderPlan->badPsWords) {
                service->setProperty("NativeLastBadPsMeta",service->renderPlan->badPsMeta,32);
                service->setProperty("NativeLastBadPsWords",service->renderPlan->badPsWords,64);
                service->setProperty("NativeLastBadPsZeroLen",service->renderPlan->badPsZeroLen,32);
#ifndef IGGT_NATIVE_HOST_TEST
                if (service->renderPlan->badPsDumpLen)
                    service->setProperty("NativeLastBadPsDump",service->renderPlan->badPsDump,service->renderPlan->badPsDumpLen);
#endif
            }
        }
#ifndef IGGT_NATIVE_HOST_TEST
        {
            char pname[24]={};
            proc_selfname(pname,sizeof(pname));
            service->setProperty("NativeLastRejectProc",pname);
            if (service->submitRejects<=32u) {
                char line[128]={};
                if (service->computePlan->rejectExtra) {
                    snprintf(line,sizeof(line),"R#%u %s c=%u t=%#x n=%u br=%#x rr=%u/%#x cr=%u/%#x x=%#x|",
                             service->submitRejects,pname,request.count,rFirstTok,rNSub,
                             service->work->lastFailStep,
                             service->renderPlan->rejectReason,service->renderPlan->rejectDetail,
                             service->computePlan->rejectReason,service->computePlan->rejectDetail,
                             service->computePlan->rejectExtra);
                } else {
                    snprintf(line,sizeof(line),"R#%u %s c=%u t=%#x n=%u br=%#x rr=%u/%#x cr=%u/%#x|",
                             service->submitRejects,pname,request.count,rFirstTok,rNSub,
                             service->work->lastFailStep,
                             service->renderPlan->rejectReason,service->renderPlan->rejectDetail,
                             service->computePlan->rejectReason,service->computePlan->rejectDetail);
                }
                service->appendRejectLog(line);
                // Keep the first sample only: the kernel can be 16 KiB and later rejects repeat the same shape.
                auto *cp=service->computePlan;
                if (cp->rejectDumpWords && !service->getProperty("NativeCompRejectDump")) {
                    service->setProperty("NativeCompRejectDump",cp->rejectDump,cp->rejectDumpWords*U32(sizeof(U32)));
                    service->setProperty("NativeCompRejectKernel",cp->kernel,cp->kernelBytes);
                }
            }
        }
#endif
        service->publishCounts();
        return kIOReturnUnsupported;
    }

    U64 start=0,end=0;
    clock_get_uptime(&start);
    service->recentMode=U32(mode);
    service->recentStart=start;
    service->recentEnd=0;
    service->recentDraws=mode==ModeRender ? service->renderPlan->drawCount : 0u;
    service->recentWalkers=mode==ModeCompute ? computeWalkers : 0u;
    if (service->recentWalkers>service->peakWalkers) service->peakWalkers=service->recentWalkers;
    bool ok=false;
    if (mode==ModeBlit) ok=service->execute(*shared->storage);
    else if (mode==ModeCompute) {
        const U32 runWalkers=computeWalkers ? computeWalkers : 1u;
        ok=service->executeCompute(*shared->storage,runWalkers==1u,true);
        for (U32 w=1u; ok && w<runWalkers; ++w) {
            ok=selectComputeWalker(request,*shared->storage,*service->computePlan,w) &&
               service->executeCompute(*shared->storage,(w+1u)==runWalkers,false);
        }
    }
    else if (mode==ModeMixed) {
        ok=true;
        for (U32 si=0u; ok && si<mixedSliceCount; ++si) {
            const auto &sl=mixedSlices[si];
            if (sl.kind == MixedCbSlice::SliceCompute) {
                ok=planCompute(request,*shared->storage,*service->computePlan,0u,sl.start,sl.end);
                if (ok) {
                    const U32 tw=service->computePlan->totalWalkers ? service->computePlan->totalWalkers : 1u;
                    ok=service->executeCompute(*shared->storage,tw==1u,true);
                    for (U32 w=1u; ok && w<tw; ++w) {
                        ok=selectComputeWalker(request,*shared->storage,*service->computePlan,w) &&
                           service->executeCompute(*shared->storage,(w+1u)==tw,false);
                    }
                }
            } else if (sl.kind == MixedCbSlice::SliceBlit) {
                ok=service->work->prepare(request,*shared->storage,sl.start,sl.end) &&
                   service->execute(*shared->storage);
            } else {
                ok=planRender(request,*shared->storage,*service->renderPlan,sl.start,sl.end) &&
                   service->executeRender(*shared->storage);
            }
        }
    }
    else ok=service->executeRender(*shared->storage);
    if ((mode==ModeRender || mode==ModeMixed) && service->renderPlan->skippedDraws) {
        service->skippedDraws+=service->renderPlan->skippedDraws;
        service->setProperty("NativeSkippedDraws",service->renderPlan->skippedDraws,32);
        service->setProperty("NativeLastSkipInfo",service->renderPlan->lastSkipInfo,32);
        if (service->renderPlan->badPsMeta || service->renderPlan->badPsWords || service->renderPlan->badPsZeroLen) {
            service->setProperty("NativeLastBadPsMeta",service->renderPlan->badPsMeta,32);
            service->setProperty("NativeLastBadPsWords",service->renderPlan->badPsWords,64);
            service->setProperty("NativeLastBadPsZeroLen",service->renderPlan->badPsZeroLen,32);
#ifndef IGGT_NATIVE_HOST_TEST
            if (service->renderPlan->badPsDumpLen)
                service->setProperty("NativeLastBadPsDump",service->renderPlan->badPsDump,service->renderPlan->badPsDumpLen);
#endif
        }
    }
    if (!ok) {
        ++service->execFails;
        service->setProperty("NativeLastExecFailMode",U32(mode),32);
#ifndef IGGT_NATIVE_HOST_TEST
        if (service->execFails<=32u) {
            char pname[24]={};
            proc_selfname(pname,sizeof(pname));
            char line[128]={};
            snprintf(line,sizeof(line),"E#%u %s m=%u s=%u/%#x|",
                     service->execFails,pname,U32(mode),service->lastExecFailSite,service->lastExecFailDetail);
            service->appendRejectLog(line);
        }
#endif
        service->publishCounts();
        return kIOReturnIOError;
    }
    clock_get_uptime(&end);
    service->recentEnd=end;
    service->submitTimeTicks+=end-start;
    ++service->submissions;
    for (unsigned i=0;i<2;++i) {
        Notification message(i ? request.completed : request.scheduled,start,end);
        io_user_reference_t args[7];
        for (unsigned k=0;k<7;++k) args[k]=message.words[k];
        const auto result=sendAsyncResult64WithOptions(completion,kIOReturnSuccess,args,7,0);
        if (result!=kIOReturnSuccess) {
            service->publishCounts();
            return result;
        }
        ++service->notifications;
    }
#ifdef IGGT_NATIVE_HOST_TEST
    service->publishCounts();
#else
    if (service->submissions<=32u || (service->submissions & 63u)==0u)
        service->publishCounts();
#endif
    return kIOReturnSuccess;
}
