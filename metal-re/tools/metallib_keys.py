#!/usr/bin/env python3
"""Recover 26B131 AIRNT compute keys and verify their descriptor and native ranges."""

import argparse
from collections import Counter, defaultdict
from hashlib import sha256
import json
from pathlib import Path
import struct

from metallib_air import function_records
from metallib_native import AGX_CPU, kc, load_commands, object_sections, universal_slices


NOTE = struct.Struct('<II16sQQ')
PAIR = struct.Struct('<QQ')
MODULE = struct.Struct('<32sQ')
DESCRIPTOR = struct.Struct('<32sQQQ')
OBJECT = struct.Struct('<9I')
HASH_ROW = struct.Struct('<32s32s32s3I I 4I')
TOOLS = {0x402: 2, 0x403: 4, 0x408: 8}


def checked(data, offset, size, section, label):
    start, length = section
    if not (start <= offset < offset + size <= start + length <= len(data)):
        raise ValueError(f'invalid {label} range {offset:#x}+{size:#x}')
    return data[offset:offset + size]


def air_notes(data, image):
    segment, = (s for s in image['segments'] if s['name'] == '__AIR_DATA')
    region = segment['fileoff'], segment['filesize']
    notes = {}
    hash_header = None
    for command, raw in load_commands(data):
        if command == 0x31:  # LC_NOTE
            _, _, owner, offset, size = NOTE.unpack(raw)
            name = owner.rstrip(b'\0').decode('ascii')
            if name in notes or size != PAIR.size:
                raise ValueError(f'unsupported or duplicate {name} note')
            notes[name] = PAIR.unpack(checked(data, offset, size, region, name))
            if name == 'AIR_HASHES':
                hash_header = offset
    for name in ('AIR_METALLIB', 'AIR_MODULE', 'AIR_OBJECT', 'AIR_DESCRIPTOR', 'AIR_HASHES', 'AIR_PIPELINE'):
        if name not in notes:
            raise ValueError(f'missing {name} note')
    return notes, region, hash_header


def hash_paths(data, offset, levels, region):
    """Follow MTLLoader ReadHashTable's child ranges. Offsets are slice-relative."""
    # Only the two-level layout is evidenced by these archives. Each table has
    # an 8-byte header, then 128 bytes per row. A branch selects [begin,end)
    # in the next table. The leaf carries the object and reflection extents.
    if levels != 2:
        raise ValueError(f'unsupported AIR_HASHES depth {levels}')
    tables = []
    for _ in range(levels):
        count, reserved = struct.unpack('<II', checked(data, offset, 8, region, 'hash header'))
        if reserved:
            raise ValueError('unsupported AIR_HASHES header')
        offset += 8
        size = count * HASH_ROW.size
        rows = checked(data, offset, size, region, 'hash table')
        tables.append(list(HASH_ROW.iter_unpack(rows)))
        offset += size
    parents, leaves = tables
    visited = set()
    for parent in parents:
        control, begin, end, _, _ = parent[6:]
        if control & 0x3fffffff or not 0 <= begin < end <= len(leaves):
            raise ValueError('invalid AIR_HASHES child range or branch')
        for index in range(begin, end):
            if index in visited:
                raise ValueError('overlapping AIR_HASHES child ranges')
            visited.add(index)
            leaf = leaves[index]
            if not leaf[6] & 0x3fffffff:
                raise ValueError('expected terminal AIR_HASHES row')
            components = []
            for row in (parent, leaf):
                used = row[6] >> 30
                components.extend(zip(row[3:3 + used], row[:used]))
            yield components, leaf[7:]
    if len(visited) != len(leaves):
        raise ValueError('unreferenced AIR_HASHES leaf')


def function_key(components):
    """MTLHashKey array constructor, restricted to the observed compute tool IDs."""
    if not components or components[0][0] != 0:
        raise ValueError('expected primary bitcode hash')
    mask = 1
    dependencies, tagged = [], []
    for tool, digest in components[1:]:
        if tool == 0 and not tagged:
            dependencies.append(digest)
            mask += 16
        elif tool in TOOLS and not mask & TOOLS[tool]:
            tagged.append(digest)
            mask |= TOOLS[tool]
        else:
            raise ValueError(f'unsupported or misplaced tool {tool:#x}')
    payload = components[0][1] + b''.join(sorted(dependencies)) + b''.join(tagged)
    return mask, sha256(payload).hexdigest()


def rebuild_compute_tables(entries, base):
    """Rebuild the measured compute-only layout with zero compiler/framework IDs.

    Take the module, derived vendor ID and ranges from AIR_OBJECT's joins.
    Do not copy the two hash tables or use their row order. The 26B131
    samples all have distinct primary hashes and one leaf per prefix.
    """
    entries = sorted(entries, key=lambda row: row[0])
    header = struct.pack('<II', len(entries), 0)
    parents, leaves = bytearray(header), bytearray(header)
    zero = bytes(32)
    for i, (primary, vendor, entry) in enumerate(entries):
        parents.extend(HASH_ROW.pack(primary, zero, vendor, 0, 0x402, 0x403,
                                     3 << 30, i, i + 1, 0, 0))
        # buildHashTable selects kind 4 for ordinary compute. emitHashes
        # puts the number of occupied slots in the high two bits.
        leaves.extend(HASH_ROW.pack(zero, zero, zero, 0x408, 0, 0, (1 << 30) | 4,
                                    entry['object_offset'] - base, entry['object_size'],
                                    entry['reflection_offset'] - base, entry['reflection_size']))
    return parents + leaves


def compute_script(script):
    """Read the AIRP FlatBuffer subset in the shipped compute-only archives."""
    def indirect(pos):
        delta, = struct.unpack_from('<I', script, pos)
        if delta < 4 or pos + delta >= len(script):
            raise ValueError('invalid AIRP indirect offset')
        return pos + delta

    def fields(table, widths):
        distance, = struct.unpack_from('<i', script, table)
        vtable = table - distance
        if vtable < 0 or distance == 0:
            raise ValueError('invalid AIRP vtable offset')
        length, size = struct.unpack_from('<HH', script, vtable)
        if length < 4 or length % 2 or size < 4 or vtable + length > len(script) or table + size > len(script):
            raise ValueError('invalid AIRP table size')
        result = {}
        for index in range((length - 4) // 2):
            rel, = struct.unpack_from('<H', script, vtable + 4 + 2 * index)
            if rel:
                if index not in widths or rel < 4 or rel + widths[index] > size:
                    raise ValueError(f'unsupported AIRP field {index} at {table:#x}')
                result[index] = table + rel
        return result

    if script[4:8] != b'AIRP':
        raise ValueError('missing AIRP identifier')
    root = fields(indirect(0), {0: 12, 1: 1, 2: 1, 3: 4})
    if len(root) != 4 or script[root[2]] != 2:
        raise ValueError('expected compute AIRP')
    pipeline = fields(indirect(root[3]), {0: 4, 1: 4})
    if len(pipeline) != 2:
        raise ValueError('incomplete AIRP pipeline')
    text = indirect(pipeline[0])
    length, = struct.unpack_from('<I', script, text)
    name = script[text + 4:text + 4 + length]
    if not name or b'\0' in name or script[text + 4 + length:text + 5 + length] != b'\0':
        raise ValueError('invalid AIRP function name')
    # Both drivers narrow slot 1 to u32 at key+0x38. The reconstructed
    # framework script also contains buffer and required-thread vectors.
    desc = fields(indirect(pipeline[1]), {1: 8, 4: 4, 10: 4})
    maximum = struct.unpack_from('<Q', script, desc[1])[0] if 1 in desc else 0
    if maximum > 0xffffffff:
        raise ValueError('AIRP maximum exceeds compute key width')

    def vector(slot, width, limit):
        if slot not in desc:
            return range(0)
        start = indirect(desc[slot])
        count, = struct.unpack_from('<I', script, start)
        end = start + 4 + count * width
        if count > limit or end > len(script):
            raise ValueError(f'invalid AIRP vector at slot {slot}')
        return range(start + 4, end, width)

    buffers = vector(4, 4, 31)
    threads = vector(10, 8, 3)
    # NativeScript::getHash (0x22854ad30), pipeline arm at 0x228553474.
    # The raw FlatBuffer layout and string length do not enter the digest.
    stream = (b'Air.PipelineScriptAir.Version' + script[root[0]:root[0] + 12]
              + struct.pack('<II', script[root[1]], script[root[2]])
              + b'Air.ComputePipelineDescriptor' + name + b'Air.ComputeFunctionDescriptor')
    # Slots 0..14 at 0x228550e28. Slot 2 defaults to u64(1). Missing
    # nested tables and vectors contribute a four-byte zero each.
    stream += struct.pack('<BQQII', 0, maximum, 1, 0, len(buffers))
    bitmap = 0
    for index, pointer in enumerate(buffers):
        buffer = fields(indirect(pointer), {0: 1})
        mutability = script[buffer[0]] if 0 in buffer else 0
        stream += b'Air.PipelineBufferDescriptor' + struct.pack('<I', mutability)
        if mutability == 1:
            bitmap |= 1 << index
    stream += struct.pack('<IBIBII', 0, 0, 0, 0, 0, len(threads))
    stream += b''.join(script[p:p + 8] for p in threads)
    stream += struct.pack('<IBII', 0, 0, 0, 0)
    # ComputeProgramKey::addToDigest uses tagged differences in this order.
    vendor = sha256()
    if bitmap:
        vendor.update(struct.pack('<HQ', 12, bitmap))
    if maximum:
        vendor.update(struct.pack('<HI', 6, maximum))
    return dict(name=name.decode('utf-8'), maximum=maximum, descriptor_id=sha256(stream).hexdigest(),
                vendor_id=vendor.hexdigest())


def slice_keys(data, subtype, base, library, replay=None, verify_writer=False):
    image = kc.parse_image(data, 0)
    if (image['cputype'], image['filetype']) != (AGX_CPU, 13) or struct.unpack_from('<I', data, 8)[0] != subtype:
        raise ValueError('AGX archive type mismatch')
    notes, region, hash_header = air_notes(data, image)
    sections = object_sections(data)

    def table(name, layout):
        offset, count = notes[name]
        rows = checked(data, offset, count * layout.size, region, name)
        return list(layout.iter_unpack(rows))

    def section(name, offset, size):
        key = '__TEXT,__' + name
        if key not in sections:
            raise ValueError(f'missing {key}')
        return checked(data, offset, size, sections[key], name)

    (_, lib_offset, lib_size, _), = table('AIR_METALLIB', struct.Struct('<16sQQQ'))
    if section('metallib', lib_offset, lib_size) != library:
        raise ValueError('embedded and universal MTLB disagree')
    names = {}
    for name, tags, _, air_size in function_records(library):
        digest = tags.get(b'HASH', b'')
        if air_size or tags.get(b'TYPE') != b'\x02' or len(digest) != 32 or digest in names:
            raise ValueError('expected distinct compute hashes in a metadata-only library')
        names[digest] = name
    modules = table('AIR_MODULE', MODULE)
    descriptors = table('AIR_DESCRIPTOR', DESCRIPTOR)
    objects = table('AIR_OBJECT', OBJECT)
    if not names or len({len(names), len(modules), len(descriptors), len(objects)}) != 1:
        raise ValueError('unsupported AIRNT object cardinality')
    # These slices use the unlabelled type-1 pipeline form. Its second word
    # indexes AIR_OBJECT, and the pipeline and object orders can differ.
    pipelines = table('AIR_PIPELINE', struct.Struct('<II'))
    if sorted(pipelines) != [(1, i) for i in range(len(objects))]:
        raise ValueError('expected one unlabelled compute pipeline per object')
    paths = {}
    for components, ranges in hash_paths(data, *notes['AIR_HASHES'], region):
        if ranges in paths or [tag for tag, _ in components] != [0, 0x402, 0x403, 0x408]:
            raise ValueError('duplicate executable or unsupported compute key components')
        paths[ranges] = components
    if replay is not None:
        replay(data, hash_header, paths)
    entries = []
    writer_inputs = []
    used_desc = set()
    for mod, desc, pos, size, ref, ref_size, ref2, size2, _ in objects:
        if mod >= len(modules) or desc >= len(descriptors) or desc in used_desc:
            raise ValueError('invalid AIR_OBJECT index')
        used_desc.add(desc)
        digest, lib_index = modules[mod]
        name = names.pop(digest, None)
        if lib_index or name is None or (ref, ref_size) != (ref2, size2):
            raise ValueError('unmatched module or reflection')
        ranges = (pos, size, ref, ref_size)
        components = paths.pop(ranges, None)
        if not components or components[0][1] != digest:
            raise ValueError(f'{name}: AIR_HASHES and AIR_OBJECT disagree')
        desc_id, start, length, _ = descriptors[desc]
        script = section('descriptor', start, length)
        decoded = compute_script(script)
        if desc_id.hex() != decoded['descriptor_id']:
            raise ValueError(f'{name}: AIR_DESCRIPTOR digest mismatch')
        if decoded['name'] != name or components[2][1].hex() != decoded['vendor_id']:
            raise ValueError(f'{name}: AIRP name or vendor digest mismatch')
        obj = section('compute', pos, size)
        reflection = section('reflection', ref, ref_size)
        target = kc.parse_image(obj, 0)
        if (target['cputype'], target['filetype']) != (AGX_CPU, 1) or struct.unpack_from('<I', obj, 8)[0] != subtype:
            raise ValueError(f'{name}: unexpected native object type')
        parts = object_sections(obj)
        text, text_size = parts.get('__TEXT,__text', (0, 0))
        ld, ld_size = parts.get('__GPU_LD_MD,__compute', (0, 0))
        encoded = name.encode('utf-8')
        marker = struct.pack('<I', len(encoded)) + encoded + b'\0'
        if (not text_size or marker not in obj[ld:ld + ld_size] or reflection[4:8] != b'AIRR'
                or marker not in reflection):
            raise ValueError(f'{name}: missing native text or metadata name')
        mask, key = function_key(components)
        entries.append(dict(name=name, mask=mask, function_id=key, maximum=decoded['maximum'],
                            components={hex(tag): value.hex() for tag, value in components},
                            descriptor_id=desc_id.hex(), script_offset=base + start, script_size=length,
                            object_offset=base + pos, object_size=size, reflection_offset=base + ref,
                            reflection_size=ref_size, text_offset=base + pos + text, text_size=text_size,
                            text_sha256=sha256(obj[text:text + text_size]).hexdigest()))
        if verify_writer:
            writer_inputs.append((digest, bytes.fromhex(decoded['vendor_id']), entries[-1]))
    if paths or len(set(e['function_id'] for e in entries)) != len(entries):
        raise ValueError('unused hash paths or ambiguous function IDs within slice')
    if verify_writer:
        start = notes['AIR_HASHES'][0]
        end = notes.get('AIR_STRTABLE', (0, 0))[0]
        if rebuild_compute_tables(writer_inputs, base) != checked(data, start, end - start, region, 'AIR_HASHES'):
            raise ValueError(f'AGX subtype {subtype:#x}: rebuilt hash tables differ from archive')
    return entries


def inventory(paths, replay=None, verify_writer=False):
    archives = []
    texts = defaultdict(set)
    maxima = Counter()
    for path in paths:
        data = path.read_bytes()
        slices = list(universal_slices(data))
        libraries = [b for cpu, _, _, b in slices if cpu == 0x01000017]
        if len(libraries) != 1:
            raise ValueError(f'{path}: expected one MTLB slice')
        library = libraries[0]
        native = []
        for cpu, subtype, base, image in slices:
            if cpu != AGX_CPU:
                continue
            entries = slice_keys(image, subtype, base, library, replay, verify_writer)
            for entry in entries:
                texts[entry['function_id']].add(entry['text_sha256'])
                maxima[entry['maximum']] += 1
            native.append(dict(subtype=subtype, offset=base, sha256=sha256(image).hexdigest(), entries=entries))
        if not native:
            raise ValueError(f'{path}: no AGX slices')
        archives.append(dict(source=str(path), sha256=sha256(data).hexdigest(), slices=native))
    summary = dict(archives=len(archives), slices=sum(len(a['slices']) for a in archives),
                   entries=maxima.total(), distinct_keys=len(texts), distinct_texts=len(set().union(*texts.values())),
                   texts_per_key=dict(sorted(Counter(map(len, texts.values())).items())),
                   maxima=dict(sorted(maxima.items())))
    return dict(summary=summary, archives=archives)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archives', nargs='*', type=Path)
    parser.add_argument('--airp', type=Path, help='inspect a standalone compute pipeline script')
    parser.add_argument('--out', type=Path, help='write a new JSON inventory with absolute file offsets')
    parser.add_argument('--replay', type=Path, help='verify with the spliced 26B131 Rosetta Metal image and Unicorn')
    parser.add_argument('--verify-writer', action='store_true',
                        help='rebuild and compare the 26B131 compute-only AIR_HASHES tables')
    args = parser.parse_args()
    try:
        if args.airp:
            if args.archives or args.out or args.replay or args.verify_writer:
                parser.error('--airp takes a standalone script only')
            print(json.dumps(compute_script(args.airp.read_bytes())))
            return
        if not args.archives:
            parser.error('supply a binary archive or --airp')
        replay = None
        if args.replay:
            from replay_metal_keys import MetalReplay
            replay = MetalReplay(args.replay)
        result = inventory(args.archives, replay, args.verify_writer)
        if args.verify_writer:
            result['summary']['verified_writer_slices'] = result['summary']['slices']
        if replay:
            result['summary']['replayed_keys'] = replay.verified
        if args.out:
            with args.out.open('x', encoding='utf-8') as stream:
                json.dump(result, stream, indent=2)
                stream.write('\n')
        print(json.dumps(result['summary']))
    except (OSError, ImportError, ValueError, struct.error, kc.MachOError) as exc:
        parser.exit(1, f'{exc}\n')


if __name__ == '__main__':
    main()
