#!/usr/bin/env python3
"""Extract native AGX compute objects from a universal Metal binary archive."""

import argparse
from collections import Counter
from contextlib import redirect_stdout
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

sys.path.append(str(Path(__file__).resolve().parents[2] / 'tools'))
import kc_symbols as kc


AGX_CPU = 0x01000013
AGX_HEADER = re.compile(re.escape(struct.pack('<II', 0xfeedfacf, AGX_CPU)))
FAT_SLICE = struct.Struct('>5I')


def load_commands(data):
    """Walk the commands of a Mach-O already validated by kc.parse_image."""
    count, size = struct.unpack_from('<II', data, 16)
    pos = kc.HEADER_64.size
    for _ in range(count):
        command, length = kc.LOAD_COMMAND.unpack_from(data, pos)
        yield command, data[pos:pos + length]
        pos += length
    if pos != kc.HEADER_64.size + size:
        raise ValueError('load commands do not cover sizeofcmds')


def object_sections(data):
    """Relocatable GPU metadata sections can share a VM address but differ on disk."""
    sections = {}
    for command, raw in load_commands(data):
        if command != kc.LC_SEGMENT_64:
            continue
        count = kc.SEGMENT_64.unpack_from(raw)[9]
        for index in range(count):
            pos = kc.SEGMENT_64.size + index * kc.SECTION_64.size
            name, segment, _, size, offset = kc.SECTION_64.unpack_from(raw, pos)[:5]
            key = (segment.rstrip(b'\0') + b',' + name.rstrip(b'\0')).decode('ascii')
            if key in sections or offset + size > len(data):
                raise ValueError(f'duplicate or out-of-range {key}')
            sections[key] = (offset, size)
    return sections


def universal_slices(data):
    if not data.startswith(b'\xca\xfe\xba\xbe') or len(data) < 8:
        raise ValueError('expected a 32-bit universal Metal archive')
    count, = struct.unpack_from('>I', data, 4)
    table_end = 8 + count * FAT_SLICE.size
    if table_end > len(data):
        raise ValueError('truncated universal slice table')
    previous_end = table_end
    entries = sorted(FAT_SLICE.iter_unpack(data[8:table_end]), key=lambda item: item[2])
    for cpu, subtype, start, size, alignment in entries:
        if alignment > 31 or start % (1 << alignment) or start < previous_end or start + size > len(data):
            raise ValueError('invalid universal slice range')
        previous_end = start + size
        yield cpu, subtype, start, data[start:previous_end]


def agx_slices(data):
    for cpu, subtype, start, image in universal_slices(data):
        if cpu == AGX_CPU:
            yield subtype, start, image


def section_range(image, name, limit):
    section, = [entry for entry in image['sections'] if entry['name'] == name]
    address, size = section['addr'], section['size']
    for seg in image['segments']:
        delta = address - seg['vmaddr']
        if 0 <= delta < seg['filesize'] and delta + size <= seg['filesize']:
            start = seg['fileoff'] + delta
            if start + size <= limit:
                return start, size
    raise ValueError(f'{name} exceeds its file-backed segment')


def compute_objects(data):
    image = kc.parse_image(data, 0)
    if image['cputype'] != AGX_CPU or image['filetype'] != 13:
        raise ValueError('expected an AGX archive image')
    start, size = section_range(image, '__TEXT,__compute', len(data))
    end = start + size
    previous_end = start
    for match in AGX_HEADER.finditer(data, start, end):
        offset = match.start()
        if offset < previous_end or offset % 16:
            continue
        target = kc.parse_image(data, offset)
        if target['filetype'] != 1:
            raise ValueError(f'expected an AGX compute object at {offset:#x}')
        text_start, text_size = section_range(target, '__TEXT,__text', end - offset)
        sections = object_sections(memoryview(data)[offset:end])
        if sections['__TEXT,__text'] != (text_start, text_size):
            raise ValueError(f'inconsistent text offset at {offset:#x}')
        symtab = target['symtab']
        if symtab is None:
            raise ValueError(f'compute object at {offset:#x} has no symbol table')
        extent = max(symtab['stroff'] + symtab['strsize'],
                     symtab['symoff'] + symtab['nsyms'] * kc.NLIST_64.size,
                     *(pos + length for pos, length in sections.values()),
                     *(seg['fileoff'] + seg['filesize'] for seg in target['segments']))
        previous_end = offset + extent
        if previous_end > end:
            raise ValueError(f'compute object at {offset:#x} exceeds the compute section')
        obj = data[offset:previous_end]
        record = {'image': target, 'base': 0}
        symbols = kc.read_symbols(obj, record, [(target['segments'], 0)], False, False)
        text_symbols = {s['name']: s['fileoff'] - text_start for s in symbols
                        if s['section'] == '__TEXT,__text' and s['fileoff'] is not None
                        and text_start <= s['fileoff'] < text_start + text_size}
        if '_agc.main' not in text_symbols:
            raise ValueError(f'compute object at {offset:#x} has no in-range _agc.main')
        yield offset, text_start, obj[text_start:text_start + text_size], text_symbols


def disassemble(code, symbols, gpu, candidates):
    """Render a linear scan and record unsupported words and operands."""
    labels = {}
    for name, offset in symbols.items():
        labels.setdefault(offset, []).append(name)
    offsets = sorted(labels)
    counts = Counter()
    lines = []
    pc = 0
    for limit in offsets + [len(code)]:
        while pc < limit:
            number = gpu.opcode_to_number(code[pc:min(limit, pc + gpu.MAX_OPCODE_LEN)])
            size = min(2, limit - pc)
            if number & 0xffff == 0 and size == 2:
                text = '.short 0x0000'
                counts['zero_words'] += 1
            else:
                text = f'.byte {code[pc:pc + size].hex()}  // unmatched'
                for descriptor in candidates[code[pc]]:
                    if not descriptor.matches(number):
                        continue
                    width = descriptor.decode_size(number)
                    if width < 2 or width % 2 or pc + width > limit:
                        continue
                    try:
                        text = str(descriptor.disassemble(number, pc=pc))
                    except (AssertionError, AttributeError, IndexError, KeyError, ValueError):
                        text = f'.byte {code[pc:pc + size].hex()}  // unsupported operands'
                        continue
                    size = width
                    break
                if text.startswith('.byte'):
                    counts['unresolved_words'] += 1
                else:
                    counts['decoded_lines'] += 1
            lines.append(f'{pc:06x}  {code[pc:pc + size].hex():<22} {text}')
            pc += size
        lines.extend(f'{name}:' for name in labels.get(pc, []))
    return '\n'.join(lines) + '\n', dict(counts)


def capture(source, output, gpu):
    data = source.read_bytes()
    report = {'source': str(source), 'sha256': hashlib.sha256(data).hexdigest(), 'slices': []}
    if gpu:
        # All descriptor widths cover the first byte. Keep their original priority order.
        candidates = [tuple(desc for desc in gpu.instruction_descriptors
                            if (byte & desc.mask & 0xff) == (desc.bits & 0xff))
                      for byte in range(256)]
    for subtype, start, image in agx_slices(data):
        objects = []
        for index, (obj_offset, text_offset, code, symbols) in enumerate(compute_objects(image)):
            offset = start + obj_offset
            stem = f'{subtype:03x}-{offset:08x}'
            binary = f'{stem}.bin'
            row = {'index': index, 'object_offset': offset, 'text_offset': offset + text_offset,
                   'text_size': len(code), 'text_sha256': hashlib.sha256(code).hexdigest(),
                   'text_symbols': symbols, 'binary': binary}
            (output / binary).write_bytes(code)
            if gpu:
                decoder_messages = io.StringIO()
                with redirect_stdout(decoder_messages):
                    asm, counts = disassemble(code, symbols, gpu, candidates)
                messages = decoder_messages.getvalue().splitlines()
                row.update(counts, asm=f'{stem}.asm', decoder_messages=len(messages))
                if messages:
                    asm += '\n' + '\n'.join(f'// Decoder: {message}' for message in messages) + '\n'
                (output / row['asm']).write_text(asm, encoding='utf-8')
            objects.append(row)
        if not objects:
            raise ValueError(f'AGX subtype {subtype:#x} has no validated compute objects')
        report['slices'].append({'subtype': subtype, 'archive_offset': start, 'objects': objects})
    if not report['slices']:
        raise ValueError('archive has no AGX slices')
    (output / 'inventory.json').write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    return sum(len(entry['objects']) for entry in report['slices'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('archive', type=Path)
    parser.add_argument('--out', required=True, type=Path)
    parser.add_argument('--disassemble', action='store_true', help='use the vendored Apple GPU decoder')
    args = parser.parse_args()
    gpu = None
    if args.disassemble:
        sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'sources' / 'applegpu'))
        import applegpu as gpu
    try:
        args.out.mkdir(parents=True, exist_ok=True)
        count = capture(args.archive, args.out, gpu)
    except (OSError, ValueError, struct.error, kc.MachOError) as exc:
        parser.exit(1, f'{args.archive}: {exc}\n')
    print(f'{args.archive.name}: {count} native AGX compute objects')


if __name__ == '__main__':
    main()
