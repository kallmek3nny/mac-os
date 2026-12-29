/* Instruction-matching C++ decompilation of 26B131-arm64e AGXCompilerCore &
 * Apple Silicon GPU drivers (M1 AGXMetal13_3, A19 Pro AGXMetalG17P, M6 AGXMetalG18G,
 * A20 Pro AGXMetalG19P): typed-malloc D0Ev deleting destructors, GenericBackendRia
 * 3-arg forwarders, RayTracingGPUBuilderGen1, __throw_bad_optional_access,
 * __throw_bad_array_new_length, and objc_msgSendSuper2 wrappers.
 */

using uint64_t = unsigned long long;
struct ObjcSuper { void *receiver; void *super_class; };

extern "C" {
extern char agxd_str[] __attribute__((visibility("hidden")));
extern void *agxd_super_cls;
void agxd_typed_delete(void *p, uint64_t token);
void agxd_fn2(void *a, void *b);
void agxd_fn3(void *a, void *b, void *c);
void *agxd_super_call(ObjcSuper *sup, const char *sel);
[[noreturn]] void agxd_throw0(void);
[[noreturn]] void agxd_throw1(const char *msg);

/* GenericBackendRia 3-arg drop-self forwarder (4 insns) */
void agxd_fwd3(void *self, void *a, void *b, void *c) { (void)self; agxd_fn3(a, b, c); }

/* RayTracingGPUBuilderGen1 block + string (4 insns) */
void agxd_rt_builder_str(const char *blk) { agxd_fn2(*(void *const *)(blk + 0x20), agxd_str); }

/* __throw_bad_array_new_length (4 insns) & __throw_bad_optional_access (6 insns) */
[[noreturn]] void agxd_throw_bad_arr(void) { agxd_throw0(); }
[[noreturn]] void agxd_throw_bad_opt(void) { agxd_throw1(agxd_str); }

/* objc_msgSendSuper2 forwarding (14 insns) */
void *agxd_super_msg0(void *self, void *sel) {
    (void)sel;
    ObjcSuper sup = { self, agxd_super_cls };
    return agxd_super_call(&sup, agxd_str);
}

void agxd_tdel_0(void *p) { agxd_typed_delete(p, 0x81c40803f642bULL); }
void agxd_tdel_1(void *p) { agxd_typed_delete(p, 0x81c40b8603338ULL); }
void agxd_tdel_2(void *p) { agxd_typed_delete(p, 0x81c40d6874129ULL); }
void agxd_tdel_3(void *p) { agxd_typed_delete(p, 0x81c40f5bf735eULL); }
void agxd_tdel_4(void *p) { agxd_typed_delete(p, 0x91c40497e86deULL); }
void agxd_tdel_5(void *p) { agxd_typed_delete(p, 0x91c409c06df79ULL); }
void agxd_tdel_6(void *p) { agxd_typed_delete(p, 0x91c40ae74f695ULL); }
void agxd_tdel_7(void *p) { agxd_typed_delete(p, 0x91c40c5670bbbULL); }
void agxd_tdel_8(void *p) { agxd_typed_delete(p, 0x91c40c859b4a5ULL); }
void agxd_tdel_9(void *p) { agxd_typed_delete(p, 0x91c40ca14eaa4ULL); }
void agxd_tdel_10(void *p) { agxd_typed_delete(p, 0xa1c40114afa65ULL); }
void agxd_tdel_11(void *p) { agxd_typed_delete(p, 0xa1c4030951706ULL); }
void agxd_tdel_12(void *p) { agxd_typed_delete(p, 0xa1c4034f8f590ULL); }
void agxd_tdel_13(void *p) { agxd_typed_delete(p, 0xa1c40711e6ffcULL); }
void agxd_tdel_14(void *p) { agxd_typed_delete(p, 0xa1c409be6959dULL); }
void agxd_tdel_15(void *p) { agxd_typed_delete(p, 0xa1c40bd48d6d6ULL); }
void agxd_tdel_16(void *p) { agxd_typed_delete(p, 0xa1c40fdd4e950ULL); }
void agxd_tdel_17(void *p) { agxd_typed_delete(p, 0xb1c40081fecb7ULL); }
void agxd_tdel_18(void *p) { agxd_typed_delete(p, 0xb1c40109fbebaULL); }
void agxd_tdel_19(void *p) { agxd_typed_delete(p, 0xb1c4036e8b8bbULL); }
void agxd_tdel_20(void *p) { agxd_typed_delete(p, 0xb1c403c1087c6ULL); }
void agxd_tdel_21(void *p) { agxd_typed_delete(p, 0xb1c4040c7cf69ULL); }
void agxd_tdel_22(void *p) { agxd_typed_delete(p, 0xb1c405248743fULL); }
void agxd_tdel_23(void *p) { agxd_typed_delete(p, 0xb1c405d07a112ULL); }
void agxd_tdel_24(void *p) { agxd_typed_delete(p, 0xb1c407e053188ULL); }
void agxd_tdel_25(void *p) { agxd_typed_delete(p, 0xb1c4096d0d6a0ULL); }
void agxd_tdel_26(void *p) { agxd_typed_delete(p, 0xb1c409bd353f6ULL); }
void agxd_tdel_27(void *p) { agxd_typed_delete(p, 0xb1c409da74dafULL); }
void agxd_tdel_28(void *p) { agxd_typed_delete(p, 0xb1c40a298d574ULL); }
void agxd_tdel_29(void *p) { agxd_typed_delete(p, 0xb1c40af7bd60dULL); }
void agxd_tdel_30(void *p) { agxd_typed_delete(p, 0xb1c40b5fd9743ULL); }
void agxd_tdel_31(void *p) { agxd_typed_delete(p, 0xb1c40bb4304deULL); }
void agxd_tdel_32(void *p) { agxd_typed_delete(p, 0xb1c40e971e78fULL); }
void agxd_tdel_33(void *p) { agxd_typed_delete(p, 0xe1c400868ab68ULL); }
void agxd_tdel_34(void *p) { agxd_typed_delete(p, 0xe1c40d30581f4ULL); }
void agxd_tdel_35(void *p) { agxd_typed_delete(p, 0xf1c401c6ecd2aULL); }
void agxd_tdel_36(void *p) { agxd_typed_delete(p, 0xf1c401f3bce50ULL); }
void agxd_tdel_37(void *p) { agxd_typed_delete(p, 0xf1c4021af387aULL); }
void agxd_tdel_38(void *p) { agxd_typed_delete(p, 0xf1c407f4873a6ULL); }
void agxd_tdel_39(void *p) { agxd_typed_delete(p, 0xf1c40fa4f168dULL); }
void agxd_tdel_40(void *p) { agxd_typed_delete(p, 0xf1c40fd552bc3ULL); }
void agxd_tdel_41(void *p) { agxd_typed_delete(p, 0x1081c40279f9e7aULL); }
void agxd_tdel_42(void *p) { agxd_typed_delete(p, 0x1081c4052f9dba2ULL); }
void agxd_tdel_43(void *p) { agxd_typed_delete(p, 0x1081c409227acb4ULL); }
void agxd_tdel_44(void *p) { agxd_typed_delete(p, 0x1081c40beb90dd3ULL); }
void agxd_tdel_45(void *p) { agxd_typed_delete(p, 0x1081c40c20badfcULL); }
void agxd_tdel_46(void *p) { agxd_typed_delete(p, 0x10a1c40e78a96faULL); }
void agxd_tdel_47(void *p) { agxd_typed_delete(p, 0x10a1c40f4a7e088ULL); }
void agxd_tdel_48(void *p) { agxd_typed_delete(p, 0x10d1c4024ed434fULL); }
void agxd_tdel_49(void *p) { agxd_typed_delete(p, 0x10d1c4092e37281ULL); }
void agxd_tdel_50(void *p) { agxd_typed_delete(p, 0x10d1c40e11ef51bULL); }
void agxd_tdel_51(void *p) { agxd_typed_delete(p, 0x10e1c4025f3f9a8ULL); }
}
