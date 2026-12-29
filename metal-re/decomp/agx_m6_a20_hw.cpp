/* Instruction-matching pure-raw C++ decompilation of shared Apple Silicon
 * M6 (AGXMetalG18G) and A20 Pro (AGXMetalG19P) HAL400 GPU driver routines:
 * HWGeometryPipelineContext (mesh/object private buffers, SCS params, point-size,
 * object stage, indirection table), HWTessellationContext, CommandEncoderWrapper,
 * ComputeContext, Framebuffer FastClearConfig, _AGCDrawBufferState,
 * GenericBackendRia compaction, and libc++ format/hex helpers.
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

extern "C" {

/* ==================== GenericBackendRia<1,2,3>::requiresCompaction ==================== */
struct BuildOptions {
    uint32_t f00;
    uint32_t mode;       /* +0x04 */
    uint8_t pad08[0x1c];
    uint8_t flag24;      /* +0x24 */
    uint8_t pad25[4];
    uint8_t flag29;      /* +0x29 */
    uint8_t pad2a[6];
    uint8_t allowCompact;/* +0x30 */
};

bool agx_ria_requires_compaction(const void *self, uint32_t leafType, const BuildOptions *opts) {
    (void)self;
    if ((uint32_t)(leafType - 10U) + 3U > 3U) {
        /* note: leafType in [7..10] -> sub #10 then cmn #3 */
    }
    if ((uint32_t)(leafType - 7U) > 3U)
        return false;
    if (!(opts->allowCompact & 1U))
        return false;
    uint32_t m = opts->mode;
    uint32_t badMode = (m < 10U) ? m : 0U;
    uint32_t fail = badMode | (uint32_t)(leafType != 2U) | (opts->flag24 ^ 1U) | opts->flag29;
    return (fail ^ 1U) & 1U;
}

/* ==================== AGX::HWGeometryPipelineContext<HAL400> ==================== */
struct StagePrivateBufs {
    uint64_t addrs[31];  /* +0x00..+0xf0 */
    uint64_t sizes[31];  /* +0xf8.. */
};

struct StageExtBufs {
    uint8_t pad00[0x28];
    uint64_t addrs[39];  /* +0x28.. */
    uint64_t sizes[39];  /* +0x160.. */
};

struct StageIndirScs {
    uint8_t pad00[0xf0];
    uint64_t indirTable; /* +0xf0 */
    uint8_t padf8[0x38];
    uint64_t scsParams;  /* +0x130 */
};

struct ObjStageDesc {
    uint8_t pad00[0x1042];
    uint8_t flags1042;   /* +0x1042: bit 2 = exportsPointSize */
    uint8_t pad1043[0x17];
    uint8_t noObjStage;  /* +0x105a: bit 0 inverted = hasObjectStage */
};

struct GeomCtxClassic {
    uint8_t pad00[0x20];
    ObjStageDesc *objDesc;       /* +0x20 */
    ObjStageDesc *vertDesc;      /* +0x28 */
    uint8_t pad30[0x4a30 - 0x30];
    StagePrivateBufs *objPriv;   /* +0x4a30 */
    StageExtBufs *objExt;        /* +0x4a38 */
    uint8_t pad4a40[0x4c40 - 0x4a40];
    const void *objScsRes;       /* +0x4c40 */
    uint8_t pad4c48[0xa6c8 - 0x4c48];
    StagePrivateBufs *meshPriv;  /* +0xa6c8 */
    StageExtBufs *meshExt;       /* +0xa6d0 */
    uint8_t pada6d8[0xa8d8 - 0xa6d8];
    const void *meshScsRes;      /* +0xa8d8 */
};

struct GeomCtxNext {
    uint8_t pad00[0x418];
    StageIndirScs *objExt;       /* +0x418 */
    uint8_t pad420[0x528 - 0x420];
    const void *objScsRes;       /* +0x528 */
    uint8_t pad530[0x820 - 0x530];
    StageIndirScs *meshExt;      /* +0x820 */
    uint8_t pad828[0x930 - 0x828];
    const void *meshScsRes;      /* +0x930 */
};

void agx_geom_set_mesh_priv_buf(GeomCtxClassic *self, uint64_t addr, uint32_t idx) {
    uint32_t slot = idx + 0x43U;
    if (slot <= 0x1eU) {
        StagePrivateBufs *p = self->meshPriv;
        p->addrs[slot] = addr;
        p->sizes[slot] = 0;
    } else {
        StageExtBufs *e = self->meshExt;
        uint32_t eslot = idx + 0x24U;
        e->addrs[eslot] = addr;
        e->sizes[eslot] = 0;
    }
}

void agx_geom_set_obj_priv_buf(GeomCtxClassic *self, uint64_t addr, uint32_t idx) {
    uint32_t slot = idx + 0x43U;
    if (slot <= 0x1eU) {
        StagePrivateBufs *p = self->objPriv;
        p->addrs[slot] = addr;
        p->sizes[slot] = 0;
    } else {
        StageExtBufs *e = self->objExt;
        uint32_t eslot = idx + 0x24U;
        e->addrs[eslot] = addr;
        e->sizes[eslot] = 0;
    }
}

bool agx_geom_exports_point_size(const GeomCtxClassic *self) {
    ObjStageDesc *d = self->vertDesc;
    if (!d)
        return false;
    return (d->flags1042 >> 2) & 1U;
}

bool agx_geom_has_object_stage(const GeomCtxClassic *self) {
    ObjStageDesc *d = self->objDesc;
    if (!d)
        return false;
    return !(d->noObjStage & 1U);
}

void agx_geom_bind_scs_classic(GeomCtxClassic *self, uint64_t addr, const void *res) {
    ((StageIndirScs *)self->objExt)->scsParams = addr;
    self->objScsRes = res;
    ((StageIndirScs *)self->meshExt)->scsParams = addr;
    self->meshScsRes = res;
}

void agx_geom_bind_scs_next(GeomCtxNext *self, uint64_t addr, const void *res) {
    self->objExt->scsParams = addr;
    self->objScsRes = res;
    self->meshExt->scsParams = addr;
    self->meshScsRes = res;
}

void agx_geom_set_indir_classic(GeomCtxClassic *self, uint64_t addr) {
    ((StageIndirScs *)self->meshExt)->indirTable = addr;
    ((StageIndirScs *)self->objExt)->indirTable = addr;
}

void agx_geom_set_indir_next(GeomCtxNext *self, uint64_t addr) {
    self->meshExt->indirTable = addr;
    self->objExt->indirTable = addr;
}

/* ==================== AGX::HWTessellationContext<HAL400> ==================== */
struct TessCtx {
    uint8_t pad00[0x48];
    float scale;     /* +0x48 */
    uint8_t pad4c[0x24];
    uint32_t dirty;  /* +0x70 */
};

void agx_tess_set_scale(TessCtx *self, float scale) {
    if (self->scale != scale) {
        self->scale = scale;
        self->dirty |= 1U;
    }
}

/* ==================== AGX::CommandEncoderWrapper<HAL400> ==================== */
struct TgMemBlock {
    uint8_t pad00[0x7f4];
    uint32_t lengths[32]; /* +0x7f4 */
};

struct EncWrapperInnerClassic {
    uint8_t pad00[0xb44];
    uint8_t dirty;        /* +0xb44 */
    uint8_t padb45[0x5a18 - 0xb45];
    TgMemBlock *tgMem;    /* +0x5a18 */
};

struct EncWrapperInnerNext {
    uint8_t pad00[0xb44];
    uint8_t dirty;        /* +0xb44 */
    uint8_t padb45[0x13f8 - 0xb45];
    TgMemBlock *tgMem;    /* +0x13f8 */
};

struct EncWrapper {
    uint64_t pad0[2];
    void *inner;          /* +0x10 */
};

void agx_enc_set_tg_mem_classic(EncWrapper *self, uint16_t len, size_t idx) {
    auto *in = (EncWrapperInnerClassic *)self->inner;
    in->tgMem->lengths[(uint32_t)idx] = len;
    in->dirty = 1;
}

void agx_enc_set_tg_mem_next(EncWrapper *self, uint16_t len, size_t idx) {
    auto *in = (EncWrapperInnerNext *)self->inner;
    in->tgMem->lengths[(uint32_t)idx] = len;
    in->dirty = 1;
}

/* ==================== AGX::ComputeContext<HAL400> ==================== */
struct ComputeCtxClassic {
    uint8_t pad[0x7072];
    uint8_t flags;        /* +0x7072 */
};

struct ComputeCtxNext {
    uint8_t pad[0x17fa];
    uint8_t flags;        /* +0x17fa */
};

void agx_compute_cf_fail_classic(ComputeCtxClassic *self) {
    self->flags |= 2U;
}

void agx_compute_cf_fail_next(ComputeCtxNext *self) {
    self->flags |= 2U;
}

/* ==================== AGX::Framebuffer::FastClearConfig ==================== */
struct StencilTexInfo {
    uint8_t pad00[0x18];
    uint32_t planePlusOne; /* +0x18 */
};

struct StencilAttDesc {
    uint8_t pad00[0xd0];
    StencilTexInfo *info;  /* +0xd0 */
};

struct StencilAttSlot {
    uint64_t pad0;
    StencilAttDesc *desc;  /* +0x08 */
    uint64_t pad1[4];
}; /* 0x30 bytes */

uint32_t agx_fb_stencil_get_tex_plane(const StencilAttSlot *slots, uint32_t attType) {
    return slots[attType].desc->info->planePlusOne - 1U;
}

/* ==================== _AGCDrawBufferState ==================== */
bool agx_draw_buf_is_rt_fmt_unknown(const uint32_t *states, uint8_t idx) {
    return (states[idx] & 0x1fU) == 0x17U;
}

bool agx_draw_buf_is_rt_part_off_unknown(const uint32_t *states, uint8_t idx) {
    return (states[idx] & 0xff000U) == 0xff000U;
}

/* ==================== libc++ hex/format helpers ==================== */
char agx_hex_to_upper(char c) {
    if ((uint32_t)(c - 'a') < 6U)
        return (char)(c - 0x20);
    return c;
}

/* ==================== Additional M6 + A20 Pro HAL400 HW / RT / ProgramKey routines ==================== */
struct ComputePrologueCtx {
    uint8_t pad00[0xb40];
    uint32_t count;      /* +0xb40 */
    uint8_t flag;        /* +0xb44 */
    uint8_t padb45[0x1b];
    uint64_t ptr;        /* +0xb60 */
};

void agx_compute_cf_prologue(ComputePrologueCtx *self) {
    self->ptr = 0;
    self->count = 0;
    self->flag = 0;
}

struct ObjTgMemDesc {
    uint8_t pad00[0x324];
    uint32_t tgLens[32]; /* +0x324 */
};

void agx_geom_set_obj_tg_mem_classic(GeomCtxClassic *self, uint32_t len, uint32_t idx) {
    ((ObjTgMemDesc *)self->objExt)->tgLens[idx] = len;
}

void agx_geom_set_obj_tg_mem_next(GeomCtxNext *self, uint32_t len, uint32_t idx) {
    ((ObjTgMemDesc *)self->objExt)->tgLens[idx] = len;
}

uint64_t agx_ria_get_bvh_size(const void *self, const uint64_t *hdr, uint64_t spanSize) {
    (void)self;
    uint64_t sz = hdr[9]; /* +0x48 */
    return sz ? sz : spanSize;
}

uint32_t agx_ria_get_leaf_type(const void *self, const char *hdr, uint64_t spanSize) {
    (void)self; (void)spanSize;
    uint64_t off = *(const uint64_t *)(hdr + 0x70);
    return *(const uint32_t *)(hdr + off + 0x40);
}

uint32_t agx_fb_make_clear_bytes(const void *self, uint32_t *outBytes) {
    *outBytes = *(const uint32_t *)((const char *)self + 0x68);
    return 4;
}

bool agx_uber_blit_is_precompiled(const void *self) {
    return *(const uint32_t *)((const char *)self + 0x2c) < 8U;
}

bool agx_bvh_builder_is_precompiled(const void *self) {
    return (*(const uint8_t *)((const char *)self + 0x2f) & 0x40U) == 0;
}

uint64_t agx_multi_clique_calc_buf_size(void) {
    return 0x011e1200ULL;
}

struct BeginRenderPassRes {
    void *ptr;
    bool ok;
};

BeginRenderPassRes agx_geom_begin_render_pass(void *self, bool flag) {
    (void)self; (void)flag;
    return { nullptr, true };
}

uint32_t agx_geom_key_icb_68(const void *self) {
    return *(const uint32_t *)((const char *)self + 0x68) & 1U;
}

uint32_t agx_geom_key_icb_60(const void *self) {
    return *(const uint32_t *)((const char *)self + 0x60) & 1U;
}

void agx_ads_begin_command(void *self, uint32_t kind) {
    *(uint32_t *)((char *)self + 0x234) = kind;
}

void *agx_geom_create_render_pipeline(void *self, void *rp) {
    (void)self;
    return rp;
}

void *agx_geom_get_obj_args_classic(GeomCtxClassic *self) { return self->objPriv; }
void *agx_geom_get_obj_drv_args_classic(GeomCtxClassic *self) { return self->objExt; }
void *agx_geom_get_obj_args_next(const void *self) { return *(void *const *)((const char *)self + 0x410); }
void *agx_geom_get_obj_drv_args_next(GeomCtxNext *self) { return self->objExt; }
void *agx_geom_get_mesh_args_next(const void *self) { return *(void *const *)((const char *)self + 0x818); }
void *agx_geom_get_mesh_drv_args_next(GeomCtxNext *self) { return self->meshExt; }

uint32_t agx_ret_0(void) { return 0; }
uint32_t agx_ret_1(void) { return 1; }
uint32_t agx_ret_2(void) { return 2; }
uint32_t agx_ret_3(void) { return 3; }
uint32_t agx_ret_48(void) { return 0x30; }

bool agx_compute_key_icb(const void *self) {
    return *(const bool *)((const char *)self + 0x60);
}

bool agx_fragment_key_icb(const void *self) {
    return *(const bool *)((const char *)self + 0xe8);
}
}
