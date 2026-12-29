/* Instruction-matching C++ decompilation of typed-allocator (tmo
 * __type_descriptor_t) thunks, member-destructor D0Ev pairs, unique_ptr
 * destructors, std::__allocate_at_least, create*Pass factories, OwningPtr
 * resets, LLVMContextDispose, and RefCountedBase::Release across 26B131-arm64e.
 */

using uint32_t = unsigned int;
using uint64_t = unsigned long long;

extern "C" {
struct AllocRes { void *p; uint64_t n; };
void tad_tfree(void *p, uint64_t tok);
void *tad_dtor(void *p);
void tad_rel(void *p);
void tad_sub(void *p);
void *tad_talloc(uint64_t sz, uint64_t tok);
__attribute__((noreturn)) void tad_throw_len(void);
void tad_ctor1(void *p, void *a0);
void tad_ctor2(void *p, void *a0, void *a1);

void tad_tfree5_00081c40803f642b(void *p) { tad_tfree(p, 0x81c40803f642bULL); }
void tad_tfree5_00081c40b8603338(void *p) { tad_tfree(p, 0x81c40b8603338ULL); }
void tad_tfree5_00081c40f5bf735e(void *p) { tad_tfree(p, 0x81c40f5bf735eULL); }
void tad_tfree5_00091c40c859b4a5(void *p) { tad_tfree(p, 0x91c40c859b4a5ULL); }
void tad_tfree5_000a1c400770be9b(void *p) { tad_tfree(p, 0xa1c400770be9bULL); }
void tad_tfree5_000a1c400ebeda77(void *p) { tad_tfree(p, 0xa1c400ebeda77ULL); }
void tad_tfree5_000a1c4030951706(void *p) { tad_tfree(p, 0xa1c4030951706ULL); }
void tad_tfree5_000a1c4034f8f590(void *p) { tad_tfree(p, 0xa1c4034f8f590ULL); }
void tad_tfree5_000a1c40711e6ffc(void *p) { tad_tfree(p, 0xa1c40711e6ffcULL); }
void tad_tfree5_000a1c4084da3afd(void *p) { tad_tfree(p, 0xa1c4084da3afdULL); }
void tad_tfree5_000a1c409be6959d(void *p) { tad_tfree(p, 0xa1c409be6959dULL); }
void tad_tfree5_000a1c40bd48d6d6(void *p) { tad_tfree(p, 0xa1c40bd48d6d6ULL); }
void tad_tfree5_000b1c4010497f39(void *p) { tad_tfree(p, 0xb1c4010497f39ULL); }
void tad_tfree5_000b1c4040c7cf69(void *p) { tad_tfree(p, 0xb1c4040c7cf69ULL); }
void tad_tfree5_000e1c40d30581f4(void *p) { tad_tfree(p, 0xe1c40d30581f4ULL); }
void tad_tfree5_000f1c4011bcabf8(void *p) { tad_tfree(p, 0xf1c4011bcabf8ULL); }
void tad_tfree5_000f1c40292d9ed0(void *p) { tad_tfree(p, 0xf1c40292d9ed0ULL); }
void tad_tfree5_000f1c40a56abfca(void *p) { tad_tfree(p, 0xf1c40a56abfcaULL); }
void tad_tfree5_000f1c40fc52a2c9(void *p) { tad_tfree(p, 0xf1c40fc52a2c9ULL); }
void tad_tfree5_01081c4020793f04(void *p) { tad_tfree(p, 0x1081c4020793f04ULL); }
void tad_tfree5_01081c40468f112e(void *p) { tad_tfree(p, 0x1081c40468f112eULL); }
void tad_tfree5_01081c4047936fdf(void *p) { tad_tfree(p, 0x1081c4047936fdfULL); }
void tad_tfree5_01081c404beef49f(void *p) { tad_tfree(p, 0x1081c404beef49fULL); }
void tad_tfree5_01081c40752b76bf(void *p) { tad_tfree(p, 0x1081c40752b76bfULL); }
void tad_tfree5_01081c407871f14b(void *p) { tad_tfree(p, 0x1081c407871f14bULL); }
void tad_tfree5_01081c409227acb4(void *p) { tad_tfree(p, 0x1081c409227acb4ULL); }
void tad_tfree5_01081c40a502281c(void *p) { tad_tfree(p, 0x1081c40a502281cULL); }
void tad_tfree5_01081c40abb4582e(void *p) { tad_tfree(p, 0x1081c40abb4582eULL); }
void tad_tfree5_01081c40ea0a3d3f(void *p) { tad_tfree(p, 0x1081c40ea0a3d3fULL); }
void tad_tfree5_010a1c4001bb053a(void *p) { tad_tfree(p, 0x10a1c4001bb053aULL); }
void tad_tfree5_010a1c400956659a(void *p) { tad_tfree(p, 0x10a1c400956659aULL); }
void tad_tfree5_010a1c400aace712(void *p) { tad_tfree(p, 0x10a1c400aace712ULL); }
void tad_tfree5_010a1c40319e9f20(void *p) { tad_tfree(p, 0x10a1c40319e9f20ULL); }
void tad_tfree5_010a1c40380937a6(void *p) { tad_tfree(p, 0x10a1c40380937a6ULL); }
void tad_tfree5_010a1c4047070a01(void *p) { tad_tfree(p, 0x10a1c4047070a01ULL); }
void tad_tfree5_010a1c4064a2ae3f(void *p) { tad_tfree(p, 0x10a1c4064a2ae3fULL); }
void tad_tfree5_010a1c406a0cc717(void *p) { tad_tfree(p, 0x10a1c406a0cc717ULL); }
void tad_tfree5_010a1c406c85f68b(void *p) { tad_tfree(p, 0x10a1c406c85f68bULL); }
void tad_tfree5_010a1c40752fe3f7(void *p) { tad_tfree(p, 0x10a1c40752fe3f7ULL); }
void tad_tfree5_010a1c4079dcd02c(void *p) { tad_tfree(p, 0x10a1c4079dcd02cULL); }
void tad_tfree5_010a1c40ab6f63fe(void *p) { tad_tfree(p, 0x10a1c40ab6f63feULL); }
void tad_tfree5_010a1c40afd1ea57(void *p) { tad_tfree(p, 0x10a1c40afd1ea57ULL); }
void tad_tfree5_010e1c4011f98dc4(void *p) { tad_tfree(p, 0x10e1c4011f98dc4ULL); }
void tad_tfree5_010e1c401969a62d(void *p) { tad_tfree(p, 0x10e1c401969a62dULL); }
void tad_tfree5_010e1c405327f41c(void *p) { tad_tfree(p, 0x10e1c405327f41cULL); }
void tad_tfree5_010e1c40acfb0d95(void *p) { tad_tfree(p, 0x10e1c40acfb0d95ULL); }
void tad_tfree5_010e1c40b10be167(void *p) { tad_tfree(p, 0x10e1c40b10be167ULL); }
void tad_tfree5_010e1c40c78a8114(void *p) { tad_tfree(p, 0x10e1c40c78a8114ULL); }
void tad_tfree5_010e1c40d52e2036(void *p) { tad_tfree(p, 0x10e1c40d52e2036ULL); }
void tad_tfree5_010e1c40d8888428(void *p) { tad_tfree(p, 0x10e1c40d8888428ULL); }
void tad_tfree5_010e1c40e1dbf6e5(void *p) { tad_tfree(p, 0x10e1c40e1dbf6e5ULL); }
void tad_tfree5_010e1c40e444526a(void *p) { tad_tfree(p, 0x10e1c40e444526aULL); }
void tad_tfree5_010e1c40f24691a2(void *p) { tad_tfree(p, 0x10e1c40f24691a2ULL); }
void tad_tfree5_010f1c4069c8bb13(void *p) { tad_tfree(p, 0x10f1c4069c8bb13ULL); }
void tad_tfree5_010f1c407765137c(void *p) { tad_tfree(p, 0x10f1c407765137cULL); }
void tad_tfree5_010f1c40c5ecc4d8(void *p) { tad_tfree(p, 0x10f1c40c5ecc4d8ULL); }
void tad_tfree5_010f1c40fef96c78(void *p) { tad_tfree(p, 0x10f1c40fef96c78ULL); }
void tad_d0rel19_8_00081c40803f642b(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0x81c40803f642bULL); }
void tad_d0rel19_8_000c1c406bcc2924(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0xc1c406bcc2924ULL); }
void tad_d0rel19_8_01081c40ccef9b50(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0x1081c40ccef9b50ULL); }
void tad_d0rel19_8_01081c40ea45a630(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0x1081c40ea45a630ULL); }
void tad_d0rel19_8_010a1c4028d036df(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0x10a1c4028d036dfULL); }
void tad_d0rel19_8_010c1c4019d36a5f(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0x10c1c4019d36a5fULL); }
void tad_d0rel19_8_010c1c40db8b25cd(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0x10c1c40db8b25cdULL); }
void tad_d0rel19_8_010d1c402886e887(char *self) { tad_rel(*(void *const *)(self + 0x8)); tad_tfree(self, 0x10d1c402886e887ULL); }
void tad_d0rel19_10_01081c40bec857d6(char *self) { tad_rel(*(void *const *)(self + 0x10)); tad_tfree(self, 0x1081c40bec857d6ULL); }
void tad_d0sub20_20_010a1c403d3344c2(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10a1c403d3344c2ULL); }
void tad_d0sub20_20_010a1c404643bda9(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10a1c404643bda9ULL); }
void tad_d0sub20_20_010a1c40613bdb84(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10a1c40613bdb84ULL); }
void tad_d0sub20_20_010a1c40811e0dd6(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10a1c40811e0dd6ULL); }
void tad_d0sub20_20_010e1c4029ad7f5d(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10e1c4029ad7f5dULL); }
void tad_d0sub20_20_010e1c40609ee17e(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10e1c40609ee17eULL); }
void tad_d0sub20_20_010e1c406f25b465(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10e1c406f25b465ULL); }
void tad_d0sub20_20_010e1c40a9a00f02(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10e1c40a9a00f02ULL); }
void tad_d0sub20_20_010e1c40bea934e7(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10e1c40bea934e7ULL); }
void tad_d0sub20_20_010e1c40c76767b2(char *self) { tad_sub(self + 0x20); tad_tfree(tad_dtor(self), 0x10e1c40c76767b2ULL); }
void tad_d0sub20_28_010a1c402268c43a(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c402268c43aULL); }
void tad_d0sub20_28_010a1c40739ff736(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c40739ff736ULL); }
void tad_d0sub20_28_010a1c40bf8d7cca(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c40bf8d7ccaULL); }
void tad_d0sub20_28_010a1c40e6eb0bff(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c40e6eb0bffULL); }
void tad_d0sub20_28_010a1c40e8434a03(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c40e8434a03ULL); }
void tad_d0sub20_28_010a1c40ebf5a71d(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c40ebf5a71dULL); }
void tad_d0sub20_28_010a1c40ee1d4641(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c40ee1d4641ULL); }
void tad_d0sub20_28_010a1c40f0772e21(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10a1c40f0772e21ULL); }
void tad_d0sub20_28_010e1c40dcdfcd89(char *self) { tad_sub(self + 0x28); tad_tfree(tad_dtor(self), 0x10e1c40dcdfcd89ULL); }
void tad_d0sub20_38_010e1c401f49a44b(char *self) { tad_sub(self + 0x38); tad_tfree(tad_dtor(self), 0x10e1c401f49a44bULL); }
void tad_d0sub20_38_010e1c403f6e8f84(char *self) { tad_sub(self + 0x38); tad_tfree(tad_dtor(self), 0x10e1c403f6e8f84ULL); }
void tad_d0sub20_38_010e1c4052d048f5(char *self) { tad_sub(self + 0x38); tad_tfree(tad_dtor(self), 0x10e1c4052d048f5ULL); }
void tad_d0sub20_38_010e1c4062430648(char *self) { tad_sub(self + 0x38); tad_tfree(tad_dtor(self), 0x10e1c4062430648ULL); }
void tad_d0sub20_38_010e1c40b0e55f9b(char *self) { tad_sub(self + 0x38); tad_tfree(tad_dtor(self), 0x10e1c40b0e55f9bULL); }
void tad_d0sub20_38_010e1c40ddcc7455(char *self) { tad_sub(self + 0x38); tad_tfree(tad_dtor(self), 0x10e1c40ddcc7455ULL); }
void tad_d0sub20_40_010e1c40eef68d7e(char *self) { tad_sub(self + 0x40); tad_tfree(tad_dtor(self), 0x10e1c40eef68d7eULL); }
void tad_d0sub20_40_010e3c400accdb94(char *self) { tad_sub(self + 0x40); tad_tfree(tad_dtor(self), 0x10e3c400accdb94ULL); }
void tad_d0sub20_40_010e3c40731f1fcc(char *self) { tad_sub(self + 0x40); tad_tfree(tad_dtor(self), 0x10e3c40731f1fccULL); }
void tad_d0sub20_40_010e3c4088d99fc2(char *self) { tad_sub(self + 0x40); tad_tfree(tad_dtor(self), 0x10e3c4088d99fc2ULL); }
void tad_d0sub20_40_010e3c40c825465e(char *self) { tad_sub(self + 0x40); tad_tfree(tad_dtor(self), 0x10e3c40c825465eULL); }
void *tad_uptr18_00020c4093837f09(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x20c4093837f09ULL); return self; }
void *tad_uptr18_00020c40a4a59cd2(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x20c40a4a59cd2ULL); return self; }
void *tad_uptr18_01020c4062d53ee8(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x1020c4062d53ee8ULL); return self; }
void *tad_uptr18_01032c40e8413399(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x1032c40e8413399ULL); return self; }
void *tad_uptr18_01080c4098bbcf0f(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x1080c4098bbcf0fULL); return self; }
void *tad_uptr18_010b2c407ff26c1c(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x10b2c407ff26c1cULL); return self; }
void *tad_uptr18_010e0c4009a2f9d2(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x10e0c4009a2f9d2ULL); return self; }
void *tad_uptr18_010f0c4004b5578b(void **self) { void *p = *self; *self = nullptr; if (p) tad_tfree(tad_dtor(p), 0x10f0c4004b5578bULL); return self; }
void *tad_ctx17_00080c40b8603338(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x80c40b8603338ULL); return self; }
void *tad_ctx17_000a0c40aff93c70(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0xa0c40aff93c70ULL); return self; }
void *tad_ctx17_01020c40d8393e82(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x1020c40d8393e82ULL); return self; }
void *tad_ctx17_01032c40b76d2c83(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x1032c40b76d2c83ULL); return self; }
void *tad_ctx17_01080c401beb856b(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x1080c401beb856bULL); return self; }
void *tad_ctx17_010a0c40ebf65d66(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10a0c40ebf65d66ULL); return self; }
void *tad_ctx17_010b0c40abd1c5c4(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10b0c40abd1c5c4ULL); return self; }
void *tad_ctx17_010b2c4023ae7bf5(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10b2c4023ae7bf5ULL); return self; }
void *tad_ctx17_010b2c405fd3736b(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10b2c405fd3736bULL); return self; }
void *tad_ctx17_010c0c40ca0a269a(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10c0c40ca0a269aULL); return self; }
void *tad_ctx17_010e0c404f53f4e5(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10e0c404f53f4e5ULL); return self; }
void *tad_ctx17_010e0c40affc2116(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10e0c40affc2116ULL); return self; }
void *tad_ctx17_010f0c400cf45a9c(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10f0c400cf45a9cULL); return self; }
void *tad_ctx17_010f0c402eae6b09(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10f0c402eae6b09ULL); return self; }
void *tad_ctx17_010f2c405441c4fc(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10f2c405441c4fcULL); return self; }
void *tad_ctx17_010f2c4064e01655(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10f2c4064e01655ULL); return self; }
void *tad_ctx17_010f2c40cf9817b6(void **self) { void *p = *self; if (p) tad_tfree(tad_dtor(p), 0x10f2c40cf9817b6ULL); return self; }
AllocRes tad_alloc18_2_01000c0052888210(void *s, uint64_t n) { (void)s; if (n >> 62) tad_throw_len(); return { tad_talloc(n << 2, 0x1000c0052888210ULL), n }; }
AllocRes tad_alloc18_3_00010c00436913f5(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x10c00436913f5ULL), n }; }
AllocRes tad_alloc18_3_00020c0093837f09(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x20c0093837f09ULL), n }; }
AllocRes tad_alloc18_3_00050c00ee9192b6(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x50c00ee9192b6ULL), n }; }
AllocRes tad_alloc18_3_00060c0044c4a2df(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x60c0044c4a2dfULL), n }; }
AllocRes tad_alloc18_3_00080c00b8603338(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x80c00b8603338ULL), n }; }
AllocRes tad_alloc18_3_01000c0000313f17(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x1000c0000313f17ULL), n }; }
AllocRes tad_alloc18_3_01000c0090d0e795(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x1000c0090d0e795ULL), n }; }
AllocRes tad_alloc18_3_01000c00ce7e837c(void *s, uint64_t n) { (void)s; if (n >> 61) tad_throw_len(); return { tad_talloc(n << 3, 0x1000c00ce7e837cULL), n }; }
AllocRes tad_alloc18_4_00020c00a4a59cd2(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x20c00a4a59cd2ULL), n }; }
AllocRes tad_alloc18_4_00060c005bb7fd7c(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x60c005bb7fd7cULL), n }; }
AllocRes tad_alloc18_4_00060c005c6656d0(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x60c005c6656d0ULL), n }; }
AllocRes tad_alloc18_4_00070c004252beb2(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x70c004252beb2ULL), n }; }
AllocRes tad_alloc18_4_00080c00803f642b(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x80c00803f642bULL), n }; }
AllocRes tad_alloc18_4_000e0c001b06d0a3(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0xe0c001b06d0a3ULL), n }; }
AllocRes tad_alloc18_4_01000c00451b5be8(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1000c00451b5be8ULL), n }; }
AllocRes tad_alloc18_4_01000c00f7f8b94b(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1000c00f7f8b94bULL), n }; }
AllocRes tad_alloc18_4_01010c0041a2d5c6(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1010c0041a2d5c6ULL), n }; }
AllocRes tad_alloc18_4_01020c003a5d3213(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1020c003a5d3213ULL), n }; }
AllocRes tad_alloc18_4_01020c005730b0c9(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1020c005730b0c9ULL), n }; }
AllocRes tad_alloc18_4_01020c005f07fb98(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1020c005f07fb98ULL), n }; }
AllocRes tad_alloc18_4_01020c00d5a9d86f(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1020c00d5a9d86fULL), n }; }
AllocRes tad_alloc18_4_01020c00eded9539(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1020c00eded9539ULL), n }; }
AllocRes tad_alloc18_4_01050c00717b85fc(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1050c00717b85fcULL), n }; }
AllocRes tad_alloc18_4_01050c00db1d6c16(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1050c00db1d6c16ULL), n }; }
AllocRes tad_alloc18_4_01060c003d32c2b7(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1060c003d32c2b7ULL), n }; }
AllocRes tad_alloc18_4_01060c007b16006e(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1060c007b16006eULL), n }; }
AllocRes tad_alloc18_4_01060c00c2e02434(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1060c00c2e02434ULL), n }; }
AllocRes tad_alloc18_4_01080c00fc6463cf(void *s, uint64_t n) { (void)s; if (n >> 60) tad_throw_len(); return { tad_talloc(n << 4, 0x1080c00fc6463cfULL), n }; }
AllocRes tad_alloc18_5_01000c00e0eab150(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1000c00e0eab150ULL), n }; }
AllocRes tad_alloc18_5_01012c0042049022(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1012c0042049022ULL), n }; }
AllocRes tad_alloc18_5_01012c0072320185(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1012c0072320185ULL), n }; }
AllocRes tad_alloc18_5_01012c00849ebcb1(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1012c00849ebcb1ULL), n }; }
AllocRes tad_alloc18_5_01020c00509ef904(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1020c00509ef904ULL), n }; }
AllocRes tad_alloc18_5_01020c00c9436bc0(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1020c00c9436bc0ULL), n }; }
AllocRes tad_alloc18_5_01032c002793daf4(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1032c002793daf4ULL), n }; }
AllocRes tad_alloc18_5_01032c00e162de82(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1032c00e162de82ULL), n }; }
AllocRes tad_alloc18_5_01050c0009b9dd74(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1050c0009b9dd74ULL), n }; }
AllocRes tad_alloc18_5_01050c002b72fc9d(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1050c002b72fc9dULL), n }; }
AllocRes tad_alloc18_5_01070c00ddd32c4b(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1070c00ddd32c4bULL), n }; }
AllocRes tad_alloc18_5_01072c00dd5fec7c(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1072c00dd5fec7cULL), n }; }
AllocRes tad_alloc18_5_01080c006bde4c18(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1080c006bde4c18ULL), n }; }
AllocRes tad_alloc18_5_01080c009938ac02(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x1080c009938ac02ULL), n }; }
AllocRes tad_alloc18_5_010a0c0000609ec7(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x10a0c0000609ec7ULL), n }; }
AllocRes tad_alloc18_5_010a0c0007f91357(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x10a0c0007f91357ULL), n }; }
AllocRes tad_alloc18_5_010a0c006b1342ff(void *s, uint64_t n) { (void)s; if (n >> 59) tad_throw_len(); return { tad_talloc(n << 5, 0x10a0c006b1342ffULL), n }; }
AllocRes tad_alloc18_6_010a0c0098b9396d(void *s, uint64_t n) { (void)s; if (n >> 58) tad_throw_len(); return { tad_talloc(n << 6, 0x10a0c0098b9396dULL), n }; }
void tad_cr1_18_000a1c409be6959d(void *a0) { tad_ctor1(tad_talloc(0x18ULL, 0xa1c409be6959dULL), a0); }
void tad_cr1_20_010e1c401acd75e7(void *a0) { tad_ctor1(tad_talloc(0x20ULL, 0x10e1c401acd75e7ULL), a0); }
void tad_cr1_20_010e1c403f90e10d(void *a0) { tad_ctor1(tad_talloc(0x20ULL, 0x10e1c403f90e10dULL), a0); }
void tad_cr1_28_010e1c407c084f8e(void *a0) { tad_ctor1(tad_talloc(0x28ULL, 0x10e1c407c084f8eULL), a0); }
void tad_cr1_30_010e1c405138a89a(void *a0) { tad_ctor1(tad_talloc(0x30ULL, 0x10e1c405138a89aULL), a0); }
void tad_cr1_e8_010e1c4044716002(void *a0) { tad_ctor1(tad_talloc(0xe8ULL, 0x10e1c4044716002ULL), a0); }
void tad_cr1_1b0_010f3c40dcd787d5(void *a0) { tad_ctor1(tad_talloc(0x1b0ULL, 0x10f3c40dcd787d5ULL), a0); }
void tad_cr1_2e0_010e3c40ca49b5b9(void *a0) { tad_ctor1(tad_talloc(0x2e0ULL, 0x10e3c40ca49b5b9ULL), a0); }
void tad_cr1_968_010e1c40773620bd(void *a0) { tad_ctor1(tad_talloc(0x968ULL, 0x10e1c40773620bdULL), a0); }
void tad_cr2_20_010e1c408b952e0c(void *a0, void *a1) { tad_ctor2(tad_talloc(0x20ULL, 0x10e1c408b952e0cULL), a0, a1); }
void tad_cr2_28_010e1c406d516254(void *a0, void *a1) { tad_ctor2(tad_talloc(0x28ULL, 0x10e1c406d516254ULL), a0, a1); }
void tad_cr2_58_010e1c408a2bebe0(void *a0, void *a1) { tad_ctor2(tad_talloc(0x58ULL, 0x10e1c408a2bebe0ULL), a0, a1); }
void tad_cr2_88_010e1c4039c9a6b6(void *a0, void *a1) { tad_ctor2(tad_talloc(0x88ULL, 0x10e1c4039c9a6b6ULL), a0, a1); }
void tad_cr2_88_010e1c40c744fce2(void *a0, void *a1) { tad_ctor2(tad_talloc(0x88ULL, 0x10e1c40c744fce2ULL), a0, a1); }
void tad_cr2_118_010e1c407b3931b3(void *a0, void *a1) { tad_ctor2(tad_talloc(0x118ULL, 0x10e1c407b3931b3ULL), a0, a1); }
void tad_cr2_120_010f1c407b3262ba(void *a0, void *a1) { tad_ctor2(tad_talloc(0x120ULL, 0x10f1c407b3262baULL), a0, a1); }
void tad_cr2_128_010e1c4036011e3e(void *a0, void *a1) { tad_ctor2(tad_talloc(0x128ULL, 0x10e1c4036011e3eULL), a0, a1); }
void tad_cr2_328_010f1c406600c379(void *a0, void *a1) { tad_ctor2(tad_talloc(0x328ULL, 0x10f1c406600c379ULL), a0, a1); }
void tad_cr2_4a8_010e1c406b3271e9(void *a0, void *a1) { tad_ctor2(tad_talloc(0x4a8ULL, 0x10e1c406b3271e9ULL), a0, a1); }
void tad_disp16_00060c4044c4a2df(void *p) { if (p) tad_tfree(tad_dtor(p), 0x60c4044c4a2dfULL); }
void tad_disp16_00080c40b8603338(void *p) { if (p) tad_tfree(tad_dtor(p), 0x80c40b8603338ULL); }
void tad_disp16_01072c404912d643(void *p) { if (p) tad_tfree(tad_dtor(p), 0x1072c404912d643ULL); }
void tad_disp16_01080c4020793f04(void *p) { if (p) tad_tfree(tad_dtor(p), 0x1080c4020793f04ULL); }
void tad_disp16_01080c40fc6463cf(void *p) { if (p) tad_tfree(tad_dtor(p), 0x1080c40fc6463cfULL); }
void tad_disp16_01092c4083d796fe(void *p) { if (p) tad_tfree(tad_dtor(p), 0x1092c4083d796feULL); }
void tad_disp16_010a0c40e3738e52(void *p) { if (p) tad_tfree(tad_dtor(p), 0x10a0c40e3738e52ULL); }
void tad_disp16_010b2c4023ae7bf5(void *p) { if (p) tad_tfree(tad_dtor(p), 0x10b2c4023ae7bf5ULL); }
void tad_disp16_010b2c40542b93bd(void *p) { if (p) tad_tfree(tad_dtor(p), 0x10b2c40542b93bdULL); }
void tad_disp16_010b2c407ff26c1c(void *p) { if (p) tad_tfree(tad_dtor(p), 0x10b2c407ff26c1cULL); }
void tad_disp16_010c0c40e2da3379(void *p) { if (p) tad_tfree(tad_dtor(p), 0x10c0c40e2da3379ULL); }
void tad_disp16_010d0c40fea563ac(void *p) { if (p) tad_tfree(tad_dtor(p), 0x10d0c40fea563acULL); }
void tad_disp16_010e0c4041b7239b(void *p) { if (p) tad_tfree(tad_dtor(p), 0x10e0c4041b7239bULL); }
void tad_own21_00080c40b8603338(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x80c40b8603338ULL); } }
void tad_own21_000a0c40aff93c70(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0xa0c40aff93c70ULL); } }
void tad_own21_01032c40b76d2c83(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x1032c40b76d2c83ULL); } }
void tad_own21_010a0c40ebf65d66(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10a0c40ebf65d66ULL); } }
void tad_own21_010b0c40abd1c5c4(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10b0c40abd1c5c4ULL); } }
void tad_own21_010b2c4023ae7bf5(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10b2c4023ae7bf5ULL); } }
void tad_own21_010b2c405fd3736b(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10b2c405fd3736bULL); } }
void tad_own21_010c0c40ca0a269a(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10c0c40ca0a269aULL); } }
void tad_own21_010e0c404f53f4e5(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10e0c404f53f4e5ULL); } }
void tad_own21_010f0c400cf45a9c(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10f0c400cf45a9cULL); } }
void tad_own21_010f0c402eae6b09(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10f0c402eae6b09ULL); } }
void tad_own21_010f2c4064e01655(void **self, void *val) { void *old = *self; if (val != old) { *self = val; if (old) tad_tfree(tad_dtor(old), 0x10f2c4064e01655ULL); } }
void tad_ref19_01012c4067077a82(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x1012c4067077a82ULL); }
void tad_ref19_01020c40d5a9d86f(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x1020c40d5a9d86fULL); }
void tad_ref19_01032c4088599e41(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x1032c4088599e41ULL); }
void tad_ref19_01032c40a863d377(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x1032c40a863d377ULL); }
void tad_ref19_01032c40b76d2c83(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x1032c40b76d2c83ULL); }
void tad_ref19_01032c40f52e126f(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x1032c40f52e126fULL); }
void tad_ref19_010b0c40513c1bfb(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x10b0c40513c1bfbULL); }
void tad_ref19_010b2c404e13d920(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x10b2c404e13d920ULL); }
void tad_ref19_010b2c406904417d(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x10b2c406904417dULL); }
void tad_ref19_010b2c40da9116a0(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x10b2c40da9116a0ULL); }
void tad_ref19_010b2c40f244b70b(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x10b2c40f244b70bULL); }
void tad_ref19_010f2c4072848110(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x10f2c4072848110ULL); }
void tad_ref19_010f2c40aa0714d7(uint32_t *self) { if (--(*self) == 0U) tad_tfree(tad_dtor(self), 0x10f2c40aa0714d7ULL); }
}
