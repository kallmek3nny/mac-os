/* Instruction-matching decompilation of 26B131-arm64e
 * libAppleParavirtCompilerPluginIOGPUFamily.dylib pure C++ entrypoints and LLVM Twine.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {
void free(void *ptr);
void _ZdlPvSt19__type_descriptor_t(void *ptr, uint64_t type_id);
void _ZdaPv(void *ptr);
[[noreturn]] void twine_assert_fail();
void *AppleParavirtCompiler_buildRequest(
    void *ctx, const void *a, size_t b, uint32_t c,
    void *d, void **e, size_t *f, void **g);
}

class AppleParavirtCompiler {
public:
    void *reply;
    void *target;
    void *extra;

    virtual ~AppleParavirtCompiler();
    static void operator delete(void *p) noexcept {
        _ZdlPvSt19__type_descriptor_t(p, 0x10A1C40A4A8B666ULL);
    }
};

__attribute__((noinline)) AppleParavirtCompiler::~AppleParavirtCompiler() {
    if (target)
        _ZdaPv(target);
}

extern "C" {
void *MTLCompilerBuildRequestWithOptions(
    void *ctx, const void *a, size_t b, uint32_t c,
    void *d, void **e, size_t *f, void **g)
{
    return AppleParavirtCompiler_buildRequest(ctx, a, b, c, d, e, f, g);
}

void MTLCompilerDelete(AppleParavirtCompiler *compiler) {
    delete compiler;
}

void MTLCompilerReleaseReply(AppleParavirtCompiler *compiler) {
    if (compiler->reply) {
        free(compiler->reply);
        compiler->reply = nullptr;
    }
}
} // extern "C"

namespace llvm {
class Twine {
public:
    enum NodeKind : uint8_t {
        NullKind = 0,
        EmptyKind = 1,
        TwineKind = 2,
        CStringKind = 3,
    };
    union Child {
        const Twine *twine;
        const char *cString;
        uint64_t pad[2];
    };
    Child LHS;
    Child RHS;
    NodeKind LHSKind;
    NodeKind RHSKind;

    Twine(const char *Str);
    bool isValid() const;
};

Twine::Twine(const char *Str) : LHSKind(EmptyKind), RHSKind(EmptyKind) {
    if (Str[0] != '\0') {
        LHS.cString = Str;
        LHSKind = CStringKind;
    } else {
        LHSKind = EmptyKind;
    }
    if (!isValid())
        twine_assert_fail();
}
} // namespace llvm
