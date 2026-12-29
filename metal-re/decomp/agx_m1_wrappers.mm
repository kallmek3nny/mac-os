/* Instruction-matching Objective-C++ decompilation of 26B131-arm64e
 * AGXMetal13_3.bundle (Apple Silicon M1 GPU driver: AGXBuffer,
 * AGXG13GFamilyCommandBuffer / _mtlnext, AGXG13GFamilyCommandQueue_mtlnext,
 * AGXG13GFamilyComputeContext_mtlnext, AGXG13GFamilyHeap,
 * AGXG13GFamilyResourceStateContext, and AGXG13GFamilyRayTracing*).
 */

#define nil ((id)0)
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

__attribute__((objc_root_class))
@interface NSObject {
    Class isa;
}
@end

extern "C" {
void objc_msgSend_dnrs(id self, void *u, SEL s);
id objc_msgSend_fwd_x2_0(id self, void *u, id arg0);
id objc_msgSend_fwd_x3_0(id self, void *u, id a0, id a1);
id objc_msgSend_fwd_x4_0(id self, void *u, id a0, id a1, id a2);
id objc_msgSend_fwd_w4_0(id self, void *u, id a0, id a1, uint32_t a2);
id objc_msgSend_fwd_x5_0(id self, void *u, id a0, id a1, id a2, id a3);
id objc_msgSend_fwd_w5_0(id self, void *u, id a0, id a1, id a2, uint32_t a3);
void objc_msgSend_fwd_x7_m1(id self, void *u, id a0, id a1, id a2, id a3, id a4, uint64_t a5);

void m1_dnrs_void(id self, SEL _cmd) { void *u; objc_msgSend_dnrs(self, u, _cmd); }
id m1_fwd_x2_0(id self, SEL _cmd) { (void)_cmd; void *u; return objc_msgSend_fwd_x2_0(self, u, nil); }
id m1_fwd_x3_0(id self, SEL _cmd, id a0) { (void)_cmd; void *u; return objc_msgSend_fwd_x3_0(self, u, a0, nil); }
id m1_fwd_x4_0(id self, SEL _cmd, id a0, id a1) { (void)_cmd; void *u; return objc_msgSend_fwd_x4_0(self, u, a0, a1, nil); }
id m1_fwd_w4_0(id self, SEL _cmd, id a0, id a1) { (void)_cmd; void *u; return objc_msgSend_fwd_w4_0(self, u, a0, a1, 0); }
id m1_fwd_x5_0(id self, SEL _cmd, id a0, id a1, id a2) { (void)_cmd; void *u; return objc_msgSend_fwd_x5_0(self, u, a0, a1, a2, nil); }
id m1_fwd_w5_0(id self, SEL _cmd, id a0, id a1, id a2) { (void)_cmd; void *u; return objc_msgSend_fwd_w5_0(self, u, a0, a1, a2, 0); }
void m1_fwd_x7_m1(id self, SEL _cmd, id a0, id a1, id a2, id a3, id a4) { (void)_cmd; void *u; objc_msgSend_fwd_x7_m1(self, u, a0, a1, a2, a3, a4, ~0ULL); }
}
