"""AIRR compute fields, shared vtables, and compiler output comparison."""

import os
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from airr_reflection import NODES, Reflection, validate


class FieldTests(unittest.TestCase):
    def test_sparse_tags_and_empty_payloads(self):
        def node(tag):
            return Reflection(struct.pack('<4HiII2Hi', 8, 12, 4, 8, 8, tag, 8, 4, 4, 4)).node(8)
        self.assertEqual(len(NODES), 256)
        self.assertEqual(node(0), {'node_type': 'NONE', 'node': None})
        self.assertEqual(node(0x84000), {'node_type': 'ClipDistanceAttr', 'node': {}})
        self.assertEqual(node(0x4200e)['node_type'], 'AmplificationCountArg')
        self.assertEqual(node(0x43002)['node']['sampling_qualifier'], 'SamplingQualifierCenter')
        self.assertEqual(node(0x80005)['node']['address_space'], 'Invalid')
        for hole in (0x4200b, 0x8202e):
            with self.assertRaisesRegex(ValueError, 'unsupported AIRR union'):
                node(hole)

    def test_unsigned_extents_and_partial_vector(self):
        blob = struct.pack('<IIQQ', 4, 2, 1 << 42, 2**64-1)
        self.assertEqual(Reflection(blob).value('extents', 0), [1 << 42, 2**64-1])
        with self.assertRaisesRegex(ValueError, 'vector extent'):
            Reflection(blob[:-1]).value('extents', 0)
        self.assertIsNone(Reflection(struct.pack('<II', 4, 0)).value('ids', 0))

    def test_enum_signed_sentinel_and_optional_boolean(self):
        view = Reflection(b'\xff\x00\x0a')
        self.assertEqual(view.value('space', 0), 'Invalid')
        self.assertEqual(view.value('space', 1), 'Private')
        self.assertEqual(view.value('predicate', 1), {'value': False})
        self.assertIsNone(view.value('predicate', None))
        with self.assertRaisesRegex(ValueError, 'unknown space'):
            view.value('space', 2)

    def test_forward_vtable_and_explicit_zero(self):
        # Two tables share the same vtable. Its address is between them.
        blob = struct.pack('<iI4HiI', -8, 0, 8, 8, 4, 0, 8, 42)
        view = Reflection(blob)
        self.assertEqual(view.table(0, 'index:v count:v'), dict(index={'value': 0}, count=None))
        self.assertEqual(view.table(16, 'index:v count:v'), dict(index={'value': 42}, count=None))

    def test_refuse_an_unmapped_slot_and_overrunning_scalar(self):
        blob = struct.pack('<4HiI', 8, 8, 0, 5, 8, 0) + bytes(8)
        for layout, reason in [('first:u', 'unexpected populated'), ('first:u second:u', 'outside')]:
            with self.subTest(layout=layout), self.assertRaisesRegex(ValueError, reason):
                Reflection(blob).table(8, layout)

    def test_short_string_and_invalid_id_vector(self):
        blob = struct.pack('<II', 4, 3) + b'abc'
        with self.assertRaisesRegex(ValueError, 'unterminated'):
            Reflection(blob).value('s', 0)
        with self.assertRaisesRegex(ValueError, 'vector extent'):
            Reflection(blob).value('ids', 0)


@unittest.skipUnless(os.environ.get('METAL_AIRR_ARCHIVE'), 'requires the 26B131 AIRR replay')
class ArchiveTests(unittest.TestCase):
    def test_populated_fields_match_the_two_compilers(self):
        from airr_layout import compare_reader
        self.assertEqual(compare_reader(Path(os.environ['METAL_AIRR_ARCHIVE'])),
                         dict(tags=256, slots=1093, populated_cases=1970, root_slots=15, printers=2))

    def test_every_native_reflection_matches_both_printers(self):
        self.assertEqual(validate(Path(os.environ['METAL_AIRR_ARCHIVE'])),
                         dict(records=2156, kernels=252, nodes=26587, arguments=458,
                              structure_fields=34363, static_allocations=414))
