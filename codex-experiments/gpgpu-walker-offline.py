#!/usr/bin/env python3
"""Offline Gen12 GPGPU_WALKER packet encoder/decoder.

This file is a source cross-check only. It does not open a GPU, submit a batch,
or claim that a complete compute pipeline is ready for hardware.

Field positions are from Mesa's Gen12 genxml definition. The packet shape and
the reference dwords are cross-checked against Intel's Tiger Lake PRM and the
Tiger Lake path in igt-gpu-tools/lib/intel_compute.c.
"""

from __future__ import annotations

import argparse
import json
from typing import Dict, Iterable, List


PACKET_DWORDS = 15
DWORD_LENGTH_BIAS = 2
DWORD_LENGTH = PACKET_DWORDS - DWORD_LENGTH_BIAS
GPGPU_WALKER_OPCODE = (0x3 << 29) | (0x2 << 27) | (0x1 << 24) | (0x5 << 16)
HEADER_PREDICATE_ENABLE = 1 << 8
HEADER_INDIRECT_PARAMETER_ENABLE = 1 << 10
HEADER_RESERVED_MASK = 0x0000FA00
U32_MASK = 0xFFFFFFFF

# Absolute Gen12 XML bit positions. For the address field, API values are byte
# offsets; the XML field carries address bits [31:6] in dword 3 bits [31:6].
FIELD_LAYOUT = {
    "interface_descriptor_offset": (32, 6),
    "indirect_data_length": (64, 17),
    "indirect_data_start_address": (102, 26),
    "thread_width_counter_maximum": (128, 6),
    "thread_height_counter_maximum": (136, 6),
    "thread_depth_counter_maximum": (144, 6),
    "simd_size": (158, 2),
    "thread_group_id_starting_x": (160, 32),
    "thread_group_id_x_dimension": (224, 32),
    "thread_group_id_starting_y": (256, 32),
    "thread_group_id_y_dimension": (320, 32),
    "thread_group_id_starting_z": (352, 32),
    "thread_group_id_z_dimension": (384, 32),
    "right_execution_mask": (416, 32),
    "bottom_execution_mask": (448, 32),
}

DWORD_ALLOWED_MASKS = {
    1: 0x0000003F,
    2: 0x0001FFFF,
    3: 0xFFFFFFC0,
    4: 0xC03F3F3F,
    5: U32_MASK,
    6: 0,
    7: U32_MASK,
    8: U32_MASK,
    9: 0,
    10: U32_MASK,
    11: U32_MASK,
    12: U32_MASK,
    13: U32_MASK,
    14: U32_MASK,
}


def _insert(words: List[int], start: int, width: int, value: int) -> None:
    if type(value) is not int or value < 0 or value >= (1 << width):
        raise ValueError("field value does not fit: start=%d width=%d value=%r" %
                         (start, width, value))
    for bit in range(width):
        if value & (1 << bit):
            absolute = start + bit
            words[absolute // 32] |= 1 << (absolute % 32)


def _extract(words: List[int], start: int, width: int) -> int:
    value = 0
    for bit in range(width):
        absolute = start + bit
        if words[absolute // 32] & (1 << (absolute % 32)):
            value |= 1 << bit
    return value


def encode(values: Dict[str, int], *, predicate_enable: bool = False,
           indirect_parameter_enable: bool = False) -> List[int]:
    unknown = set(values) - set(FIELD_LAYOUT)
    if unknown:
        raise ValueError("unknown GPGPU_WALKER fields: %s" % sorted(unknown))

    words = [0] * PACKET_DWORDS
    words[0] = GPGPU_WALKER_OPCODE | DWORD_LENGTH
    if predicate_enable:
        words[0] |= HEADER_PREDICATE_ENABLE
    if indirect_parameter_enable:
        words[0] |= HEADER_INDIRECT_PARAMETER_ENABLE

    for name, (start, width) in FIELD_LAYOUT.items():
        value = values.get(name, 0)
        if name == "indirect_data_start_address":
            if value & 0x3F:
                raise ValueError("indirect data start must be 64-byte aligned")
            value >>= 6
        _insert(words, start, width, value)
    return words


def decode(words: Iterable[int]) -> Dict[str, object]:
    packet = list(words)
    if len(packet) != PACKET_DWORDS:
        raise ValueError("GPGPU_WALKER must contain exactly 15 dwords")
    if any(type(word) is not int or word < 0 or word > U32_MASK for word in packet):
        raise ValueError("packet dwords must be unsigned 32-bit integers")
    if packet[0] & 0xFFFF0000 != GPGPU_WALKER_OPCODE:
        raise ValueError("command header is not the Gen12 GPGPU_WALKER opcode")
    if packet[0] & 0xFF != DWORD_LENGTH:
        raise ValueError("Gen12 GPGPU_WALKER dword length must be 13 (15 total)")
    if packet[0] & HEADER_RESERVED_MASK:
        raise ValueError("reserved command header bits are nonzero")
    for index, allowed in DWORD_ALLOWED_MASKS.items():
        if packet[index] & ~allowed:
            raise ValueError("reserved bits are nonzero in dword %d" % index)

    decoded: Dict[str, object] = {
        "predicate_enable": bool(packet[0] & HEADER_PREDICATE_ENABLE),
        "indirect_parameter_enable": bool(packet[0] & HEADER_INDIRECT_PARAMETER_ENABLE),
    }
    for name, (start, width) in FIELD_LAYOUT.items():
        value = _extract(packet, start, width)
        if name == "indirect_data_start_address":
            value <<= 6
        decoded[name] = value
    return decoded


def reference_vector(indirect_data_start_address: int) -> List[int]:
    """Instantiate the igt TGL vector with a synthetic aligned start offset."""
    return [
        0x7105000D, 0x00000000, 0x00000C80,
        indirect_data_start_address, 0x8000000F,
        0x00000000, 0x00000000, 0x00000002,
        0x00000000, 0x00000000, 0x00000001,
        0x00000000, 0x00000001, 0xFFFFFFFF, 0xFFFFFFFF,
    ]


def self_check() -> Dict[str, object]:
    # The address is synthetic; all other dwords match the Tiger Lake sequence
    # in igt-gpu-tools. This vector is never submitted to the laptop.
    fields = {
        "interface_descriptor_offset": 0,
        "indirect_data_length": 0xC80,
        "indirect_data_start_address": 0x1000,
        "thread_width_counter_maximum": 15,
        "thread_height_counter_maximum": 0,
        "thread_depth_counter_maximum": 0,
        "simd_size": 2,
        "thread_group_id_starting_x": 0,
        "thread_group_id_x_dimension": 2,
        "thread_group_id_starting_y": 0,
        "thread_group_id_y_dimension": 1,
        "thread_group_id_starting_z": 0,
        "thread_group_id_z_dimension": 1,
        "right_execution_mask": U32_MASK,
        "bottom_execution_mask": U32_MASK,
    }
    words = encode(fields)
    expected = reference_vector(0x1000)
    if words != expected:
        raise AssertionError("encoded dwords differ from the source-derived vector")
    decoded = decode(words)
    for name, value in fields.items():
        if decoded[name] != value:
            raise AssertionError("round-trip mismatch for %s" % name)
    if decoded["predicate_enable"] or decoded["indirect_parameter_enable"]:
        raise AssertionError("header flags differ from the reference vector")
    return {"status": "PASS", "dword_count": len(words),
            "packet_hex": ["0x%08x" % word for word in words],
            "decoded": decoded,
            "scope": "offline packet-format check; no GPU submission"}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--self-check", action="store_true",
                        help="round-trip the igt Tiger Lake walker vector")
    args = parser.parse_args()
    if not args.self_check:
        parser.error("select --self-check; this utility has no submit mode")
    print(json.dumps(self_check(), indent=2, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
