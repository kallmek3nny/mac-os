#!/usr/bin/env python3
"""test_intel_gt_blit_base_shape.py -- which copy command each caller issues, and
that scanout blits name an ALIGNED base with coordinates.

Audit 2026-12-03, before any hardware run, found two envelope violations that no
host suite could see because both live in how the IOKit shells CALL the encoders:

* every copy was XY_FAST_COPY_BLT, whose linear pitch must be a multiple of 16
  and whose bases must be 64-byte aligned, while the staging copy accepted pitch
  4 and the scanout upload passed a pixel address as its base;
* the scanout fill passed ``gpuBase + y*stride + x*4`` as an XY_COLOR_BLT base,
  cacheline aligned only when x is a multiple of 16.

``tests/test_intel_gt_fill.cpp`` and ``tests/test_intel_gt_scanout.cpp`` pin the
encoders and the upload coordinator. This module pins the callers:

1. the boot self-test, and nothing else, uses ``gtEncodeFastCopy32`` /
   ``gtEncodeFastCopy32Irq``;
2. ``fillScanoutRect32()`` blits to ``state->plan.gpuBase`` with ``x,y`` and
   never to the rebased ``fill.gpuAddress``;
3. the upload coordinator blits to ``target->plan.gpuBase`` with the band's
   real coordinates and never to ``band.gpuAddress``.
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


def code(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return re.sub(r"\s+", "", text)


def kext_sources():
    return {name: read(name) for name in sorted(os.listdir(KEXT))
            if name.endswith((".cpp", ".hpp"))}


def audit(sources):
    problems = []
    fast_users = sorted(name for name, text in sources.items()
                        if name != "IntelGtBlitter.hpp" and "gtEncodeFastCopy32" in code(text))
    if fast_users != ["IntelGtBringup.cpp"]:
        problems.append("fast copy is used outside the boot self-test: %s" % fast_users)
    bringup = code(sources.get("IntelGtBringup.cpp", ""))
    if bringup.count("gtEncodeFastCopy32Irq(b,16,source,dest,32,32,Fence,fSequence)") != 1 or \
            bringup.count("gtEncodeFastCopy32(b,16,source,dest,32,32,Fence,fSequence)") != 1:
        problems.append("the boot self-test is not the 32x32 fast copy")
    if "constGTBlitSurface32source={Source,4096,128},dest={Dest,4096,128};" not in bringup:
        problems.append("the boot self-test surfaces are not page-aligned pitch-128 pool pages")
    scanout = code(sources.get("IntelGtScanout.cpp", ""))
    if "constGTBlitSurface32dest={state->plan.gpuBase,state->plan.mappedBytes,fill.pitch};" not in scanout:
        problems.append("the scanout fill does not blit to the aligned window base")
    if "FenceGpuAddress,fSequence,x,y)" not in scanout:
        problems.append("the scanout fill does not pass the rectangle's coordinates")
    if "fill.gpuAddress" in scanout:
        problems.append("the scanout fill still uses the rebased pixel address")
    upload = code(sources.get("IntelGtScanoutUpload.hpp", ""))
    if "constGTBlitSurface32dest={target->plan.gpuBase,target->plan.mappedBytes,band.pitch};" not in upload:
        problems.append("the upload does not blit to the aligned window base")
    if "storage->fenceAddress,sequence,input->x,input->y+out->rowsCompleted)" not in upload:
        problems.append("the upload does not pass the band's coordinates")
    if "band.gpuAddress" in upload:
        problems.append("the upload still uses the rebased pixel address")
    return problems


class BlitBaseTests(unittest.TestCase):
    def setUp(self):
        self.sources = kext_sources()

    def mutated(self, name, old, new):
        self.assertEqual(self.sources[name].count(old), 1,
                         "mutation anchor %r occurs %d times in %s"
                         % (old, self.sources[name].count(old), name))
        changed = dict(self.sources)
        changed[name] = changed[name].replace(old, new)
        return audit(changed)

    def test_the_shipped_callers_are_inside_the_envelopes(self):
        self.assertEqual(audit(self.sources), [])

    def test_comment_stripping_is_real(self):
        self.assertNotIn("rebased", code("// rebased pixel address\nint x;"))

    def test_a_second_fast_copy_caller_is_caught(self):
        problems = self.mutated("IntelGtPersistentSurfaces.cpp",
                                "if (!gtEncodeCopy32(reinterpret_cast<UInt32 *>(fCPU+BatchPoolOffset),16,",
                                "if (!gtEncodeFastCopy32(reinterpret_cast<UInt32 *>(fCPU+BatchPoolOffset),16,")
        self.assertEqual(len(problems), 1)
        self.assertIn("IntelGtPersistentSurfaces.cpp", problems[0])

    def test_a_boot_self_test_on_the_legacy_copy_is_caught(self):
        problems = self.mutated("IntelGtBringup.cpp",
                                "        : gtEncodeFastCopy32(b,16,source,dest,32,32,Fence,fSequence);",
                                "        : gtEncodeCopy32(b,16,source,dest,32,32,Fence,fSequence);")
        self.assertEqual(problems, ["the boot self-test is not the 32x32 fast copy"])

    def test_a_rebased_scanout_fill_is_caught(self):
        problems = self.mutated(
            "IntelGtScanout.cpp",
            "const GTBlitSurface32 dest={state->plan.gpuBase,state->plan.mappedBytes,fill.pitch};",
            "const GTBlitSurface32 dest={fill.gpuAddress,fill.bytes,fill.pitch};")
        self.assertIn("the scanout fill does not blit to the aligned window base", problems)
        self.assertIn("the scanout fill still uses the rebased pixel address", problems)

    def test_a_scanout_fill_without_coordinates_is_caught(self):
        problems = self.mutated("IntelGtScanout.cpp", "FenceGpuAddress,fSequence,x,y)) {",
                                "FenceGpuAddress,fSequence)) {")
        self.assertEqual(problems, ["the scanout fill does not pass the rectangle's coordinates"])

    def test_a_rebased_upload_is_caught(self):
        problems = self.mutated(
            "IntelGtScanoutUpload.hpp",
            "const GTBlitSurface32 dest={target->plan.gpuBase,target->plan.mappedBytes,band.pitch};",
            "const GTBlitSurface32 dest={band.gpuAddress,band.bytes,band.pitch};")
        self.assertIn("the upload does not blit to the aligned window base", problems)
        self.assertIn("the upload still uses the rebased pixel address", problems)

    def test_an_upload_without_coordinates_is_caught(self):
        problems = self.mutated("IntelGtScanoutUpload.hpp",
                                "                            input->x,input->y+out->rowsCompleted))",
                                "                            0u,0u))")
        self.assertEqual(problems, ["the upload does not pass the band's coordinates"])


if __name__ == "__main__":
    unittest.main()
