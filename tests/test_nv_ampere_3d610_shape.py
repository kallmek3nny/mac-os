"""Structural shape gate for NVAmpere3d610.hpp: enforces zero direct write32,
strict 6-step 0xC797 bring-up order, reverse teardown order, and routing of
3D submissions through the shared audited preflight + executor."""
from pathlib import Path
import re
import unittest

import test_no_unguarded_writes as stock
from test_nv_gsp_booter_sec2_runner_shape import compact

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "phase0-kext" / "NVAmpere3d610.hpp"


def audit(text):
    source = stock.strip_code(text)
    errors = []
    if re.search(r"(?:\.|->)\s*write32\s*\(", source):
        errors.append("NVAmpere3d610.hpp must never call write32 directly")

    bodies = {}
    for name in ("nvGspBringupGa107GraphicsChannel610",
                 "nvGspTeardownGa107GraphicsChannel610",
                 "nvAmpere3dSubmitClearAndWait610",
                 "nvAmpere3dSubmitDrawAndWait610"):
        span = stock.find_definition(source, name)
        if span is None:
            errors.append("missing " + name)
        else:
            bodies[name] = compact(source[span[0]:span[1] + 1])
    if errors:
        return errors

    bu = bodies["nvGspBringupGa107GraphicsChannel610"]
    anchors = (
        "if(!io->allowWrites){",
        "NV_GSP_RM_CLASS_KEPLER_CHANNEL_GROUP_A",
        "NV_GSP_RM_CLASS_AMPERE_CHANNEL_GPFIFO_A",
        "NV_GSP_RM_CLASS_AMPERE_B",
        "NV_GSP_RM_CTRL_CMD_GPFIFO_BIND",
        "NV_GSP_RM_CTRL_CMD_GPFIFO_SCHEDULE",
        "NV_GSP_RM_CTRL_CMD_GET_WORK_SUBMIT_TOKEN",
        "nvAmpereEvaluateChannel(",
    )
    pos = [bu.find(a) for a in anchors]
    if any(p < 0 for p in pos) or pos != sorted(pos):
        errors.append("3D bring-up must follow strict 6-step OpenRM order + readiness evaluation")

    td = bodies["nvGspTeardownGa107GraphicsChannel610"]
    td_anchors = (
        "{channel->h3dObj,&channel->obj3dAllocated}",
        "{channel->hChannel,&channel->channelAllocated}",
        "{channel->h3dTsg,&channel->tsgAllocated}",
    )
    td_pos = [td.find(a) for a in td_anchors]
    if any(p < 0 for p in td_pos) or td_pos != sorted(td_pos) or "if(session->faulted)break;" not in td:
        errors.append("3D teardown must free h3dObj -> hChannel -> h3dTsg and stop on faulted session")

    for sub in ("nvAmpere3dSubmitClearAndWait610", "nvAmpere3dSubmitDrawAndWait610"):
        if ("nvAmpereComputeValidateSubmitPreflight610(" not in bodies[sub] or
                "nvAmpereComputeExecuteFencedPush610(" not in bodies[sub]):
            errors.append(sub + " must route through audited preflight and executor")
    return errors


class Ampere3d610ShapeTests(unittest.TestCase):
    def setUp(self):
        self.text = HEADER.read_text(encoding="utf-8")

    def test_live_header_passes_all_shape_invariants(self):
        self.assertEqual(audit(self.text), [])

    def test_reordered_teardown_is_caught(self):
        mut = self.text.replace(
            "{channel->h3dObj, &channel->obj3dAllocated},\n        {channel->hChannel, &channel->channelAllocated},",
            "{channel->hChannel, &channel->channelAllocated},\n        {channel->h3dObj, &channel->obj3dAllocated},",
            1,
        )
        self.assertNotEqual(mut, self.text)
        self.assertIn("3D teardown must free h3dObj -> hChannel -> h3dTsg and stop on faulted session", audit(mut))

    def test_bypassed_preflight_is_caught(self):
        mut = self.text.replace("nvAmpereComputeValidateSubmitPreflight610(", "noop(", 1)
        self.assertNotEqual(mut, self.text)
        self.assertIn("nvAmpere3dSubmitClearAndWait610 must route through audited preflight and executor", audit(mut))


if __name__ == "__main__":
    unittest.main()
