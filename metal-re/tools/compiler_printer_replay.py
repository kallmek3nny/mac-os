#!/usr/bin/env python3
"""Replay the 26B131 AIRR reflection writers in both GPUCompilerImpl splices."""

import argparse
from collections import Counter
import csv
from hashlib import sha256
import json
from pathlib import Path
import struct

import unicorn as uc
from unicorn import arm64_const as arm, x86_const as x86

from compiler_recovery import ARM, ROSETTA
from compiler_printer import PRINTERS
from instruction_map import kc
from metallib_keys import inventory


ROOT = {ARM: 0x2285bf3e0, ROSETTA: 0x7ffb15c78d58}
SERVICES = {
    ARM: dict(write=0x23010c910, char=0x23010c920, number=0x23010c9b0, wide=0x23010c9d0,
              resize=0x230110d60, release=0x230110fb0, copy=0x2301114e0, length=0x230111590,
              fill=0x230111500, quote=0x228923e78),
    ROSETTA: dict(write=0x7ffb1697175e, char=0x7ffb16971764, number=0x7ffb1697179a,
                  wide=0x7ffb169717a6, resize=0x7ffb16973102, release=0x7ffb169731e0,
                  copy=0x7ffb169733d2, length=0x7ffb16973414, fill=0x7ffb169733de,
                  quote=0x7ffb16033cce),
}
# The first 11 arrays have trailing nulls. The last one is the address space list.
ENUM_RANGES = {
    ARM: ((0x268b3aed0, 0x268b3b060), (0x268b3b9e8, 0x268b3ba40)),
    ROSETTA: ((0x7ffb415e6490, 0x7ffb415e6638), (0x7ffb415f0758, 0x7ffb415f07b0)),
}
AUTH_RANGES = ((0x22843c968, 0x22843c9f8), (0x2285753d4, 0x228575824),
               (0x22859ac4c, 0x22859ae6c), (0x2285bf3e0, 0x2285c2904),
               (0x228603d18, 0x228669e38), (0x22892e35c, 0x22892e8dc))
INPUT, STACK, STREAM, HEAP, OUTPUT, STOP = (0x100000, 0x300000, 0x400000, 0x500000, 0x900000, 0xd00000)


def cstring(vm, ptr):
    out = bytearray()
    while len(out) < 65536:
        chunk = vm.mem_read(ptr + len(out), min(128, 4096 - ((ptr + len(out)) & 4095)))
        if 0 in chunk:
            return bytes(out + chunk[:chunk.index(0)])
        out += chunk
    raise ValueError('unterminated compiler string')


class Printer:
    def __init__(self, image):
        data = image.read_bytes()
        self.digest = sha256(data).hexdigest()
        self.label, self.entry, self.end, *_ = PRINTERS[self.digest]
        self.arm = self.digest == ARM
        self.services = {addr: name for name, addr in SERVICES[self.digest].items()}
        self.calls = Counter()
        self.changes = {}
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
            vm.mem_write(va, data[off:off+length])
        vm.mem_map(INPUT, 0x100000)
        vm.mem_map(STACK-0x100000, 0x100000)
        vm.mem_map(STREAM, 0x1000)
        vm.mem_map(HEAP, 0x400000)
        vm.mem_map(OUTPUT, 0x400000)
        vm.mem_map(STOP, 4096)
        if self.arm:
            for page in {pc & ~4095 for pc in self.services if pc >= 0x230000000}:
                vm.mem_map(page, 4096)
            for start, end in AUTH_RANGES:
                raw = vm.mem_read(start, end-start)
                for i in range(0, len(raw), 4):
                    word = raw[i:i+4].hex()
                    if word in ('7f2303d5', 'ff2303d5', 'ff0f5fd6'):
                        self.changes[hex(start+i)] = word
                        vm.mem_write(start+i, ret if word == 'ff0f5fd6' else bytes.fromhex('1f2003d5'))
        # Restore just the dyld chained pointers read by the enum printers.
        base = 0x180000000 if self.arm else 0x7ff800000000
        for a, b in ENUM_RANGES[self.digest]:
            for slot in range(a, b, 8):
                raw, = struct.unpack('<Q', vm.mem_read(slot, 8))
                if not raw:
                    continue
                target = base + (raw & 0x3ffffffff)
                name = cstring(vm, target).decode('ascii')
                if not name.isidentifier():
                    raise ValueError(f'bad enum at {slot:#x}')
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
            cursor, = struct.unpack('<Q', vm.mem_read(STREAM+32, 8))
            if not OUTPUT <= cursor <= STOP-len(body):
                raise ValueError('stream overflow')
            if body:
                vm.mem_write(cursor, body)
            vm.mem_write(STREAM+32, struct.pack('<Q', cursor+len(body)))
        elif kind == 'quote':
            dest, src = (vm.reg_read(arm.UC_ARM64_REG_X8), a) if self.arm else (a, b)
            text = cstring(vm, src).decode('utf8') if src else ''
            quoted = json.dumps(text, ensure_ascii=False).replace('/', '\\/').encode('utf8')
            length = len(quoted)
            if length <= 22:
                data = quoted.ljust(23, b'\0') + bytes([length]) if self.arm else \
                       (bytes([length*2])+quoted).ljust(24, b'\0')
            else:
                if self.next_string + length >= OUTPUT:
                    raise ValueError('temporary string arena exhausted')
                vm.mem_write(self.next_string, quoted+b'\0')
                capacity = (length + 16) & ~15
                words = ((self.next_string, length, capacity | 1 << 63) if self.arm
                         else (capacity | 1, length, self.next_string))
                data = struct.pack('<3Q', *words)
                self.next_string += capacity
            vm.mem_write(dest, data)
            result = dest
        elif kind == 'resize':
            length = vm.mem_read(a + (23 if self.arm else 0), 1)[0]
            if not self.arm:
                length >>= 1
            if b > 22 or length > 22 or n not in (0, 32):
                raise ValueError('expected a short indentation string')
            if b > length:
                vm.mem_write(a + length + (0 if self.arm else 1), bytes([n])*(b-length))
            vm.mem_write(a + (23 if self.arm else 0), bytes([b if self.arm else b*2]))
            vm.mem_write(a + b + (0 if self.arm else 1), b'\0')
        elif kind == 'length':
            result = len(cstring(vm, a))
        elif kind in ('copy', 'fill'):
            if n > 0x100000:
                raise ValueError('unexpected string copy')
            vm.mem_write(a, bytes(vm.mem_read(b, n)) if kind == 'copy' else bytes([b & 255])*n)
        elif kind != 'release':
            raise ValueError(kind)
        vm.reg_write(self.result, result)

    def run(self, blob, node=None, buffered=False):
        vm = self.vm
        vm.context_restore(self.initial)
        self.next_string = HEAP
        if len(blob) > 0x100000:
            raise ValueError('reflection too large')
        if node is None:
            if blob[4:8] != b'AIRR':
                raise ValueError('expected AIRR')
            ptr, = struct.unpack_from('<I', blob)
            entry = ROOT[self.digest]
        else:
            ptr, entry = node, self.entry
        if not 0 <= ptr <= len(blob)-4:
            raise ValueError('root outside reflection')
        vm.mem_write(INPUT, blob)
        vm.mem_write(STREAM+24, struct.pack('<QQ', STOP if buffered else OUTPUT, OUTPUT))
        vm.reg_write(self.args[0], INPUT+ptr)
        vm.reg_write(self.args[1], STREAM)
        if self.arm:
            vm.reg_write(self.sp, STACK-16)
            vm.reg_write(arm.UC_ARM64_REG_LR, STOP)
        else:
            vm.reg_write(self.sp, STACK-8)
            vm.mem_write(STACK-8, struct.pack('<Q', STOP))
        try:
            vm.emu_start(entry, STOP, count=5000000)
        except uc.UcError as exc:
            raise ValueError(f'{self.label} at {vm.reg_read(self.pc):#x}: {exc}') from exc
        end, = struct.unpack('<Q', vm.mem_read(STREAM+32, 8))
        if vm.reg_read(self.pc) != STOP or not OUTPUT < end < STOP:
            raise ValueError('incomplete printer run')
        return bytes(vm.mem_read(OUTPUT, end-OUTPUT))


def node_blob(tag):
    # Two-field union with its payload pointing to a real empty table.
    return struct.pack('<4HiII2Hi', 8, 12, 4, 8, 8, tag, 8, 4, 4, 4)


def printers(archive):
    root = archive/'Instruction-maps-20261213'
    return [Printer(root/f'26B131-{arch}'/'lowering'/'libGPUCompilerImpl-32023.macho')
            for arch in ('arm64e', 'rosetta')]


def agree(values, case):
    first, second = values
    if first != second:
        raise ValueError(f'printer disagreement for {case}')
    return first


def schema(archive, pair):
    names = []
    for arch in ('arm64e', 'rosetta'):
        image = archive/'Instruction-maps-20261213'/f'26B131-{arch}'/'lowering'/'libGPUCompilerImpl-32023.macho'
        data = image.read_bytes()
        start = data.index(b'\0NONE\0FragmentFunction\0')+1
        stop = data.index(b'\0MeshEmulationFragmentAnalysisResult\0', start)
        names.append(data[start:data.index(b'\0', stop+1)].decode('ascii').split('\0'))
    expected = agree(names, 'type names')
    agree([v.enums for v in pair], 'enum strings')
    reads = {v.label: [] for v in pair}

    def log(vm, access, addr, size, value, printer):
        reads[printer.label].append((vm.reg_read(printer.pc), addr-INPUT-20, size))

    hooks = [v.vm.hook_add(uc.UC_HOOK_MEM_READ, log, user_data=v, begin=INPUT+24, end=INPUT+83) for v in pair]
    # Sparse pages used by the comparison trees and relative switch tables.
    pages = [0, 1, *range(0x20, 0x25), *range(0x40, 0x49), *range(0x80, 0x86)]
    candidates = {page*4096+i for page in pages for i in range(64)}
    candidates.update((page*4096-1) & 0xffffffff for page in pages)
    candidates.update((0x80000000, 0x7fffffff, 0x86000))
    kinds, fields, missing = {}, [], []
    for tag in sorted(candidates):
        # The 64-byte payload vtable is present with every slot absent. The
        # reader must consult the corresponding halfword to select a default.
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
            if [(offset, size) for _, offset, size in trace] != [(4+2*i, 2) for i in range(len(defaults))]:
                raise ValueError(f'unexpected vtable reads for {name}')
        for i, (key, default) in enumerate(defaults.items()):
            fields.append((hex(tag), name, i, 4+2*i, key, json.dumps(default),
                           *(hex(reads[v.label][i][0]) for v in pair)))
    for v, hook in zip(pair, hooks):
        v.vm.hook_del(hook)
    if [obj['node_type'] for obj in kinds.values()] != expected or len(set(expected)) != len(expected):
        raise ValueError('tag inventory differs from the compiler string sequence')
    for tag in kinds:
        short = agree([v.run(node_blob(tag), 8) for v in pair], hex(tag))
        if json.loads(short) != kinds[tag]:
            raise ValueError('absent slot and short vtable defaults differ')
    return kinds, fields, missing


def flat_nodes(blob):
    """Decode the AIRR vector and union tags independently from the printer."""
    def get(fmt, at):
        if at < 0 or at + struct.calcsize(fmt) > len(blob):
            raise ValueError('truncated AIRR record')
        return struct.unpack_from(fmt, blob, at)[0]

    def indirect(at):
        offset = get('<I', at)
        if offset < 4 or at+offset > len(blob)-4:
            raise ValueError('bad AIRR offset')
        return at+offset

    def field(table, slot):
        vt = table-get('<i', table)
        length = get('<H', vt)
        if length % 2 or length < 6+slot*2 or vt+length > len(blob):
            raise ValueError('missing AIRR slot')
        offset = get('<H', vt+4+slot*2)
        if offset < 4 or offset+4 > get('<H', vt+2):
            raise ValueError('bad AIRR field')
        return table+offset

    if blob[4:8] != b'AIRR':
        raise ValueError('expected AIRR reflection')
    vector = indirect(field(indirect(0), 1))
    count = get('<I', vector)
    if not count or vector+4+4*count > len(blob):
        raise ValueError('invalid AIRR node count')
    return [get('<I', field(indirect(vector+4+i*4), 0)) for i in range(count)]


def validate(text, name, tags, kinds):
    obj = json.loads(text)
    nodes = obj['nodes']
    if obj['kernel_functions'] != [{'id': 0}] or len(nodes) != len(tags):
        raise ValueError('unexpected kernel or node count')
    for tag, node in zip(tags, nodes):
        ref = kinds[tag]
        if node['node_type'] != ref['node_type'] or list(node['node']) != list(ref['node']):
            raise ValueError(f'node or field order mismatch for {tag:#x}')
    kernel = nodes[0]
    if kernel['node_type'] != 'KernelFunction' or kernel['node']['name'] != name:
        raise ValueError('kernel name mismatch')
    args = []
    for ref in kernel['node']['arguments'] or []:
        index = ref['id']
        if not 0 < index < len(nodes) or not nodes[index]['node_type'].endswith('Arg'):
            raise ValueError('invalid argument reference')
        arg = nodes[index]
        args.append((index, arg['node_type'], arg['node']))
    return args


def table(path, columns, rows):
    with path.open('x', encoding='utf8', newline='') as stream:
        writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
        writer.writerow(columns.split())
        writer.writerows(rows)


def save(path, obj):
    with path.open('x', encoding='utf8', newline='\n') as out:
        json.dump(obj, out, indent=2)
        out.write('\n')


def replay(archive, output):
    pair = printers(archive)
    kinds, fields, missing = schema(archive, pair)
    output.mkdir()
    table(output/'fields.tsv', 'tag type slot vtable_offset key default arm_pc rosetta_pc', fields)
    save(output/'defaults.json', {hex(k): v for k, v in kinds.items()})
    save(output/'unrecognized.json', missing)
    native = archive/'26B131-arm64e'/'lowering'/'native-shaders'
    objects = archive/'Instruction-maps-20261214'/'Decompiled'/'26B131-ShaderCache'/'objects.tsv'
    if sha256(objects.read_bytes()).hexdigest() != 'e2845bb9534f78e4ff990b5a8f0c76e178a6f33ced34371bce27836cc8c05f1b':
        raise ValueError('wrong compute inventory')
    with objects.open(encoding='utf8', newline='') as stream:
        pending = {(row['archive'], int(row['subtype'], 0), row['function_id']): row
                   for row in csv.DictReader(stream, delimiter='\t')}
    source = inventory(sorted(native.rglob('Archive_release*.metallib')))
    records, arguments, unique = [], [], {}
    counts = Counter()
    for group in source['archives']:
        path = Path(group['source'])
        data = path.read_bytes()
        relative = path.relative_to(native).as_posix()
        for sl in group['slices']:
            for entry in sl['entries']:
                name, key = entry['name'], entry['function_id']
                previous = pending.pop((relative, sl['subtype'], key))
                if previous['name'] != name or previous['sha256'] != entry['text_sha256']:
                    raise ValueError('native inventory mismatch')
                offset, size = entry['reflection_offset'], entry['reflection_size']
                blob = data[offset:offset+size]
                digest = sha256(blob).hexdigest()
                if key in unique and unique[key][0] != blob:
                    raise ValueError('different reflection for the same function key')
                unique[key] = blob, name
                records.append((relative, hex(sl['subtype']), name, key, offset, size, digest))
    if pending or len(records) != source['summary']['entries'] or len(unique) != source['summary']['distinct_keys']:
        raise ValueError('incomplete archive inventory')
    table(output/'reflections.tsv', 'archive subtype name function_id offset size sha256', records)
    out = output/'json'
    out.mkdir()
    per_kernel = []
    for i, (key, (blob, name)) in enumerate(sorted(unique.items())):
        tags = flat_nodes(blob)
        text = agree([v.run(blob, buffered=True) for v in pair], name)
        if not i and any(v.run(blob) != text for v in pair):
            raise ValueError('different stream paths')
        args = validate(text, name, tags, kinds)
        counts.update(kinds[t]['node_type'] for t in tags)
        with (out/(key+'.json')).open('xb') as fp:
            fp.write(text)
        per_kernel.append((name, key, len(tags), len(args), len(text), sha256(text).hexdigest()))
        for index, typ, arg in args:
            arguments.append((name, key, index, typ, arg.get('name'), arg.get('type_name'),
                              *(json.dumps(arg.get(k)) for k in ('location_index', 'location_count',
                                 'access_qualifier', 'address_space', 'buffer_size', 'type_size', 'type_align'))))
    table(output/'kernels.tsv', 'name function_id nodes arguments bytes json_sha256', per_kernel)
    table(output/'arguments.tsv', 'kernel function_id node type name type_name location count access address_space '
          'buffer_size type_size type_align', arguments)
    result = dict(build='26B131', native=source['summary'], tags=len(kinds), slots=len(fields),
                  unknown_probes=len(missing), distinct_reflections=len({row[-1] for row in records}),
                  comparisons=len(unique), nodes=counts.total(), node_types=counts, arguments=len(arguments),
                  enum_strings=pair[0].enums, printers={v.label: dict(sha256=v.digest, root=hex(ROOT[v.digest]),
                  node=hex(v.entry), services={k: hex(a) for k, a in SERVICES[v.digest].items()},
                  calls=v.calls, auth_words=v.changes) for v in pair},
                  sha256={f.name: sha256(f.read_bytes()).hexdigest() for f in sorted(output.iterdir()) if f.is_file()})
    save(output/'report.json', result)
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path, help='compiler-decompilation directory')
    parser.add_argument('output', type=Path, help='fresh results directory')
    result = replay(**vars(parser.parse_args()))
    print(json.dumps({k: v for k, v in result.items() if isinstance(v, int)}))
