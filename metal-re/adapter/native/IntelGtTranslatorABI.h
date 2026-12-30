// SPDX-License-Identifier: MIT
// Shared kernel <-> iggt-shaderd translation mailbox ABI for real-time
// Gen11 (Ice Lake) -> Tiger Lake Gen12 (12p1) shader binary translation.
#pragma once
#ifndef IGGT_TRANSLATOR_ABI_H
#define IGGT_TRANSLATOR_ABI_H

#define IGGT_TRANSLATOR_CLIENT_TYPE   0x4947u /* 'IG' administrator-only */
#define IGGT_TRANS_SEL_MAP_MAILBOX    0u      /* 0 in, 16B out (IgGtTranslatorMapReply) */
#define IGGT_TRANS_SEL_WAIT_JOB       1u      /* 0 in, 4B out  (IgGtTranslatorWaitReply) */
#define IGGT_TRANS_SEL_COMPLETE_JOB   2u      /* 8B in (IgGtTranslatorCompleteReq), 0 out */
#define IGGT_TRANS_SEL_COMPUTE_LIMIT  3u      /* optional unsigned int input: supported compute bytes */
#define IGGT_TRANS_LEGACY_COMPUTE_BYTES 16384u

#define IGGT_TRANS_STAGE_COMPUTE      0u
#define IGGT_TRANS_STAGE_VS           1u
#define IGGT_TRANS_STAGE_PS           2u

#define IGGT_TRANS_MAX_SHADER_BYTES   655360u
#define IGGT_TRANS_MAX_CURBE_DWORDS   64u
#define IGGT_TRANS_MAILBOX_BYTES      1572864u
#define IGGT_TRANS_REPLY_FLAG_RT_READ        0x00000001u /* PS uses hdc.rc RT Read (needs inter-draw RT flush) */
#define IGGT_TRANS_REPLY_FLAG_PS_FORCE_SIMD8  0x00000002u /* PS hdc.rc write is SIMD8 ((8|M0)); dispatch 8-pixel */
#define IGGT_TRANS_REPLY_FLAG_PS_FORCE_SIMD16 0x00000004u /* PS hdc.rc write is SIMD16 ((16|M0)); dispatch 16-pixel */
#define IGGT_TRANS_REPLY_FLAG_PS_SCRATCH      0x00000008u /* PS uses BTI 0xFF A32 scratch space (enable 3DSTATE_PS scratch) */
#define IGGT_TRANS_REPLY_COMP_TEX_WRITE_SHIFT 8u         /* bits 15:8  = compute shader dc1 typed write/atomic BTI mask (0..7) */
#define IGGT_TRANS_REPLY_COMP_TEX_READ_SHIFT  16u        /* bits 23:16 = compute shader smpl/dc1 typed read BTI mask (0..7) */
#define IGGT_TRANS_REPLY_COMP_TEX_MASK_VALID  0x80000000u /* compute shader BTI masks populated from IGA_GEN11 disasm */

struct IgGtTranslatorMapReply {
    unsigned long long userAddress;
    unsigned long long bytes;
};

struct IgGtTranslatorWaitReply {
    unsigned int jobId;
};

struct IgGtTranslatorCompleteReq {
    unsigned int jobId;
    unsigned int status; /* 0 = ok, nonzero = rejected/error */
};

struct IgGtTranslateJob {
    unsigned int jobId;
    unsigned int stage;           /* IGGT_TRANS_STAGE_* */
    unsigned int gen11Bytes;      /* 16..IGGT_TRANS_MAX_SHADER_BYTES */
    /* Compute parameters (stage == COMPUTE): */
    unsigned int curbeDwords;     /* 0..IGGT_TRANS_MAX_CURBE_DWORDS */
    unsigned int threadsPerGroup;
    unsigned int groupCountY;
    unsigned int simd16;
    unsigned int localR1[8];
    unsigned int localR2[8];
    unsigned int curbe[IGGT_TRANS_MAX_CURBE_DWORDS];
    /* 3D Render parameters (stage == VS or PS): */
    unsigned int constGrfs;
    unsigned int sbeAttrs;
    unsigned int vsBufBaseVa;
    unsigned int vsBufBti;
    unsigned int psTexBti;
    unsigned int reserved[3];
    unsigned char gen11[IGGT_TRANS_MAX_SHADER_BYTES];
};

struct IgGtTranslateReply {
    unsigned int jobId;
    unsigned int status;
    unsigned int gen12Bytes;      /* 16..IGGT_TRANS_MAX_SHADER_BYTES, multiple of 16 */
    unsigned int reserved;
    unsigned char gen12[IGGT_TRANS_MAX_SHADER_BYTES];
};

struct IgGtTranslatorMailbox {
    IgGtTranslateJob job;
    IgGtTranslateReply reply;
};

static_assert(sizeof(IgGtTranslatorMapReply) == 16, "map reply");
static_assert(sizeof(IgGtTranslatorWaitReply) == 4, "wait reply");
static_assert(sizeof(IgGtTranslatorCompleteReq) == 8, "complete req");
static_assert(sizeof(IgGtTranslatorMailbox) <= IGGT_TRANS_MAILBOX_BYTES, "mailbox fits 1536 KiB");

#endif /* IGGT_TRANSLATOR_ABI_H */
