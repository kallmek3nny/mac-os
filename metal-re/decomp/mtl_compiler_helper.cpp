/* Instruction-matching decompilation of 26B131-arm64e libMTLCompilerHelper-32023.dylib
 * and libMTLCompilerHelper-32024.dylib pure C++ core routines (10 exact functions in each).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {
void *malloc_type_malloc(size_t size, uint64_t type_id);
void free(void *ptr);
void *memset(void *dst, int val, size_t len);
void *memcpy(void *dst, const void *src, size_t len);
void _ZdlPvSt19__type_descriptor_t(void *ptr, uint64_t type_id);
void reader_dtor_body(void *self);
[[noreturn]] void _ZNSt3__120__throw_length_errorB9nqe220106EPKc(const char *msg);
}

struct HashEntry {
    int next;
    uint32_t offset;
    const char *name;
};

class StaticHashTable {
public:
    uint32_t numBuckets;
    int *buckets;
    uint32_t numEntries;
    uint32_t capacity;
    HashEntry *entries;

    void init(uint32_t count);
    ~StaticHashTable();
    void addFunction(const char *name, uint32_t offset);
};

void StaticHashTable::init(uint32_t count) {
    size_t bbytes = 4ULL * count;
    numBuckets = count;
    buckets = (int *)malloc_type_malloc(bbytes, 0x100004052888210ULL);
    memset(buckets, 0xff, bbytes);
    capacity = count;
    size_t ebytes = 16ULL * count;
    entries = (HashEntry *)malloc_type_malloc(ebytes, 0x1050040606E6C2FULL);
    memset(entries, 0xff, ebytes);
    numEntries = 0;
}

StaticHashTable::~StaticHashTable() {
    free(buckets);
    free(entries);
}

void StaticHashTable::addFunction(const char *name, uint32_t offset) {
    HashEntry *e = &entries[numEntries];
    e->next = -1;
    e->offset = offset;
    e->name = name;
    uint32_t h = 0;
    uint32_t mult = 1;
    for (uint32_t i = 0; name[i] != 0; ++i) {
        h += mult * (signed char)name[i];
        mult <<= 1;
    }
    uint32_t b = h % numBuckets;
    int prev = buckets[b];
    buckets[b] = (int)numEntries;
    if (prev != -1)
        e->next = prev;
    numEntries++;
}

class MTLCompilerHelper {
public:
    virtual void *openBuiltInFileReader(const char *path);
    virtual ~MTLCompilerHelper();
    static void operator delete(void *p) noexcept {
        _ZdlPvSt19__type_descriptor_t(p, 0x81C40B8603338ULL);
    }
};

MTLCompilerHelper::~MTLCompilerHelper() {}

class MTLCompilerBuiltInFileReaderImpl {
public:
    StaticHashTable table;
    void *buffer;
    const char *data;
    size_t pos;
    size_t size;

    virtual ~MTLCompilerBuiltInFileReaderImpl();
    bool readBytes(void *dst, size_t count);
    static void operator delete(void *p) noexcept {
        _ZdlPvSt19__type_descriptor_t(p, 0x10F1C408EAD3CEEULL);
    }
};

__attribute__((noinline)) MTLCompilerBuiltInFileReaderImpl::~MTLCompilerBuiltInFileReaderImpl() {
    reader_dtor_body(this);
}

bool MTLCompilerBuiltInFileReaderImpl::readBytes(void *dst, size_t count) {
    size_t cur = pos;
    size_t lim = size;
    size_t end = cur + count;
    if (end <= lim) {
        memcpy(dst, data + cur, count);
        pos += count;
    }
    return end <= lim;
}

namespace llvm {
class Module;
struct StringRef { const char *data; size_t len; };
template <typename T> struct Optional { T val; bool hasVal; };

class GlobalValue {
public:
    enum LinkageTypes { ExternalLinkage = 0 };
    uint8_t pad[0x20];
    uint32_t flags;
    bool isDeclarationForLinker() const;
    void setLinkage(LinkageTypes LT);
};

void GlobalValue::setLinkage(LinkageTypes LT) {
    bool isLocal = (uint32_t)((int)LT - 7) < 2u;
    uint32_t f = flags;
    if (isLocal)
        f &= ~0x30u;
    f = (f & ~0xfu) | ((uint32_t)LT & 0xfu);
    flags = f;
    if (((uint32_t)LT & 0xfu) - 7u < 2u) {
        flags = f | 0x4000u;
    } else if ((f & 0x30u) != 0) {
        if (!isDeclarationForLinker())
            flags |= 0x4000u;
    }
}
} // namespace llvm

namespace std {
inline namespace __1 {
template <class C> struct char_traits {};
template <class C> struct allocator {};
template <class C, class T, class A>
class basic_string {
public:
    uint8_t bytes[24];
    [[noreturn]] void __throw_length_error() const __attribute__((abi_tag("nqe220106")));
};
template <>
[[noreturn]] void basic_string<char, char_traits<char>, allocator<char>>::__throw_length_error() const {
    _ZNSt3__120__throw_length_errorB9nqe220106EPKc("basic_string");
}
template <class T, class A>
class vector {
public:
    [[noreturn]] void __throw_length_error() const __attribute__((abi_tag("nqe220106")));
};
template <>
[[noreturn]] void vector<llvm::Module *, allocator<llvm::Module *>>::__throw_length_error() const {
    _ZNSt3__120__throw_length_errorB9nqe220106EPKc("vector");
}
}
}

struct EmptyOptionalString {
    uint8_t bytes[24];
    bool hasVal;
};

extern "C" EmptyOptionalString llvm_fnref_empty_optional_cb(long, llvm::StringRef) {
    EmptyOptionalString r;
    r.bytes[0] = 0;
    r.hasVal = false;
    return r;
}
