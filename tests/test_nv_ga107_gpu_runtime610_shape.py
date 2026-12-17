"""Structural shape gate for NVGa107GpuRuntime610.hpp: enforces zero direct
write32, event-tracker gating on all submissions, compute context-init
prerequisite, buffer quarantine on fault, and strict reverse teardown order."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVGa107GpuRuntime610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVGa107GpuRuntime610.hpp must never call write32 directly")

    bodies = {}
    for name in ("nvGa107RuntimeCopyBuffers610", "nvGa107RuntimeDispatchCompute610",
                 "nvGa107RuntimeUnregisterBuffer610", "nvGa107RuntimeTeardown610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    for sub in ("nvGa107RuntimeCopyBuffers610", "nvGa107RuntimeDispatchCompute610"):
        if "if(!nvGspEventTracker610SubmissionAllowed(&rt->events))returnNV_RT610_ERR_EVENT_BLOCKED;" not in bodies[sub]:
            errors.append(sub + " must gate submission on nvGspEventTracker610SubmissionAllowed")

    if "!rt->computeContextInitialized" not in bodies["nvGa107RuntimeDispatchCompute610"]:
        errors.append("compute dispatch must require computeContextInitialized")

    if "if(rt->buffers[slot].quarantined)returnNV_RT610_ERR_QUARANTINED;" not in bodies["nvGa107RuntimeUnregisterBuffer610"]:
        errors.append("buffer unregister must refuse quarantined slots")

    td = bodies["nvGa107RuntimeTeardown610"]
    anchors = (
        "nvGspTeardownGa107ComputeChannel610(",
        "nvGspTeardownGa107CeChannel610(",
        "nvGspUnmapAndFreeMemory610(",
        "nvGspRmFree610(",
        "nvGspTeardownGa107RmCore610(",
    )
    pos = [td.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("runtime teardown must follow strict reverse order: Compute -> CE -> buffers -> virtual -> core")

    return errors


class Ga107GpuRuntime610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_missing_event_gate_is_caught(self):
        mut = self.text.replace(
            "if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) return NV_RT610_ERR_EVENT_BLOCKED;",
            "",
            1,
        )
        self.assertNotEqual(mut, self.text)
        # First occurrence is in bootstrap; mutate copy specifically:
        mut2 = self.text.replace(
            "if (!rt->initialized || !rt->ceChannelReady) return NV_RT610_ERR_STATE;\n    if (!nvGspEventTracker610SubmissionAllowed(&rt->events)) return NV_RT610_ERR_EVENT_BLOCKED;",
            "if (!rt->initialized || !rt->ceChannelReady) return NV_RT610_ERR_STATE;",
            1,
        )
        self.assertNotEqual(mut2, self.text)
        self.assertIn("nvGa107RuntimeCopyBuffers610 must gate submission on nvGspEventTracker610SubmissionAllowed",
                      audit(mut2))

    def test_missing_compute_init_prereq_is_caught(self):
        mut = self.text.replace("|| !rt->computeContextInitialized", "", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("compute dispatch must require computeContextInitialized", audit(mut))

    def test_missing_quarantine_guard_is_caught(self):
        mut = self.text.replace(
            "if (rt->buffers[slot].quarantined)\n        return NV_RT610_ERR_QUARANTINED;",
            "",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("buffer unregister must refuse quarantined slots", audit(mut))


if __name__ == "__main__":
    unittest.main()
