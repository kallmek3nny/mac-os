/* Instruction-matching C++ decompilation of 26B131-arm64e libsrc2module.dylib
 * (ScalarExprEmitter::VisitBinMul 15-insn, ComplexExprEmitter::VisitBinMul
 * 24-insn, and ASTDeclReader::VisitImplicitParamDecl 11-insn).
 */

using uint16_t = unsigned short;
using uint64_t = unsigned long long;

extern "C" {
void s2e_fn1(void *a);
void s2e_fn2(void *a, const void *b);
struct Big40 { uint64_t w[5]; };
struct Big24 { uint64_t w[3]; };
struct Pair64 { uint64_t a, b; };
struct ComplexBin { Pair64 lhs; Pair64 rhs; void *ty; };

Big40 s2e_emit_bin_info(void *self, void *expr);
Big24 s2e_read_parm(void *self, void *decl);
Pair64 s2e_visit_complex(void *self, void *expr);
void s2e_emit_complex_op(void *self, ComplexBin *info);

/* x7 (15 insns): ScalarExprEmitter::VisitBinMul */
void s2e_scalar_visit_bin(void *self, void *expr) {
    Big40 info = s2e_emit_bin_info(self, expr);
    s2e_fn2(self, &info);
}

/* x4 (24 insns): ComplexExprEmitter::VisitBinMul */
void s2e_complex_visit_bin(char *self, const char *expr) {
    *(uint16_t *)(self + 0x10) = 0U;
    ComplexBin cb;
    cb.lhs = s2e_visit_complex(self, *(void *const *)(expr + 0x18));
    cb.rhs = s2e_visit_complex(self, *(void *const *)(expr + 0x20));
    cb.ty = *(void *const *)(expr + 8);
    s2e_emit_complex_op(self, &cb);
}

/* x6 (11 insns): ASTDeclReader::VisitImplicitParamDecl */
void s2e_ast_reader_parm(void *self, void *decl) {
    Big24 tmp = s2e_read_parm(self, decl);
    s2e_fn1(&tmp);
}
}
