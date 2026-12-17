#!/usr/bin/env python3
"""Replay macOS 26 Tahoe AIRR reflection printers and diff the schema against macOS 27 Golden Gate."""

import argparse
from collections import Counter
import csv
from hashlib import sha256
import json
from pathlib import Path
import struct

import unicorn as uc
from unicorn import arm64_const as arm, x86_const as x86

from airr_layout import fixture, vector_sample
from compiler_printer_replay import (
    HEAP, INPUT, OUTPUT, STACK, STOP, STREAM, agree, cstring, node_blob,
)
from instruction_map import kc


TAHOE_ARM = '6d599377211136795b25f7923b1fe4a59a2262ce362d1e0dcd5f34816b966653'
TAHOE_INTEL = '83247b8701883aeab882e21c8734f4d54f7745498573ade488827d8df29dd594'

SPECS = {
    TAHOE_ARM: dict(
        label='25G83-arm64e',
        rel='25G83-arm64e/lowering/libGPUCompilerImpl-32023.macho',
        arm=True,
        root=0x243ac464c,
        node=0x2438f18e8,
        base=0x180000000,
        mask=0x3ffffffff,
        enum_ranges=((0x2905dee78, 0x2905defe0), (0x2905defe8, 0x2905df040)),
        services=dict(
            write=0x243b62514, char=0x243b62524, number=0x243b625b4, wide=0x243b625d4,
            init=0x243b664a4, resize=0x243b66504, release=0x243b66714,
            copy=0x243b66c44, length=0x243b66cf4, quote=0x243ac3eac,
        ),
    ),
    TAHOE_INTEL: dict(
        label='25G342-x86_64h',
        rel='25G342-x86_64h/lowering/libGPUCompilerImpl-32023.macho',
        arm=False,
        root=0x7ffc0cf6fb48,
        node=0x7ffc0cfb7824,
        base=0x7ff800000000,
        mask=0xfffffffff,
        enum_ranges=((0x7ffc41565980, 0x7ffc41565b00), (0x7ffc41565b08, 0x7ffc41565b60)),
        services=dict(
            write=0x7ffc0d296be2, char=0x7ffc0d296be8, number=0x7ffc0d296c1e, wide=0x7ffc0d296c2a,
            resize=0x7ffc0d2983dc, release=0x7ffc0d2984a2, copy=0x7ffc0d298694,
            fill=0x7ffc0d2986a0, length=0x7ffc0d2986d6, quote=0x7ffc0d21a3b1,
        ),
    ),
}

# Tahoe has 11 enum families (Golden Gate adds `progress` between `patch` and `rounding`,
# and names address space index 8 "Generic" where Tahoe stores "").
TAHOE_ENUMS = {
    'primitive': (0, 3), 'patch': (3, 5), 'rounding': (5, 8), 'depth': (8, 12),
    'access': (12, 17), 'sampling': (17, 22), 'interpolation': (22, 27),
    'topology': (27, 31), 'imageblock': (31, 34), 'tensor': (34, 36), 'space': (37, 47),
}


class TahoePrinter:
    def __init__(self, image):
        data = image.read_bytes()
        self.digest = sha256(data).hexdigest()
        if self.digest not in SPECS:
            raise ValueError(f'unexpected compiler splice {self.digest}')
        spec = SPECS[self.digest]
        self.spec = spec
        self.label = spec['label']
        self.arm = spec['arm']
        self.services = {addr: name for name, addr in spec['services'].items()}
        self.calls = Counter()
        self.auth_patched = 0
        self.enums = []
        if self.arm:
            vm = uc.Uc(uc.UC_ARCH_ARM64, uc.UC_MODE_ARM)
            self.args = (arm.UC_ARM64_REG_X0, arm.UC_ARM64_REG_X1, arm.UC_ARM64_REG_X2)
            self.sp, self.pc, self.result = arm.UC_ARM64_REG_SP, arm.UC_ARM64_REG_PC, arm.UC_ARM64_REG_X0
            ret = bytes.fromhex('c0035fd6')
        else:
            vm = uc.Uc(uc.UC_ARCH_X86, uc.UC_MODE_64)
            self.args = (x86.UC_X86_REG_RDI, x86.UC_X86_REG_RSI, x86.UC_X86_REG_RDX)
            self.sp, self.pc, self.result = x86.UC_X86_REG_RSP, x86.UC_X86_REG_RIP, x86.UC_X86_REG_RAX
            ret = b'\xc3'
        self.vm = vm
        segments = {s['name']: s for s in kc.parse_image(data, 0)['segments']}
        for seg in (segments['__TEXT'], segments['__DATA_CONST']):
            va, off, length = (seg[k] for k in ('vmaddr', 'fileoff', 'filesize'))
            vm.mem_map(va & ~4095, ((va + length + 4095) & ~4095) - (va & ~4095))
            vm.mem_write(va, data[off:off + length])
        vm.mem_map(INPUT, 0x100000)
        vm.mem_map(STACK - 0x100000, 0x100000)
        vm.mem_map(STREAM, 0x1000)
        vm.mem_map(HEAP, 0x400000)
        vm.mem_map(OUTPUT, 0x400000)
        vm.mem_map(STOP, 4096)
        if self.arm:
            # Substitute PACIASP/PACIBSP/RETAB in private emulator memory only.
            txt = segments['__TEXT']
            raw = bytearray(data[txt['fileoff']:txt['fileoff'] + txt['filesize']])
            nop = bytes.fromhex('1f2003d5')
            for i in range(0, len(raw) - 3, 4):
                w = raw[i:i + 4]
                if w == b'\x7f\x23\x03\xd5' or w == b'\xff\x23\x03\xd5':
                    raw[i:i + 4] = nop
                    self.auth_patched += 1
                elif w == b'\xff\x0f\x5f\xd6':
                    raw[i:i + 4] = ret
                    self.auth_patched += 1
            vm.mem_write(txt['vmaddr'], bytes(raw))
        # Resolve dyld chained pointers in the enum tables. Note Tahoe slot 8 of space is "".
        for a, b in spec['enum_ranges']:
            for slot in range(a, b, 8):
                raw_ptr, = struct.unpack('<Q', vm.mem_read(slot, 8))
                if not raw_ptr:
                    continue
                target = spec['base'] + (raw_ptr & spec['mask'])
                name = cstring(vm, target).decode('ascii')
                if name and not name.isidentifier():
                    raise ValueError(f'bad enum string {name!r} at {slot:#x}')
                self.enums.append(name)
                vm.mem_write(slot, struct.pack('<Q', target))
        for pc in self.services:
            vm.mem_write(pc, ret)
            vm.hook_add(uc.UC_HOOK_CODE, self.service, begin=pc, end=pc)
        self.initial = vm.context_save()

    def service(self, vm, pc, size, _):
        kind = self.services[pc]
        self.calls[kind] += 1
        a, b, n = vm.reg_read_batch(self.args)
        result = a
        if kind in ('write', 'char', 'number', 'wide'):
            if a != STREAM or (kind == 'write' and n > 0x100000):
                raise ValueError(f'bad stream arguments at {pc:#x}')
            if kind == 'write':
                body = bytes(vm.mem_read(b, n)) if n else b''
            elif kind == 'char':
                body = bytes([b & 255])
            else:
                body = str(b).encode('ascii')
            cursor, = struct.unpack('<Q', vm.mem_read(STREAM + 32, 8))
            if not OUTPUT <= cursor <= STOP - len(body):
                raise ValueError('stream overflow')
            if body:
                vm.mem_write(cursor, body)
            vm.mem_write(STREAM + 32, struct.pack('<Q', cursor + len(body)))
        elif kind == 'quote':
            dest, src = (vm.reg_read(arm.UC_ARM64_REG_X8), a) if self.arm else (a, b)
            text = cstring(vm, src).decode('utf8') if src else ''
            quoted = json.dumps(text, ensure_ascii=False).replace('/', '\\/').encode('utf8')
            length = len(quoted)
            if length <= 22:
                data = (quoted.ljust(23, b'\0') + bytes([length]) if self.arm
                        else (bytes([length * 2]) + quoted).ljust(24, b'\0'))
            else:
                if self.next_string + length >= OUTPUT:
                    raise ValueError('temporary string arena exhausted')
                vm.mem_write(self.next_string, quoted + b'\0')
                cap = (length + 16) & ~15
                words = ((self.next_string, length, cap | (1 << 63)) if self.arm
                         else (cap | 1, length, self.next_string))
                data = struct.pack('<3Q', *words)
                self.next_string += cap
            vm.mem_write(dest, data)
            result = dest
        elif kind == 'init':
            if b > 22 or n not in (0, 32):
                raise ValueError(f'unexpected string init ({b}, {n})')
            data = (bytes([n]) * b).ljust(23, b'\0') + bytes([b])
            vm.mem_write(a, data)
        elif kind == 'resize':
            length = vm.mem_read(a + (23 if self.arm else 0), 1)[0]
            if not self.arm:
                length >>= 1
            if b > 22 or length > 22 or n not in (0, 32):
                raise ValueError('expected a short indentation string')
            if b > length:
                vm.mem_write(a + length + (0 if self.arm else 1), bytes([n]) * (b - length))
            vm.mem_write(a + (23 if self.arm else 0), bytes([b if self.arm else b * 2]))
            vm.mem_write(a + b + (0 if self.arm else 1), b'\0')
        elif kind == 'length':
            result = len(cstring(vm, a))
        elif kind in ('copy', 'fill'):
            if n > 0x100000:
                raise ValueError('unexpected string copy')
            vm.mem_write(a, bytes(vm.mem_read(b, n)) if kind == 'copy' else bytes([b & 255]) * n)
        elif kind != 'release':
            raise ValueError(kind)
        vm.reg_write(self.result, result)

    def run(self, blob, node=None, buffered=True):
        vm = self.vm
        vm.context_restore(self.initial)
        self.next_string = HEAP
        if len(blob) > 0x100000:
            raise ValueError('reflection too large')
        if node is None:
            if blob[4:8] != b'AIRR':
                raise ValueError('expected AIRR')
            ptr, = struct.unpack_from('<I', blob)
            entry = self.spec['root']
        else:
            ptr, entry = node, self.spec['node']
        if not 0 <= ptr <= len(blob) - 4:
            raise ValueError('root outside reflection')
        vm.mem_write(INPUT, blob)
        vm.mem_write(STREAM + 24, struct.pack('<QQ', STOP if buffered else OUTPUT, OUTPUT))
        vm.reg_write(self.args[0], INPUT + ptr)
        vm.reg_write(self.args[1], STREAM)
        if self.arm:
            vm.reg_write(self.sp, STACK - 16)
            vm.reg_write(arm.UC_ARM64_REG_LR, STOP)
        else:
            vm.reg_write(self.sp, STACK - 8)
            vm.mem_write(STACK - 8, struct.pack('<Q', STOP))
        try:
            vm.emu_start(entry, STOP, count=5000000)
        except uc.UcError as exc:
            raise ValueError(f'{self.label} at {vm.reg_read(self.pc):#x}: {exc}') from exc
        end, = struct.unpack('<Q', vm.mem_read(STREAM + 32, 8))
        if vm.reg_read(self.pc) != STOP or not OUTPUT < end < STOP:
            raise ValueError('incomplete printer run')
        return bytes(vm.mem_read(OUTPUT, end - OUTPUT))


def tahoe_printers(root):
    return [TahoePrinter(root / SPECS[d]['rel']) for d in (TAHOE_ARM, TAHOE_INTEL)]


def sample_field(pair, tag, slot, name, field, value, child=b'', extra=(0, 0)):
    blob = fixture(tag, slot, value, child, extra)
    raw = agree([v.run(blob, 8, True) for v in pair], f'{name}.{field}={value}')
    obj = json.loads(raw)
    if obj['node_type'] != name:
        raise ValueError('printer selected another tag')
    return obj['node'][field]


def probe_kind(pair, tag, slot, name, field, default, enums):
    def probe(*args):
        return sample_field(pair, tag, slot, name, field, *args)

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
        kind, = [key for key, values in enums.items()
                 if default in values or (key == 'space' and default == 'Invalid')]
        for n, value in enumerate(enums[kind]):
            if value == '':
                # Tahoe stores an empty string at address-space index 8 and prints an unquoted
                # unassigned enum hole (filled as "Generic" in Golden Gate 26B131).
                blob = fixture(tag, slot, n)
                raw = agree([v.run(blob, 8, True) for v in pair], f'{name}.{field}={n}')
                if f'"{field}": \n'.encode('ascii') not in raw and f'"{field}": ,'.encode('ascii') not in raw:
                    raise ValueError(f'expected unassigned enum hole at {name}.{field}={n}: {raw!r}')
                continue
            if probe(n) != value:
                raise ValueError(f'wrong {name}.{field} enum at {n}: expected {value!r}')
        if kind == 'space' and probe(255) != 'Invalid':
            raise ValueError('missing signed address space')
        return kind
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


def measure_tahoe(root):
    pair = tahoe_printers(root)
    names = []
    for digest in (TAHOE_ARM, TAHOE_INTEL):
        data = (root / SPECS[digest]['rel']).read_bytes()
        start = data.index(b'\0NONE\0FragmentFunction\0') + 1
        stop = data.index(b'\0MeshEmulationFragmentAnalysisResult\0', start)
        names.append(data[start:data.index(b'\0', stop + 1)].decode('ascii').split('\0'))
    expected = agree(names, 'Tahoe type names')
    agree([v.enums for v in pair], 'Tahoe enum strings')
    enums = {name: pair[0].enums[a:b] for name, (a, b) in TAHOE_ENUMS.items()}

    reads = {v.label: [] for v in pair}

    def log(vm, access, addr, size, value, printer):
        reads[printer.label].append((vm.reg_read(printer.pc), addr - INPUT - 20, size))

    hooks = [v.vm.hook_add(uc.UC_HOOK_MEM_READ, log, user_data=v, begin=INPUT + 24, end=INPUT + 83)
             for v in pair]
    pages = [0, 1, *range(0x20, 0x25), *range(0x40, 0x49), *range(0x80, 0x86)]
    candidates = sorted({page * 4096 + i for page in pages for i in range(64)}
                        | {(page * 4096 - 1) & 0xffffffff for page in pages}
                        | {0x80000000, 0x7fffffff, 0x86000})
    kinds, fields, missing = {}, [], []
    for tag in candidates:
        blob = struct.pack('<4HiII2H', 8, 12, 4, 8, 8, tag, 68, 64, 4) + bytes(60) + struct.pack('<i', 64)
        for trace in reads.values():
            trace.clear()
        raw = agree([v.run(blob, 8, True) for v in pair], hex(tag))
        if raw == b'{\n      "node_type": ,\n      "node": null\n    }':
            if any(reads.values()):
                raise ValueError('unknown tag read payload slots')
            missing.append(hex(tag))
            continue
        obj = json.loads(raw)
        name = obj['node_type']
        kinds[tag] = obj
        defaults = obj['node'] or {}
        for trace in reads.values():
            if [(offset, size) for _, offset, size in trace] != [(4 + 2 * i, 2) for i in range(len(defaults))]:
                raise ValueError(f'unexpected vtable reads for {name}')
        for i, (key, default) in enumerate(defaults.items()):
            fields.append((hex(tag), name, i, 4 + 2 * i, key, json.dumps(default),
                           *(hex(reads[v.label][i][0]) for v in pair)))
    for v, hook in zip(pair, hooks):
        v.vm.hook_del(hook)
    if [obj['node_type'] for obj in kinds.values()] != expected or len(set(expected)) != len(expected):
        raise ValueError('Tahoe tag inventory differs from compiler string table')
    for tag in kinds:
        short = agree([v.run(node_blob(tag), 8) for v in pair], hex(tag))
        if json.loads(short) != kinds[tag]:
            raise ValueError('absent slot and short vtable defaults differ')

    # Measure every populated field encoding across both Tahoe architectures.
    nodes, counts = {}, Counter()
    for tag, obj in kinds.items():
        name = obj['node_type']
        layout = []
        for slot, (field, default) in enumerate((obj['node'] or {}).items()):
            kind = probe_kind(pair, tag, slot, name, field, default, enums)
            counts[kind] += 1
            token = field + ':' + kind
            if kind in enums or (kind == 'u' and default):
                token += '=' + str(default)
            layout.append(token)
        nodes[hex(tag)] = [name, ' '.join(layout)]
    schema_doc = dict(build='25G', images=[v.digest for v in pair], enums=enums, nodes=nodes)
    return pair, schema_doc, kinds, fields, missing, counts


def diff_schemas(tahoe, golden):
    """Compare Tahoe (25G) and Golden Gate (26B) AIRR schemas at enum, tag and field-slot granularity."""
    enum_added = {k: golden['enums'][k] for k in sorted(golden['enums'].keys() - tahoe['enums'].keys())}
    enum_removed = {k: tahoe['enums'][k] for k in sorted(tahoe['enums'].keys() - golden['enums'].keys())}
    enum_changed = {}
    for k in sorted(tahoe['enums'].keys() & golden['enums'].keys()):
        if tahoe['enums'][k] != golden['enums'][k]:
            enum_changed[k] = dict(tahoe=tahoe['enums'][k], golden=golden['enums'][k])

    t_nodes, g_nodes = tahoe['nodes'], golden['nodes']
    tags_added = {k: g_nodes[k] for k in sorted(g_nodes.keys() - t_nodes.keys(), key=lambda x: int(x, 0))}
    tags_removed = {k: t_nodes[k] for k in sorted(t_nodes.keys() - g_nodes.keys(), key=lambda x: int(x, 0))}
    tags_changed = {}
    for k in sorted(t_nodes.keys() & g_nodes.keys(), key=lambda x: int(x, 0)):
        if t_nodes[k] != g_nodes[k]:
            t_name, t_layout = t_nodes[k]
            g_name, g_layout = g_nodes[k]
            t_slots, g_slots = t_layout.split(), g_layout.split()
            tags_changed[k] = dict(
                tahoe_name=t_name, golden_name=g_name,
                tahoe_slots=len(t_slots), golden_slots=len(g_slots),
                prefix_identical=t_slots == g_slots[:len(t_slots)],
                appended=g_slots[len(t_slots):] if t_slots == g_slots[:len(t_slots)] else None,
                tahoe_layout=t_layout, golden_layout=g_layout,
            )
    return dict(
        tahoe_tags=len(t_nodes),
        golden_tags=len(g_nodes),
        tahoe_slots=sum(len(v[1].split()) for v in t_nodes.values()),
        golden_slots=sum(len(v[1].split()) for v in g_nodes.values()),
        enums=dict(added=enum_added, removed=enum_removed, changed=enum_changed),
        nodes=dict(added=tags_added, removed=tags_removed, changed=tags_changed),
    )


def verify_archive_wire_compat(pair, archive):
    """Run both Tahoe printers on all 252 distinct Golden Gate compute archive reflections."""
    native = archive / '26B131-arm64e' / 'lowering' / 'native-shaders'
    ref_tsv = archive / 'Instruction-maps-20261214' / 'Decompiled' / '26B131-AIRR' / 'reflections.tsv'
    gg_json = archive / 'Instruction-maps-20261214' / 'Decompiled' / '26B131-AIRR' / 'json'
    seen = {}
    with ref_tsv.open(encoding='utf8', newline='') as fp:
        for row in csv.DictReader(fp, delimiter='\t'):
            key = row['function_id']
            if key in seen:
                continue
            seen[key] = (row['archive'], int(row['offset']), int(row['size']), row['sha256'], row['name'])
    files = {}
    matched_after_projection = 0
    for key, (rel, offset, size, expected_sha, name) in sorted(seen.items()):
        if rel not in files:
            files[rel] = (native / rel).read_bytes()
        blob = files[rel][offset:offset + size]
        if sha256(blob).hexdigest() != expected_sha:
            raise ValueError(f'archive reflection digest mismatch for {name}')
        tahoe_raw = agree([v.run(blob, buffered=True) for v in pair], name)
        tahoe_obj = json.loads(tahoe_raw)
        golden_obj = json.loads((gg_json / f'{key}.json').read_bytes())
        # Project Golden Gate's two new trailing null KernelFunction fields to verify exact equality.
        for node in golden_obj['nodes']:
            if node['node_type'] == 'KernelFunction':
                if node['node'].get('persistent') is not None or node['node'].get('forward_progress_usage') is not None:
                    raise ValueError(f'Golden Gate archive reflection {name} populates new KernelFunction fields')
                del node['node']['persistent']
                del node['node']['forward_progress_usage']
        if json.dumps(tahoe_obj) != json.dumps(golden_obj):
            raise ValueError(f'wire-compatibility mismatch for {name}')
        matched_after_projection += 1
    return dict(distinct_reflections=len(seen), wire_compatible=matched_after_projection)


def compare(root, archive=None, output=None):
    pair, tahoe_schema, kinds, fields, missing, counts = measure_tahoe(root)
    golden_schema = json.loads(Path(__file__).with_name('airr_schema.json').read_bytes())
    diff = diff_schemas(tahoe_schema, golden_schema)
    compat = verify_archive_wire_compat(pair, archive) if archive else None
    report = dict(
        tahoe_build='25G83/25G342',
        golden_build=golden_schema['build'],
        tahoe_images=tahoe_schema['images'],
        golden_images=golden_schema['images'],
        unknown_probes=len(missing),
        tahoe_field_kinds=dict(counts),
        diff=diff,
        archive_wire_compat=compat,
        printers={v.label: dict(sha256=v.digest, root=hex(v.spec['root']), node=hex(v.spec['node']),
                                auth_patched=v.auth_patched, calls=dict(v.calls)) for v in pair},
    )
    if output:
        output.mkdir(parents=True, exist_ok=False)
        with (output / 'tahoe-airr-schema.json').open('x', encoding='utf8', newline='\n') as fp:
            json.dump(tahoe_schema, fp, indent=2)
            fp.write('\n')
        with (output / 'tahoe-fields.tsv').open('x', encoding='utf8', newline='') as fp:
            writer = csv.writer(fp, delimiter='\t', lineterminator='\n')
            writer.writerow('tag type slot vtable_offset key default arm_pc intel_pc'.split())
            writer.writerows(fields)
        with (output / 'report.json').open('x', encoding='utf8', newline='\n') as fp:
            json.dump(report, fp, indent=2)
            fp.write('\n')
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path, help='macos-26-27 splice root')
    parser.add_argument('--archive', type=Path, help='compiler-decompilation root for 252 archive wire-compat checks')
    parser.add_argument('--output', type=Path, help='fresh output directory for schema, field table and diff report')
    args = parser.parse_args()
    res = compare(args.root, args.archive, args.output)
    print(json.dumps(res, indent=2))
