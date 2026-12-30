// SPDX-License-Identifier: MIT
// iggt-shaderd: Root helper daemon that translates unseen Apple Gen11 (Ice Lake)
// compute and 3D VS/PS shader binaries into Tiger Lake Gen12 (12p1) binaries
// using Intel's libiga_s64 (IGA_GEN11 -> rewriter -> IGA_GEN12p1 with SWSB
// auto-dependencies). Maintains a two-tier translation cache (Tier 1: 64 MiB /
// 4096-entry in-memory LRU; Tier 2: persistent /var/db/iggt-shader-cache/v119/)
// so kext ShaderCache misses and reboots serve translated binaries in <0.5 ms
// without re-invoking IGA.
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <cerrno>
#include <chrono>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <list>
#include <memory>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "IntelGtGen11Translate.hpp"
#include "IntelGtTranslatorABI.h"

using namespace IntelGtConnection;

namespace {
constexpr uint32_t IGGT_SHADERD_CACHE_VER  = 119u;
constexpr uint32_t IGGT_SHADERD_DISK_MAGIC = 0x43474749u; // 'IGGC'
constexpr const char *IGGT_SHADERD_CACHE_ROOT = "/var/db/iggt-shader-cache";
constexpr size_t IGGT_SHADERD_MAX_FAIL_DUMPS  = 32u;

volatile sig_atomic_t gStop = 0;
void onSignal(int) { gStop = 1; }

struct Hash128 {
    uint64_t lo = 0u;
    uint64_t hi = 0u;
    bool operator==(const Hash128 &o) const noexcept { return lo == o.lo && hi == o.hi; }
};

struct Hash128Hasher {
    size_t operator()(const Hash128 &h) const noexcept {
        return static_cast<size_t>(h.lo ^ (h.hi * 0x9e3779b97f4a7c15ULL));
    }
};

// Fast 64-bit word-at-a-time 128-bit mixer (16 bytes/iter dual-accumulator loop
// with xxHash64 primes + SplitMix64 finalizer). Hashes 431 KiB in ~30 us.
struct FastHash128 {
    uint64_t lo = 0xcbf29ce484222325ULL;
    uint64_t hi = 0x84222325cbf29ce4ULL;

    static inline uint64_t rotl64(uint64_t x, unsigned r) noexcept {
        return (x << r) | (x >> (64u - r));
    }

    static inline uint64_t fmix64(uint64_t z) noexcept {
        z ^= z >> 30;
        z *= 0xbf58476d1ce4e5b9ULL;
        z ^= z >> 27;
        z *= 0x94d049bb133111ebULL;
        z ^= z >> 31;
        return z;
    }

    inline void mixWord(uint64_t w) noexcept {
        lo ^= w;
        lo *= 0x9e3779b185ebca87ULL;
        lo = rotl64(lo, 31) + 0x165667b19e3779f9ULL;
        hi ^= (w ^ rotl64(lo, 23));
        hi *= 0xc2b2ae3d27d4eb4fULL;
        hi = rotl64(hi, 27) + 0x85ebca77c2b2ae63ULL;
    }

    inline void mixU32(uint32_t v) noexcept {
        mixWord(static_cast<uint64_t>(v) | (0x9e3779b9ULL << 32));
    }

    inline void mixU32Pair(uint32_t a, uint32_t b) noexcept {
        mixWord(static_cast<uint64_t>(a) | (static_cast<uint64_t>(b) << 32));
    }

    inline void mixBytes(const void *data, size_t len) noexcept {
        const auto *p = static_cast<const uint8_t *>(data);
        mixWord(static_cast<uint64_t>(len));
        size_t i = 0u;
        for (; i + 16u <= len; i += 16u) {
            uint64_t w0 = 0u, w1 = 0u;
            std::memcpy(&w0, p + i, 8u);
            std::memcpy(&w1, p + i + 8u, 8u);
            lo ^= w0;
            lo *= 0x9e3779b185ebca87ULL;
            lo = rotl64(lo, 31) ^ w1;
            lo += 0x165667b19e3779f9ULL;
            hi ^= w1;
            hi *= 0xc2b2ae3d27d4eb4fULL;
            hi = rotl64(hi, 27) ^ w0;
            hi += 0x85ebca77c2b2ae63ULL;
        }
        if (i + 8u <= len) {
            uint64_t w = 0u;
            std::memcpy(&w, p + i, 8u);
            mixWord(w);
            i += 8u;
        }
        if (i < len) {
            uint64_t tail = 0u;
            std::memcpy(&tail, p + i, len - i);
            mixWord(tail ^ (static_cast<uint64_t>(len - i) << 56));
        }
    }

    inline Hash128 finish() const noexcept {
        const uint64_t fLo = fmix64(lo ^ rotl64(hi, 31));
        const uint64_t fHi = fmix64(hi ^ rotl64(fLo, 19));
        return {fLo, fHi};
    }
};

uint64_t hashPayload64(const uint8_t *data, uint32_t len) {
    FastHash128 h;
    h.mixU32(IGGT_SHADERD_DISK_MAGIC);
    h.mixBytes(data, len);
    const Hash128 r = h.finish();
    return r.lo ^ r.hi;
}

// Hash ONLY the exact job inputs that affect the translated Gen12 binary & replyFlags.
Hash128 hashTranslateJob(const IgGtTranslateJob &job) {
    FastHash128 h;
    h.mixU32Pair(IGGT_SHADERD_CACHE_VER, job.stage);
    h.mixU32(job.gen11Bytes);

    if (job.stage == IGGT_TRANS_STAGE_COMPUTE) {
        const bool useRawIndirect = (job.reserved[1] != 0u);
        h.mixU32Pair(job.simd16, job.reserved[1]);
        if (!useRawIndirect) {
            const uint32_t hasLocal = (job.reserved[0] != 0u) ? 1u : 0u;
            const uint32_t cdw = (job.curbeDwords <= IGGT_TRANS_MAX_CURBE_DWORDS)
                                     ? job.curbeDwords
                                     : IGGT_TRANS_MAX_CURBE_DWORDS;
            h.mixU32Pair(hasLocal, cdw);
            h.mixU32Pair(job.threadsPerGroup, job.groupCountY);
            if (cdw > 0u) {
                h.mixBytes(job.curbe, static_cast<size_t>(cdw) * sizeof(uint32_t));
            }
            if (hasLocal) {
                h.mixBytes(job.localR1, sizeof(job.localR1));
                h.mixBytes(job.localR2, sizeof(job.localR2));
            }
        }
    } else if (job.stage == IGGT_TRANS_STAGE_VS || job.stage == IGGT_TRANS_STAGE_PS) {
        const bool isVs = (job.stage == IGGT_TRANS_STAGE_VS);
        // Identity-BTI PS (psUseNativeBtiBufs=bit4 && psIdentityBti=bit6) keeps Apple BTIs verbatim
        // and never consults curbe[] buffer VAs/BTIs.
        const bool isIdentityPs = !isVs && ((job.reserved[0] & (16u | 64u)) == (16u | 64u));
        h.mixU32Pair(job.constGrfs, isVs ? 0u : job.sbeAttrs);
        h.mixU32Pair(job.vsBufBaseVa, job.vsBufBti);
        h.mixU32Pair(job.psTexBti, job.reserved[0]);
        h.mixU32Pair(job.reserved[1], job.reserved[2]);
        if (isVs || !isIdentityPs) {
            const uint32_t cdw = (job.curbeDwords <= IGGT_TRANS_MAX_CURBE_DWORDS)
                                     ? job.curbeDwords
                                     : IGGT_TRANS_MAX_CURBE_DWORDS;
            h.mixU32(cdw);
            if (cdw > 0u) {
                h.mixBytes(job.curbe, static_cast<size_t>(cdw) * sizeof(uint32_t));
            }
        }
    }

    if (job.gen11Bytes > 0u && job.gen11Bytes <= IGGT_TRANS_MAX_SHADER_BYTES) {
        h.mixBytes(job.gen11, job.gen11Bytes);
    }
    return h.finish();
}

struct DiskCacheHeader {
    uint32_t magic;
    uint32_t version;
    uint64_t hashLo;
    uint64_t hashHi;
    uint32_t stage;
    uint32_t gen11Bytes;
    uint32_t replyFlags;
    uint32_t gen12Bytes;
    uint64_t payloadHash;
};
static_assert(sizeof(DiskCacheHeader) == 48u, "DiskCacheHeader packed size");

bool ensureDir(const char *path) {
    if (mkdir(path, 0755) == 0) return true;
    if (errno == EEXIST) {
        struct stat st = {};
        return (stat(path, &st) == 0 && S_ISDIR(st.st_mode));
    }
    return false;
}

std::string versionedCacheDir() {
    char buf[128];
    std::snprintf(buf, sizeof(buf), "%s/v%u", IGGT_SHADERD_CACHE_ROOT,
                  static_cast<unsigned int>(IGGT_SHADERD_CACHE_VER));
    return std::string(buf);
}

size_t sweepDiskCacheDir(const std::string &dir, bool onlyTmp, size_t *outBinCount = nullptr) {
    if (outBinCount) *outBinCount = 0u;
    DIR *d = opendir(dir.c_str());
    if (!d) return 0u;
    size_t removed = 0u;
    size_t bins = 0u;
    while (struct dirent *ent = readdir(d)) {
        const char *nm = ent->d_name;
        if (nm[0] == '\0' || nm[0] == '.') continue;
        const size_t len = std::strlen(nm);
        const bool isTmp = (len > 4u && std::strcmp(nm + len - 4u, ".tmp") == 0);
        const bool isBin = (len > 4u && std::strcmp(nm + len - 4u, ".bin") == 0);
        if (onlyTmp ? isTmp : (isTmp || isBin)) {
            const std::string full = dir + "/" + nm;
            if (unlink(full.c_str()) == 0) ++removed;
        } else if (isBin) {
            ++bins;
        }
    }
    closedir(d);
    if (outBinCount) *outBinCount = bins;
    return removed;
}

struct CachedShader {
    Hash128 key;
    uint32_t stage = 0u;
    uint32_t gen11Bytes = 0u;
    uint32_t replyFlags = 0u;
    uint32_t gen12Bytes = 0u;
    std::vector<uint8_t> gen12;
};

class ShaderTranslationCache {
public:
    static constexpr size_t kMaxRamEntries = 4096u;
    static constexpr size_t kMaxRamBytes   = 64u * 1024u * 1024u; // 64 MiB

    uint64_t ramHits  = 0u;
    uint64_t diskHits = 0u;
    uint64_t igaCount = 0u;
    uint64_t igaFails = 0u;

    void initDisk() {
        cacheDir_ = versionedCacheDir();
        diskEnabled_ = ensureDir(IGGT_SHADERD_CACHE_ROOT) && ensureDir(cacheDir_.c_str());
        if (diskEnabled_) {
            size_t existingBins = 0u;
            const size_t sweptTmp = sweepDiskCacheDir(cacheDir_, /*onlyTmp=*/true, &existingBins);
            fprintf(stderr,
                    "[iggt-shaderd] cache ready: dir=%s (%zu disk entries, swept %zu stale .tmp, RAM cap %zu MiB / %zu)\n",
                    cacheDir_.c_str(), existingBins, sweptTmp,
                    kMaxRamBytes / (1024u * 1024u), kMaxRamEntries);
        } else {
            fprintf(stderr,
                    "[iggt-shaderd] WARNING: disk cache unavailable at %s (errno=%d); using RAM-only LRU (%zu MiB / %zu)\n",
                    cacheDir_.c_str(), errno,
                    kMaxRamBytes / (1024u * 1024u), kMaxRamEntries);
        }
    }

    bool lookupRam(const Hash128 &key, uint32_t stage, uint32_t gen11Bytes,
                   uint32_t &outReplyFlags, uint32_t &outGen12Bytes, unsigned char *outBuf) {
        auto it = index_.find(key);
        if (it == index_.end()) return false;
        auto lit = it->second;
        if (lit->stage != stage || lit->gen11Bytes != gen11Bytes ||
            lit->gen12Bytes != lit->gen12.size() ||
            lit->gen12Bytes < 16u || lit->gen12Bytes > IGGT_TRANS_MAX_SHADER_BYTES) {
            return false;
        }
        if (lit != lru_.begin()) {
            lru_.splice(lru_.begin(), lru_, lit);
        }
        outReplyFlags = lit->replyFlags;
        outGen12Bytes = lit->gen12Bytes;
        std::memcpy(outBuf, lit->gen12.data(), lit->gen12Bytes);
        ++ramHits;
        return true;
    }

    void insertRam(const Hash128 &key, uint32_t stage, uint32_t gen11Bytes,
                   uint32_t replyFlags, const uint8_t *gen12Data, uint32_t gen12Bytes) {
        if (!gen12Data || gen12Bytes < 16u || gen12Bytes > IGGT_TRANS_MAX_SHADER_BYTES) return;
        auto it = index_.find(key);
        if (it != index_.end()) {
            auto lit = it->second;
            ramBytes_ -= lit->gen12.size();
            lit->stage = stage;
            lit->gen11Bytes = gen11Bytes;
            lit->replyFlags = replyFlags;
            lit->gen12Bytes = gen12Bytes;
            lit->gen12.assign(gen12Data, gen12Data + gen12Bytes);
            ramBytes_ += lit->gen12.size();
            if (lit != lru_.begin()) {
                lru_.splice(lru_.begin(), lru_, lit);
            }
            evictRamIfNeeded();
            return;
        }
        CachedShader entry;
        entry.key = key;
        entry.stage = stage;
        entry.gen11Bytes = gen11Bytes;
        entry.replyFlags = replyFlags;
        entry.gen12Bytes = gen12Bytes;
        entry.gen12.assign(gen12Data, gen12Data + gen12Bytes);
        ramBytes_ += entry.gen12.size();
        lru_.push_front(std::move(entry));
        index_[key] = lru_.begin();
        evictRamIfNeeded();
    }

    bool lookupDisk(const Hash128 &key, uint32_t stage, uint32_t gen11Bytes,
                    uint32_t &outReplyFlags, uint32_t &outGen12Bytes, unsigned char *outBuf) {
        if (!diskEnabled_) return false;
        const std::string path = diskPathFor(key);
        FILE *fp = std::fopen(path.c_str(), "rb");
        if (!fp) return false;

        if (std::fseek(fp, 0, SEEK_END) != 0) {
            std::fclose(fp);
            return false;
        }
        const long fileSz = std::ftell(fp);
        if (fileSz < static_cast<long>(sizeof(DiskCacheHeader) + 16u) ||
            std::fseek(fp, 0, SEEK_SET) != 0) {
            std::fclose(fp);
            unlink(path.c_str());
            return false;
        }

        DiskCacheHeader hdr = {};
        if (std::fread(&hdr, sizeof(hdr), 1u, fp) != 1u) {
            std::fclose(fp);
            unlink(path.c_str());
            return false;
        }
        if (hdr.magic != IGGT_SHADERD_DISK_MAGIC ||
            hdr.version != IGGT_SHADERD_CACHE_VER ||
            hdr.gen12Bytes < 16u ||
            hdr.gen12Bytes > IGGT_TRANS_MAX_SHADER_BYTES ||
            (hdr.gen12Bytes & 15u) != 0u ||
            static_cast<uint64_t>(fileSz) != sizeof(DiskCacheHeader) + static_cast<uint64_t>(hdr.gen12Bytes)) {
            std::fclose(fp);
            unlink(path.c_str());
            return false;
        }
        if (hdr.hashLo != key.lo || hdr.hashHi != key.hi ||
            hdr.stage != stage || hdr.gen11Bytes != gen11Bytes) {
            std::fclose(fp);
            return false;
        }
        if (std::fread(outBuf, 1u, hdr.gen12Bytes, fp) != hdr.gen12Bytes) {
            std::fclose(fp);
            unlink(path.c_str());
            return false;
        }
        std::fclose(fp);

        const uint64_t actualHash = hashPayload64(reinterpret_cast<const uint8_t *>(outBuf), hdr.gen12Bytes);
        if (actualHash != hdr.payloadHash) {
            fprintf(stderr, "[iggt-shaderd] evicted corrupt disk cache entry %s\n", path.c_str());
            unlink(path.c_str());
            return false;
        }

        outReplyFlags = hdr.replyFlags;
        outGen12Bytes = hdr.gen12Bytes;
        ++diskHits;
        return true;
    }

    bool saveDisk(const Hash128 &key, uint32_t stage, uint32_t gen11Bytes,
                  uint32_t replyFlags, const uint8_t *gen12Data, uint32_t gen12Bytes) {
        if (!diskEnabled_ || !gen12Data || gen12Bytes < 16u ||
            gen12Bytes > IGGT_TRANS_MAX_SHADER_BYTES || (gen12Bytes & 15u) != 0u) {
            return false;
        }
        DiskCacheHeader hdr = {};
        hdr.magic       = IGGT_SHADERD_DISK_MAGIC;
        hdr.version     = IGGT_SHADERD_CACHE_VER;
        hdr.hashLo      = key.lo;
        hdr.hashHi      = key.hi;
        hdr.stage       = stage;
        hdr.gen11Bytes  = gen11Bytes;
        hdr.replyFlags  = replyFlags;
        hdr.gen12Bytes  = gen12Bytes;
        hdr.payloadHash = hashPayload64(gen12Data, gen12Bytes);

        const std::string finalPath = diskPathFor(key);
        char tmpName[96];
        std::snprintf(tmpName, sizeof(tmpName), "%016llx_%016llx.%d.tmp",
                      static_cast<unsigned long long>(key.lo),
                      static_cast<unsigned long long>(key.hi),
                      static_cast<int>(getpid()));
        const std::string tmpPath = cacheDir_ + "/" + tmpName;

        FILE *fp = std::fopen(tmpPath.c_str(), "wb");
        if (!fp) return false;
        const bool wroteOk = (std::fwrite(&hdr, sizeof(hdr), 1u, fp) == 1u) &&
                             (std::fwrite(gen12Data, 1u, gen12Bytes, fp) == gen12Bytes) &&
                             (std::fflush(fp) == 0);
        const bool closedOk = (std::fclose(fp) == 0);
        if (!wroteOk || !closedOk) {
            unlink(tmpPath.c_str());
            return false;
        }
        if (std::rename(tmpPath.c_str(), finalPath.c_str()) != 0) {
            unlink(tmpPath.c_str());
            return false;
        }
        return true;
    }

    size_t ramEntries() const noexcept { return lru_.size(); }
    size_t ramBytes() const noexcept { return ramBytes_; }

private:
    std::string diskPathFor(const Hash128 &key) const {
        char nameBuf[64];
        std::snprintf(nameBuf, sizeof(nameBuf), "%016llx_%016llx.bin",
                      static_cast<unsigned long long>(key.lo),
                      static_cast<unsigned long long>(key.hi));
        return cacheDir_ + "/" + nameBuf;
    }

    void evictRamIfNeeded() {
        while (!lru_.empty() && (lru_.size() > kMaxRamEntries || ramBytes_ > kMaxRamBytes)) {
            const auto &victim = lru_.back();
            ramBytes_ -= victim.gen12.size();
            index_.erase(victim.key);
            lru_.pop_back();
        }
    }

    std::string cacheDir_;
    bool diskEnabled_ = false;
    std::list<CachedShader> lru_;
    std::unordered_map<Hash128, std::list<CachedShader>::iterator, Hash128Hasher> index_;
    size_t ramBytes_ = 0u;
};

ShaderTranslationCache gCache;
std::unordered_set<Hash128, Hash128Hasher> gFailedDumpHashes;

void maybeDumpFailedBinary(const Hash128 &key, const IgGtTranslateJob &job) {
    if (gFailedDumpHashes.find(key) != gFailedDumpHashes.end()) return;
    if (gFailedDumpHashes.size() >= IGGT_SHADERD_MAX_FAIL_DUMPS) return;
    gFailedDumpHashes.insert(key);
    mkdir("/var/tmp/iggt-fail", 0755);
    char dumpPath[192];
    std::snprintf(dumpPath, sizeof(dumpPath), "/var/tmp/iggt-fail/iggt-fail-s%u-%uB-%016llx.bin",
                  job.stage, job.gen11Bytes, static_cast<unsigned long long>(key.lo));
    if (FILE *checkFp = std::fopen(dumpPath, "rb")) {
        std::fclose(checkFp);
    } else if (FILE *dumpFp = std::fopen(dumpPath, "wb")) {
        std::fwrite(job.gen11, 1u, job.gen11Bytes, dumpFp);
        std::fclose(dumpFp);
    }
}

bool translateOne(const IgGtTranslateJob &job, IgGtTranslateReply &reply) {
    reply.jobId = job.jobId;
    reply.status = 1u;
    reply.gen12Bytes = 0u;
    reply.reserved = 0u;
    if (!job.gen11Bytes || job.gen11Bytes > IGGT_TRANS_MAX_SHADER_BYTES || (job.gen11Bytes & 7u))
        return false;
    if (job.stage == IGGT_TRANS_STAGE_COMPUTE &&
        (job.curbeDwords > ComputePlan::MaxCurbeDwords || job.gen11Bytes > ComputePlan::MaxKernelBytes))
        return false;
    if (job.stage != IGGT_TRANS_STAGE_COMPUTE &&
        job.stage != IGGT_TRANS_STAGE_VS &&
        job.stage != IGGT_TRANS_STAGE_PS) {
        fprintf(stderr, "[iggt-shaderd] job %u stage=%u failed (%uB): unknown stage\n",
                job.jobId, job.stage, job.gen11Bytes);
        return false;
    }

    const Hash128 key = hashTranslateJob(job);

    // Tier 1: In-memory LRU cache (<0.5 ms hit path).
    uint32_t cachedFlags = 0u;
    uint32_t cachedBytes = 0u;
    if (gCache.lookupRam(key, job.stage, job.gen11Bytes, cachedFlags, cachedBytes, reply.gen12)) {
        reply.reserved = cachedFlags;
        reply.gen12Bytes = cachedBytes;
        reply.status = 0u;
        if (gCache.ramHits <= 8u || (gCache.ramHits % 500u) == 0u) {
            fprintf(stderr,
                    "[iggt-shaderd] job %u stage=%u RAM HIT %uB -> %uB (h=%016llx, ramHits=%llu diskHits=%llu iga=%llu mem=%zu/%zuKB)\n",
                    job.jobId, job.stage, job.gen11Bytes, reply.gen12Bytes,
                    static_cast<unsigned long long>(key.lo),
                    static_cast<unsigned long long>(gCache.ramHits),
                    static_cast<unsigned long long>(gCache.diskHits),
                    static_cast<unsigned long long>(gCache.igaCount),
                    gCache.ramEntries(),
                    gCache.ramBytes() / 1024u);
        }
        return true;
    }

    // Tier 2: Persistent on-disk cache (checked before invoking IGA).
    const auto tDisk0 = std::chrono::steady_clock::now();
    if (gCache.lookupDisk(key, job.stage, job.gen11Bytes, cachedFlags, cachedBytes, reply.gen12)) {
        const double diskMs = std::chrono::duration<double, std::milli>(
                                  std::chrono::steady_clock::now() - tDisk0)
                                  .count();
        gCache.insertRam(key, job.stage, job.gen11Bytes, cachedFlags,
                         reinterpret_cast<const uint8_t *>(reply.gen12), cachedBytes);
        reply.reserved = cachedFlags;
        reply.gen12Bytes = cachedBytes;
        reply.status = 0u;
        if (gCache.diskHits <= 32u || job.gen11Bytes > 8192u || (gCache.diskHits % 250u) == 0u) {
            fprintf(stderr,
                    "[iggt-shaderd] job %u stage=%u DISK HIT %uB -> %uB in %.2fms (h=%016llx, diskHits=%llu)\n",
                    job.jobId, job.stage, job.gen11Bytes, reply.gen12Bytes, diskMs,
                    static_cast<unsigned long long>(key.lo),
                    static_cast<unsigned long long>(gCache.diskHits));
        }
        return true;
    }

    // Tier 3 (Cold Miss): Invoke IGA Gen11 -> Tiger Lake Gen12p1 translator.
    const auto tIga0 = std::chrono::steady_clock::now();
    std::vector<unsigned char> out;
    std::string err;
    bool ok = false;
    bool hasRtRead = false;
    if (job.stage == IGGT_TRANS_STAGE_COMPUTE) {
        auto scratch = std::make_unique<ComputePlan>();
        auto &plan = *scratch;
        plan.kernelBytes = job.gen11Bytes;
        std::memcpy(plan.kernel, job.gen11, job.gen11Bytes);
        plan.curbeDwords = job.curbeDwords;
        std::memcpy(plan.curbe, job.curbe, job.curbeDwords * sizeof(U32));
        plan.threadsPerGroup = job.threadsPerGroup;
        plan.groupCountY = job.groupCountY;
        plan.simdWidth = (job.simd16 == 2u) ? 32u : ((job.simd16 == 1u) ? 16u : 8u);
        plan.simd16 = (job.simd16 == 1u);
        plan.simd32 = (job.simd16 == 2u);
        plan.hasLocalPayload = (job.reserved[0] != 0u);
        plan.useRawIndirect = (job.reserved[1] != 0u);
        std::memcpy(plan.localR1, job.localR1, sizeof(plan.localR1));
        std::memcpy(plan.localR2, job.localR2, sizeof(plan.localR2));
        plan.valid = true;
        U32 texWriteMask = 0u, texReadMask = 0u;
#ifdef IGGT_HAS_IGA
        ok = translateGen11BinaryToGen12(plan, out, &err, &texWriteMask, &texReadMask);
#else
        (void)plan;
        err = "iggt-shaderd built without IGGT_HAS_IGA";
        ok = false;
#endif
        if (ok) {
            reply.reserved |= IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID |
                              ((texWriteMask & 0xFFu) << IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT) |
                              ((texReadMask & 0xFFu) << IGGT_TRANS_REPLY_COMP_TEX_READ_SHIFT);
        }
    } else {
        const bool isVs = (job.stage == IGGT_TRANS_STAGE_VS);
        RenderTranslateOptions opts = {};
        opts.constGrfs       = job.constGrfs;
        opts.sbeAttrs        = job.sbeAttrs;
        opts.vsBufBaseVa     = job.vsBufBaseVa;
        opts.vsBufBti        = job.vsBufBti;
        opts.psTexBti        = job.psTexBti;
        opts.isHwVertexFetch    = (job.reserved[0] & 1u) != 0u;
        opts.allowA64           = (job.reserved[0] & 2u) != 0u;
        opts.psSimd16           = !isVs && ((job.reserved[0] & 4u) != 0u);
        opts.hasRt1             = !isVs && ((job.reserved[0] & 8u) != 0u);
        opts.psUseNativeBtiBufs = !isVs && ((job.reserved[0] & 16u) != 0u);
        opts.psAllow16Samplers  = !isVs && ((job.reserved[0] & 32u) != 0u);
        opts.psIdentityBti      = !isVs && ((job.reserved[0] & 64u) != 0u);
        opts.hwElemCount        = job.reserved[1];
        opts.psAttrStartGrf  = isVs ? 0u : (job.reserved[2] & 0xFFFFu);
        opts.psTexExtraBti   = isVs ? 0u : (job.reserved[2] >> 16u);
        opts.hwElemMask      = isVs ? job.reserved[2] : 0u;
        if (isVs) {
            if (job.curbeDwords >= 16u) {
                opts.vsBuf1Va  = job.curbe[0];
                opts.vsBuf2Va  = job.curbe[1];
                opts.vsBuf3Va  = job.curbe[2];
                opts.vsBuf1Bti = job.curbe[8];
                opts.vsBuf2Bti = job.curbe[9];
                opts.vsBuf3Bti = job.curbe[10];
                for (U32 ei = 0u; ei < 4u; ++ei) {
                    opts.vsBufExtraVa[ei]  = job.curbe[3u + ei];
                    opts.vsBufExtraBti[ei] = job.curbe[11u + ei];
                }
            } else if (job.curbeDwords >= 8u) {
                opts.vsBuf1Va  = job.curbe[0];
                opts.vsBuf2Va  = job.curbe[1];
                opts.vsBuf3Va  = job.curbe[2];
                opts.vsBuf1Bti = job.curbe[4];
                opts.vsBuf2Bti = job.curbe[5];
                opts.vsBuf3Bti = job.curbe[6];
            }
        } else {
            opts.psBuf0Va        = (job.curbeDwords >= 1u) ? job.curbe[0] : 0u;
            opts.psBuf1Va        = (job.curbeDwords >= 2u) ? job.curbe[1] : 0u;
            if (job.curbeDwords >= 16u) {
                opts.psBuf2Va  = job.curbe[2];
                opts.psBuf3Va  = job.curbe[3];
                opts.psBuf0Bti = job.curbe[8] ? job.curbe[8] : 0x10u;
                opts.psBuf1Bti = job.curbe[9] ? job.curbe[9] : 0x11u;
                opts.psBuf2Bti = job.curbe[10];
                opts.psBuf3Bti = job.curbe[11];
                for (U32 ei = 0u; ei < 4u; ++ei) {
                    opts.psBufExtraVa[ei]  = job.curbe[4u + ei];
                    opts.psBufExtraBti[ei] = job.curbe[12u + ei];
                }
            } else if (job.curbeDwords >= 8u) {
                opts.psBuf2Va  = job.curbe[2];
                opts.psBuf3Va  = job.curbe[3];
                opts.psBuf0Bti = job.curbe[4] ? job.curbe[4] : 0x10u;
                opts.psBuf1Bti = job.curbe[5] ? job.curbe[5] : 0x11u;
                opts.psBuf2Bti = job.curbe[6];
                opts.psBuf3Bti = job.curbe[7];
            } else {
                opts.psBuf0Bti = (job.curbeDwords >= 3u && job.curbe[2]) ? job.curbe[2] : 0x10u;
                opts.psBuf1Bti = (job.curbeDwords >= 4u && job.curbe[3]) ? job.curbe[3] : 0x11u;
            }
        }
        U32 simdOverride = 0u;
        bool usesScratch = false;
#ifdef IGGT_HAS_IGA
        ok = translateGen11RenderBinaryToGen12(job.gen11, job.gen11Bytes,
                                               isVs, opts, out, &err, &hasRtRead, &simdOverride, &usesScratch);
#else
        (void)opts;
        err = "iggt-shaderd built without IGGT_HAS_IGA";
        ok = false;
#endif
        if (ok && !isVs && hasRtRead) reply.reserved |= IGGT_TRANS_REPLY_FLAG_RT_READ;
        if (ok && !isVs && simdOverride == 8u)  reply.reserved |= IGGT_TRANS_REPLY_FLAG_PS_FORCE_SIMD8;
        if (ok && !isVs && simdOverride == 16u) reply.reserved |= IGGT_TRANS_REPLY_FLAG_PS_FORCE_SIMD16;
        if (ok && !isVs && usesScratch)         reply.reserved |= IGGT_TRANS_REPLY_FLAG_PS_SCRATCH;
    }

    if (!ok || out.size() < 16u || out.size() > IGGT_TRANS_MAX_SHADER_BYTES || (out.size() & 15u)) {
        reply.reserved = 0u;
        ++gCache.igaFails;
        if (job.stage == IGGT_TRANS_STAGE_COMPUTE) {
            fprintf(stderr,
                    "[iggt-shaderd] job %u stage=0 failed (%uB, simd16=%u, raw=%u, cdw=%u, h=%016llx): %s\n",
                    job.jobId, job.gen11Bytes, job.simd16, job.reserved[1], job.curbeDwords,
                    static_cast<unsigned long long>(key.lo), err.c_str());
        } else if (job.stage == IGGT_TRANS_STAGE_VS) {
            const U32 vOff = (job.curbeDwords >= 16u) ? 8u : 4u;
            fprintf(stderr,
                    "[iggt-shaderd] job %u stage=1 failed (%uB, vsBuf=%#x@%u,%#x@%u,%#x@%u,%#x@%u, cdw=%u, h=%016llx): %s\n",
                    job.jobId, job.gen11Bytes,
                    job.vsBufBaseVa, job.vsBufBti,
                    (job.curbeDwords >= 8u) ? job.curbe[0] : 0u, (job.curbeDwords >= 8u) ? job.curbe[vOff + 0u] : 0u,
                    (job.curbeDwords >= 8u) ? job.curbe[1] : 0u, (job.curbeDwords >= 8u) ? job.curbe[vOff + 1u] : 0u,
                    (job.curbeDwords >= 8u) ? job.curbe[2] : 0u, (job.curbeDwords >= 8u) ? job.curbe[vOff + 2u] : 0u,
                    job.curbeDwords, static_cast<unsigned long long>(key.lo), err.c_str());
        } else {
            const U32 bOff = (job.curbeDwords >= 16u) ? 8u : 4u;
            const U32 b0 = (job.curbeDwords >= 8u) ? (job.curbe[bOff + 0u] ? job.curbe[bOff + 0u] : 0x10u) : ((job.curbeDwords >= 3u && job.curbe[2]) ? job.curbe[2] : 0x10u);
            const U32 b1 = (job.curbeDwords >= 8u) ? (job.curbe[bOff + 1u] ? job.curbe[bOff + 1u] : 0x11u) : ((job.curbeDwords >= 4u && job.curbe[3]) ? job.curbe[3] : 0x11u);
            const U32 b2 = (job.curbeDwords >= 8u) ? job.curbe[bOff + 2u] : 0u;
            const U32 b3 = (job.curbeDwords >= 8u) ? job.curbe[bOff + 3u] : 0u;
            fprintf(stderr,
                    "[iggt-shaderd] job %u stage=%u failed (%uB, texBti=%#x, vsBti=%u, psBuf=%#x@%u,%#x@%u,%#x@%u,%#x@%u,%#x@%u,%#x@%u, h=%016llx): %s\n",
                    job.jobId, job.stage, job.gen11Bytes, job.psTexBti, job.vsBufBti,
                    (job.curbeDwords >= 1u) ? job.curbe[0] : 0u, b0,
                    (job.curbeDwords >= 2u) ? job.curbe[1] : 0u, b1,
                    (job.curbeDwords >= 8u) ? job.curbe[2] : 0u, b2,
                    (job.curbeDwords >= 8u) ? job.curbe[3] : 0u, b3,
                    (job.curbeDwords >= 16u) ? job.curbe[4] : 0u, (job.curbeDwords >= 16u) ? job.curbe[12] : 0u,
                    (job.curbeDwords >= 16u) ? job.curbe[5] : 0u, (job.curbeDwords >= 16u) ? job.curbe[13] : 0u,
                    static_cast<unsigned long long>(key.lo), err.c_str());
        }
        // Dump unseen failed binaries (capped at 32 unique hashes) without redundant IGA re-disassembly.
        maybeDumpFailedBinary(key, job);
        return false;
    }

    const auto gen12Bytes = static_cast<uint32_t>(out.size());
    std::memcpy(reply.gen12, out.data(), gen12Bytes);
    reply.gen12Bytes = gen12Bytes;
    reply.status = 0u;

    const auto *gen12Ptr = reinterpret_cast<const uint8_t *>(out.data());
    gCache.insertRam(key, job.stage, job.gen11Bytes, reply.reserved, gen12Ptr, gen12Bytes);
    const bool savedDisk = gCache.saveDisk(key, job.stage, job.gen11Bytes, reply.reserved, gen12Ptr, gen12Bytes);
    ++gCache.igaCount;

    const double igaMs = std::chrono::duration<double, std::milli>(
                             std::chrono::steady_clock::now() - tIga0)
                             .count();
    if (job.jobId <= 32u || job.gen11Bytes > 8192u || (job.jobId % 500u) == 0u) {
        fprintf(stderr,
                "[iggt-shaderd] job %u stage=%u translated %uB -> %uB Tiger Lake 12p1 in %.2fms (h=%016llx, %s, iga=%llu)\n",
                job.jobId, job.stage, job.gen11Bytes, reply.gen12Bytes, igaMs,
                static_cast<unsigned long long>(key.lo),
                savedDisk ? "RAM+disk" : "RAM-only",
                static_cast<unsigned long long>(gCache.igaCount));
    }
    return true;
}
} // namespace

int main(int argc, char **argv) {
    setbuf(stdout, nullptr);
    setbuf(stderr, nullptr);

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--clear-cache") == 0) {
            const std::string dir = versionedCacheDir();
            const size_t removed = sweepDiskCacheDir(dir, /*onlyTmp=*/false);
            fprintf(stderr, "[iggt-shaderd] cleared %zu cache entries from %s\n", removed, dir.c_str());
            return 0;
        }
        if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            fprintf(stderr, "Usage: iggt-shaderd [--clear-cache] [--help]\n");
            return 0;
        }
        fprintf(stderr, "[iggt-shaderd] unknown option: %s\n", argv[i]);
        return 1;
    }

    std::signal(SIGINT, onSignal);
    std::signal(SIGTERM, onSignal);
    std::signal(SIGPIPE, SIG_IGN);

    gCache.initDisk();

    while (!gStop) {
        io_service_t svc = IOServiceGetMatchingService(kIOMainPortDefault,
                                                       IOServiceMatching("IntelGtNativeTest"));
        if (!svc) {
            sleep(1);
            continue;
        }
        io_connect_t conn = IO_OBJECT_NULL;
        kern_return_t kr = IOServiceOpen(svc, mach_task_self(), IGGT_TRANSLATOR_CLIENT_TYPE, &conn);
        IOObjectRelease(svc);
        if (kr != KERN_SUCCESS || conn == IO_OBJECT_NULL) {
            fprintf(stderr, "[iggt-shaderd] IOServiceOpen(0x4947) failed kr=%#x (need root / service ready)\n", kr);
            sleep(1);
            continue;
        }
        IgGtTranslatorMapReply mapRep = {};
        size_t mapSz = sizeof(mapRep);
        kr = IOConnectCallStructMethod(conn, IGGT_TRANS_SEL_MAP_MAILBOX, nullptr, 0, &mapRep, &mapSz);
        if (kr != KERN_SUCCESS || mapSz != sizeof(mapRep) || !mapRep.userAddress ||
            mapRep.bytes < sizeof(IgGtTranslatorMailbox)) {
            fprintf(stderr, "[iggt-shaderd] mapMailbox failed kr=%#x\n", kr);
            IOServiceClose(conn);
            sleep(1);
            continue;
        }
        auto *mb = reinterpret_cast<IgGtTranslatorMailbox *>(static_cast<uintptr_t>(mapRep.userAddress));
        // Optional negotiation: old drivers only produce <=16 KiB inputs.
        const U32 capacity=ComputePlan::MaxKernelBytes;
        kr=IOConnectCallStructMethod(conn,IGGT_TRANS_SEL_COMPUTE_LIMIT,&capacity,sizeof(capacity),nullptr,nullptr);
        if (kr!=KERN_SUCCESS && kr!=kIOReturnUnsupported)
            fprintf(stderr,"[iggt-shaderd] compute limit advertisement failed kr=%#x\n",kr);
        fprintf(stderr, "[iggt-shaderd] connected to IntelGtNativeTest (mailbox=%#llx, %lluB)\n",
                mapRep.userAddress, mapRep.bytes);

        auto localJob = std::make_unique<IgGtTranslateJob>();
        auto localReply = std::make_unique<IgGtTranslateReply>();
        while (!gStop) {
            IgGtTranslatorWaitReply waitRep = {};
            size_t waitSz = sizeof(waitRep);
            kr = IOConnectCallStructMethod(conn, IGGT_TRANS_SEL_WAIT_JOB, nullptr, 0, &waitRep, &waitSz);
            if (kr != KERN_SUCCESS || waitSz != sizeof(waitRep) || !waitRep.jobId) {
                if (!gStop) fprintf(stderr, "[iggt-shaderd] waitJob ended kr=%#x\n", kr);
                break;
            }
            // Copy only the active shader bytes out of shared mailbox (vs 65 KiB!).
            const size_t jobHdr = offsetof(IgGtTranslateJob, gen11);
            std::memcpy(localJob.get(), &mb->job, jobHdr);
            const size_t g11Copy = (localJob->gen11Bytes <= IGGT_TRANS_MAX_SHADER_BYTES) ? localJob->gen11Bytes : 0u;
            if (g11Copy) std::memcpy(localJob->gen11, mb->job.gen11, g11Copy);
            std::memset(localReply.get(), 0, offsetof(IgGtTranslateReply, gen12));
            translateOne(*localJob, *localReply);
            const size_t repHdr = offsetof(IgGtTranslateReply, gen12);
            const size_t g12Copy = (localReply->status == 0u && localReply->gen12Bytes <= IGGT_TRANS_MAX_SHADER_BYTES)
                ? localReply->gen12Bytes : 0u;
            std::memcpy(&mb->reply, localReply.get(), repHdr + g12Copy);
            IgGtTranslatorCompleteReq done = {waitRep.jobId, localReply->status};
            kr = IOConnectCallStructMethod(conn, IGGT_TRANS_SEL_COMPLETE_JOB, &done, sizeof(done), nullptr, nullptr);
            if (kr == kIOReturnBadArgument) {
                fprintf(stderr, "[iggt-shaderd] completeJob(%u) stale/aborted by client (continuing without disconnect)\n", waitRep.jobId);
                continue;
            }
            if (kr != KERN_SUCCESS) {
                fprintf(stderr, "[iggt-shaderd] completeJob(%u) failed kr=%#x\n", waitRep.jobId, kr);
                break;
            }
        }
        IOServiceClose(conn);
        if (!gStop) sleep(1);
    }
    fprintf(stderr, "[iggt-shaderd] exiting cleanly (ramHits=%llu diskHits=%llu iga=%llu fails=%llu)\n",
            static_cast<unsigned long long>(gCache.ramHits),
            static_cast<unsigned long long>(gCache.diskHits),
            static_cast<unsigned long long>(gCache.igaCount),
            static_cast<unsigned long long>(gCache.igaFails));
    return 0;
}
