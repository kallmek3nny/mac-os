#!/usr/bin/env python3
"""Recover versioned AIR function names, generic IDs and intersection declarations from 26B131."""

import argparse
from collections import Counter, defaultdict
import gzip
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

import capstone as cs

from compiler_recovery import ARM, ROSETTA, SURVEYS
from instruction_map import kc


# Bit order in getIntersectionResultFunctionDeclaration's third argument.
FEATURES = ('intersection_function_buffer', 'instancing', 'multi_level_instancing',
            'triangle_data', 'curve_data', 'world_space_data', 'user_data',
            'primitive_motion', 'instance_motion', 'extended_limits')
# The requirement is a mask of alternatives. Instance IDs support either mode.
KINDS = (('release', 0), ('get_type', 0), ('get_distance', 0), ('get_geometry_id', 0),
         ('get_primitive_id', 0), ('get_ray_origin', 0), ('get_ray_direction', 0),
         ('get_ray_min_distance', 0), ('get_primitive_data', 0), ('get_function_id', 1),
         ('get_instance_count', 4), ('get_instance_id', 6), ('get_user_instance_id', 6),
         ('get_triangle_barycentric_coord', 8), ('is_triangle_front_facing', 8),
         ('get_curve_parameter', 16), ('get_object_to_world_transform', 32),
         ('get_world_to_object_transform', 32))
GENERIC_COUNT = 22282


def declaration_name(kind, mask):
    """Return the name for an observed feature combination, or None if absent."""
    if not 0 <= kind < len(KINDS) or not 0 <= mask < 1 << len(FEATURES):
        raise ValueError('unknown intersection result kind or feature bit')
    family, required = KINDS[kind]
    if (mask & 6 == 6 or (mask & 64 and not mask & 1) or
            (mask & 0x120 and not mask & 6) or (required and not mask & required)):
        return None
    parts = [feature for bit, feature in enumerate(FEATURES) if mask & (1 << bit)]
    return '.'.join(['air', family + '_intersection_result', *parts])


def intersection_names():
    return {name: (kind, mask) for kind in range(len(KINDS)) for mask in range(1 << len(FEATURES))
            if (name := declaration_name(kind, mask)) is not None}


def version_key(version):
    return tuple(map(int, version.split('.')))


class Compiler:
    """The two pinned splices keep different dyld pointer encodings."""

    def __init__(self, image, survey):
        self.data = image.read_bytes()
        self.digest = sha256(self.data).hexdigest()
        symbols = survey.read_bytes()
        if self.digest not in SURVEYS or sha256(symbols).hexdigest() != SURVEYS[self.digest]:
            raise ValueError('requires a matched 26B131 GPUCompilerImpl splice and symbol survey')
        self.arm = self.digest == ARM
        self.segments = kc.parse_image(self.data, 0)['segments']
        self.decoder = (cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM) if self.arm else
                        cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64))
        self.decoder.detail = True
        routines = defaultdict(dict)
        for name, address in json.loads(symbols)['symbols']:
            match = re.search(r'AIRFunctionInfo(\d+d\d+)(C1E|12isOverloaded|28getFunctionIDForGenericAIRID|'
                              r'28getGenericAIRIDForFunctionID)', name)
            if match:
                routines[match[1].replace('d', '.')][match[2]] = address
        if len(routines) != 13 or any(len(group) != 4 for group in routines.values()):
            raise ValueError('incomplete AIRFunctionInfo method set')
        self.profiles = {v: self.profile(routines[v]) for v in sorted(routines, key=version_key)}

    def offset(self, address, size):
        for seg in self.segments:
            delta = address - seg['vmaddr']
            if 0 <= delta and delta + size <= seg['filesize']:
                off = seg['fileoff'] + delta
                if off + size <= len(self.data):
                    return off
        raise ValueError(f'unmapped compiler data at {address:#x}')

    def pointer(self, slot):
        low, = struct.unpack_from('<I', self.data, self.offset(slot, 8))
        return low + (0x180000000 if self.arm else 0x7ffb00000000)

    def profile(self, routines):
        def instructions(pc):
            pos = self.offset(pc, 88)
            return list(self.decoder.disasm(self.data[pos:pos+88], pc))

        def reference(seq, index):
            ins = seq[index]
            if self.arm:
                add = seq[index+1]
                if (ins.mnemonic != 'adrp' or add.mnemonic != 'add' or
                        ins.operands[0].reg != add.operands[1].reg):
                    raise ValueError(f'bad page-relative reference at {ins.address:#x}')
                return ins.operands[1].imm + add.operands[2].imm
            if ins.mnemonic != 'lea' or ins.operands[1].mem.base != cs.x86.X86_REG_RIP:
                raise ValueError(f'bad RIP-relative reference at {ins.address:#x}')
            return ins.address + ins.size + ins.operands[1].mem.disp

        ctor = instructions(routines['C1E'])
        names = reference(ctor, 3 if self.arm else 10)
        count = ctor[9 if self.arm else 12].operands[1].imm
        vtable = reference(ctor, 13 if self.arm else 15) + (16 if self.arm else 0)
        profile = dict(names=names, count=count, vtable=vtable, ctor=routines['C1E'])
        for label, slot, key in (('overloaded', 0x28, '12isOverloaded'),
                                 ('from_generic', 0x40, '28getFunctionIDForGenericAIRID'),
                                 ('to_generic', 0x48, '28getGenericAIRIDForFunctionID')):
            pc = self.pointer(vtable + slot)
            if pc != routines[key]:
                raise ValueError(f'virtual method mismatch at {vtable + slot:#x}')
            profile[label + '_pc'] = pc
            profile[label] = reference(instructions(pc), 2 if self.arm else 4 if slot == 0x28 else 5)
        return profile

    def functions(self, version):
        profile = self.profiles[version]
        count = profile['count']
        self.offset(profile['names'], count * 8)
        bitmap = self.offset(profile['overloaded'], (count >> 3) + 1)
        forward = struct.unpack_from(f'<{GENERIC_COUNT}I', self.data,
                                     self.offset(profile['from_generic'], GENERIC_COUNT * 4))
        reverse = struct.unpack_from(f'<{count}I', self.data, self.offset(profile['to_generic'], count * 4))
        if sum(bool(value) for value in forward) != count:
            raise ValueError(f'{version} forward table is not one-to-one')
        previous = ''
        for local, generic in enumerate(reverse, 1):
            if not 1 <= generic <= GENERIC_COUNT or forward[generic-1] != local:
                raise ValueError(f'{version} inconsistent generic mapping for {local}')
            address = self.pointer(profile['names'] + (local-1)*8)
            offset = self.offset(address, 1)
            name = self.data[offset:self.data.index(0, offset, offset+256)].decode('ascii')
            if not name.startswith('air.') or name <= previous:
                raise ValueError(f'{version} invalid name order at {local}')
            previous = name
            overloaded = bool(self.data[bitmap + (local >> 3)] & (1 << (local & 7)))
            yield (generic, local, name, overloaded)


def catalog(arm, rosetta):
    """Compare all local IDs in both binaries before publishing the version joins."""
    if arm.digest != ARM or rosetta.digest != ROSETTA or arm.profiles.keys() != rosetta.profiles.keys():
        raise ValueError('expected matching arm64e and Rosetta compilers')
    expected = intersection_names()
    functions = defaultdict(dict)
    counts = {}
    for version in arm.profiles:
        totals = Counter()
        for left, right in zip(arm.functions(version), rosetta.functions(version), strict=True):
            if left != right:
                raise ValueError(f'AIR {version} mismatch: {left} vs {right}')
            generic, local, name, overloaded = left
            functions[generic][version] = (local, name, overloaded)
            totals['functions'] += 1
            totals['overloaded'] += overloaded
            totals['intersection_results'] += name in expected
        counts[version] = dict(totals)
    rows = []
    for generic in range(1, GENERIC_COUNT+1):
        variants = functions[generic]
        local, name, _ = variants['2.9']
        if local != generic:
            raise ValueError('unexpected AIR 2.9 numbering')
        row = dict(generic=generic, name=name, versions={})
        for version, (number, spelling, overloaded) in variants.items():
            fields = dict(local=number, overloaded=overloaded)
            if spelling != name:
                fields['name'] = spelling
            row['versions'][version] = fields
        if name in expected:
            kind, mask = expected.pop(name)
            row.update(kind=kind, mask=mask)
        elif '_intersection_result' in name:
            raise ValueError(f'unmodelled intersection function {name}')
        rows.append(row)
    if expected:
        raise ValueError(f'{len(expected)} predicted names missing from compiler')
    return dict(images={arm.digest: arm.profiles, rosetta.digest: rosetta.profiles},
                versions=counts, features=FEATURES, functions=rows)


def query(catalog, version, *, name=None, generic=None, local=None):
    """Select the compiler's exact base spelling for one version."""
    if sum(v is not None for v in (name, generic, local)) != 1:
        raise ValueError('choose one name, generic ID or local ID')
    if version not in catalog['versions']:
        raise ValueError(f'unknown AIR version {version}')
    for row in catalog['functions']:
        fields = row['versions'].get(version)
        if not fields:
            continue
        spelling = fields.get('name', row['name'])
        if name == spelling or local == fields['local'] or generic == row['generic']:
            result = dict(version=version, generic=row['generic'], local=fields['local'],
                          name=spelling, overloaded=fields['overloaded'])
            if 'kind' in row:
                result.update(kind=row['kind'], mask=hex(row['mask']),
                              features=[f for i, f in enumerate(catalog['features']) if row['mask'] & (1 << i)])
            return result
    return None


def resolve(index, version, spelling):
    """Match the longest registered prefix and the compiler's overload discriminator."""
    prefix = spelling
    while prefix.startswith('air.'):
        entry = query(index, version, name=prefix)
        if entry:
            suffix = spelling[len(prefix):]
            if entry['overloaded'] != bool(suffix):
                return None
            return dict(entry, suffix=suffix)
        prefix = prefix.rpartition('.')[0]
    return None


def library_calls(index, paths):
    """Bind direct AIR calls to the original MTLB records, retaining each call's location."""
    from llvmlite import binding
    from metallib_air import modules

    libraries = []
    resolved = {}
    for path in paths:
        data = path.read_bytes()
        records = []
        for name, kind, offset, payload in modules(data):
            calls = []
            with binding.create_context() as ctx, binding.parse_bitcode(payload, context=ctx) as module:
                match = re.fullmatch(r'air64_v(\d)(\d+)-apple-.+', module.triple)
                if not match:
                    raise ValueError(f'unrecognized AIR target {module.triple}')
                version = '.'.join(match.groups())
                declarations = {fn.name for fn in module.functions if fn.is_declaration}
                for fn in module.functions:
                    if fn.is_declaration:
                        continue
                    for block_number, block in enumerate(fn.blocks):
                        for ordinal, instruction in enumerate(block.instructions):
                            if instruction.opcode not in ('call', 'invoke', 'callbr'):
                                continue
                            callee = list(instruction.operands)[-1].name
                            if not callee.startswith('air.') or callee not in declarations:
                                continue
                            key = (version, callee)
                            if key not in resolved:
                                result = resolve(index, version, callee)
                                if not result:
                                    raise ValueError(f'unresolved AIR {version} function {callee}')
                                resolved[key] = result
                            calls.append([fn.name, block_number, ordinal, callee])
            records.append(dict(name=name, kind=kind, version=version, offset=offset,
                                size=len(payload), sha256=sha256(payload).hexdigest(), calls=calls))
        if not records:
            raise ValueError(f'no AIR modules in {path}')
        libraries.append(dict(source=path.name, sha256=sha256(data).hexdigest(), records=records))
    return dict(columns=['function', 'block_index', 'instruction_index', 'callee'],
                resolved=[dict(result, spelling=spelling) for (_, spelling), result in sorted(resolved.items())],
                libraries=libraries)


def evidence(index, root):
    """Extract a small instruction-level index from the verified 26B131 exports."""
    from instruction_map import instruction_effects, sections
    from metal_coverage import implicit_effect, read_map, rosetta_switch, switch

    result = {}
    for arch, digest, agx_hash, helpers in (
            ('arm64e', ARM, '4efaea768df879f22735f41257d1028dec95a3da2cb30ab243ac99f60222d5c7',
             (0x2286eef18, 0x2287ce02c, 0x2286f0ea4, 0x2286f0f4c, 0x2286f10f8)),
            ('rosetta', ROSETTA, 'd3a5fae7501f2ebf86868d0daaadb7399f6286810d2bd8ed26e19314e6b57a94',
             (0x7ffb15dbe4a2, 0x7ffb15ebe7bc, 0x7ffb15dc42a8, 0x7ffb15dccbb0, 0x7ffb1605a3e2))):
        base = root / ('26B131-' + arch) / 'lowering'
        verified = root / 'verified-instructions-20261213'
        profiles = index['images'][digest]
        wanted = {address for profile in profiles.values() for k, address in profile.items()
                  if k == 'ctor' or k.endswith('_pc')} | set(helpers)
        full = root / 'full-maps-hfzj3_1g' / (digest + '.jsonl.gz')
        compiler = {rec['entry']: rec for rec in read_map(full, digest, 'all-functions') if rec['entry'] in wanted}
        if compiler.keys() != wanted or len(wanted) != 57:
            raise ValueError('missing AIR routines')
        ids = {f['generic'] for f in index['functions'] if 'kind' in f}
        for entry in helpers[2:4]:
            labels = {int(n) for n in re.findall(r'\bcase (\d+):', '\n'.join(compiler[entry]['code']))}
            if labels != ids or len(ids) != 6168:
                raise ValueError(f'decompiled cases disagree with names at {entry:#x}')

        def agx_map(suffix):
            path = verified / f'AGX-yield-{arch}{suffix}.jsonl.gz'
            return {rec['entry']: rec for rec in read_map(path, agx_hash, 'selected')}

        agx = agx_map('')
        corrected = agx_map('-noret')
        if len(agx) != (9 if arch == 'arm64e' else 8) or len(corrected) != 4 or not corrected.keys() <= agx.keys():
            raise ValueError('missing AGX yield routines')
        for entry, record in corrected.items():
            original = agx[entry]['rows']
            if entry == 0x7ffb16982a1e:
                if original[-1][:2] != [0x7ffb16983715, '90']:
                    raise ValueError('unexpected alignment after failure call')
                original = original[:-1]
            if [row[:2] for row in original] != [row[:2] for row in record['rows']]:
                raise ValueError(f'changed AGX instructions at {entry:#x}')
            record['corrected_noreturn'] = True
        agx.update(corrected)
        for filename, records, image_hash in (('libGPUCompilerImpl-32023', compiler, digest),
                                                ('AGXCompilerCore', agx, agx_hash)):
            data = (base / (filename + '.macho')).read_bytes()
            if sha256(data).hexdigest() != image_hash:
                raise ValueError(f'wrong image for {filename}')
            processor, regions = sections(data)
            text = regions[0]
            start, end, offset, _ = text
            counts = Counter(functions=len(records))
            seen = set()
            for entry, record in records.items():
                if not record.get('code') or any('JUMPOUT(' in line for line in record['code']):
                    raise ValueError(f'unresolved listing at {entry:#x}')
                effects = []
                for row in record['rows']:
                    pc, raw, mnemonic, operands, _, lines = row
                    pos = offset + pc - start
                    size = len(raw) // 2
                    if (not start <= pc < pc+size <= end or pc in seen or not mnemonic or
                            data[pos:pos+size].hex() != raw or any(not 1 <= n <= len(record['code']) for n in lines)):
                        raise ValueError(f'inconsistent instruction at {pc:#x}')
                    seen.add(pc)
                    effect = instruction_effects(processor, row)
                    description = implicit_effect((mnemonic + ' ' + operands).strip())
                    if mnemonic == 'ud2':
                        description = 'raise invalid opcode exception'
                    if raw == '660f3a0ac00a' and processor == 'x86_64':
                        description = ('XMM0.low_f32 = ceil(XMM0.low_f32), upper 96 bits unchanged, '
                                       'precision exception suppressed')
                    if description:
                        effect['architectural_effect'] = description
                    if effect['status'] != 'translated' and not description:
                        raise ValueError(f'needs explicit effect at {pc:#x}')
                    counts[effect['status']] += 1
                    counts['linked'] += bool(lines)
                    counts['bytes'] += size
                    effects.append(effect)
                record['effects'] = effects
            counts['instructions'] = len(seen)
            item = dict(sha256=image_hash, totals=counts, functions=records)
            if filename == 'AGXCompilerCore':
                if arch == 'arm64e':
                    table = switch(data, text, 0x22925c660, 0x2292d6de0, 10)
                else:
                    decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
                    decoder.detail = True
                    table = rosetta_switch(decoder, data, text, 0x7ffb169e6ea0, 0x7ffb169e6a09,
                                           10, 0x7ffb169e69fb, 0x7ffb169e69f4)
                    pos = offset + 0x7ffb16983715 - start
                    if data[pos:pos+7] != b'\x90' + bytes(6):
                        raise ValueError('unexpected Rosetta alignment')
                    item['padding'] = [[0x7ffb16983715, 0x7ffb1698371c]]
                if set(table['targets']) - seen:
                    raise ValueError('AGX dispatch target lacks an instruction')
                item['replacement_switch'] = table
            else:
                item['helpers'] = dict(zip(('lookup', 'search', 'any_result', 'specific_result', 'declaration'), helpers))
            result[f'{arch}/{filename}'] = item
    return result


def instruction(index, address):
    for image, item in index.items():
        for record in item['functions'].values():
            if not any(a <= address < z for a, z in record['chunks']):
                continue
            for row, effect in zip(record['rows'], record['effects'], strict=True):
                pc, raw, mnemonic, operands, head, lines = row
                if pc <= address < pc + len(raw)//2:
                    shown = lines if len(lines) <= 20 else lines[:10] + lines[-10:]
                    return dict(image=image, sha256=item['sha256'], entry=hex(record['entry']), name=record['name'],
                                pc=hex(pc), raw=raw, asm=(mnemonic + ' ' + operands).strip(), ida_head=hex(head),
                                lines={n: record['code'][n-1] for n in shown}, omitted=len(lines)-len(shown),
                                effects=effect, corrected_noreturn=record.get('corrected_noreturn', False))
    raise ValueError(f'{address:#x} is outside the selected routines')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    build = commands.add_parser('build')
    for field in ('arm_image', 'arm_survey', 'rosetta_image', 'rosetta_survey', 'output'):
        build.add_argument(field, type=Path)
    find = commands.add_parser('lookup')
    find.add_argument('catalog', type=Path)
    find.add_argument('version')
    by = find.add_mutually_exclusive_group(required=True)
    by.add_argument('--name')
    by.add_argument('--generic', type=lambda s: int(s, 0))
    by.add_argument('--local', type=lambda s: int(s, 0))
    by.add_argument('--call', help='resolve a call spelling, including its overload suffix')
    calls = commands.add_parser('calls')
    calls.add_argument('catalog', type=Path)
    calls.add_argument('output', type=Path)
    calls.add_argument('libraries', type=Path, nargs='+')
    extract = commands.add_parser('evidence')
    extract.add_argument('catalog', type=Path)
    extract.add_argument('root', type=Path, help='directory containing the image and map folders')
    extract.add_argument('output', type=Path)
    inspect = commands.add_parser('instruction')
    inspect.add_argument('evidence', type=Path)
    inspect.add_argument('address', type=lambda value: int(value, 0))
    args = parser.parse_args()
    if args.command == 'instruction':
        with gzip.open(args.evidence, 'rt', encoding='utf8') as stream:
            print(json.dumps(instruction(json.load(stream), args.address), indent=2))
        return
    if args.command == 'evidence':
        result = evidence(json.loads(args.catalog.read_bytes()), args.root)
        with gzip.open(args.output, 'xt', encoding='utf8') as stream:
            json.dump(result, stream, separators=(',', ':'))
        print(json.dumps({key: item['totals'] for key, item in result.items()}))
        return
    if args.command == 'lookup':
        index = json.loads(args.catalog.read_bytes())
        result = (resolve(index, args.version, args.call) if args.call is not None else
                  query(index, args.version, name=args.name, generic=args.generic, local=args.local))
        if result is None:
            parser.error(f'no such registration in AIR {args.version}')
        print(json.dumps(result, indent=2))
        return
    if args.command == 'calls':
        result = library_calls(json.loads(args.catalog.read_bytes()), args.libraries)
        with args.output.open('x', encoding='utf8') as stream:
            json.dump(result, stream, separators=(',', ':'))
        records = [rec for lib in result['libraries'] for rec in lib['records']]
        print(json.dumps(dict(modules=len(records), calls=sum(len(rec['calls']) for rec in records),
                              spellings=len(result['resolved']))))
        return
    result = catalog(Compiler(args.arm_image, args.arm_survey), Compiler(args.rosetta_image, args.rosetta_survey))
    with args.output.open('x', encoding='utf8') as stream:
        json.dump(result, stream, separators=(',', ':'))
    print(json.dumps(result['versions']))


if __name__ == '__main__':
    main()
