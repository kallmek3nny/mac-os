/* Instruction-matching C++ decompilation of 26B131-arm64e
 * libGPUCompiler-32023.dylib (Apple's Metal GPU Compiler public C API:
 * _LLVMExtraDisposeBinary PAC virtual destructor dispatch for llvm::object::Binary,
 * _MTLGPUCompilerEnableGlobalBindingInDylibSupport, and
 * _MTLGPUCompilerEnableGlobalBuiltinInDylibSupport).
 */

namespace llvm { namespace object {
class Binary {
public:
    virtual ~Binary();
};
}}

extern "C" {
void gc3_dispose_binary(llvm::object::Binary *b) {
    if (b)
        delete b;
}

extern const char gc3_dylib_sym[];
void gc3_trace_begin(void *slot, const char *name, void *a, void *b);
void gc3_trace_end(void *slot);

void gc3_enable_dylib_support(void) {
    void *slot;
    gc3_trace_begin(&slot, gc3_dylib_sym, nullptr, nullptr);
    gc3_trace_end(&slot);
}
}
