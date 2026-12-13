"""Exercise the driver directory, wrapper spans and symbol binding."""

from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from air_runtime import runtime_modules


class RuntimeTests(unittest.TestCase):
    def setUp(self):
        # Both symbols use absolute offsets to a size prefix. The bitcode
        # offset inside a wrapper is relative to its magic, after that prefix.
        directory = struct.pack('<I2sI2sI', 2, b'A', 16, b'B', 52)
        entry = struct.pack('<6I', 32, 0x0b17c0de, 0, 20, 5, 0xffffffff)
        self.data = bytearray(directory + entry + b'BC\xc0\xdeA' + bytes(7) + entry + b'BC\xc0\xdeB' + bytes(7))

    def test_directory_order_and_payload_extents(self):
        self.assertEqual(list(runtime_modules(self.data)), [('A', 20, 40, b'BC\xc0\xdeA'),
                                                           ('B', 56, 76, b'BC\xc0\xdeB')])

    def test_no_address_alias_or_padding_misclassification(self):
        for offset, value, reason in ((12, 16, 'discontinuous'), (10, 65, 'duplicate'),
                                      (32, 13, 'bounds'), (51, 1, 'padding')):
            with self.subTest(offset=offset), self.assertRaisesRegex(ValueError, reason):
                data = self.data.copy()
                data[offset] = value
                list(runtime_modules(data))

    def test_trailing_and_truncated_records(self):
        for data in (self.data[:-1], self.data + b'\x00'):
            with self.assertRaises(ValueError):
                list(runtime_modules(data))
