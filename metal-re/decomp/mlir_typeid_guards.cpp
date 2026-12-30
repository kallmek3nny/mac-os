/* Instruction-matching C++ decompilation of MLIR TypeID lazy-initialization
 * guard helpers (__cxa_guard_acquire / __cxa_guard_release cold out-of-line
 * initializers for hasTrait, InterfaceMap, and RegisteredOperationName) in
 * 26B131-arm64e MetalPerformanceShadersGraph.
 */

using uint32_t = unsigned int;

extern "C" {
extern char tid_guard_g[8] __attribute__((visibility("hidden")));
extern void *tid_val_g __attribute__((visibility("hidden")));
extern const char tid_name_g[] __attribute__((visibility("hidden")));

void *tid_get_guard(void);
int tid_guard_acq(void *g);
void tid_guard_rel(void *g);
void *tid_make_0(void);
void *tid_make_str(const char *s, uint32_t len);
void *tid_store_and_get_guard(void *val);

/* 16i: indirect guard + 0-arg make + store_and_get_guard */
void mlir_tid_guard_16(void) {
    if (tid_guard_acq(tid_get_guard())) {
        tid_guard_rel(tid_store_and_get_guard(tid_make_0()));
    }
}

/* 17i: direct guard + 0-arg make + store_and_get_guard */
void mlir_tid_guard_17(void) {
    if (tid_guard_acq(tid_guard_g)) {
        tid_guard_rel(tid_store_and_get_guard(tid_make_0()));
    }
}

void mlir_tid_g20_4(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x4U))); }
void mlir_tid_g20_5(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x5U))); }
void mlir_tid_g20_6(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x6U))); }
void mlir_tid_g20_9(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x9U))); }
void mlir_tid_g20_b(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0xbU))); }
void mlir_tid_g20_d(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0xdU))); }
void mlir_tid_g20_e(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0xeU))); }
void mlir_tid_g20_f(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0xfU))); }
void mlir_tid_g20_10(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x10U))); }
void mlir_tid_g20_11(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x11U))); }
void mlir_tid_g20_12(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x12U))); }
void mlir_tid_g20_13(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x13U))); }
void mlir_tid_g20_14(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x14U))); }
void mlir_tid_g20_15(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x15U))); }
void mlir_tid_g20_16(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x16U))); }
void mlir_tid_g20_17(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x17U))); }
void mlir_tid_g20_18(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x18U))); }
void mlir_tid_g20_19(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x19U))); }
void mlir_tid_g20_1a(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x1aU))); }
void mlir_tid_g20_1b(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x1bU))); }
void mlir_tid_g20_1c(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x1cU))); }
void mlir_tid_g20_1d(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x1dU))); }
void mlir_tid_g20_1e(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x1eU))); }
void mlir_tid_g20_1f(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x1fU))); }
void mlir_tid_g20_20(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x20U))); }
void mlir_tid_g20_21(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x21U))); }
void mlir_tid_g20_22(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x22U))); }
void mlir_tid_g20_23(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x23U))); }
void mlir_tid_g20_24(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x24U))); }
void mlir_tid_g20_25(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x25U))); }
void mlir_tid_g20_26(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x26U))); }
void mlir_tid_g20_27(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x27U))); }
void mlir_tid_g20_28(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x28U))); }
void mlir_tid_g20_29(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x29U))); }
void mlir_tid_g20_2a(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x2aU))); }
void mlir_tid_g20_2b(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x2bU))); }
void mlir_tid_g20_2c(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x2cU))); }
void mlir_tid_g20_2d(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x2dU))); }
void mlir_tid_g20_2e(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x2eU))); }
void mlir_tid_g20_2f(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x2fU))); }
void mlir_tid_g20_30(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x30U))); }
void mlir_tid_g20_31(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x31U))); }
void mlir_tid_g20_32(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x32U))); }
void mlir_tid_g20_35(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x35U))); }
void mlir_tid_g20_36(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x36U))); }
void mlir_tid_g20_37(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x37U))); }
void mlir_tid_g20_3b(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x3bU))); }
void mlir_tid_g20_3e(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x3eU))); }
void mlir_tid_g20_3f(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x3fU))); }
void mlir_tid_g20_40(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x40U))); }
void mlir_tid_g20_44(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x44U))); }
void mlir_tid_g20_4c(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x4cU))); }
void mlir_tid_g20_50(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x50U))); }
void mlir_tid_g20_5c(void) { if (tid_guard_acq(tid_guard_g)) tid_guard_rel(tid_store_and_get_guard(tid_make_str(tid_name_g, 0x5cU))); }
void mlir_tid_g23_3(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x3U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_4(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x4U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_5(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x5U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_6(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x6U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_9(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x9U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_b(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0xbU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_c(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0xcU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_d(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0xdU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_e(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0xeU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_f(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0xfU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_10(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x10U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_12(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x12U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_14(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x14U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_15(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x15U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_16(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x16U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_17(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x17U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_19(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x19U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_1a(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x1aU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_1b(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x1bU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_1d(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x1dU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_1e(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x1eU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_1f(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x1fU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_20(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x20U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_21(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x21U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_22(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x22U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_23(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x23U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_24(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x24U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_25(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x25U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_26(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x26U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_27(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x27U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_28(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x28U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_29(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x29U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_2a(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x2aU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_2b(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x2bU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_2c(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x2cU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_2d(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x2dU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_2e(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x2eU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_2f(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x2fU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_30(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x30U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_31(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x31U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_32(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x32U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_33(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x33U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_34(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x34U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_35(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x35U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_36(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x36U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_37(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x37U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_39(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x39U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_3a(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x3aU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_3b(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x3bU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_3c(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x3cU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_3d(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x3dU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_3e(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x3eU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_3f(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x3fU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_40(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x40U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_41(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x41U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_42(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x42U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_44(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x44U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_47(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x47U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_48(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x48U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_4c(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x4cU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_4e(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x4eU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_52(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x52U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_54(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x54U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_56(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x56U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_58(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x58U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_5c(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x5cU); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_89(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x89U); tid_guard_rel(tid_guard_g); } }
void mlir_tid_g23_92(void) { if (tid_guard_acq(tid_guard_g)) { tid_val_g = tid_make_str(tid_name_g, 0x92U); tid_guard_rel(tid_guard_g); } }
}
