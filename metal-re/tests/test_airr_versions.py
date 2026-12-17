"""Unit controls and live cross-release verification for Tahoe vs Golden Gate AIRR reflection."""

import json
import os
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import airr_versions as av


class DiffTests(unittest.TestCase):
    def test_diff_detects_added_nodes_enums_and_trailing_slots(self):
        tahoe = dict(
            enums=dict(patch=['A', 'B'], space=['Private', '', 'IntersectionResult']),
            nodes={
                '0x0': ['NONE', ''],
                '0x2': ['KernelFunction', 'name:s arguments:ids'],
            },
        )
        golden = dict(
            enums=dict(patch=['A', 'B'], progress=['Auto', 'Weak'], space=['Private', 'Generic', 'IntersectionResult']),
            nodes={
                '0x0': ['NONE', ''],
                '0x2': ['KernelFunction', 'name:s arguments:ids persistent:id'],
                '0x1007': ['PersistentFnAttr', 'persistence:b'],
            },
        )
        diff = av.diff_schemas(tahoe, golden)
        self.assertEqual((diff['tahoe_tags'], diff['golden_tags']), (2, 3))
        self.assertEqual((diff['tahoe_slots'], diff['golden_slots']), (2, 4))
        self.assertEqual(diff['enums']['added'], {'progress': ['Auto', 'Weak']})
        self.assertEqual(diff['enums']['removed'], {})
        self.assertEqual(diff['enums']['changed']['space']['tahoe'][1], '')
        self.assertEqual(diff['enums']['changed']['space']['golden'][1], 'Generic')
        self.assertEqual(list(diff['nodes']['added']), ['0x1007'])
        self.assertEqual(diff['nodes']['removed'], {})
        kdiff = diff['nodes']['changed']['0x2']
        self.assertTrue(kdiff['prefix_identical'])
        self.assertEqual(kdiff['appended'], ['persistent:id'])

    def test_diff_flags_non_trailing_layout_mutation(self):
        tahoe = dict(enums={}, nodes={'0x2': ['KernelFunction', 'name:s arguments:ids']})
        golden = dict(enums={}, nodes={'0x2': ['KernelFunction', 'arguments:ids name:s']})
        diff = av.diff_schemas(tahoe, golden)
        self.assertFalse(diff['nodes']['changed']['0x2']['prefix_identical'])
        self.assertIsNone(diff['nodes']['changed']['0x2']['appended'])


@unittest.skipUnless(
    os.environ.get('METAL_CORPUS_INPUTS') and os.environ.get('METAL_AIRR_ARCHIVE'),
    'requires macOS 26 Tahoe and 27 Golden Gate compiler splices and AIRR archive',
)
class LiveCrossReleaseTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.root = Path(os.environ['METAL_CORPUS_INPUTS'])
        cls.archive = Path(os.environ['METAL_AIRR_ARCHIVE'])
        cls.report = av.compare(cls.root, cls.archive)

    def test_tahoe_vs_golden_gate_exact_delta(self):
        diff = self.report['diff']
        self.assertEqual((diff['tahoe_tags'], diff['golden_tags']), (254, 256))
        self.assertEqual((diff['tahoe_slots'], diff['golden_slots']), (1089, 1093))
        self.assertEqual(sorted(diff['nodes']['added']), ['0x1007', '0x1008'])
        self.assertEqual(diff['nodes']['added']['0x1007'][0], 'PersistentFnAttr')
        self.assertEqual(diff['nodes']['added']['0x1008'][0], 'ForwardProgressUsageFnAttr')
        self.assertEqual(diff['nodes']['removed'], {})
        self.assertEqual(list(diff['nodes']['changed']), ['0x2'])
        self.assertTrue(diff['nodes']['changed']['0x2']['prefix_identical'])
        self.assertEqual(diff['nodes']['changed']['0x2']['appended'],
                         ['persistent:id', 'forward_progress_usage:id'])
        self.assertEqual(list(diff['enums']['added']), ['progress'])
        self.assertEqual(diff['enums']['removed'], {})
        self.assertEqual(list(diff['enums']['changed']), ['space'])
        self.assertEqual(diff['enums']['changed']['space']['tahoe'][8], '')
        self.assertEqual(diff['enums']['changed']['space']['golden'][8], 'Generic')

    def test_all_252_golden_gate_reflections_wire_compatible_with_tahoe(self):
        self.assertEqual(self.report['archive_wire_compat'],
                         dict(distinct_reflections=252, wire_compatible=252))


if __name__ == '__main__':
    unittest.main()
