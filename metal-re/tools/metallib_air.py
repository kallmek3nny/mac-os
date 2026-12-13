#!/usr/bin/env python3
"""Inventory the wrapped AIR modules in source-form MTLB libraries."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import struct


HEADER = struct.Struct('<4s12x9Q')
WRAPPER = struct.Struct('<5I')
WRAPPER_MAGIC = 0x0b17c0de


def function_tags(data, start, end):
    tags = {}
    while start + 4 <= end:
        tag = data[start:start + 4]
        start += 4
        if tag == b'ENDT' and start == end:
            return tags
        if tag == b'ENDT' or tag in tags or start + 2 > end:
            break
        size, = struct.unpack_from('<H', data, start)
        start += 2
        if start + size > end:
            break
        tags[tag] = data[start:start + size]
        start += size
    raise ValueError('malformed function tag record')


def function_records(data):
    """Read the common function list, including name-only native libraries."""
    if len(data) < HEADER.size:
        raise ValueError('truncated MTLB header')
    magic, declared_size, records, record_size, public, public_size, private, private_size, air, air_size = (
        HEADER.unpack_from(data))
    record_end = records + 4 + record_size
    if magic != b'MTLB' or declared_size != len(data):
        raise ValueError('invalid MTLB magic or size')
    if not (HEADER.size <= records < record_end <= public <= public + public_size <= private
            <= private + private_size <= air <= air + air_size <= len(data)):
        raise ValueError('invalid MTLB section ranges')

    count, = struct.unpack_from('<I', data, records)
    position = records + 4
    for _ in range(count):
        if position + 4 > record_end:
            raise ValueError('truncated function record size')
        size, = struct.unpack_from('<I', data, position)
        if size < 8 or position + size > record_end:
            raise ValueError('function record exceeds the function list')
        tags = function_tags(data, position + 4, position + size)
        name = tags.get(b'NAME', b'')
        if not name.endswith(b'\0') or len(name) < 2 or b'\0' in name[:-1]:
            raise ValueError('invalid function name')
        yield name[:-1].decode('utf-8'), tags, air, air_size
        position += size
    if position != record_end:
        raise ValueError('function count does not cover the section')


def modules(data):
    for name, tags, air, air_size in function_records(data):
        if len(tags.get(b'TYPE', b'')) != 1 or len(tags.get(b'OFFT', b'')) != 24 or len(tags.get(b'MDSZ', b'')) != 8:
            raise ValueError('function has no supported AIR record')
        _, _, relative = struct.unpack('<3Q', tags[b'OFFT'])
        wrapped_size, = struct.unpack('<Q', tags[b'MDSZ'])
        if wrapped_size < WRAPPER.size or relative + wrapped_size > air_size:
            raise ValueError('AIR wrapper exceeds the bitcode section')
        wrapper = air + relative
        magic, version, inner, length, _ = WRAPPER.unpack_from(data, wrapper)
        if magic != WRAPPER_MAGIC or version != 0 or not WRAPPER.size <= inner <= wrapped_size - length:
            raise ValueError('invalid AIR bitcode wrapper')
        offset = wrapper + inner
        payload = data[offset:offset + length]
        if not payload.startswith(b'BC\xc0\xde'):
            raise ValueError('AIR payload has no LLVM bitcode magic')
        yield name, tags[b'TYPE'][0], offset, payload


def capture(path, output, emit_ir):
    data = path.read_bytes()
    functions = list(modules(data))
    result = {'source': str(path), 'size': len(data), 'sha256': hashlib.sha256(data).hexdigest(), 'functions': []}
    if emit_ir:
        from llvmlite import binding
    for index, (name, kind, offset, payload) in enumerate(functions):
        entry = dict(name=name, kind=kind, offset=offset, size=len(payload),
                     sha256=hashlib.sha256(payload).hexdigest())
        if emit_ir:
            with binding.parse_bitcode(payload) as module:
                entry['triple'] = module.triple
                filename = f'{index:03d}-{re.sub(r"[^a-zA-Z0-9._-]", "_", name)[:80]}.ll'
                ir = str(module)
                entry['ir'] = filename
                entry['defined_functions'] = [fn.name for fn in module.functions if not fn.is_declaration]
                (output / filename).write_text(ir, encoding='utf-8')
        result['functions'].append(entry)
    (output / 'inventory.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(f'{path.name}: {len(functions)} AIR modules')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('libraries', nargs='+', type=Path)
    parser.add_argument('--out', required=True, type=Path)
    parser.add_argument('--ir', action='store_true', help='disassemble LLVM bitcode with llvmlite')
    args = parser.parse_args()
    for path in args.libraries:
        output = args.out / path.name
        try:
            output.mkdir(parents=True, exist_ok=True)
            capture(path, output, args.ir)
        except (OSError, ImportError, RuntimeError, ValueError) as exc:
            parser.exit(1, f'{path}: {exc}\n')


if __name__ == '__main__':
    main()
