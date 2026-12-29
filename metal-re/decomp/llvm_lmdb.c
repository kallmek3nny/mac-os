/* Instruction-matching decompilation of 26B131-arm64e libllvm-lmdb.dylib
 * (Apple's Metal shader cache LMDB storage engine: error strings, key/dup
 * comparators, transaction & cursor lifecycle, DBI flags/callbacks,
 * MIDL/MID2L binary search & list ops, environment config & stats).
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned long size_t;
typedef uint64_t mdb_size_t;

typedef struct MDB_val {
    size_t mv_size;
    void *mv_data;
} MDB_val;

typedef int (*MDB_cmp_func)(const MDB_val *a, const MDB_val *b);

typedef struct MDB_db {
    uint32_t md_pad;
    uint16_t md_flags;    /* +0x04 */
    uint16_t md_depth;    /* +0x06 */
    uint64_t md_branch;   /* +0x08 */
    uint64_t md_leaf;     /* +0x10 */
    uint64_t md_overflow; /* +0x18 */
    uint64_t md_entries;  /* +0x20 */
    uint64_t md_root;     /* +0x28 */
} MDB_db; /* 0x30 bytes */

typedef struct MDB_dbx {
    MDB_val md_name;      /* +0x00 (16 B) */
    MDB_cmp_func md_cmp;  /* +0x10 */
    MDB_cmp_func md_dcmp; /* +0x18 */
    void *md_rel;         /* +0x20 */
    void *md_relctx;      /* +0x28 */
} MDB_dbx; /* 0x30 bytes */

typedef struct MDB_meta {
    uint8_t pad00[0x48];
    MDB_db mm_dbs[1];     /* +0x48: flags at +0x4c, depth at +0x4e, branch..entries at +0x50..+0x68 */
    uint8_t pad78[0x08];
    uint64_t mm_txnid;    /* +0x80 */
} MDB_meta;

typedef struct MDB_env {
    int me_fd;               /* +0x00 */
    int me_lfd;              /* +0x04 */
    int me_mfd;              /* +0x08 */
    uint32_t me_flags;       /* +0x0c */
    uint32_t me_psize;       /* +0x10 */
    uint32_t me_os_psize;    /* +0x14 */
    uint32_t me_maxreaders;  /* +0x18 */
    uint32_t me_close_readers;/* +0x1c */
    uint32_t me_numdbs;      /* +0x20 */
    uint32_t me_maxdbs;      /* +0x24 */
    uint64_t pad28;
    char *me_path;           /* +0x30 */
    char *me_map;            /* +0x38 */
    void *me_txns;           /* +0x40 */
    MDB_meta *me_metas[2];   /* +0x48 */
    uint8_t pad58[0x30];
    MDB_dbx *me_dbxs;        /* +0x88 */
    uint16_t *me_dbflags;    /* +0x90 */
    uint32_t *me_dbiseqs;    /* +0x98 */
    uint8_t padA0[0x20];
    void **me_dirty_list;    /* +0xc0 */
    uint8_t padC8[0x30];
    void *me_userctx;        /* +0xf8 */
} MDB_env;

typedef struct MDB_cursor MDB_cursor;

typedef struct MDB_txn {
    struct MDB_txn *mt_parent; /* +0x00 */
    struct MDB_txn *mt_child;  /* +0x08 */
    uint64_t mt_next_pgno;     /* +0x10 */
    uint64_t mt_txnid;         /* +0x18 */
    MDB_env *mt_env;           /* +0x20 */
    uint8_t pad28[0x28];
    MDB_dbx *mt_dbxs;          /* +0x50 */
    MDB_db *mt_dbs;            /* +0x58 */
    uint32_t *mt_dbiseqs;      /* +0x60 */
    MDB_cursor **mt_cursors;   /* +0x68 */
    uint8_t *mt_dbflags;       /* +0x70 */
    uint32_t mt_numdbs;        /* +0x78 */
    uint32_t mt_flags;         /* +0x7c */
} MDB_txn;

struct MDB_cursor {
    MDB_cursor *mc_next;    /* +0x00 */
    MDB_cursor *mc_backup;  /* +0x08 */
    void *mc_xcursor;       /* +0x10 */
    MDB_txn *mc_txn;        /* +0x18 */
    uint32_t mc_dbi;        /* +0x20 */
    uint8_t pad24[0x20];
    uint32_t mc_flags;      /* +0x44 */
};

typedef struct MDB_stat {
    uint32_t ms_psize;
    uint32_t ms_depth;
    uint64_t ms_branch_pages;
    uint64_t ms_leaf_pages;
    uint64_t ms_overflow_pages;
    uint64_t ms_entries;
} MDB_stat;

typedef struct MDB_ID2 {
    uint64_t mid;
    void *mptr;
} MDB_ID2;

extern char *strerror(int errnum);
extern void free(void *p);
extern void *malloc_type_malloc(size_t sz, uint64_t type_id);
extern void *malloc_type_realloc(void *p, size_t sz, uint64_t type_id);
extern int mdb_cmp_int(const MDB_val *a, const MDB_val *b);
extern int mdb_cmp_long(const MDB_val *a, const MDB_val *b);
extern int mdb_txn_renew0(MDB_txn *txn);
extern void mdb_txn_end(MDB_txn *txn, uint32_t mode);
extern void mdb_env_close0(MDB_env *env, int excl);
extern int mdb_env_copyfd2(MDB_env *env, int fd, uint32_t flags);
extern int mdb_env_copy2(MDB_env *env, const char *path, uint32_t flags);

__attribute__((visibility("hidden"))) extern const char *const mdb_errstr[20];

const char *mdb_strerror(int err) {
    if (!err)
        return "Successful return: 0";
    if ((uint32_t)(err + 30799) < 20U)
        return mdb_errstr[(uint32_t)(err + 30799)];
    return strerror(err);
}

int mdb_cmp(MDB_txn *txn, uint32_t dbi, const MDB_val *a, const MDB_val *b) {
    return txn->mt_dbxs[dbi].md_cmp(a, b);
}

int mdb_dcmp(MDB_txn *txn, uint32_t dbi, const MDB_val *a, const MDB_val *b) {
    MDB_cmp_func f = txn->mt_dbxs[dbi].md_dcmp;
    if (f == mdb_cmp_int && a->mv_size == 8)
        f = mdb_cmp_long;
    return f(a, b);
}

int mdb_txn_renew(MDB_txn *txn) {
    if (!txn || (txn->mt_flags & 0x20001U) != 0x20001U)
        return 0x16;
    return mdb_txn_renew0(txn);
}

MDB_env *mdb_txn_env(MDB_txn *txn) {
    return txn ? txn->mt_env : (MDB_env *)0;
}

uint64_t mdb_txn_id(MDB_txn *txn) {
    return txn ? txn->mt_txnid : 0;
}

void mdb_txn_reset(MDB_txn *txn) {
    if (!txn || !(txn->mt_flags & 0x20000U))
        return;
    mdb_txn_end(txn, 3);
}

void mdb_txn_abort(MDB_txn *txn) {
    if (!txn)
        return;
    if (txn->mt_child)
        mdb_txn_abort(txn->mt_child);
    mdb_txn_end(txn, 0x00200022U);
}

void mdb_cursor_close(MDB_cursor *mc) {
    if (!mc || mc->mc_backup)
        return;
    if ((mc->mc_flags & 0x40U) && mc->mc_txn->mt_cursors) {
        MDB_cursor **prev = &mc->mc_txn->mt_cursors[mc->mc_dbi];
        while (*prev && *prev != mc)
            prev = &(*prev)->mc_next;
        if (*prev == mc)
            *prev = mc->mc_next;
    }
    free(mc);
}

MDB_txn *mdb_cursor_txn(MDB_cursor *mc) {
    return mc ? mc->mc_txn : (MDB_txn *)0;
}

uint32_t mdb_cursor_dbi(MDB_cursor *mc) {
    return mc->mc_dbi;
}

void mdb_dbi_close(MDB_env *env, uint32_t dbi) {
    if (dbi < 2U || dbi >= env->me_maxdbs)
        return;
    char *ptr = (char *)env->me_dbxs[dbi].md_name.mv_data;
    if (!ptr)
        return;
    env->me_dbxs[dbi].md_name.mv_size = 0;
    env->me_dbxs[dbi].md_name.mv_data = (void *)0;
    env->me_dbflags[dbi] = 0;
    env->me_dbiseqs[dbi]++;
    free(ptr);
}

int mdb_dbi_flags(MDB_txn *txn, uint32_t dbi, uint32_t *flags) {
    if (!txn || dbi >= txn->mt_numdbs || !(txn->mt_dbflags[dbi] & 0x10U))
        return 0x16;
    *flags = txn->mt_dbs[dbi].md_flags & 0x7fffU;
    return 0;
}

int mdb_set_compare(MDB_txn *txn, uint32_t dbi, MDB_cmp_func cmp) {
    if (!txn || dbi >= txn->mt_numdbs || !(txn->mt_dbflags[dbi] & 0x10U))
        return 0x16;
    txn->mt_dbxs[dbi].md_cmp = cmp;
    return 0;
}

int mdb_set_dupsort(MDB_txn *txn, uint32_t dbi, MDB_cmp_func cmp) {
    if (!txn || dbi >= txn->mt_numdbs || !(txn->mt_dbflags[dbi] & 0x10U))
        return 0x16;
    txn->mt_dbxs[dbi].md_dcmp = cmp;
    return 0;
}

int mdb_set_relfunc(MDB_txn *txn, uint32_t dbi, void *rel) {
    if (!txn || dbi >= txn->mt_numdbs || !(txn->mt_dbflags[dbi] & 0x10U))
        return 0x16;
    txn->mt_dbxs[dbi].md_rel = rel;
    return 0;
}

int mdb_set_relctx(MDB_txn *txn, uint32_t dbi, void *ctx) {
    if (!txn || dbi >= txn->mt_numdbs || !(txn->mt_dbflags[dbi] & 0x10U))
        return 0x16;
    txn->mt_dbxs[dbi].md_relctx = ctx;
    return 0;
}

uint32_t mdb_midl_search(const uint64_t *ids, uint64_t id) {
    uint32_t n = (uint32_t)ids[0];
    if (!n)
        return 1;
    uint32_t base = 0;
    uint32_t cursor = 1;
    uint64_t val = 0;
    while (n > 0) {
        uint32_t pivot = n >> 1;
        cursor = base + pivot + 1U;
        val = ids[cursor];
        if (val < id) {
            n = pivot;
        } else if (val > id) {
            base = cursor;
            n = n - pivot - 1U;
        } else {
            return cursor;
        }
    }
    if (val > id)
        cursor++;
    return cursor;
}

uint64_t *mdb_midl_alloc(int num) {
    uint64_t *ids = (uint64_t *)malloc_type_malloc(((size_t)(long)num + 2) * sizeof(uint64_t), 0x0100004000313f17ULL);
    if (ids) {
        *ids++ = (uint64_t)(long)num;
        *ids = 0;
    }
    return ids;
}

void mdb_midl_free(uint64_t *ids) {
    if (ids)
        free(ids - 1);
}

void mdb_midl_shrink(uint64_t **idp) {
    uint64_t *ids = *idp;
    if (*(--ids) > 0x1ffffULL) {
        ids = (uint64_t *)malloc_type_realloc(ids, 0x100008ULL, 0x0100004000313f17ULL);
        if (ids) {
            *ids++ = 0x1ffffULL;
            *idp = ids;
        }
    }
}

uint32_t mdb_mid2l_search(const MDB_ID2 *ids, uint64_t id) {
    uint32_t n = (uint32_t)ids[0].mid;
    if (!n)
        return 1;
    uint32_t base = 0;
    uint32_t cursor = 1;
    uint64_t val = 0;
    while (n > 0) {
        uint32_t pivot = n >> 1;
        cursor = base + pivot + 1U;
        val = ids[cursor].mid;
        if (id < val) {
            n = pivot;
        } else if (id > val) {
            base = cursor;
            n = n - pivot - 1U;
        } else {
            return cursor;
        }
    }
    if (id > val)
        cursor++;
    return cursor;
}

int mdb_mid2l_append(MDB_ID2 *ids, const MDB_ID2 *id) {
    if (ids[0].mid >= 0x1ffffULL)
        return -2;
    ids[0].mid++;
    ids[ids[0].mid] = *id;
    return 0;
}

const char *mdb_version(int *major, int *minor, int *patch) {
    if (major) *major = 0;
    if (minor) *minor = 9;
    if (patch) *patch = 29;
    return "LMDB 0.9.29: (March 16, 2021)";
}

int mdb_env_set_maxdbs(MDB_env *env, uint32_t dbs) {
    if (env->me_map)
        return 0x16;
    env->me_maxdbs = dbs + 2U;
    return 0;
}

int mdb_env_set_maxreaders(MDB_env *env, uint32_t readers) {
    if (!readers || env->me_map)
        return 0x16;
    env->me_maxreaders = readers;
    return 0;
}

int mdb_env_get_maxreaders(MDB_env *env, uint32_t *readers) {
    if (!env || !readers)
        return 0x16;
    *readers = env->me_maxreaders;
    return 0;
}

void mdb_env_close(MDB_env *env) {
    if (!env)
        return;
    void **node;
    while ((node = env->me_dirty_list) != (void **)0) {
        env->me_dirty_list = (void **)*node;
        free(node);
    }
    mdb_env_close0(env, 0);
    free(env);
}

int mdb_env_copyfd(MDB_env *env, int fd) {
    return mdb_env_copyfd2(env, fd, 0);
}

int mdb_env_copy(MDB_env *env, const char *path) {
    return mdb_env_copy2(env, path, 0);
}

int mdb_env_set_flags(MDB_env *env, uint32_t flag, int onoff) {
    if (flag & 0xfeebffffU)
        return 0x16;
    if (onoff)
        env->me_flags |= flag;
    else
        env->me_flags &= ~flag;
    return 0;
}

int mdb_env_get_flags(MDB_env *env, uint32_t *flags) {
    if (!env || !flags)
        return 0x16;
    *flags = env->me_flags & 0x01ff4001U;
    return 0;
}

int mdb_env_set_userctx(MDB_env *env, void *ctx) {
    if (!env)
        return 0x16;
    env->me_userctx = ctx;
    return 0;
}

void *mdb_env_get_userctx(MDB_env *env) {
    return env ? env->me_userctx : (void *)0;
}

int mdb_env_set_assert(MDB_env *env, void *func) {
    (void)func;
    return env ? 0 : 0x16;
}

int mdb_env_get_path(MDB_env *env, const char **path) {
    if (!env || !path)
        return 0x16;
    *path = env->me_path;
    return 0;
}

int mdb_env_get_fd(MDB_env *env, int *fd) {
    if (!env || !fd)
        return 0x16;
    *fd = env->me_fd;
    return 0;
}

int mdb_env_stat(MDB_env *env, MDB_stat *stat) {
    if (!env || !stat)
        return 0x16;
    MDB_meta *meta = env->me_metas[env->me_metas[0]->mm_txnid < env->me_metas[1]->mm_txnid];
    stat->ms_psize = env->me_psize;
    stat->ms_depth = meta->mm_dbs[0].md_depth;
    stat->ms_branch_pages = meta->mm_dbs[0].md_branch;
    stat->ms_leaf_pages = meta->mm_dbs[0].md_leaf;
    stat->ms_overflow_pages = meta->mm_dbs[0].md_overflow;
    stat->ms_entries = meta->mm_dbs[0].md_entries;
    return 0;
}

int mdb_env_get_maxkeysize(MDB_env *env) {
    (void)env;
    return 0x1ff;
}
