// SPDX-License-Identifier: MIT
// Bounded BGRA8 upload through the existing driver-owned BCS0 scratch page.
// The callback must fence AND retire each batch before returning success.
#ifndef IntelGtScanoutUpload_hpp
#define IntelGtScanoutUpload_hpp

#include "IntelGtBlitABI.h"
#include "IntelGtBlitter.hpp"
#include "IntelGtCopyPlan.hpp"
#include "IntelGtScanoutLive.hpp"

#define IG_GTSU_NOT_ATTEMPTED 0u
#define IG_GTSU_OK 1u
#define IG_GTSU_BAD_INPUT 2u
#define IG_GTSU_BAD_TARGET 3u
#define IG_GTSU_BAD_STORAGE 4u
#define IG_GTSU_BAD_IO 5u
#define IG_GTSU_PLAN_FAILED 6u
#define IG_GTSU_ENCODE_FAILED 7u
#define IG_GTSU_MAPPING_CHANGED 8u
#define IG_GTSU_SUBMIT_FAILED 9u

struct IGGtScanoutUploadInput {
    const unsigned char *pixels;
    IGU32 x, y, width, height, pitch, bytes;
};

struct IGGtScanoutUploadTarget {
    IGGtScanoutPlan plan;
    IGU32 width, height, pitch, control;
};

struct IGGtScanoutUploadStorage {
    unsigned char *source;
    IGU32 sourceBytes, sourceAddress;
    IGU32 *batch;
    IGU32 batchWords, fenceAddress;
    IGU32 *sequence;
};

struct IGGtScanoutUploadIo {
    void *context;
    bool (*mappingCurrent)(void *);
    bool (*submitAndRetire)(void *, IGU32 sequence);
};

struct IGGtScanoutUploadResult {
    IGU32 verdict;
    IGU32 detail;
    IGU32 rowsCompleted;
    IGU32 bandsCompleted;
    IGU32 pixelBytesCompleted;
};

static inline IGU32 igGtScanoutUpload32(const IGGtScanoutUploadInput *input,
                                       const IGGtScanoutUploadTarget *target,
                                       const IGGtScanoutUploadStorage *storage,
                                       const IGGtScanoutUploadIo *io,
                                       IGGtScanoutUploadResult *out)
{
    if (!out) return IG_GTSU_BAD_INPUT;
    *out=IGGtScanoutUploadResult{};
    const auto finish=[out](IGU32 verdict)->IGU32 { out->verdict=verdict; return verdict; };
    IGU64 needed=0;
    if (!input || !input->pixels || input->width>1024u || input->height>1024u ||
        input->pitch>4096u || (input->pitch&3u) ||
        !igGtCopy32SurfaceBytes(input->width,input->height,input->pitch,&needed) ||
        needed>input->bytes || input->bytes>IGGT_COPY32_MAX_BYTES)
        return finish(IG_GTSU_BAD_INPUT);
    if (!target || !igFbPlaneEnabled(target->control) || !igPresentLinearLayout(target->control) ||
        !igGtScanoutBgra8(target->control)) return finish(IG_GTSU_BAD_TARGET);
    IGGtScanoutFill whole={};
    out->detail=igGtScanoutFillRect32(&target->plan,target->width,target->height,
        target->pitch,4u,input->x,input->y,input->width,input->height,&whole);
    if (!igGtScanoutFillSucceeded(out->detail)) return finish(IG_GTSU_BAD_TARGET);
    if (!storage || !storage->source || storage->sourceBytes<IG_GTCP_SCRATCH_BYTES_POLICY_4096 ||
        (storage->sourceAddress&4095u) || !storage->batch || storage->batchWords<16u || !storage->sequence)
        return finish(IG_GTSU_BAD_STORAGE);
    if (!io || !io->context || !io->mappingCurrent || !io->submitAndRetire)
        return finish(IG_GTSU_BAD_IO);

    const GTBlitSurface32 source={storage->sourceAddress,IG_GTCP_SCRATCH_BYTES_POLICY_4096,input->pitch};
    // height is <=1024 and each successful plan advances at least one row.
    while (out->rowsCompleted<input->height) {
        IGGtCopy32Chunk chunk={};
        out->detail=igGtCopy32PlanChunk(input->width,input->height,input->pitch,
            out->rowsCompleted,IG_GTCP_SCRATCH_BYTES_POLICY_4096,&chunk);
        if (!igGtCopy32PlanSucceeded(out->detail)) return finish(IG_GTSU_PLAN_FAILED);
        IGGtScanoutFill band={};
        out->detail=igGtScanoutFillRect32(&target->plan,target->width,target->height,
            target->pitch,4u,input->x,input->y+out->rowsCompleted,input->width,chunk.rows,&band);
        if (!igGtScanoutFillSucceeded(out->detail)) return finish(IG_GTSU_PLAN_FAILED);
        // 2026-12-03: the band above stays the bounds judgement, but its
        // rebased address is no longer the blit base. The destination is the
        // page-aligned window with the band's real (x, y): a linear base must
        // be cacheline aligned on Gen8+, and gpuBase + y*stride + x*4 was
        // aligned only when x was a multiple of 16.
        const GTBlitSurface32 dest={target->plan.gpuBase,target->plan.mappedBytes,band.pitch};
        IGU32 sequence=*storage->sequence+1u;
        if (!sequence) sequence=1u;
        IGU32 batch[16]={};
        if (!gtEncodeCopy32(batch,16u,source,dest,input->width,chunk.rows,
                            storage->fenceAddress,sequence,
                            input->x,input->y+out->rowsCompleted))
            return finish(IG_GTSU_ENCODE_FAILED);
        if (!io->mappingCurrent(io->context)) return finish(IG_GTSU_MAPPING_CHANGED);

        // Only CPU-stage the source. The destination is changed solely by BCS0.
        // No scratch or batch reuse occurs until submitAndRetire returns true.
        for (IGU32 i=0; i<IG_GTCP_SCRATCH_BYTES_POLICY_4096; ++i) storage->source[i]=0;
        for (IGU32 i=0; i<chunk.usedBytes; ++i) storage->source[i]=input->pixels[chunk.byteOffset+i];
        for (IGU32 i=0; i<16u; ++i) storage->batch[i]=batch[i];
        *storage->sequence=sequence;
        if (!io->submitAndRetire(io->context,sequence)) return finish(IG_GTSU_SUBMIT_FAILED);
        out->rowsCompleted+=chunk.rows;
        ++out->bandsCompleted;
        out->pixelBytesCompleted+=chunk.rows*input->width*4u;
    }
    if (!io->mappingCurrent(io->context)) return finish(IG_GTSU_MAPPING_CHANGED);
    return finish(IG_GTSU_OK);
}

static inline const char *igGtScanoutUploadVerdictName(IGU32 verdict)
{
    switch (verdict) {
    case IG_GTSU_NOT_ATTEMPTED: return "not-attempted";
    case IG_GTSU_OK: return "all-upload-bands-fenced-and-retired";
    case IG_GTSU_BAD_INPUT: return "invalid-upload-surface";
    case IG_GTSU_BAD_TARGET: return "invalid-bgra8-scanout-rectangle";
    case IG_GTSU_BAD_STORAGE: return "upload-scratch-unavailable";
    case IG_GTSU_BAD_IO: return "upload-callbacks-unavailable";
    case IG_GTSU_PLAN_FAILED: return "upload-band-plan-failed";
    case IG_GTSU_ENCODE_FAILED: return "upload-band-encode-failed";
    case IG_GTSU_MAPPING_CHANGED: return "scanout-mapping-not-current";
    case IG_GTSU_SUBMIT_FAILED: return "upload-band-did-not-retire";
    default: return "unknown-upload-verdict";
    }
}

#endif // IntelGtScanoutUpload_hpp
