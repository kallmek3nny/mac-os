/* Instruction-matching C++ decompilation of libc++ red-black tree balancing
 * (std::__1::__tree_balance_after_insert, 115i -O2 and 114i -Os) and small
 * sorting networks (std::__1::__sort3, __sort4, __sort5) across 26B131-arm64e
 * Metal, AGX, LLVM, MLIR, and ComposeFilters binaries. 100% pure-raw ARM64e.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using int32_t = int;
using uint64_t = unsigned long long;
using int64_t = long long;

struct RbNode { RbNode *left; RbNode *right; RbNode *parent; bool is_black; };
static inline bool rb_is_left(RbNode *x) { return x == x->parent->left; }
static inline void rb_rot_left(RbNode *x) {
    RbNode *y = x->right; x->right = y->left;
    if (x->right) x->right->parent = x;
    y->parent = x->parent;
    if (rb_is_left(x)) x->parent->left = y; else x->parent->right = y;
    y->left = x; x->parent = y;
}
static inline void rb_rot_right(RbNode *x) {
    RbNode *y = x->left; x->left = y->right;
    if (x->left) x->left->parent = x;
    y->parent = x->parent;
    if (rb_is_left(x)) x->parent->left = y; else x->parent->right = y;
    y->right = x; x->parent = y;
}

template<typename T> static inline void lx_swp(T &a, T &b) { T t = a; a = b; b = t; }

template<typename It, typename Comp>
static inline bool lx_sort3(It x, It y, It z, Comp c) {
    if (!c(*y, *x)) {
        if (!c(*z, *y)) return false;
        lx_swp(*y, *z);
        if (c(*y, *x)) lx_swp(*x, *y);
        return true;
    }
    if (c(*z, *y)) { lx_swp(*x, *z); return true; }
    lx_swp(*x, *y);
    if (c(*z, *y)) lx_swp(*y, *z);
    return true;
}

template<typename It, typename Comp>
static inline void lx_sort4(It x1, It x2, It x3, It x4, Comp c) {
    lx_sort3(x1, x2, x3, c);
    if (c(*x4, *x3)) {
        lx_swp(*x3, *x4);
        if (c(*x3, *x2)) {
            lx_swp(*x2, *x3);
            if (c(*x2, *x1)) lx_swp(*x1, *x2);
        }
    }
}

template<typename It, typename Comp>
static inline void lx_sort5(It x1, It x2, It x3, It x4, It x5, Comp c) {
    lx_sort4(x1, x2, x3, x4, c);
    if (c(*x5, *x4)) {
        lx_swp(*x4, *x5);
        if (c(*x4, *x3)) {
            lx_swp(*x3, *x4);
            if (c(*x3, *x2)) {
                lx_swp(*x2, *x3);
                if (c(*x2, *x1)) lx_swp(*x1, *x2);
            }
        }
    }
}

/* Branchless sort3/4/5 (for scalar types in libc++!) */
template<typename It, typename Comp>
static inline bool cond_swap(It x, It y, Comp c) {
    bool r = c(*y, *x);
    auto tmp = r ? *x : *y;
    *y = r ? *x : *y;
    *x = r ? *y : *x;
    return r;
}

struct S8_u0  { uint32_t k, v; };
struct S8_i0  { int32_t  k, v; };
struct S12_u0 { uint32_t k, a, b; };
struct S16_u0 { uint64_t k, v; };
struct S16_i0 { int64_t  k, v; };
struct S16_u8 { uint64_t v, k; };
struct S16_w0 { uint32_t k, a, b, c; };
struct S24_u0 { uint64_t k, a, b; };
struct S24_i0 { int64_t  k, a, b; };
struct S24_u8 { uint64_t a, k, b; };
struct S24_u16{ uint64_t a, b, k; };
struct S24_w0 { uint32_t k, a, b, c, d, e; };
struct S32_u0 { uint64_t k, a, b, c; };
struct S32_u8 { uint64_t a, k, b, c; };
struct S32_w0 { uint32_t k, a[7]; };
struct S40_u0 { uint64_t k, a[4]; };
struct S48_u0 { uint64_t k, a[5]; };

extern "C" {
void lx_tree_balance_after_insert(RbNode *root, RbNode *x) {
    x->is_black = (x == root);
    while (x != root && !x->parent->is_black) {
        if (rb_is_left(x->parent)) {
            RbNode *y = x->parent->parent->right;
            if (y && !y->is_black) {
                x = x->parent; x->is_black = true;
                x = x->parent; x->is_black = (x == root);
                y->is_black = true;
            } else {
                if (!rb_is_left(x)) { x = x->parent; rb_rot_left(x); }
                x = x->parent; x->is_black = true;
                x = x->parent; x->is_black = false;
                rb_rot_right(x); break;
            }
        } else {
            RbNode *y = x->parent->parent->left;
            if (y && !y->is_black) {
                x = x->parent; x->is_black = true;
                x = x->parent; x->is_black = (x == root);
                y->is_black = true;
            } else {
                if (rb_is_left(x)) { x = x->parent; rb_rot_right(x); }
                x = x->parent; x->is_black = true;
                x = x->parent; x->is_black = false;
                rb_rot_left(x); break;
            }
        }
    }
}

#define DEF_SORTS_FIELD(TAG, T, OP) \
bool lx_s3_##TAG(T *a, T *b, T *c) { return lx_sort3(a, b, c, [](const T &x, const T &y){ return x.k OP y.k; }); } \
void lx_s4_##TAG(T *a, T *b, T *c, T *d) { lx_sort4(a, b, c, d, [](const T &x, const T &y){ return x.k OP y.k; }); } \
void lx_s5_##TAG(T *a, T *b, T *c, T *d, T *e) { lx_sort5(a, b, c, d, e, [](const T &x, const T &y){ return x.k OP y.k; }); }

#define DEF_SORTS_SCALAR(TAG, T, OP) \
bool lx_s3_##TAG(T *a, T *b, T *c) { return lx_sort3(a, b, c, [](T x, T y){ return x OP y; }); } \
void lx_s4_##TAG(T *a, T *b, T *c, T *d) { lx_sort4(a, b, c, d, [](T x, T y){ return x OP y; }); } \
void lx_s5_##TAG(T *a, T *b, T *c, T *d, T *e) { lx_sort5(a, b, c, d, e, [](T x, T y){ return x OP y; }); }

DEF_SORTS_SCALAR(u32_lt, uint32_t, <)
DEF_SORTS_SCALAR(u32_gt, uint32_t, >)
DEF_SORTS_SCALAR(i32_lt, int32_t,  <)
DEF_SORTS_SCALAR(i32_gt, int32_t,  >)
DEF_SORTS_SCALAR(u64_lt, uint64_t, <)
DEF_SORTS_SCALAR(u64_gt, uint64_t, >)
DEF_SORTS_SCALAR(i64_lt, int64_t,  <)
DEF_SORTS_SCALAR(i64_gt, int64_t,  >)
DEF_SORTS_SCALAR(f32_lt, float,    <)
DEF_SORTS_SCALAR(f64_lt, double,   <)

DEF_SORTS_FIELD(s8u0_lt,  S8_u0,  <)
DEF_SORTS_FIELD(s8u0_gt,  S8_u0,  >)
DEF_SORTS_FIELD(s8i0_lt,  S8_i0,  <)
DEF_SORTS_FIELD(s12u0_lt, S12_u0, <)
DEF_SORTS_FIELD(s16u0_lt, S16_u0, <)
DEF_SORTS_FIELD(s16u0_gt, S16_u0, >)
DEF_SORTS_FIELD(s16i0_lt, S16_i0, <)
DEF_SORTS_FIELD(s16u8_lt, S16_u8, <)
DEF_SORTS_FIELD(s16w0_lt, S16_w0, <)
DEF_SORTS_FIELD(s24u0_lt, S24_u0, <)
DEF_SORTS_FIELD(s24u0_gt, S24_u0, >)
DEF_SORTS_FIELD(s24i0_lt, S24_i0, <)
DEF_SORTS_FIELD(s24u8_lt, S24_u8, <)
DEF_SORTS_FIELD(s24u16_lt,S24_u16,<)
DEF_SORTS_FIELD(s24w0_lt, S24_w0, <)
DEF_SORTS_FIELD(s32u0_lt, S32_u0, <)
DEF_SORTS_FIELD(s32u8_lt, S32_u8, <)
DEF_SORTS_FIELD(s32w0_lt, S32_w0, <)
DEF_SORTS_FIELD(s40u0_lt, S40_u0, <)
DEF_SORTS_FIELD(s48u0_lt, S48_u0, <)
}
