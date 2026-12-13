"""Independent controls for Metal's signed, PC-relative switch entries."""

from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from metal_recovery import switch


class SwitchTests(unittest.TestCase):
    def setUp(self):
        # ADRP resolves the page at the dispatch site. The displacement
        # stored in each table cell is relative to ADR, not BR or the cell.
        self.data = bytearray(256)
        self.text = (0x1000, 0x1100, 0, '__TEXT,__text')
        struct.pack_into('<8I', self.data, 0x20, 0xf100061f, 0x9a9f9210,
                         0x90000011, 0x91020231, 0xb8b07a30, 0x10000011, 0x8b100230, 0xd61f0200)
        struct.pack_into('<2i', self.data, 0x80, -0x30, 0xc)

    def decode(self):
        return switch(self.data, self.text, 0x1080, 0x103c, 2)

    def test_signed_targets(self):
        self.assertEqual(self.decode()['targets'], [0x1004, 0x1040])

    def test_large_table_bound_comes_from_mov(self):
        count = 8749
        struct.pack_into('<II', self.data, 0x1c, 0xd2844591, 0xeb11021f)
        self.data.extend(bytes(count * 4))
        text = (0x1000, 0x1000 + len(self.data), 0, 'text')
        self.assertEqual(len(switch(self.data, text, 0x1080, 0x103c, count)['targets']), count)
        with self.assertRaisesRegex(ValueError, 'unrecognized switch'):
            switch(self.data, text, 0x1080, 0x103c, count - 1)

    def test_table_reference_must_match(self):
        self.data[0x2d] ^= 0x10
        with self.assertRaisesRegex(ValueError, 'references'):
            self.decode()

    def test_target_inside_table(self):
        struct.pack_into('<i', self.data, 0x80, 0x50)
        with self.assertRaisesRegex(ValueError, 'destination'):
            self.decode()
