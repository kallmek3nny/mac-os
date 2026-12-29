/* Instruction-matching C++ decompilation of 26B131-arm64e
 * MetalPerformanceShadersGraph.framework (mlir::RewriterBase::replaceOpWithNewOp<Op>
 * across 46+ MLIR operations with exact Apple ARM64e PAC vtable discriminators
 * 0xa65d for mlir::RewriterBase and 0xea8a for replaceOp).
 */

namespace mlir {
class Operation;
class RewriterBase {
public:
    virtual void slot0();
    virtual void replaceOp(Operation *op, Operation *newOp);
};
}

extern "C" {
mlir::Operation *mlrw_create_op(char *builder, void *loc);
mlir::Operation *mlrw_create_op_3(char *builder, void *loc, void *a2);
mlir::Operation *mlrw_create_op_4(char *builder, void *loc, void *a2, void *a3);
mlir::Operation *mlrw_create_op_5(char *builder, void *loc, void *a2, void *a3, void *a4);
mlir::Operation *mlrw_create_op_6(char *builder, void *loc, void *a2, void *a3, void *a4, void *a5);

mlir::Operation *mlrw_replace_op_0(mlir::RewriterBase *rw, mlir::Operation *op) {
    void *loc = *(void *const *)((const char *)op + 0x18);
    mlir::Operation *newOp = mlrw_create_op((char *)rw + 8, loc);
    rw->replaceOp(op, newOp);
    return newOp;
}
mlir::Operation *mlrw_replace_op_1(mlir::RewriterBase *rw, mlir::Operation *op, void *a2) {
    void *loc = *(void *const *)((const char *)op + 0x18);
    mlir::Operation *newOp = mlrw_create_op_3((char *)rw + 8, loc, a2);
    rw->replaceOp(op, newOp);
    return newOp;
}
mlir::Operation *mlrw_replace_op_2(mlir::RewriterBase *rw, mlir::Operation *op, void *a2, void *a3) {
    void *loc = *(void *const *)((const char *)op + 0x18);
    mlir::Operation *newOp = mlrw_create_op_4((char *)rw + 8, loc, a2, a3);
    rw->replaceOp(op, newOp);
    return newOp;
}
mlir::Operation *mlrw_replace_op_3(mlir::RewriterBase *rw, mlir::Operation *op, void *a2, void *a3, void *a4) {
    void *loc = *(void *const *)((const char *)op + 0x18);
    mlir::Operation *newOp = mlrw_create_op_5((char *)rw + 8, loc, a2, a3, a4);
    rw->replaceOp(op, newOp);
    return newOp;
}
mlir::Operation *mlrw_replace_op_4(mlir::RewriterBase *rw, mlir::Operation *op, void *a2, void *a3, void *a4, void *a5) {
    void *loc = *(void *const *)((const char *)op + 0x18);
    mlir::Operation *newOp = mlrw_create_op_6((char *)rw + 8, loc, a2, a3, a4, a5);
    rw->replaceOp(op, newOp);
    return newOp;
}
}
