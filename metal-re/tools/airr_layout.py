#!/usr/bin/env python3
"""Measure 26B131 AIRR field encodings with the two archived compiler printers."""

import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import struct

from compiler_printer_replay import agree, node_blob, printers, schema


# 26B131 enum tables are ordered identically in both splices. The signed
# address-space discriminator uses 0xff for the entry preceding Private.
ENUMS = {'primitive': (0, 3), 'patch': (3, 5), 'progress': (5, 8), 'rounding': (8, 11),
         'depth': (11, 15), 'access': (15, 20), 'sampling': (20, 25), 'interpolation': (25, 30),
         'topology': (30, 34), 'imageblock': (34, 37), 'tensor': (37, 39), 'space': (40, 50)}


def fixture(tag, slot, value, child=b'', extra=(0, 0)):
    """One present field, with independent union and payload vtables."""
    blob = bytearray(128+len(child))
    struct.pack_into('<4HiII2H', blob, 0, 8, 12, 4, 8, 8, tag, 68, 64, 24)
    struct.pack_into('<H', blob, 24+2*slot, 4)
    struct.pack_into('<iIII', blob, 84, 64, value, *extra)
    blob[128:] = child
    return bytes(blob)


def vector_sample():
    # The first vector element is simultaneously an ID and a relative
    # pointer to a valid empty table or string. A second nonzero word makes
    # a single 64-bit element distinguishable from a 32-bit reference.
    data = bytearray(48)
    struct.pack_into('<3I', data, 0, 1, 28, 17)
    struct.pack_into('<2H', data, 24, 4, 4)
    # At +32 an offset of 8 points to the vtable at +24. As a string the
    # same word is a length followed by eight printable characters.
    struct.pack_into('<i8s', data, 32, 8, b'testcase')
    return data


def sample(pair, tag, slot, name, field, value, child=b'', extra=(0, 0)):
    blob = fixture(tag, slot, value, child, extra)
    raw = agree([v.run(blob, 8, True) for v in pair], f'{name}.{field}={value}')
    obj = json.loads(raw)
    if obj['node_type'] != name:
        raise ValueError('printer selected another tag')
    return obj['node'][field]


def kind_of(pair, tag, slot, name, field, default, enums):
    def probe(*args):
        return sample(pair, tag, slot, name, field, *args)

    if type(default) is bool:
        if probe(1) is not True or probe(0) is not False:
            raise ValueError('unexpected boolean')
        return 'b'
    if type(default) is int:
        if probe(0x9a675321) != 0x9a675321 or probe(0) != 0:
            raise ValueError('unexpected integer width')
        return 'u'
    if default == '':
        if probe(40, struct.pack('<I5s', 4, b'wave\0')) != 'wave':
            raise ValueError('expected a string')
        return 's'
    if isinstance(default, str):
        kind, = [key for key, values in enums.items() if default in values or
                 (key == 'space' and default == 'Invalid')]
        for n, value in enumerate(enums[kind]):
            if probe(n) != value:
                raise ValueError(f'wrong {name}.{field} enum at {n}')
        if kind == 'space' and probe(255) != 'Invalid':
            raise ValueError('missing signed address space')
        return kind

    # A 40-byte offset reaches a zero-length vector, or a nested table with
    # no slots. Inline optionals print a wrapper even for an explicit zero.
    result = probe(40, bytes(32), (13, 21))
    if result == {'id': 40}:
        if probe(0) != {'id': 0}:
            raise ValueError('lost node zero')
        return 'id'
    if result == {'value': 40}:
        if probe(0) != {'value': 0}:
            raise ValueError('lost explicit zero')
        return 'v'
    if result == {'value': True}:
        if probe(0) != {'value': False}:
            raise ValueError('lost optional false')
        return 'predicate'
    if result == dict(bit_offset=40, bit_size=13, storage_size=21):
        return 'bitfield'
    if result == dict(return_type=None, arguments=None):
        nested = struct.pack('<iIII4H4I', -16, 13, 20, 0, 8, 12, 4, 8, 0, 2, 7, 6)
        if probe(40, nested) != dict(return_type={'id': 13}, arguments=[{'id': 7}, {'id': 6}]):
            raise ValueError('unexpected stitching record')
        return 'stitch'
    if result is None:
        data = vector_sample()
        result = probe(40, data)
        if result == [{'id': 28}]:
            return 'ids'
        if result == [(17 << 32) + 28]:
            return 'extents'
        if result == ['testcase']:
            return 'strings'
        if isinstance(result, list) and len(result) == 1 and 'field_name' in result[0]:
            return 'fields'
    raise ValueError(f'unknown representation for {name}.{field}: {result!r}')


def measure(archive):
    pair = printers(archive)
    kinds, fields, missing = schema(archive, pair)
    enums = {name: pair[0].enums[a:b] for name, (a, b) in ENUMS.items()}
    nodes, counts = {}, Counter()
    for tag, obj in kinds.items():
        name = obj['node_type']
        layout = []
        for slot, (field, default) in enumerate((obj['node'] or {}).items()):
            kind = kind_of(pair, tag, slot, name, field, default, enums)
            counts[kind] += 1
            token = field+':'+kind
            if kind in enums or (kind == 'u' and default):
                token += '='+str(default)
            layout.append(token)
        nodes[hex(tag)] = [name, ' '.join(layout)]
    if counts.total() != len(fields) or (len(nodes), len(fields), len(missing)) != (256, 1093, 1177):
        raise ValueError('incomplete reflection layout')
    return dict(build='26B131', images=[v.digest for v in pair], enums=enums, nodes=nodes), counts


def encode(measured):
    parts = ['{']
    for key in ('build', 'images'):
        parts.append(f'  "{key}": '+json.dumps(measured[key])+',')
    for key in ('enums', 'nodes'):
        parts.append(f'  "{key}": {{')
        parts.append(',\n'.join(f'    "{k}": '+json.dumps(v) for k, v in measured[key].items()))
        parts.append('  },' if key == 'enums' else '  }')
    return ('\n'.join(parts)+'\n}\n').encode('utf8')


def populated(kind, enums):
    """Independent examples with unequal vector elements and nonzero high words."""
    if kind in enums:
        for value in range(len(enums[kind])):
            yield value, b''
        if kind == 'space':
            yield 255, b''
    elif kind == 's':
        yield 40, struct.pack('<I', 7)+b'arg/xyz\0'
    elif kind == 'strings':
        yield 40, struct.pack('<4I4sI4s', 2, 8, 12, 3, b'one\0', 3, b'two\0')
    elif kind == 'extents':
        yield 40, struct.pack('<IQQ', 2, 0x1122334455667788, 0xfedcba9876543210)
    elif kind == 'ids':
        yield 40, struct.pack('<4I', 3, 3, 0, 5)
    elif kind == 'stitch':
        yield 40, struct.pack('<iIII4H4I', -16, 2, 20, 0, 8, 12, 4, 8, 0, 2, 1, 3)
    elif kind == 'fields':
        # A single field with all twelve members including the three
        # previously absent raster-order, render-target and inline slots.
        data = bytearray(128)
        struct.pack_into('<II', data, 0, 1, 36)
        struct.pack_into('<14H', data, 12, 28, 52, *range(4, 52, 4))
        struct.pack_into('<13I', data, 40, 28, 1, 8, 16, 3, 32, 40, 48, 2, 0, 4, 5, 6)
        for i, name in enumerate((b'uint', b'item', b'user')):
            struct.pack_into('<I5s', data, 92+12*i, 4, name)
        yield 40, data
    else:
        yield 0, b''
        yield 1 if kind in ('b', 'predicate') else 0x81234567, b''


def compare_reader(archive):
    from airr_reflection import ENUMS as names, NODES, Reflection, decode
    pair = printers(archive)
    counts = Counter()

    def compare(blob, at):
        replies = [vm.run(blob, at, buffered=bool(i)) for i, vm in enumerate(pair)]
        expected = json.loads(agree(replies, 'populated record'))
        actual = decode(blob) if at is None else Reflection(blob).node(at)
        # Use JSON to preserve type and field order (False == 0 in Python).
        if json.dumps(expected) != json.dumps(actual):
            raise ValueError(f'AIRR disagreement: {expected!r} vs {actual!r}')

    for tag, (name, layout) in NODES.items():
        compare(node_blob(tag), 8)
        counts['tags'] += 1
        for slot, token in enumerate(layout.split()):
            kind = token.split(':')[1].split('=')[0]
            for value, child in populated(kind, names):
                compare(fixture(tag, slot, value, child, (12, 83)), 8)
                counts['populated_cases'] += 1
            counts['slots'] += 1

    # One complete library with a dense nodes vector, all sparse union
    # tags, every root index and two different static allocations.
    root = bytearray(124+4*len(NODES))
    struct.pack_into('<I4s2H15H', root, 0, 44, b'AIRR', 34, 72, 4, *range(16, 72, 4))
    struct.pack_into('<4I', root, 44, 36, 0, 4, 0)
    struct.pack_into('<I', root, 60, 60)
    struct.pack_into('<I', root, 120, len(NODES))
    index = {}
    for i, (tag, (name, _)) in enumerate(NODES.items()):
        index[name] = i
        pos = 124+4*i
        struct.pack_into('<I', root, pos, len(root)+8-pos)
        root.extend(node_blob(tag))
    for i, name in enumerate(('FragmentFunction', 'IntersectionFunction', 'KernelFunction', 'VertexFunction',
                              'VisibleFunction', 'MeshFunction', 'ObjectFunction', 'FunctionConstant', None,
                              'MeshEmulationMeshKernel', 'GlobalBinding', 'VisibleFunctionReference', 'CIFunction')):
        pos = 64+4*i
        struct.pack_into('<I', root, pos, len(root)-pos)
        if name:
            root.extend(struct.pack('<2I', 1, index[name]))
        else:
            root.extend(struct.pack('<3I4H6I', 2, 16, 24, 8, 12, 4, 8, 8, 32, 4, 20, 64, 8))
    compare(bytes(root), None)
    return dict(**counts, root_slots=15, printers=len(pair))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path)
    parser.add_argument('--output', type=Path, help='create a fresh schema, otherwise check the installed schema')
    parser.add_argument('--compare-reader', action='store_true', help='exercise every present field on both printers')
    args = parser.parse_args()
    if args.compare_reader:
        print(json.dumps(compare_reader(args.archive)))
        raise SystemExit(0)
    measured, counts = measure(args.archive)
    payload = encode(measured)
    if args.output:
        with args.output.open('xb') as stream:
            stream.write(payload)
    elif json.loads(Path(__file__).with_name('airr_schema.json').read_bytes()) != measured:
        raise ValueError('replayed schema differs')
    print(json.dumps(dict(tags=len(measured['nodes']), fields=counts.total(), kinds=counts,
                          sha256=sha256(payload).hexdigest())))
