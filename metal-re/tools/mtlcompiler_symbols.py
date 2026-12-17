#!/usr/bin/env python3
"""Compare MTLCompiler 32024 and Metal surveys using JSON and Mach-O load commands only."""

import argparse
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import json
from pathlib import Path
import re
import struct
from uuid import UUID


COMPILER = '/System/Library/PrivateFrameworks/MTLCompiler.framework/Versions/32024/MTLCompiler'
METAL = '/System/Library/Frameworks/Metal.framework/Versions/A/Metal'
BUILDS = ('25G83-arm64e', '25G83-rosetta', '25G342-x86_64h', '26B131-arm64e', '26B131-rosetta')
PAIRS = {
    'arm64e': (BUILDS[0], BUILDS[3]), 'rosetta': (BUILDS[1], BUILDS[4]),
    'intel_to_rosetta': (BUILDS[2], BUILDS[4]), 'tahoe_x86': (BUILDS[1], BUILDS[2]),
    '25G83': (BUILDS[0], BUILDS[1]), '26B131': (BUILDS[3], BUILDS[4]),
}
COLD = re.compile(r'\.cold\.\d+$')
METHODS = (('methods', '-'), ('class_methods', '+'))
PROTOCOLS = ('required_instance', 'required_class', 'optional_instance', 'optional_class')


def check(ok, message):
    if not ok:
        raise ValueError(message)


def macho_header(stream):
    """Read exactly the little-endian dylib header and its load commands."""
    header = stream.read(32)
    check(len(header) == 32, 'truncated Mach-O header')
    magic, cpu, subtype, kind, count, size, _, _ = struct.unpack('<8I', header)
    check(magic == 0xfeedfacf and kind == 6 and 8 * count <= size <= 1 << 20, 'invalid dylib header')
    raw = stream.read(size)
    check(len(raw) == size, 'truncated load commands')
    result = dict(cpu=cpu, subtype=subtype, header_bytes=32 + size,
                  header_sha256=sha256(header + raw).hexdigest(), export_commands=[])
    pos = 0
    sections = {}
    for _ in range(count):
        check(pos + 8 <= size, 'truncated load command')
        cmd, length = struct.unpack_from('<II', raw, pos)
        check(length >= 8 and length % 8 == 0 and pos + length <= size, 'invalid command size')
        data = raw[pos:pos + length]
        pos += length
        if cmd == 0x1b:
            check(length == 24 and 'uuid' not in result, 'bad or duplicate LC_UUID')
            result['uuid'] = str(UUID(bytes=data[8:])).upper()
        elif cmd == 0xd:
            start, = struct.unpack_from('<I', data, 8)
            check(24 <= start < length and b'\0' in data[start:] and 'image' not in result, 'invalid LC_ID_DYLIB')
            result['image'] = data[start:].split(b'\0', 1)[0].decode()
        elif cmd == 0x19:
            segment = data[8:24].rstrip(b'\0')
            address, vmsize = struct.unpack_from('<QQ', data, 24)
            nsects, = struct.unpack_from('<I', data, 64)
            check(72 + nsects * 80 == length, 'invalid segment sections')
            if segment == b'__TEXT':
                check('base' not in result, 'duplicate __TEXT')
                result['base'] = address
            for index in range(nsects):
                name, owner, va, span = struct.unpack_from('<16s16sQQ', data, 72 + 80 * index)
                name = name.rstrip(b'\0').decode()
                check(owner.rstrip(b'\0') == segment, 'unexpected section owner')
                if name == '__text' and segment == b'__TEXT':
                    check('text' not in result and address <= va < va + span <= address + vmsize,
                          'invalid __text extent')
                    result['text'] = [va, span]
                if name in ('__objc_classlist', '__objc_catlist', '__objc_protolist', '__objc_selrefs'):
                    check(span % 8 == 0 and name not in sections, f'invalid {name} pointer table')
                    sections[name] = span // 8
        elif cmd == 2:
            result['symtab_count'], = struct.unpack_from('<I', data, 12)
        elif cmd in (0xb, 0x22, 0x80000022, 0x80000033):
            result['export_commands'].append(hex(cmd))
    check(pos == size and all(k in result for k in ('uuid', 'image', 'base', 'text')), 'incomplete load commands')
    result['pointer_counts'] = sections
    return result


def survey_identity(install, header, inventory, objc):
    """The symbols JSON has no UUID field. Bind it through its sibling and the inventory."""
    identity = header or inventory
    check(identity and identity['image'] == install, f'missing or wrong image for {install}')
    uid = identity['uuid']
    check(str(UUID(uid)).upper() == uid, 'invalid survey UUID')
    check(objc['image'] == install and objc['uuid'] == uid and objc['base'] == identity['base'],
          f'Objective-C UUID, install name or base mismatch for {uid}')
    if inventory:
        check(all(inventory[k] == identity[k] for k in ('uuid', 'image', 'base', 'text')),
              f'inventory / Mach-O mismatch for {uid}')
    if header:
        for table, group in [('__objc_classlist', 'classes'), ('__objc_catlist', 'categories'),
                             ('__objc_protolist', 'protocols')]:
            check(header['pointer_counts'].get(table, 0) == len(objc[group]), f'{uid} {table} count mismatch')
    return identity['text']


def read_image(root, build, install, inventory, read_json):
    directory = root / build
    survey = directory / 'userspace-survey'
    name = install.rsplit('/', 1)[1]
    binary = 'MTLCompiler-32024.macho' if install == COMPILER else 'Metal.macho'
    matches = [p for p in (directory / binary, directory / 'lowering' / binary) if p.is_file()]
    check(len(matches) == 1 or (not matches and build == '25G83-rosetta'), f'{build}: expected one {binary}')
    header = entry = None
    if matches:
        with matches[0].open('rb') as stream:
            header = macho_header(stream)
        header['path'] = matches[0].relative_to(root).as_posix()
        cpu = 0x100000c if build.endswith('-arm64e') else 0x1000007
        check(header['cpu'] == cpu, f'{build}: CPU mismatch')
    if inventory:
        entries = [row for row in inventory['images'] if row['image'] == install]
        check(len(entries) == 1, f'{build}: ambiguous inventory entry for {install}')
        entry = dict(entries[0])
        text, = [s for s in entry['sections'] if s['section'] == '__TEXT,__text']
        entry.update(base=entry['address'], text=[text['address'], text['size']])
    uid = (header or entry)['uuid']
    stem = f'{name}-{uid}'
    objc_path, symbol_path = [survey / f'{stem}.{suffix}.json' for suffix in ('objc', 'symbols')]
    objc = read_json(objc_path)
    va, span = survey_identity(install, header, entry, objc)
    symbols = read_json(symbol_path)
    starts = set(symbols['function_starts'])
    pairs = set(map(tuple, symbols['symbols']))
    check(starts and len(starts) == len(symbols['function_starts']) and
          va <= min(starts) <= max(starts) < va + span, f'{uid}: invalid function starts')
    check(pairs and len(pairs) == len(symbols['symbols']), f'{uid}: duplicate or empty symbols')
    if entry:
        check((entry['objc'], entry['symbols'], entry['objc_stats'], entry['named_symbols'], entry['functions']) ==
              (objc_path.name, symbol_path.name, objc['stats'], len(pairs), len(starts)),
              f'{uid}: survey files disagree with inventory')
    metadata = dict(uuid=uid, image=install, base=objc['base'], text=[va, span], header=header,
                    objc=objc_path.relative_to(root).as_posix(), symbols=symbol_path.relative_to(root).as_posix(),
                    inventory=bool(entry), symbol_rows=len(pairs), distinct_names=len({n for n, _ in pairs}),
                    starts=len(starts), objc_stats=objc['stats'])
    return metadata, pairs, starts, objc


def cpp_member(symbol):
    """Decode the first length-prefixed MTL owner and direct, ordinary member names.

    The exact mangling is the comparison key. Retain C1/C2, D1/D2, nested types
    and templates as separate symbols without calling them ordinary methods.
    """
    match = re.match(r'^__ZN[KVrRO]*(\d+)(MTL.*)', symbol)
    if not match:
        return '', ''
    width, rest = int(match[1]), match[2]
    owner = rest[:width]
    member = re.match(r'^(\d+)(.+)', rest[width:])
    if member:
        length = int(member[1])
        if member[2][length:].startswith('E'):
            return owner, member[2][:length]
    return owner, ''


def compiler_rows(pairs, starts):
    grouped = defaultdict(list)
    for name, address in sorted(pairs):
        grouped[name].append(address)
    rows = {}
    for name, addresses in grouped.items():
        hits = sum(addr in starts for addr in addresses)
        check(hits in (0, len(addresses)), f'ambiguous function label {name}')
        primary = COLD.sub('', name)
        cold = primary != name
        owner, method = '', ''
        scopes = ['symbols']
        if name.startswith('__Z'):
            scopes.append('cpp_names')
            owner, method = cpp_member(primary)
            if hits:
                scopes.append('cpp_starts')
                if cold:
                    check(any(addr in starts for addr in grouped.get(primary, [])), f'orphan cold label {name}')
                    scopes.append('cpp_cold')
                else:
                    scopes.append('cpp_functions')
                    if not name.startswith(('__ZL', '__ZZ')) and '_GLOBAL__N_' not in name and '$_' not in name:
                        scopes.append('cpp_external_form')
                    if owner:
                        scopes.append('mtl_functions')
                    if owner.startswith('MTLCompiler'):
                        scopes.append('compiler_functions')
                if owner == 'MTLCompilerObject':
                    scopes.append('object_cold' if cold else 'object_functions')
                    if method and not cold:
                        scopes.append('object_methods')
            elif owner == 'MTLCompilerObject':
                raise ValueError(f'object symbol missing function start: {name}')
        elif hits and name.startswith(('_MTLCodeGenService', '_MTLSimCompiler')) and not cold:
            scopes.append('c_entry_names')
        elif name.startswith('_objc_msgSend$'):
            scopes.append('message_stubs')
        rows[name] = dict(addresses=addresses, function_start=bool(hits), owner=owner, method=method,
                          scopes=scopes)
    return rows


def objc_rows(objc, pairs, starts):
    stats = objc['stats']
    check(not any(value for key, value in stats.items() if key.endswith('_fail')), 'Objective-C survey failures')
    classes, methods, protocols = {}, {}, {}
    for group in ('classes', 'categories', 'protocols'):
        check(len(objc[group]) == stats[group], f'Objective-C count mismatch for {group}')
        for item in objc[group]:
            name = item['name']
            if group == 'protocols':
                for key in PROTOCOLS:
                    for selector, encoding, _ in item[key]:
                        token = f'{name} {key} {selector}'
                        check(token not in protocols, f'duplicate protocol declaration {token}')
                        protocols[token] = dict(owner=name, encoding=encoding)
                continue
            if group == 'classes':
                check(name not in classes and ('_OBJC_CLASS_$_' + name, item['address']) in pairs,
                      f'Objective-C class symbol mismatch for {name}')
                classes[name] = {k: item[k] for k in ('address', 'superclass', 'instance_start', 'instance_size')}
            else:
                name = f'{item["cls"]}({name})'
            for key, sign in METHODS:
                for selector, encoding, imp in item[key]:
                    token = f'{sign}[{name} {selector}]'
                    check(token not in methods and imp in starts and (token, imp) in pairs,
                          f'unmatched or duplicate Objective-C method {token}')
                    methods[token] = dict(owner=name, category=group == 'categories', encoding=encoding, imp=imp)
    check(len(methods) + len(protocols) == stats['methods'], 'Objective-C method count mismatch')
    check({n.removeprefix('_OBJC_CLASS_$_') for n, _ in pairs if n.startswith('_OBJC_CLASS_$_')} == set(classes),
          'unaccounted Objective-C class symbol')
    return classes, methods, protocols


def status(before, after):
    """Compare exact identities. Relocation alone does not change a method."""
    if before is None:
        return 'added' if after is not None else ''
    if after is None:
        return 'removed'
    if before.get('encoding') != after.get('encoding'):
        return 'encoding_changed'
    if any(before.get(key) != after.get(key) for key in ('superclass', 'instance_start', 'instance_size')):
        return 'layout_changed'
    return 'stable'


def compare(rows, left, right, details=False):
    a, b = rows[left], rows[right]
    changes = defaultdict(list)
    for key in sorted(a.keys() | b.keys()):
        changes[status(a.get(key), b.get(key))].append(key)
    counts = dict(left=len(a), right=len(b), shared=len(a.keys() & b.keys()))
    for kind in ('stable', 'added', 'removed', 'encoding_changed', 'layout_changed'):
        counts[kind] = len(changes[kind])
    if details:
        counts['names'] = {k: v for k, v in changes.items() if v}
    return counts


def check_previous(reference, left, right, images, symbols, methods):
    """Recompute the original comparison using only the selected survey identities."""
    check((reference['left'], reference['right']) == (left.split('-')[0], right.split('-')[0]),
          'wrong comparison builds')
    checks = {}
    for image, install in [('compiler', COMPILER), ('metal', METAL)]:
        item = reference['shared'][install]
        for side, build in [('left', left), ('right', right)]:
            metadata = images[build][image]
            check(item[side + '_uuid'] == metadata['uuid'] and
                  item['objc'][side + '_stats'] == metadata['objc_stats'], f'{build}: comparison UUID or stats')
        a, b = symbols[left][image], symbols[right][image]
        check(sorted(b - a) == item['added_symbols'] and sorted(a - b) == item['removed_symbols'],
              f'{image}: previous symbol changes disagree')
        # The prior JSON uses a different key format and mixes methods with
        # ivars, protocol requirements, properties and class layouts.
        fields = {}
        for build in (left, right):
            fields[build] = {}
            if image == 'metal':
                for token, row in methods[build].items():
                    kind = 'category' if row['category'] else 'class'
                    key = 'class_methods' if token.startswith('+') else 'methods'
                    owner, selector = token[2:-1].split(' ', 1)
                    fields[build][f'{kind} {owner} {key} {selector}'] = [[row['encoding']]]
        x, y = fields[left], fields[right]
        expected = dict(added={k: y[k] for k in y.keys() - x.keys()},
                        removed={k: x[k] for k in x.keys() - y.keys()},
                        changed={k: [x[k], y[k]] for k in x.keys() & y.keys() if x[k] != y[k]})
        for kind, delta in expected.items():
            recorded = {k: v for k, v in item['objc'][kind].items()
                        if re.match(r'^(class|category) \S+ (methods|class_methods) ', k)}
            check(recorded == delta, f'{image}: previous {kind} method records disagree')
        checks[image] = dict(added_symbols=len(b - a), removed_symbols=len(a - b),
                             method_deltas={k: len(v) for k, v in expected.items()})
    return checks


def check_targets(root, build, metadata, pairs, starts, read_json):
    focused = read_json(root / build / 'lowering' / 'MTLCompiler-32024.json')
    check(focused, f'{build}: empty 32024 target list')
    for address, name in focused.items():
        check((name, int(address)) in pairs and int(address) in starts, f'wrong 32024 target {name}')
    # This list also contains targets from 32023, AGXCompilerCore and GPUCompilerImpl.
    targets = read_json(root / f'{build}-compiler-decomp-targets.json')['MTLCompiler']
    sources = Counter()
    selected = set()
    for target in targets:
        source = target['source'].replace('\\', '/').rsplit('/', 1)[-1]
        sources[source] += 1
        if source == Path(metadata['symbols']).name:
            selected.add((target['name'], int(target['address'], 16)))
    check(selected and selected <= pairs, f'{build}: 32024 name/address mismatch in targets')
    check(all((n, a) in selected for n, a in pairs if n.startswith('__ZN17MTLCompilerObject')),
          f'{build}: object missing from target list')
    return dict(focused_starts=len(focused), matched_32024=len(selected), source_counts=dict(sources))


def corroboration(groups, images):
    """Compare exact delta sets across architectures and the two Tahoe x86 layouts."""
    agreements = {}
    for scope, rows in groups.items():
        def changes(pair):
            left, right = (rows[b].keys() for b in PAIRS[pair])
            return right - left, left - right

        arm_added, arm_removed = changes('arm64e')
        x86_added, x86_removed = changes('rosetta')
        agreements[scope] = dict(added_identical=arm_added == x86_added, removed_identical=arm_removed == x86_removed,
                                 added_both=len(arm_added & x86_added), removed_both=len(arm_removed & x86_removed))
    encodings = {}
    for version in ('25G83', '26B131'):
        arm, x86 = (groups['compiler_methods'][b] for b in PAIRS[version])
        differences = Counter()
        changed = 0
        for key in arm.keys() & x86.keys():
            a, b = arm[key]['encoding'], x86[key]['encoding']
            changed += a != b
            if len(a) != len(b):
                differences['unequal_length'] += 1
            else:
                differences.update(f'{x} -> {y}' for x, y in zip(a, b) if x != y)
        encodings[version] = dict(methods_differing=changed, character_differences=dict(differences))
    layouts = []
    for build in PAIRS['tahoe_x86']:
        base = images[build]['compiler']['base']
        layouts.append({(name, address - base) for name, item in groups['symbols'][build].items()
                        if item['function_start'] for address in item['addresses']})
    return dict(build_deltas=agreements, compiler_method_encodings_arm_to_x86=encodings,
                tahoe_x86_named_start_offsets=dict(identical=layouts[0] == layouts[1],
                                                    shared=len(layouts[0] & layouts[1])))


def analyze(root):
    inputs, images, symbols = {}, {}, {}
    compiler, classes, methods, protocols = {}, {}, {}, {}

    def read_json(path):
        data = path.read_bytes()
        inputs[path.relative_to(root).as_posix()] = sha256(data).hexdigest()
        return json.loads(data)

    for build in BUILDS:
        path = root / build / 'userspace-survey' / 'inventory.json'
        inventory = read_json(path) if path.is_file() or build != '26B131-rosetta' else None
        if inventory:
            check(inventory['build'] == build.split('-')[0], f'{build}: wrong inventory build')
        images[build] = {k: inventory[k] for k in ('version', 'architecture', 'source_uuid')} if inventory else {}
        symbols[build] = {}
        for image, install in [('compiler', COMPILER), ('metal', METAL)]:
            meta, pairs, starts, objc = read_image(root, build, install, inventory, read_json)
            images[build][image] = meta
            symbols[build][image] = {name for name, _ in pairs}
            cl, imp, declarations = objc_rows(objc, pairs, starts)
            if install == COMPILER:
                check(not (cl or imp or declarations), f'{build}: unexpected 32024 Objective-C definitions')
                compiler[build] = compiler_rows(pairs, starts)
                if build.endswith('-arm64e'):
                    meta['targets'] = check_targets(root, build, meta, pairs, starts, read_json)
            else:
                check('MTLCompiler' in cl and imp, f'{build}: missing Metal compiler classes')
                classes[build], methods[build], protocols[build] = cl, imp, declarations

    previous = {}
    for arch in ('arm64e', 'rosetta'):
        comparison = read_json(root / f'userspace-comparison-{arch}.json')
        previous[arch] = check_previous(comparison, *PAIRS[arch], images, symbols, methods)

    groups = defaultdict(lambda: {b: {} for b in BUILDS})
    for build in BUILDS:
        for name, row in compiler[build].items():
            for scope in row['scopes']:
                groups[scope][build][name] = row
        for name, row in classes[build].items():
            groups['classes'][build][name] = row
            if 'Compiler' in name:
                groups['compiler_classes'][build][name] = row
        for name, row in methods[build].items():
            groups['methods'][build][name] = row
            if 'Compiler' in row['owner']:
                groups['compiler_methods'][build][name] = row
            if row['owner'] == 'MTLCompiler':
                groups['mtlcompiler_methods'][build][name] = row
            if 'Compile' in row['owner']:
                groups['compile_methods'][build][name] = row
        for name, row in protocols[build].items():
            groups['protocol_methods'][build][name] = row
            if 'Compiler' in row['owner']:
                groups['compiler_protocol_methods'][build][name] = row

    focus = {'object_methods', 'object_cold', 'compiler_methods', 'compiler_classes', 'c_entry_names'}
    comparisons = {}
    for key, (left, right) in PAIRS.items():
        comparisons[key] = dict(left=left, right=right, groups={
            scope: compare(rows, left, right, details=scope in focus and key == 'arm64e')
            for scope, rows in groups.items()})
    for build in BUILDS:
        stats = {scope: len(rows[build]) for scope, rows in groups.items()}
        stats['object_method_spellings'] = len({row['method'] for row in groups['object_methods'][build].values()})
        images[build]['counts'] = stats

    report = dict(
        scope='MTLCompiler 32024 C++ and companion Metal.framework Objective-C definitions',
        visibility='Unknown. The surveys retain name/address pairs without n_type or export flags.',
        evidence='The symbol survey includes generated Objective-C labels. IMP membership also uses function_starts.',
        definitions={
            'cpp_names': 'All distinct __Z names in the UUID-selected 32024 survey',
            'cpp_starts': '__Z names at a surveyed function start, including cold fragments',
            'cpp_functions': 'cpp_starts excluding numbered .cold suffixes',
            'cpp_external_form': 'Spelling filter only. Excludes __ZL, __ZZ, _GLOBAL__N_ and $_ from cpp_functions.',
            'mtl_functions': 'cpp_functions with a length-prefixed outer MTL owner',
            'compiler_functions': 'mtl_functions with an outer owner beginning MTLCompiler',
            'object_functions': 'MTLCompilerObject functions including constructor, destructor and nested symbols',
            'object_methods': 'Direct named MTLCompilerObject methods by exact mangling, preserving overloads',
            'methods': 'Metal class and category implementations keyed by sign, owner and selector',
            'compiler_methods': 'Metal implementations whose owner contains Compiler',
            'compile_methods': 'Metal implementations whose owner contains Compile, including request data',
            'protocol_methods': 'Metal declarations keyed by protocol, requirement kind and selector',
            'layout_changed': 'Class superclass, instance_start or instance_size differs',
            'message_stubs': 'Survey names beginning _objc_msgSend$ in the 32024 image',
            'stable': 'Exact name present on both sides with unchanged encoding or class layout where compared',
            'shared': 'Present on both sides, including changed encodings or layouts',
            'addresses': 'Unslid survey virtual addresses. A name can have multiple addresses.',
        },
        builds=images, comparisons=comparisons, previous_comparisons=previous, json_sha256=inputs,
        corroboration=corroboration(groups, images))
    return report, dict(symbols=compiler, classes=classes, methods=methods, protocols=protocols)


def matrix(kind, records):
    names = sorted(set().union(*(set(rows) for rows in records.values())))
    fields = {'symbols': ('addresses', 'function_start', 'scopes'),
              'classes': ('address', 'superclass', 'instance_start', 'instance_size'),
              'methods': ('imp', 'encoding'), 'protocols': ('encoding',)}[kind]
    yield ['name', 'owner', 'method', *PAIRS, *(f'{b}.{f}' for b in BUILDS for f in fields)]
    for name in names:
        rows = {b: records[b].get(name) for b in BUILDS}
        example = next(row for row in rows.values() if row)
        line = [name, example.get('owner', ''), example.get('method', '')]
        line.extend(status(rows[l], rows[r]) for l, r in PAIRS.values())
        for row in rows.values():
            for field in fields:
                if row is None:
                    line.append('')
                elif field == 'addresses':
                    line.append(','.join(map(hex, row[field])))
                elif field in ('address', 'imp'):
                    line.append(hex(row[field]))
                elif field == 'scopes':
                    line.append(','.join(row[field]))
                else:
                    line.append(row[field])
        yield line


def write_results(directory, report, tables):
    directory.mkdir(parents=True, exist_ok=False)
    hashes = {}
    for kind, records in tables.items():
        path = directory / f'{kind}.tsv'
        with path.open('x', encoding='utf-8', newline='') as stream:
            csv.writer(stream, delimiter='\t', lineterminator='\n').writerows(matrix(kind, records))
        hashes[path.name] = sha256(path.read_bytes()).hexdigest()
    with (directory / 'report.json').open('x', encoding='utf-8', newline='\n') as stream:
        json.dump(dict(report, tsv_sha256=hashes), stream, indent=2, sort_keys=True)
        stream.write('\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('root', type=Path, help='local macos-26-27 tree')
    parser.add_argument('output', type=Path, help='new directory for report.json and comparison matrices')
    args = parser.parse_args()
    try:
        report, tables = analyze(args.root)
        write_results(args.output, report, tables)
        for scope in ('object_methods', 'compiler_methods', 'methods'):
            stats = report['comparisons']['arm64e']['groups'][scope]
            print(scope, {k: v for k, v in stats.items() if k != 'names'})
    except (OSError, ValueError, KeyError, TypeError, struct.error) as exc:
        parser.exit(1, f'{exc}\n')


if __name__ == '__main__':
    main()
