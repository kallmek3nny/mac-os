#!/usr/bin/env python3
"""Inspect offline IOAccelerator queue bytes for macOS 26.7.3 build 25G342."""

import argparse
import json
import struct
from pathlib import Path


SUBMIT_HEADER = struct.Struct('<II')
SUBMIT_RECORD = struct.Struct('<IIQQ')
CONTROL_HEADER = struct.Struct('<IIII')
SEGMENT_HEADER = struct.Struct('<QIIII')
RESOURCE_RECORD_SIZE = 88
COMMAND_HEADER = struct.Struct('<II')
TOKEN_FAMILIES = {0x00010000: 'render', 0x00030000: 'blit', 0x00040000: 'compute'}


def decode_submit(data):
    if len(data) < SUBMIT_HEADER.size:
        raise ValueError('queue input is missing its 8-byte header')
    header_word, count = SUBMIT_HEADER.unpack_from(data)
    expected = SUBMIT_HEADER.size + count * SUBMIT_RECORD.size
    if len(data) != expected:
        raise ValueError(f'queue length {len(data)} does not match {count} records ({expected} bytes)')
    records = [
        dict(command_shmem_id=command, control_shmem_id=control,
             submit_notification_value=submit, descriptor_value=descriptor)
        for command, control, submit, descriptor in SUBMIT_RECORD.iter_unpack(data[SUBMIT_HEADER.size:])
    ]
    return dict(connection_type=8, selector=1, header_word=header_word, records=records)


def decode_commands(command_data, start, end):
    commands = []
    cursor = start
    while cursor < end:
        remaining = end - cursor
        if remaining < COMMAND_HEADER.size:
            raise ValueError(f'truncated command header at byte {cursor:#x}')
        token, size = COMMAND_HEADER.unpack_from(command_data, cursor)
        if not COMMAND_HEADER.size <= size <= remaining or size % 4:
            raise ValueError(f'invalid command length {size} at byte {cursor:#x}')
        family = token & 0xFFFF0000
        commands.append(dict(offset=cursor, size=size, token=f'0x{token:08x}',
                             family=TOKEN_FAMILIES.get(family, 'other')))
        cursor += size
    return commands


def decode_segments(control_data, command_data):
    if len(control_data) < CONTROL_HEADER.size:
        raise ValueError('control data is missing its 16-byte header')
    word0, word1, count, mode = CONTROL_HEADER.unpack_from(control_data)
    if mode != 0:
        raise ValueError(f'only unflagged segment-control buffers are decoded (mode={mode:#x})')
    cursor = CONTROL_HEADER.size
    if count > (len(control_data) - cursor) // SEGMENT_HEADER.size:
        raise ValueError('segment count exceeds the available control buffer')

    segments = []
    for index in range(count):
        remaining = len(control_data) - cursor
        if remaining < SEGMENT_HEADER.size:
            raise ValueError(f'truncated segment header at index {index}')
        identifier, start, end, word16, resource_count = SEGMENT_HEADER.unpack_from(control_data, cursor)
        resource_offset = cursor + SEGMENT_HEADER.size
        next_segment = resource_offset + resource_count * RESOURCE_RECORD_SIZE
        if next_segment > len(control_data):
            raise ValueError(f'segment {index} resource records exceed the control buffer')
        if not start <= end <= len(command_data):
            raise ValueError(f'segment {index} command range [{start:#x}, {end:#x}) is out of bounds')
        segments.append(dict(
            header_offset=cursor, header_qword=identifier, header_word_16=word16,
            command_start=start, command_end=end, resource_table_offset=resource_offset,
            resource_record_count=resource_count, commands=decode_commands(command_data, start, end),
        ))
        cursor = next_segment
    return dict(header_words=[word0, word1], bytes_consumed=cursor,
                remaining_control_bytes=len(control_data) - cursor, segments=segments)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='mode', required=True)
    envelope = commands.add_parser('envelope', help='decode queue selector 1 input')
    envelope.add_argument('input', type=Path)
    segments = commands.add_parser('segments', help='decode an unflagged control buffer and its command bytes')
    segments.add_argument('control', type=Path)
    segments.add_argument('commands', type=Path)
    args = parser.parse_args()
    try:
        if args.mode == 'envelope':
            result = decode_submit(args.input.read_bytes())
        else:
            result = decode_segments(args.control.read_bytes(), args.commands.read_bytes())
    except (OSError, ValueError) as exc:
        parser.exit(1, f'{exc}\n')
    print(json.dumps(dict(macos_build='25G342', **result), indent=2))


if __name__ == '__main__':
    main()
