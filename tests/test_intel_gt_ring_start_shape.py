#!/usr/bin/env python3
"""test_intel_gt_ring_start_shape.py -- submitBatch() composes at ring offset 0.

``IntelGtBringup::submitBatch()`` used to append every 144-byte packet at the
carried tail of a 4096-byte ring. The 29th submission after ``start()`` then
straddled the ring end, which no Intel engine accepts (found by audit
2026-12-03, before any hardware run; ``phase0-kext/IntelGtDispatch.hpp``).
``tests/test_intel_gt_mocs.cpp`` pins the arithmetic and the policy constant.
It cannot see the caller: the shell is IOKit code no host suite compiles, and
putting ``fRingTail`` back into the two arguments leaves every C++ suite green.

This module reads the comment-stripped body of ``submitBatch()`` and pins:

1. the composer is called with ``IG_GTD_SUBMIT_RING_START_POLICY_0`` for BOTH
   the head and the tail argument, and ``fRingTail`` is not an argument;
2. the result is checked with ``igGtdPacketContiguous()`` before anything is
   submitted;
3. the saved context image's RING_HEAD slot is rewound to the same constant
   and its RING_TAIL slot is set to the composed tail, both before the first
   ELSQ store;
4. the descriptor is still composed with force-restore, without which the
   engine would not reload the rewound pointers.

Every control mutates one thing in a copy of the source and names the property
it must break.
"""

import os
import re
import unittest

_TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
_REPO = os.path.dirname(_TESTS_DIR)
SOURCE = os.path.join(_REPO, "phase0-kext", "IntelGtBringup.cpp")


def read():
    with open(SOURCE, "r", encoding="utf-8", errors="replace") as handle:
        return handle.read().replace("\r\n", "\n")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def submit_body(source):
    code = strip_comments(source)
    start = code.find("bool IntelGtBringup::submitBatch(")
    if start < 0:
        return None
    brace = code.find("{", start)
    depth = 0
    for index in range(brace, len(code)):
        if code[index] == "{":
            depth += 1
        elif code[index] == "}":
            depth -= 1
            if depth == 0:
                return re.sub(r"\s+", "", code[brace:index + 1])
    return None


def audit(source):
    body = submit_body(source)
    if body is None:
        return ["submitBatch() not found"]
    problems = []
    call = re.search(r"igGtdWriteBcs0MocsBatchStartToRing\(([^;]*?)\);", body)
    if not call:
        return ["the ring composer is not called"]
    arguments = call.group(1).split(",")
    policy = "IG_GTD_SUBMIT_RING_START_POLICY_0"
    if len(arguments) < 4 or arguments[2] != policy or arguments[3] != policy:
        problems.append("the composer is not given the policy start for head and tail")
    if any("fRingTail" in argument for argument in arguments):
        problems.append("the carried tail is passed to the composer")
    elsq = body.find("write32(BCS+0x510,")
    doorbell = body.find("write32(BCS+0x550,1)")
    if elsq < 0 or doorbell < 0:
        problems.append("the ELSQ store or the doorbell is missing")
    contiguous = body.find("igGtdPacketContiguous(4096u,%s,nextTail)" % policy)
    if contiguous < 0 or contiguous > elsq:
        problems.append("the composed packet is not checked for contiguity before submission")
    head = body.find("r[IG_GTLRC_RING_HEAD_VALUE_SLOT_I915_0x05]=%s;" % policy)
    tail = body.find("r[IG_GTLRC_RING_TAIL_VALUE_SLOT_I915_0x07]=nextTail;")
    if head < 0 or head > elsq:
        problems.append("RING_HEAD is not rewound in the context image before the ELSQ store")
    if tail < 0 or tail > elsq:
        problems.append("RING_TAIL is not set in the context image before the ELSQ store")
    if "IG_GTX_CTXDESC_LEGACY64_I915_3,true)" not in body:
        problems.append("the descriptor is not composed with force-restore")
    if not (0 <= call.start() < elsq < doorbell):
        problems.append("compose, ELSQ store and doorbell are out of order")
    return problems


class RingStartTests(unittest.TestCase):
    def setUp(self):
        self.source = read()

    def mutate(self, old, new):
        self.assertEqual(self.source.count(old), 1,
                         "mutation anchor %r occurs %d times" % (old, self.source.count(old)))
        return audit(self.source.replace(old, new))

    def test_the_shipped_shell_composes_at_the_ring_start(self):
        self.assertEqual(audit(self.source), [])

    def test_a_missing_function_is_reported(self):
        self.assertEqual(audit(self.source.replace("IntelGtBringup::submitBatch(", "IntelGtBringup::x(")),
                         ["submitBatch() not found"])

    def test_carrying_the_tail_again_is_caught(self):
        problems = self.mutate("""        ring,4096/sizeof(UInt32),IG_GTD_SUBMIT_RING_START_POLICY_0,
        IG_GTD_SUBMIT_RING_START_POLICY_0,(UInt64)Batch,&fMocs,""",
                               "        ring,4096/sizeof(UInt32),fRingTail,fRingTail,(UInt64)Batch,&fMocs,")
        self.assertIn("the composer is not given the policy start for head and tail", problems)
        self.assertIn("the carried tail is passed to the composer", problems)

    def test_a_policy_head_with_a_carried_tail_is_caught(self):
        problems = self.mutate("""        IG_GTD_SUBMIT_RING_START_POLICY_0,(UInt64)Batch,&fMocs,""",
                               "        fRingTail,(UInt64)Batch,&fMocs,")
        self.assertIn("the composer is not given the policy start for head and tail", problems)

    def test_not_rewinding_ring_head_is_caught(self):
        problems = self.mutate(
            "    r[IG_GTLRC_RING_HEAD_VALUE_SLOT_I915_0x05]=IG_GTD_SUBMIT_RING_START_POLICY_0;\n", "")
        self.assertEqual(problems,
                         ["RING_HEAD is not rewound in the context image before the ELSQ store"])

    def test_not_setting_ring_tail_is_caught(self):
        problems = self.mutate("    r[IG_GTLRC_RING_TAIL_VALUE_SLOT_I915_0x07]=nextTail;\n", "")
        self.assertEqual(problems,
                         ["RING_TAIL is not set in the context image before the ELSQ store"])

    def test_dropping_the_contiguity_check_is_caught(self):
        problems = self.mutate(
            " ||\n        !igGtdPacketContiguous(4096u,IG_GTD_SUBMIT_RING_START_POLICY_0,nextTail)) {",
            ") {")
        self.assertEqual(problems,
                         ["the composed packet is not checked for contiguity before submission"])

    def test_dropping_force_restore_is_caught(self):
        problems = self.mutate("IG_GTX_CTXDESC_LEGACY64_I915_3,true);", "IG_GTX_CTXDESC_LEGACY64_I915_3,false);")
        self.assertEqual(problems, ["the descriptor is not composed with force-restore"])

    def test_a_rewind_that_survives_only_in_a_comment_does_not_count(self):
        problems = self.mutate(
            "    r[IG_GTLRC_RING_HEAD_VALUE_SLOT_I915_0x05]=IG_GTD_SUBMIT_RING_START_POLICY_0;\n",
            "    // r[IG_GTLRC_RING_HEAD_VALUE_SLOT_I915_0x05]=IG_GTD_SUBMIT_RING_START_POLICY_0;\n")
        self.assertEqual(problems,
                         ["RING_HEAD is not rewound in the context image before the ELSQ store"])


if __name__ == "__main__":
    unittest.main()
