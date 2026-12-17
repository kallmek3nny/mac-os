#!/usr/bin/env python3
"""Offline tests for the Gen12 GPGPU_WALKER packet helper.

These tests only encode and decode Python integers. They never open a GPU or
submit a command stream.
"""

from __future__ import annotations

import importlib.util
import random
import sys
import unittest
from pathlib import Path

_module_path = Path(__file__).resolve().with_name("gpgpu-walker-offline.py")
_spec = importlib.util.spec_from_file_location("gpgpu_walker_offline", _module_path)
if _spec is None or _spec.loader is None:
    raise RuntimeError("could not load offline packet helper")
walker = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(walker)


class GpgpuWalkerOfflineTests(unittest.TestCase):
    def setUp(self) -> None:
        self.reference = walker.reference_vector(0x1000)

    def test_source_vector_round_trip(self) -> None:
        result = walker.self_check()
        self.assertEqual(result["status"], "PASS")
        decoded_fields = result["decoded"].copy()
        decoded_fields.pop("predicate_enable")
        decoded_fields.pop("indirect_parameter_enable")
        self.assertEqual(walker.encode(decoded_fields), self.reference)

    def test_maximum_fields_round_trip(self) -> None:
        fields = {
            "interface_descriptor_offset": 0x3F,
            "indirect_data_length": 0x1FFFF,
            "indirect_data_start_address": 0xFFFFFFC0,
            "thread_width_counter_maximum": 0x3F,
            "thread_height_counter_maximum": 0x3F,
            "thread_depth_counter_maximum": 0x3F,
            "simd_size": 0x3,
            "thread_group_id_starting_x": 0xFFFFFFFF,
            "thread_group_id_x_dimension": 0xFFFFFFFF,
            "thread_group_id_starting_y": 0xFFFFFFFF,
            "thread_group_id_y_dimension": 0xFFFFFFFF,
            "thread_group_id_starting_z": 0xFFFFFFFF,
            "thread_group_id_z_dimension": 0xFFFFFFFF,
            "right_execution_mask": 0xFFFFFFFF,
            "bottom_execution_mask": 0xFFFFFFFF,
        }
        packet = walker.encode(fields, predicate_enable=True,
                               indirect_parameter_enable=True)
        decoded = walker.decode(packet)
        for name, value in fields.items():
            self.assertEqual(decoded[name], value, name)
        self.assertTrue(decoded["predicate_enable"])
        self.assertTrue(decoded["indirect_parameter_enable"])

    def test_dispatch_geometry_scale_ladder(self) -> None:
        # These are packet-field capacity checks only. They do not claim that
        # each launch is legal for a specific EU kernel or safe to submit.
        dimensions = (
            (1, 1, 1), (2, 1, 1), (4, 1, 1), (16, 1, 1),
            (256, 1, 1), (4096, 1, 1), (65535, 1, 1),
            (1, 16, 16), (64, 64, 1), (256, 256, 4),
            (1 << 20, 1, 1), (0xFFFFFFFF, 1, 1),
        )
        for x, y, z in dimensions:
            fields = {
                "thread_group_id_x_dimension": x,
                "thread_group_id_y_dimension": y,
                "thread_group_id_z_dimension": z,
            }
            with self.subTest(dimensions=(x, y, z)):
                decoded = walker.decode(walker.encode(fields))
                self.assertEqual(decoded["thread_group_id_x_dimension"], x)
                self.assertEqual(decoded["thread_group_id_y_dimension"], y)
                self.assertEqual(decoded["thread_group_id_z_dimension"], z)

    def test_deterministic_round_trip_stress(self) -> None:
        rng = random.Random(0x54474C)
        names = tuple(walker.FIELD_LAYOUT)
        for case in range(2048):
            fields = {}
            for name in names:
                _, width = walker.FIELD_LAYOUT[name]
                value = rng.getrandbits(width)
                if name == "indirect_data_start_address":
                    value <<= 6
                fields[name] = value
            packet = walker.encode(
                fields,
                predicate_enable=bool(case & 1),
                indirect_parameter_enable=bool(case & 2),
            )
            decoded = walker.decode(packet)
            for name, value in fields.items():
                self.assertEqual(decoded[name], value, (case, name))
            self.assertEqual(decoded["predicate_enable"], bool(case & 1))
            self.assertEqual(decoded["indirect_parameter_enable"], bool(case & 2))

    def test_rejects_unknown_field(self) -> None:
        with self.assertRaisesRegex(ValueError, "unknown"):
            walker.encode({"not_a_walker_field": 1})

    def test_rejects_field_overflow(self) -> None:
        for name, (_, width) in walker.FIELD_LAYOUT.items():
            overflow = 1 << width
            if name == "indirect_data_start_address":
                overflow <<= 6
            with self.subTest(field=name):
                with self.assertRaisesRegex(ValueError, "does not fit"):
                    walker.encode({name: overflow})

    def test_rejects_non_integer_field(self) -> None:
        with self.assertRaisesRegex(ValueError, "does not fit"):
            walker.encode({"simd_size": True})

    def test_rejects_unaligned_indirect_address(self) -> None:
        with self.assertRaisesRegex(ValueError, "64-byte aligned"):
            walker.encode({"indirect_data_start_address": 0x1001})

    def test_rejects_wrong_packet_length(self) -> None:
        for packet in (self.reference[:-1], self.reference + [0]):
            with self.subTest(length=len(packet)):
                with self.assertRaisesRegex(ValueError, "exactly 15"):
                    walker.decode(packet)

    def test_rejects_non_u32_dword(self) -> None:
        for bad_word in (-1, 1 << 32, True):
            packet = self.reference.copy()
            packet[1] = bad_word
            with self.subTest(word=bad_word):
                with self.assertRaisesRegex(ValueError, "unsigned 32-bit"):
                    walker.decode(packet)

    def test_rejects_wrong_opcode(self) -> None:
        packet = self.reference.copy()
        packet[0] ^= 1 << 16
        with self.assertRaisesRegex(ValueError, "opcode"):
            walker.decode(packet)

    def test_rejects_wrong_dword_length(self) -> None:
        packet = self.reference.copy()
        packet[0] = (packet[0] & ~0xFF) | 12
        with self.assertRaisesRegex(ValueError, "dword length"):
            walker.decode(packet)

    def test_rejects_reserved_header_bit(self) -> None:
        packet = self.reference.copy()
        packet[0] |= 1 << 9
        with self.assertRaisesRegex(ValueError, "header bits"):
            walker.decode(packet)

    def test_rejects_reserved_packet_bits(self) -> None:
        bad_dword4 = self.reference.copy()
        bad_dword4[4] |= 1 << 25
        with self.assertRaisesRegex(ValueError, "dword 4"):
            walker.decode(bad_dword4)

        bad_reserved_dword = self.reference.copy()
        bad_reserved_dword[6] = 1
        with self.assertRaisesRegex(ValueError, "dword 6"):
            walker.decode(bad_reserved_dword)


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(GpgpuWalkerOfflineTests)
    result = unittest.TextTestRunner(stream=sys.stdout, verbosity=2).run(suite)
    raise SystemExit(0 if result.wasSuccessful() else 1)
