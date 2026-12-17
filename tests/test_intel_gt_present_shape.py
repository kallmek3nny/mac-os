#!/usr/bin/env python3
"""test_intel_gt_present_shape.py -- structural observer over the present shell.

``phase0-kext/IntelGtPresent.cpp`` is IOKit glue: no host suite can compile it,
so no C++ check executes a line of it. ``tests/test_intel_gt_present.cpp``
proves the plan and the batches are right; nothing there proves the shell USES
them in the order that makes them safe. Deleting the cache flush, or freeing the
back buffer before the page directory stops naming it, leaves every C++ suite
and the cross-compile green.

This module pins that ordering, by reading comment-stripped source:

 1. a flush CLFLUSHes the rectangle before the GPU reads it, and only after the
    request was judged by a dry run;
 2. every submission is bracketed by validateScanoutMapping() and a failed one
    latches fFaulted;
 3. a zero-displacement scroll returns before any submission;
 4. the file performs no MMIO at all;
 5. releaseBackbuffer() clears the PD with read-back and frees storage only
    after that proof, quarantining otherwise;
 6. closeBackbuffer() refuses to touch the PD unless the engine is retired;
 7. the client buffer is cleared before it is installed;
 8. no function returns while holding fQueueLock;
 9. cleanup() releases the back buffer before the scanout and the arena;
10. the user client lets only the opening connection flush, close or map, and
    closes the buffer on clientClose() and free().

``audit()`` is shared by the live tree and by every negative control. Each
control applies ONE mutation to a copy of the source and asserts WHICH property
broke, so a gate that returned an empty list unconditionally cannot pass.
"""

import os
import re
import unittest

_TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
_REPO = os.path.dirname(_TESTS_DIR)
KEXT = os.path.join(_REPO, "phase0-kext")


def read(name):
    with open(os.path.join(KEXT, name), "r", encoding="utf-8", errors="replace") as handle:
        return handle.read().replace("\r\n", "\n")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def function_body(code, signature):
    """The brace-balanced body of the function whose header contains ``signature``."""
    start = code.find(signature)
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
                return code[brace:index + 1]
    return None


def order(body, *needles):
    """True when every needle occurs and each first occurrence follows the last."""
    position = -1
    for needle in needles:
        found = body.find(needle, position + 1)
        if found < 0:
            return False
        position = found
    return True


def audit(present_src, bringup_src, client_src):
    problems = []
    present = strip_comments(present_src)
    bringup = strip_comments(bringup_src)
    client = strip_comments(client_src)

    def body_of(code, signature, label):
        body = function_body(code, signature)
        if body is None:
            problems.append("%s: function not found" % label)
            return ""
        return body

    flush = body_of(present, "IntelGtBringup::flushBackbufferRect32(", "flush")
    scroll = body_of(present, "IntelGtBringup::scrollScanoutRect32(", "scroll")
    release = body_of(present, "IntelGtBringup::releaseBackbuffer(", "release")
    close = body_of(present, "IntelGtBringup::closeBackbuffer(", "close")
    install = body_of(present, "IntelGtBringup::installBackbuffer(", "install")
    opened = body_of(present, "IntelGtBringup::openBackbuffer32(", "open")
    copy_memory = body_of(present, "IntelGtBringup::copyBackbufferMemory(", "copy-memory")

    # 1. flush: dry run, validate, CLFLUSH, real encode, submit, validate.
    if flush and not order(flush, "dryRun", "igGtPresentFlushByteRange(",
                           "validateScanoutMapping()", "flushCpuRect(",
                           "igGtPresentEncodeFlush32(batch", "submitBatch(",
                           "validateScanoutMapping()"):
        problems.append("flush: dry-run / validate / CLFLUSH / encode / submit / "
                        "validate are not in that order")
    # 2 and 3. scroll.
    if scroll and not order(scroll, "dryRun", "IG_GTPR_OP_NOTHING_TO_DO",
                            "validateScanoutMapping()",
                            "igGtPresentEncodeScroll32(batch", "submitBatch(",
                            "validateScanoutMapping()"):
        problems.append("scroll: dry-run / nothing-to-do / validate / encode / "
                        "submit / validate are not in that order")
    for label, body in (("flush", flush), ("scroll", scroll)):
        if body and body.count("submitBatch(") != 1:
            problems.append("%s: expected exactly one submission" % label)
        if body and not re.search(r"!submitBatch\(fSequence\)\)\s*\{\s*fFaulted=true;", body):
            problems.append("%s: a failed submission does not latch fFaulted" % label)
        if body and "igGtPresentOpComposed(verdict)" not in body:
            problems.append("%s: the composed-batch verdict is not consulted" % label)

    # 4. no MMIO anywhere in the file.
    for token in ("write32(", "read32(", "fMMIO", "irqWrite32("):
        if token in present:
            problems.append("present shell performs MMIO: %s" % token)

    # 5. release ordering.
    if release:
        if not order(release, "pd[slot]=0ull;", "if (pd[slot]!=0ull) cleared=false;",
                     "if (!cleared)", "state->unsafe=true;", "return false;",
                     "state->installed=false;", "releasePresentStorage(state);",
                     "fPresentRuntime=nullptr;"):
            problems.append("release: PD clear, read-back, quarantine and free are "
                            "not in the proven order")
        if release.count("releasePresentStorage(") != 1:
            problems.append("release: storage must be freed at exactly one site")
        if not order(release, "if (state->unsafe) return false;", "if (state->installed)"):
            problems.append("release: a quarantined buffer is not refused first")
    # 6. close guard.
    if close and not order(close, "!fRetired || fFaulted || fSubmissionPending",
                           "releaseBackbuffer()"):
        problems.append("close: the PD may be cleared while the engine is not retired")
    # 7. install: occupancy check before allocation, clear before install.
    if install:
        if not order(install, "pd[plan.firstPdIndex+k]!=0ull", "IOMalloc("):
            problems.append("install: PD occupancy is not checked before allocating")
        if not order(install, "bzero(state->cpu,plan.mappedBytes);",
                     "flushCpuRange(state->cpu,plan.mappedBytes);",
                     "state->installed=true;", "pd[slot]=state->pdEntries[k];",
                     "if (pd[slot]!=state->pdEntries[k])"):
            problems.append("install: the buffer is not cleared and flushed before "
                            "its tables are installed with read-back")
        if "kIOMemoryKernelUserShared" not in install:
            problems.append("install: the client-mapped buffer is not allocated "
                            "kIOMemoryKernelUserShared")
        if not order(install, "scanoutPresentTarget(&target)", "validateScanoutMapping()",
                     "igGtPresentPlanBackbuffer("):
            problems.append("install: the scanout is not validated before planning")

    # 8. no return while holding the queue lock.
    for label, body in (("flush", flush), ("scroll", scroll), ("close", close),
                        ("open", opened), ("copy-memory", copy_memory)):
        if not body:
            continue
        if body.count("IOLockLock(fQueueLock);") != 1 or \
                body.count("IOLockUnlock(fQueueLock);") != 1:
            problems.append("%s: fQueueLock is not taken and dropped exactly once" % label)
            continue
        held = body[body.index("IOLockLock(fQueueLock);"):
                    body.index("IOLockUnlock(fQueueLock);")]
        if re.search(r"\breturn\b", held):
            problems.append("%s: returns while holding fQueueLock" % label)

    # 9. cleanup ordering in the owner.
    cleanup = body_of(bringup, "void IntelGtBringup::cleanup()", "cleanup")
    if cleanup and not order(cleanup, "releaseBackbuffer()", "releaseScanout()",
                             "releasePersistentSurface()", "restoreGGTT()",
                             "fPool->complete("):
        problems.append("cleanup: the back buffer is not released before the "
                        "scanout, the arena, the GGTT and the pool")
    if "fPresentRuntime=nullptr;" not in body_of(bringup, "bool IntelGtBringup::init(", "init"):
        problems.append("init: fPresentRuntime is not initialised")

    # 10. user client ownership.
    dispatch = body_of(client, "IntelGtBlitUserClient::dispatchMethod(", "dispatch")
    for selector in ("IGGT_BACKBUFFER_FLUSH32_SELECTOR", "IGGT_BACKBUFFER_CLOSE_SELECTOR"):
        block = function_body(dispatch, "if (selector==%s)" % selector) if dispatch else None
        if not block:
            problems.append("client: %s is not dispatched" % selector)
        elif not order(block, "if (!fOwnsBackbuffer) return kIOReturnNotPermitted;",
                       "fOwner->" if "FLUSH" in selector else "closeOwnedBackbuffer()"):
            problems.append("client: %s does not require ownership first" % selector)
    block = function_body(dispatch, "if (selector==IGGT_BACKBUFFER_OPEN_SELECTOR)") if dispatch else None
    if not block or not order(block, "if (fOwnsBackbuffer) return kIOReturnExclusiveAccess;",
                              "fOwner->openBackbuffer32(", "fOwnsBackbuffer=true;"):
        problems.append("client: OPEN does not refuse a second open or record ownership")
    for selector in ("IGGT_SCANOUT_SCROLL32_SELECTOR", "IGGT_BACKBUFFER_OPEN_SELECTOR",
                     "IGGT_BACKBUFFER_FLUSH32_SELECTOR", "IGGT_BACKBUFFER_CLOSE_SELECTOR"):
        block = function_body(dispatch, "if (selector==%s)" % selector) if dispatch else None
        if block and not order(block, "reserved0 || req->reserved1", "bzero(response"):
            problems.append("client: %s does not refuse nonzero reserved fields "
                            "before clearing the response" % selector)
    memory = body_of(client, "IntelGtBlitUserClient::clientMemoryForType(", "client-memory")
    if memory and not order(memory, "*memory=nullptr;", "ClientCallLock callLock(fCallLock);",
                            "type!=IGGT_BACKBUFFER_MEMORY_TYPE",
                            "if (!fOwnsBackbuffer) return kIOReturnNotPermitted;",
                            "fOwner->copyBackbufferMemory()"):
        problems.append("client: mapping does not check type and ownership under "
                        "the call lock before asking the owner")
    for label, signature in (("clientClose", "IntelGtBlitUserClient::clientClose()"),
                             ("free", "void IntelGtBlitUserClient::free()")):
        body = body_of(client, signature, label)
        if body and not order(body, "closeOwnedBackbuffer()", "closeSurfaces()"):
            problems.append("client: %s does not close the back buffer" % label)
    owned = body_of(client, "IntelGtBlitUserClient::closeOwnedBackbuffer()", "close-owned")
    if owned and not order(owned, "if (!fOwnsBackbuffer) return kIOReturnSuccess;",
                           "fOwnsBackbuffer=false;", "fOwner->closeBackbuffer()"):
        problems.append("client: ownership is not dropped before the owner is asked")
    return problems


class LiveTreeTests(unittest.TestCase):
    def setUp(self):
        self.present = read("IntelGtPresent.cpp")
        self.bringup = read("IntelGtBringup.cpp")
        self.client = read("IntelGtBlitUserClient.cpp")

    def test_the_shipped_shell_has_every_property(self):
        problems = audit(self.present, self.bringup, self.client)
        self.assertEqual(problems, [], "\n".join(problems))

    def test_the_stripper_removes_the_prose(self):
        # The file's header comment says "CLFLUSHed first"; a gate reading
        # prose would find the flush in a file whose call had been deleted.
        self.assertIn("CLFLUSH", self.present)
        self.assertNotIn("CLFLUSHed", strip_comments(self.present))

    def test_a_missing_function_is_reported_not_skipped(self):
        problems = audit(self.present.replace("IntelGtBringup::flushBackbufferRect32(",
                                              "IntelGtBringup::renamedFlush("),
                         self.bringup, self.client)
        self.assertIn("flush: function not found", problems)

    def mutated(self, which, old, new, count=1):
        sources = {"present": self.present, "bringup": self.bringup, "client": self.client}
        self.assertEqual(sources[which].count(old), count,
                         "mutation anchor %r occurs %d times" % (old, sources[which].count(old)))
        sources[which] = sources[which].replace(old, new)
        return audit(sources["present"], sources["bringup"], sources["client"])

    def assert_one(self, problems, fragment):
        self.assertTrue(any(fragment in p for p in problems),
                        "expected %r in %r" % (fragment, problems))

    def test_deleting_the_cache_flush_is_caught(self):
        self.assert_one(self.mutated("present",
                                     "            flushCpuRect(state->cpu,state->plan,x,y,w,h);\n", ""),
                        "flush: dry-run / validate / CLFLUSH")

    def test_flushing_after_the_submission_is_caught(self):
        source = self.present
        line = "            flushCpuRect(state->cpu,state->plan,x,y,w,h);\n"
        anchor = "                ++state->flushes;\n"
        self.assertEqual(source.count(line), 1)
        self.assertEqual(source.count(anchor), 1)
        moved = source.replace(line, "").replace(anchor, anchor + line)
        self.assert_one(audit(moved, self.bringup, self.client),
                        "flush: dry-run / validate / CLFLUSH")

    def test_dropping_the_post_submit_validation_is_caught(self):
        problems = self.mutated("present", """            } else if (!validateScanoutMapping()) {
                result=kIOReturnNotReady;
            } else {
                ++state->flushes;""", """            } else {
                ++state->flushes;""")
        self.assert_one(problems, "flush: dry-run / validate / CLFLUSH")

    def test_not_latching_a_failed_submission_is_caught(self):
        problems = self.mutated("present", """            } else if (!submitBatch(fSequence)) {
                fFaulted=true;
                result=kIOReturnIOError;
            } else if (!validateScanoutMapping()) {
                result=kIOReturnNotReady;
            } else {
                if (outOverlapped)""", """            } else if (!submitBatch(fSequence)) {
                result=kIOReturnIOError;
            } else if (!validateScanoutMapping()) {
                result=kIOReturnNotReady;
            } else {
                if (outOverlapped)""")
        self.assert_one(problems, "scroll: a failed submission does not latch fFaulted")

    def test_submitting_a_zero_displacement_scroll_is_caught(self):
        problems = self.mutated("present", "if (verdict==IG_GTPR_OP_NOTHING_TO_DO) {",
                                "if (false) {")
        self.assert_one(problems, "scroll: dry-run / nothing-to-do")

    def test_an_mmio_access_is_caught(self):
        problems = self.mutated("present", "    setProperty(\"GTPresentCloseIOReturn\"",
                                "    write32(0x70180,0);\n    setProperty(\"GTPresentCloseIOReturn\"")
        self.assert_one(problems, "present shell performs MMIO: write32(")

    def test_freeing_before_the_pd_is_cleared_is_caught(self):
        source = self.present
        free_line = "    releasePresentStorage(state);\n    fPresentRuntime=nullptr;\n"
        self.assertEqual(source.count(free_line), 1)
        anchor = "    if (state->installed) {\n        if (!fCPU) {"
        self.assertEqual(source.count(anchor), 1)
        moved = source.replace(free_line, "").replace(anchor, free_line + anchor)
        self.assert_one(audit(moved, self.bringup, self.client), "release: PD clear")

    def test_dropping_the_pd_readback_is_caught(self):
        problems = self.mutated("present", "            if (pd[slot]!=0ull) cleared=false;\n", "")
        self.assert_one(problems, "release: PD clear")

    def test_not_quarantining_an_unproven_clear_is_caught(self):
        problems = self.mutated("present", """            // A PD slot may still name these tables. Keep everything alive.
            state->unsafe=true;
""", "")
        self.assert_one(problems, "release: PD clear")

    def test_closing_while_not_retired_is_caught(self):
        problems = self.mutated("present",
                                "if (!fRetired || fFaulted || fSubmissionPending) result=kIOReturnBusy;\n        else if",
                                "if")
        self.assert_one(problems, "close: the PD may be cleared")

    def test_installing_an_uncleared_buffer_is_caught(self):
        problems = self.mutated("present", "    bzero(state->cpu,plan.mappedBytes);\n", "")
        self.assert_one(problems, "install: the buffer is not cleared")

    def test_allocating_before_the_occupancy_check_is_caught(self):
        problems = self.mutated("present", "        if (pd[plan.firstPdIndex+k]!=0ull) {",
                                "        if (false) {")
        self.assert_one(problems, "install: PD occupancy")

    def test_returning_with_the_lock_held_is_caught(self):
        problems = self.mutated("present", """    if (state) {
        state->clientOpen=false;""", """    if (!state) return kIOReturnSuccess;
    if (state) {
        state->clientOpen=false;""")
        self.assert_one(problems, "close: returns while holding fQueueLock")

    def test_releasing_the_scanout_first_is_caught(self):
        source = self.bringup
        block_start = source.index("    // The shadow back buffer's leaf tables hang from the same private PD")
        block_end = source.index("    // The borrowed scanout leaf tables hang from the same private PD")
        block = source[block_start:block_end]
        target = "    if (!restoreGGTT()) {"
        self.assertEqual(source.count(target), 1)
        moved = (source[:block_start] + source[block_end:]).replace(target, block + target)
        self.assert_one(audit(self.present, moved, self.client), "cleanup: the back buffer")

    def test_flushing_without_ownership_is_caught(self):
        problems = self.mutated("client", """        // Only the connection that opened the buffer may flush it.
        if (!fOwnsBackbuffer) return kIOReturnNotPermitted;
""", "")
        self.assert_one(problems, "IGGT_BACKBUFFER_FLUSH32_SELECTOR does not require ownership")

    def test_mapping_without_ownership_is_caught(self):
        problems = self.mutated("client", """    if (!fOwnsBackbuffer) return kIOReturnNotPermitted;
    IOMemoryDescriptor *descriptor""", "    IOMemoryDescriptor *descriptor")
        self.assert_one(problems, "client: mapping does not check type and ownership")

    def test_a_second_open_is_caught(self):
        problems = self.mutated("client",
                                "        if (fOwnsBackbuffer) return kIOReturnExclusiveAccess;\n", "")
        self.assert_one(problems, "client: OPEN does not refuse a second open")

    def test_not_closing_on_client_close_is_caught(self):
        problems = self.mutated("client", "    (void)closeOwnedBackbuffer();\n", "")
        self.assert_one(problems, "client: clientClose does not close the back buffer")

    def test_ignoring_reserved_fields_is_caught(self):
        source = self.client
        anchor = "IgGtBackbufferFlush32Response *>(args->structureOutput);\n        if (req->reserved0 || req->reserved1) return kIOReturnBadArgument;\n"
        self.assertEqual(source.count(anchor), 1)
        mutated = source.replace(anchor, anchor.split("\n")[0] + "\n")
        self.assert_one(audit(self.present, self.bringup, mutated),
                        "IGGT_BACKBUFFER_FLUSH32_SELECTOR does not refuse nonzero reserved")


if __name__ == "__main__":
    unittest.main()
