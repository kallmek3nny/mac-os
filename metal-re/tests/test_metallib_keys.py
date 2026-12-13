"""Small regression controls for the 26B131 AIRNT reader. No Apple binaries required."""

from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from metallib_keys import compute_script, function_key, hash_paths, rebuild_compute_tables


class ComputeKeyTests(unittest.TestCase):
    def setUp(self):
        # A prefix and its leaf from G17P bitonicSortPairs16, plus a second
        # child to distinguish child ranges from one-to-one row pairing.
        self.data = bytearray(8 + 128 + 8 + 256)
        struct.pack_into('<I', self.data, 0, 1)
        self.data[8:40] = bytes.fromhex('028f531c51bc89a690bcb45e0f153a73e50256050e794989d0b358bf2d60d47f')
        self.data[72:104] = bytes.fromhex('e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855')
        struct.pack_into('<6I', self.data, 104, 0, 0x402, 0x403, 0xc0000000, 0, 2)
        struct.pack_into('<I', self.data, 136, 2)
        self.data[144] = 1
        struct.pack_into('<8I', self.data, 240, 0x408, 0, 0, 0x40000004, 16, 32, 48, 64)
        struct.pack_into('<8I', self.data, 368, 0x408, 0, 0, 0x40000004, 0x159d0, 0xb310, 0x5649d0, 0x480)

    def paths(self):
        return list(hash_paths(self.data, 0, 2, (0, len(self.data))))

    def test_zero_framework_component_contributes_to_the_key(self):
        (changed, _), (components, ranges) = self.paths()
        self.assertEqual(ranges, (0x159d0, 0xb310, 0x5649d0, 0x480))
        self.assertEqual(function_key(components),
                         (15, '46a490f00d68da7c8942a7724be88d9ed7e5c3a0de6f524f3576e7ed2d2df360'))
        self.assertEqual(function_key(changed),
                         (15, '3b8a3e459d5c432805c3fb65868d31b2dab410aaba26fe335847cbcb5860504e'))

    def test_child_range_past_end(self):
        struct.pack_into('<I', self.data, 124, 3)
        with self.assertRaisesRegex(ValueError, 'child range'):
            self.paths()

    def test_orphaned_leaf(self):
        struct.pack_into('<I', self.data, 120, 1)
        with self.assertRaisesRegex(ValueError, 'unreferenced'):
            self.paths()

    def test_writer_preserves_compute_kind_and_rebases_both_ranges(self):
        # A single complete G17P path, rebased to child zero. Neither the
        # mask nor the number of components supplies the terminal kind.
        expected = self.data[:144] + self.data[272:]
        struct.pack_into('<I', expected, 124, 1)
        struct.pack_into('<I', expected, 136, 1)
        ranges = dict(object_offset=0x1a690, object_size=0xb310,
                      reflection_offset=0x569690, reflection_size=0x480)
        rebuilt = rebuild_compute_tables([(bytes(self.data[8:40]), bytes(self.data[72:104]), ranges)], 0x4cc0)
        self.assertEqual(rebuilt, expected)

    def test_descriptor_id_survives_flatbuffer_relocation(self):
        # Repack the root pointer with extra padding before the vtable.
        script = bytes.fromhex('14000000 41495250 0c001800 08000600 07001400 0c000000 00000102 '
                               '00000000 04000000 00000000 0c000000 08000c00 04000800 08000000 '
                               '10000000 08000000 04000400 04000000 12000000') + b'bitonicSortPairs16\0\0'
        relocated = b'\x1c\0\0\0AIRP' + bytes(8) + script[8:]
        expected = '5dc75ae96695eb595f0a3090ebb20088b4b5ae9d758a06ecfad7fd1c62fde281'
        self.assertEqual(compute_script(script)['descriptor_id'], expected)
        self.assertEqual(compute_script(relocated)['descriptor_id'], expected)
        with self.assertRaises(ValueError):
            compute_script(script[:-2])
