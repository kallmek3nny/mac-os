// SPDX-License-Identifier: MIT
// Host-side rehearsal for the bounded Gen12 RCS 3D-pipeline entry preamble.
// A green run proves composition and refusal atomicity. It does not submit RCS.

#include "IntelGtRcs3d.hpp"
#include <cstdio>
#include <cstring>

static int gChecks = 0;
static int gFailures = 0;

static void check(bool value, const char *label)
{
    ++gChecks;
    if (!value) {
        ++gFailures;
        std::printf("FAIL %s\n", label);
    }
}

static void checkU32(const char *label, IGU32 got, IGU32 want)
{
    ++gChecks;
    if (got != want) {
        ++gFailures;
        std::printf("FAIL %s got 0x%08X want 0x%08X\n", label, got, want);
    }
}

static void testVerdicts(void)
{
    checkU32("not attempted is zero", IG_GTR3D_PREAMBLE_NOT_ATTEMPTED, 0u);
    checkU32("ok is one", IG_GTR3D_PREAMBLE_OK, 1u);
    checkU32("null span is two", IG_GTR3D_PREAMBLE_NULL_SPAN, 2u);
    checkU32("short span is three", IG_GTR3D_PREAMBLE_SPAN_TOO_SHORT, 3u);
    checkU32("limit is four", IG_GTR3D_PREAMBLE_LIMIT, 4u);
    IGU32 named = 0u;
    for (IGU32 verdict = 0u; verdict < IG_GTR3D_PREAMBLE_LIMIT; ++verdict) {
        const char *name = igGtRcs3dPreambleVerdictName(verdict);
        check(name != 0 && name[0] != '\0', "every verdict below limit has a name");
        if (name != 0 && std::strcmp(name, "unknown RCS 3D preamble verdict") == 0) ++named;
    }
    checkU32("no known verdict uses unknown name", named, 0u);
    check(std::strcmp(igGtRcs3dPreambleVerdictName(IG_GTR3D_PREAMBLE_LIMIT),
                      "unknown RCS 3D preamble verdict") == 0,
          "limit is the sentinel");
    check(igGtRcs3dPreambleSucceeded(IG_GTR3D_PREAMBLE_OK), "OK succeeds");
    check(!igGtRcs3dPreambleSucceeded(IG_GTR3D_PREAMBLE_NULL_SPAN), "null fails");
    check(!igGtRcs3dPreambleSucceeded(IG_GTR3D_PREAMBLE_LIMIT), "limit fails");
}

static void testSourceWords(void)
{
    checkU32("preamble length", igGtRcs3dPreambleWords(), 8u);
    checkU32("pipeline select render word",
             IG_GTR3D_PIPELINE_SELECT_I915_0x69040000 |
                 IG_GTR3D_TGL_PIPELINE_SELECT_FIELDS,
             0x69041310u);
    checkU32("PIPE_CONTROL header", IG_GTR3D_PIPE_CONTROL_HEADER_I915_0x7A000004,
             0x7A000004u);
    checkU32("PIPE_CONTROL HDC pipeline flush",
             IG_GTR3D_PIPE_CONTROL_HDC_FLUSH_I915_0x00000200, 0x00000200u);
    checkU32("PIPE_CONTROL CS stall", IG_GTR3D_PIPE_CONTROL_CS_STALL_I915_0x00100000,
             0x00100000u);
    checkU32("VF_STATISTICS opcode", IG_GTR3D_VF_STATISTICS_I915_0x680B0000,
             0x680B0000u);
}

static void testComposition(void)
{
    IGU32 words[IG_GTR3D_PREAMBLE_DWORDS + 1u];
    for (IGU32 &word : words) word = 0xA5A5A5A5u;
    IGU32 written = 0xFFFFFFFFu;
    const IGU32 verdict = igGtRcs3dWritePreamble(words,
        IG_GTR3D_PREAMBLE_DWORDS + 1u, &written);
    checkU32("preamble succeeds", verdict, IG_GTR3D_PREAMBLE_OK);
    checkU32("preamble writes eight words", written, 8u);
    checkU32("PIPE_CONTROL opens with HDC flush", words[0], 0x7A000204u);
    checkU32("CS stall is second PIPE_CONTROL dword", words[1], 0x00100000u);
    checkU32("PIPE_CONTROL address low is zero", words[2], 0u);
    checkU32("PIPE_CONTROL address high is zero", words[3], 0u);
    checkU32("PIPE_CONTROL immediate low is zero", words[4], 0u);
    checkU32("PIPE_CONTROL immediate high is zero", words[5], 0u);
    checkU32("masked 3D select follows the flush", words[6], 0x69041310u);
    checkU32("VF statistics end the preamble disabled", words[7], 0x680B0000u);
    checkU32("word after preamble is untouched", words[8], 0xA5A5A5A5u);
}

static void testRefusalsAreAtomic(void)
{
    IGU32 words[IG_GTR3D_PREAMBLE_DWORDS];
    for (IGU32 &word : words) word = 0x5A5A5A5Au;
    IGU32 written = 0xFFFFFFFFu;
    checkU32("null span refusal", igGtRcs3dWritePreamble(0, 8u, &written),
             IG_GTR3D_PREAMBLE_NULL_SPAN);
    checkU32("null span writes zero", written, 0u);
    written = 0xFFFFFFFFu;
    checkU32("short span refusal", igGtRcs3dWritePreamble(words, 7u, &written),
             IG_GTR3D_PREAMBLE_SPAN_TOO_SHORT);
    checkU32("short span writes zero", written, 0u);
    for (IGU32 word : words) checkU32("refusal leaves span poisoned", word, 0x5A5A5A5Au);
    checkU32("exact span with no out count succeeds", igGtRcs3dWritePreamble(words, 8u, 0),
             IG_GTR3D_PREAMBLE_OK);
}

int main(void)
{
    std::printf("IntelGtRcs3d.hpp -- bounded Gen12 RCS 3D entry preamble\n");
    testVerdicts();
    testSourceWords();
    testComposition();
    testRefusalsAreAtomic();
    std::printf("\n%d checks, %d failures\n", gChecks, gFailures);
    return gFailures ? 1 : 0;
}
