#!/usr/bin/env python3
"""Resolve runtime AIR definitions and direct calls in the Tahoe and Golden Gate driver resources."""

import argparse
from collections import Counter, defaultdict
from functools import lru_cache
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

from air_intrinsics import resolve


def runtime_modules(data):
    """Yield (name, wrapper, bitcode, payload) from the packed driver name directory."""
    if len(data) < 4:
        raise ValueError('missing runtime directory')
    count, = struct.unpack_from('<I', data)
    if not 0 < count <= (len(data)-4)//6:
        raise ValueError('invalid runtime entry count')
    pos = 4
    directory = {}
    for _ in range(count):
        end = data.find(b'\0', pos)
        if end <= pos or end + 5 > len(data):
            raise ValueError('missing runtime name or offset')
        name = data[pos:end].decode('utf8')
        if name in directory:
            raise ValueError(f'duplicate runtime symbol {name}')
        directory[name], = struct.unpack_from('<I', data, end+1)
        pos = end+5
    for name, start in directory.items():
        if start != pos or start + 24 > len(data):
            raise ValueError(f'discontinuous wrapper at {name}')
        size, magic, version, offset, length, cpu = struct.unpack_from('<6I', data, start)
        wrapper = start + 4
        pos = wrapper + size
        if (magic, version, offset, cpu) != (0x0b17c0de, 0, 20, 0xffffffff):
            raise ValueError(f'unsupported AIR wrapper for {name}')
        if pos > len(data) or size != (offset + length + 15) & ~15:
            raise ValueError(f'invalid AIR wrapper bounds for {name}')
        body = wrapper + offset
        payload = data[body:body+length]
        if not payload.startswith(b'BC\xc0\xde') or any(data[body+length:pos]):
            raise ValueError(f'invalid bitcode or padding for {name}')
        yield name, wrapper, body, payload
    if pos != len(data):
        raise ValueError('unclaimed bytes after runtime directory')


def analyze(payload, expected):
    from llvmlite import binding
    with binding.create_context() as ctx, binding.parse_bitcode(payload, context=ctx) as module:
        match = re.fullmatch(r'air64_v(\d)(\d+)-apple-.+', module.triple)
        if not match:
            raise ValueError(f'unsupported target {module.triple}')
        functions = [f for f in module.functions if not f.is_declaration]
        globals_ = [g for g in module.global_variables if not g.is_declaration]
        if [obj.name for obj in functions + globals_] != [expected]:
            raise ValueError(f'directory does not identify the sole definition of {expected}')
        counts, calls, indirect = Counter(), [], []
        for function in functions:
            producers = {}
            for block_number, block in enumerate(function.blocks):
                for ordinal, insn in enumerate(block.instructions):
                    producers[insn] = (block_number, ordinal, insn.opcode)
                    counts[insn.opcode] += 1
                    if insn.opcode in ('call', 'invoke', 'callbr'):
                        callee = list(insn.operands)[-1]
                        direct = callee.value_kind == binding.ValueKind.function
                        if not direct:
                            indirect.append((len(calls), callee))
                        calls.append([block_number, ordinal, callee.name if direct else None])
        result = dict(name=expected, triple=module.triple, version='.'.join(match.groups()),
                      kind='function' if functions else 'global', opcodes=counts, calls=calls)
        if indirect:
            result['indirect'] = [dict(call=i, producer=producers.get(value), operand=str(value).strip())
                                  for i, value in indirect]
        return result


def inventory(index, paths):
    """Keep all paths, count each container once and parse each distinct payload once."""
    containers = {}
    modules = {}
    registrations = defaultdict(dict)
    totals = Counter()

    @lru_cache(maxsize=None)
    def identify(version, name):
        if name and name.startswith('air.'):
            registrations[version][name] = resolve(index, version, name)
            return registrations[version][name]
        return None

    for path in sorted(paths):
        data = path.read_bytes()
        if data[:4] in (b'MTLB', b'\xca\xfe\xba\xbe'):
            continue
        digest = sha256(data).hexdigest()
        if digest in containers:
            containers[digest]['sources'].append(str(path))
            continue
        records = []
        for name, wrapper, offset, payload in runtime_modules(data):
            key = sha256(payload).hexdigest()
            if key not in modules:
                modules[key] = analyze(payload, name)
            module = modules[key]
            if name != module['name']:
                raise ValueError('payload shared under inconsistent names')
            version = module['version']
            if version not in index['versions']:
                raise ValueError(f'unknown AIR version {version}')
            totals[module['kind']] += 1
            totals['instructions'] += sum(module['opcodes'].values())
            totals['registered_definitions'] += bool(identify(version, name))
            for _, _, callee in module['calls']:
                if not callee:
                    totals['indirect_calls'] += 1
                elif callee.startswith('air.'):
                    totals['air_calls'] += 1
                    totals['resolved_air_calls'] += bool(identify(version, callee))
                else:
                    totals['other_named_calls'] += 1
            records.append(dict(wrapper=wrapper, offset=offset, size=len(payload), payload=key))
        containers[digest] = dict(sources=[str(path)], records=records)
    if not modules:
        raise ValueError('no runtime AIR containers')
    totals.update(containers=len(containers), distinct_payloads=len(modules),
                  paths=sum(len(info['sources']) for info in containers.values()))
    return dict(totals=totals, containers=containers, modules=modules, registrations=registrations,
                call_columns=['block_index', 'instruction_index', 'callee'])


def bindings(runtime, framework):
    """Join exact call spellings to versioned payloads and keep the driver bundle provenance."""
    candidates = defaultdict(lambda: defaultdict(set))
    for container in runtime['containers'].values():
        bundles = {Path(path.replace('\\', '/')).parts[-4] for path in container['sources']}
        for rec in container['records']:
            key = rec['payload']
            module = runtime['modules'][key]
            if module['kind'] == 'function':
                candidates[module['version'], module['name']][key].update(bundles)
    counts = Counter((rec['version'], call[3]) for lib in framework['libraries']
                     for rec in lib['records'] for call in rec['calls'])
    results = []
    for reg in framework['resolved']:
        k = (reg['version'], reg['spelling'])
        implementations = candidates.get(k, {})
        if implementations:
            results.append(dict(**reg, calls=counts[k],
                                candidates={p: sorted(bundles) for p, bundles in implementations.items()}))
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('catalog', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('roots', type=Path, nargs='+')
    parser.add_argument('--framework', type=Path, help='join an air_intrinsics.py calls report')
    args = parser.parse_args()
    paths = []
    for root in args.roots:
        files = [p for p in root.rglob('*.metallib') if p.is_file()]
        if not files:
            raise ValueError(f'no metallibs under {root}')
        paths.extend(files)
    result = inventory(json.loads(args.catalog.read_bytes()), paths)
    if args.framework:
        result['framework_matches'] = bindings(result, json.loads(args.framework.read_bytes()))
    with args.output.open('x', encoding='utf8') as stream:
        json.dump(result, stream, separators=(',', ':'))
    print(json.dumps(result['totals']))


if __name__ == '__main__':
    main()
