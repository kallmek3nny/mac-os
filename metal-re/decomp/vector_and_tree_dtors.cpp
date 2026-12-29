/* Instruction-matching C++ decompilation of libc++ std::vector / std::__tree /
 * std::unique_ptr<__hash_node> and Z3 vector<T> / vector<svector<T>> destructors
 * across 26B131-arm64e MetalPerformanceShadersGraph, all 8 Apple Silicon AGX GPU
 * drivers (M1-M6 & A19/A20 Pro), Metal.framework, MetalTools, GPUTools,
 * AGXCompilerCore, libGLDPlugin32023, libLLVMContainer, libLLVM-32023, and
 * libsrc2module.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;

extern "C" {
void vt_dealloc(void *p);
void *vt_elem_dtor(void *p);
void vt_destroy_elems(void *v);
void vt_clear(void *v);
void vt_rel(void *p);
void vt_tree_wrap(void *p, void *root);

/* Z3 vector<svector<T>>::~vector (27 insns @ -O2) */
void *vt_z3_svector_dtor(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char **cur = (char **)p;
            do {
                char *inner = *cur;
                if (inner) vt_dealloc(inner - 8);
                ++cur;
            } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}

/* Z3 vector<trivial>::~vector (14 insns @ -O2 -enable-shrink-wrap=false) */
void *vt_z3_trivial_dtor(char **self) {
    char *p = *self;
    if (p) vt_dealloc(p - 8);
    return self;
}

/* Z3 vector<ref_vector<...>>::~vector (16 insns @ -Os) */
void *vt_z3_call_dealloc(char **self) {
    if (*self) {
        vt_destroy_elems(self);
        vt_dealloc(*self - 8);
    }
    return self;
}

/* libc++ std::vector<T>::__destroy_vector::operator() (21 insns @ -Os) */
void vt_std_vec_destroy_op(char ***self) {
    char **v = *self;
    if (*v) {
        vt_clear(v);
        vt_dealloc(**self);
    }
}

/* libc++ unique_ptr<__hash_node<pair<u64, vector<T>>>>::~unique_ptr (26 insns @ -O2) */
void *vt_std_uptr_hashnode_vec(char **self) {
    char *p = *self;
    *self = nullptr;
    if (p) {
        if (*((const uint8_t *)self + 0x10) == 1U) {
            char *vb = *(char *const *)(p + 0x18);
            if (vb) {
                *(char **)(p + 0x20) = vb;
                vt_dealloc(vb);
            }
        }
        vt_dealloc(p);
    }
    return self;
}

/* libc++ std::__tree::destroy wrapper (11 insns @ -Os) */
void vt_std_tree_wrap(char *self, void *root) {
    char *slot = self + 8;
    vt_tree_wrap(&slot, root);
}

void *vt_z3_stride_8(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x8; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_10(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x10; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_20(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x20; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_28(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x28; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_30(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x30; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_38(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x38; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_40(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x40; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_48(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x48; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_58(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x58; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_60(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x60; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_78(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x78; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_98(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0x98; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_z3_stride_e0(char **self) {
    char *p = *self;
    if (p) {
        uint32_t n = *(const uint32_t *)(p - 4);
        if (n) {
            char *cur = p;
            do { cur = (char *)vt_elem_dtor(cur) + 0xe0; } while (--n);
            p = *self;
        }
        vt_dealloc(p - 8);
    }
    return self;
}
void *vt_std_rel_8(char **self) {
    char *beg = self[0];
    if (beg) {
        char *end = self[1];
        char *p = beg;
        if (beg != end) {
            do { end -= 0x8; vt_rel(*(void *const *)end); } while (end != beg);
            p = self[0];
        }
        self[1] = beg;
        vt_dealloc(p);
    }
    return self;
}
void *vt_std_rel_18(char **self) {
    char *beg = self[0];
    if (beg) {
        char *end = self[1];
        char *p = beg;
        if (beg != end) {
            do { end -= 0x18; vt_rel(*(void *const *)end); } while (end != beg);
            p = self[0];
        }
        self[1] = beg;
        vt_dealloc(p);
    }
    return self;
}
void *vt_std_rel_20(char **self) {
    char *beg = self[0];
    if (beg) {
        char *end = self[1];
        char *p = beg;
        if (beg != end) {
            do { end -= 0x20; vt_rel(*(void *const *)end); } while (end != beg);
            p = self[0];
        }
        self[1] = beg;
        vt_dealloc(p);
    }
    return self;
}
}
