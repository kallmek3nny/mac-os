#!/usr/bin/env python3
'''
Inventory Metal images and write labeled static disassembly and Objective-C ABI dumps.
The input stays read-only. `compare` reports named ABI and byte-level changes.
'''

import argparse
from collections import defaultdict
import hashlib
import json
import mmap
from pathlib import Path
import re
import struct
import sys
import uuid

import dyldcache as dc
import objc_dump as od

sys.path.append(str(Path(__file__).resolve().parents[2] / 'tools'))
import kc_symbols as kc


USER_IMAGE = re.compile(
    r'/(?:[^/]*(?:Metal|GPUCompiler|MTLCompiler|MTLGPUDebug|MTLSim|MTLDriver|AMDMTL|AGX|'
    r'IOAccelerator|IOGPU|GPUInfo|GPUWrangler)[^/]*\.(?:framework|bundle)/|'
    r'lib(?:air|Metal|MTL|GPUSupport)[^/]*\.dylib$)', re.IGNORECASE,
)
KERNEL_ENTRY = re.compile(r'AGX|IOGPU|IOAccelerator|GPUWrangler|Graphics|Radeon|AMD.*(?:Controller|Framebuffer)',
                          re.IGNORECASE)
PROCESSOR = {0x01000007: 'x86_64', 0x0100000c: 'arm64'}
SLICE_TYPES = {'arm64': (0x0100000c, 0), 'arm64e': (0x0100000c, 2),
               'x86_64': (0x01000007, 3), 'x86_64h': (0x01000007, 8)}
INSTRUCTION_FLAGS = 0x80000400
DIRECT_BRANCH = re.compile(r'(?:j[a-z]+|call|b(?:l|\.[a-z]+)?)$')
RTKIT_ENTRY = struct.Struct('<4sIII')


def write_json(path, data):
    temporary = path.with_suffix(path.suffix + '.part')
    temporary.write_text(json.dumps(data, indent=2) + '\n', encoding='utf-8')
    temporary.replace(path)


def section_name(section):
    return f'{section.segname},{section.name}'


def executable_sections(image):
    return [section for section in image.sections if section.size and not section.zerofill
            and section.flags & INSTRUCTION_FLAGS]


def objc_payload(image):
    dumper = od.ObjCDumper(image)
    classes = dumper.all_classes()
    protocols = dumper.all_protocols()
    categories = dumper.all_categories()
    return dict(image=image.path, uuid=image.uuid, base=image.base, scheme=repr(dumper.scheme),
                stats=dumper.stats, classes=classes, protocols=protocols, categories=categories)


def objc_symbols(payload):
    for owner in payload['classes'] + payload['categories']:
        name = owner.get('cls') or owner.get('name') or '?'
        if 'cls' in owner:
            name = f'{name}({owner["name"]})'
        for key, prefix in (('methods', '-'), ('class_methods', '+')):
            for selector, _, address in owner[key]:
                if address:
                    yield (f'{prefix}[{name} {selector}]', address)


def write_disassembly(path, image, sections, symbols, starts, imports):
    import capstone as cs

    processor = PROCESSOR[image.cputype]
    if processor == 'x86_64':
        decoder = cs.Cs(cs.CS_ARCH_X86, cs.CS_MODE_64)
        decoder.syntax = cs.CS_OPT_SYNTAX_INTEL
    else:
        decoder = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)
    decoder.skipdata = True
    labels = defaultdict(set)
    for name, addr in symbols:
        labels[addr].add(name)
    for addr, name in imports.items():
        labels[addr].add(f'{name} (import)')
    for addr in starts:
        if not labels[addr]:
            labels[addr].add(f'sub_{addr:x}')

    temporary = path.with_suffix(path.suffix + '.part')
    with temporary.open('w', encoding='utf-8', newline='\n') as out:
        out.write(f'# {image.path}\n# UUID {image.uuid}, {processor}, image base {image.base:#x}\n')
        out.write('# Linear decode of instruction-marked sections at original VM addresses.\n')
        out.write('# Embedded data may decode as instructions. Function labels use retained metadata.\n')
        for info, code in sections:
            addr = info['address']
            out.write(f'\n# {info["section"]} {addr:#x}, {len(code)} bytes\n')
            decoded_end = addr
            for instruction_addr, size, mnemonic, operands in decoder.disasm_lite(code, addr):
                if instruction_addr != decoded_end:
                    raise ValueError(f'decoder skipped unreported bytes at {decoded_end:#x}')
                decoded_end += size
                for name in sorted(labels.get(instruction_addr, ())):
                    out.write(f'\n{name}:\n')
                start = instruction_addr - addr
                raw = code[start:start + size].hex()
                target = re.fullmatch(r'(?:#)?(0x[0-9a-f]+)', operands)
                annotation = ''
                if target and DIRECT_BRANCH.fullmatch(mnemonic):
                    names = labels.get(int(target[1], 16))
                    if names:
                        annotation = f'  # {min(names)}'
                out.write(f'{instruction_addr:016x}  {raw:30s}  {mnemonic:9s} {operands}{annotation}\n')
            info['trailing_bytes'] = addr + len(code) - decoded_end
            if info['trailing_bytes']:
                raw = code[decoded_end - addr:].hex()
                out.write(f'{decoded_end:016x}  {raw:30s}  .bytes\n')
    temporary.replace(path)


def collect(image, out, disassemble, is_cache, known_symbols=None):
    symbols = image.symbols() if known_symbols is None else known_symbols
    starts = image.function_starts() if known_symbols is None else []
    imports = image.indirect_symbols() if known_symbols is None else {}
    name = image.path.rsplit('/', 1)[-1]
    name = re.sub(r'[^a-zA-Z0-9._-]', '_', name)
    stem = f'{name}-{image.uuid or format(image.base, "x")}'
    entry = dict(image=image.path, uuid=image.uuid, address=image.base,
                 processor=PROCESSOR[image.cputype], dependencies=image.dependencies,
                 functions=len(starts), sections=[])
    if (is_cache or isinstance(image, StandaloneImage)) and any(
            section.name.startswith('__objc_') for section in image.sections):
        try:
            payload = objc_payload(image)
            entry['objc'] = stem + '.objc.json'
            entry['objc_stats'] = payload['stats']
            write_json(out / entry['objc'], payload)
            symbols += list(objc_symbols(payload))
        except dc.CacheError as exc:
            entry['objc_error'] = str(exc)

    symbols = sorted(set((name, addr) for name, addr in symbols if name and addr))
    entry['symbols'] = stem + '.symbols.json'
    write_json(out / entry['symbols'], dict(symbols=symbols, function_starts=starts, imports=imports))
    entry['named_symbols'] = len(symbols)
    sections = []
    for section in executable_sections(image):
        code = image.read_vm(section.addr, section.size)
        if len(code) != section.size:
            raise dc.CacheError(f'{image.path} has a truncated {section_name(section)} section')
        info = dict(section=section_name(section), address=section.addr, size=section.size,
                    sha256=hashlib.sha256(code).hexdigest())
        sections.append((info, code))
        entry['sections'].append(info)
    if disassemble and sections:
        entry['assembly'] = stem + '.asm'
        write_disassembly(out / entry['assembly'], image, sections, symbols, starts, imports)
    return entry


class CollectionImage(dc.Image):
    def __init__(self, buffer, record):
        self.buffer, self.record = buffer, record
        super().__init__(self, record['id'], record['vmaddr'])

    def read(self, addr, size):
        for segment in self.record['image']['segments']:
            offset = addr - segment['vmaddr']
            if 0 <= offset < segment['vmsize'] and offset + size <= segment['filesize']:
                begin = self.record['base'] + segment['fileoff'] + offset
                return self.buffer[begin:begin + size]
        raise dc.CacheError(f'{self.path} address {addr:#x}+{size:#x} is not file-backed')


class StandaloneImage(dc.Image):
    def __init__(self, data, path, arch):
        self.data = data
        header = kc.parse_image(data, 0)
        self.layout = header['segments']
        segment = next((seg for seg in self.layout if seg['fileoff'] == 0 and seg['filesize']), None)
        if segment is None:
            raise dc.CacheError(f'{path}: Mach-O header has no mapped segment')
        super().__init__(self, path, segment['vmaddr'])
        if (self.cputype, self.cpusubtype & 0xffffff) != SLICE_TYPES[arch]:
            raise dc.CacheError(f'{path}: expected {arch} Mach-O slice')
        self.fixups = header.get('fixups')
        self.targets = None
        self.binds = {}

    def _linkedit_file(self):
        return self, 0

    @property
    def buf(self):
        return self.data

    def read(self, addr, size):
        offset = kc.vm_to_fileoff(addr, [(self.layout, 0)])
        if offset is None or offset + size > len(self.data):
            raise dc.CacheError(f'{self.path}: unmapped range {addr:#x}+{size:#x}')
        return self.data[offset:offset + size]

    def mapping_for(self, addr):
        return kc.vm_to_fileoff(addr, [(self.layout, 0)])

    def cstring(self, addr, limit=4096):
        offset = self.mapping_for(addr)
        if offset is None:
            return ''
        return self.data[offset:offset + limit].split(b'\0', 1)[0].decode('utf-8', 'replace')

    def relative_selector_base(self):
        return None

    def scheme(self):
        return 'standalone Mach-O chained rebases' if self.fixups else 'standalone Mach-O VM addresses'

    def decode_at(self, slot, raw, clear_low=0):
        if self.targets is None:
            self.targets = self.read_fixup_targets() if self.fixups else {}
        target = self.targets.get(slot, raw)
        if target is None:
            return None
        target &= ~clear_low
        return target if target and self.mapping_for(target) is not None else None

    def read_fixup_targets(self):
        data = self.data
        begin = self.fixups['dataoff']
        end = begin + self.fixups['datasize']
        if end > len(data):
            raise dc.CacheError(f'{self.path}: chained fixups exceed file size')
        version, starts, imports, strings, count, import_format, symbols_format = struct.unpack_from(
            '<7I', data, begin)
        if version or symbols_format or import_format not in (1, 2, 3):
            raise dc.CacheError(f'{self.path}: unsupported chained fixup header')
        index = begin + starts
        nsegments, = struct.unpack_from('<I', data, index)
        targets = {}
        if nsegments > len(self.layout):
            raise dc.CacheError(f'{self.path}: chained fixup segment count exceeds load commands')
        for i, seg in enumerate(self.layout[:nsegments]):
            relative, = struct.unpack_from('<I', data, index + 4 + i * 4)
            if not relative:
                continue
            pos = index + relative
            length, page_size, fmt, _, _, pages = struct.unpack_from('<IHHQIH', data, pos)
            if pos + length > end or length < 22 + pages * 2 or not page_size:
                raise dc.CacheError(f'{self.path}: malformed chained fixup pages')
            if fmt not in (1, 2, 6, 9, 12):
                raise dc.CacheError(f'{self.path}: unsupported standalone pointer format {fmt}')
            for page in range(pages):
                start, = struct.unpack_from('<H', data, pos + 22 + page * 2)
                if start == 0xffff:
                    continue
                if start & 0x8000:
                    raise dc.CacheError(f'{self.path}: multiple standalone chains in one page')
                page_origin = page * page_size
                while True:
                    if start + 8 > page_size or page_origin + start + 8 > seg['filesize']:
                        raise dc.CacheError(f'{self.path}: chained fixup leaves its page')
                    within = page_origin + start
                    raw, = struct.unpack_from('<Q', data, seg['fileoff'] + within)
                    slot = seg['vmaddr'] + within
                    if fmt in (2, 6):
                        target = raw & ((1 << 36) - 1)
                        stride = ((raw >> 51) & 0xfff) * 4
                        ordinal = raw & 0xffffff if raw >> 63 else None
                        base = 0 if fmt == 2 else self.base
                    else:
                        authenticated = raw >> 63
                        target = raw & ((1 << (32 if authenticated else 43)) - 1)
                        stride = ((raw >> 51) & 0x7ff) * 8
                        ordinal = raw & (0xffffff if fmt == 12 else 0xffff) if raw & (1 << 62) else None
                        base = 0 if fmt == 1 and not authenticated else self.base
                    targets[slot] = base + target if ordinal is None else None
                    if ordinal is not None and ordinal < count:
                        offset = begin + imports + ordinal * (4, 8, 16)[import_format - 1]
                        name_offset = (struct.unpack_from('<Q', data, offset)[0] >> 32 if import_format == 3
                                       else struct.unpack_from('<I', data, offset)[0] >> 9)
                        name_start = begin + strings + name_offset
                        name_end = data.find(b'\0', name_start, end)
                        if name_end >= 0:
                            self.binds[slot] = data[name_start:name_end].decode('utf-8', 'replace')
                    if not stride:
                        break
                    start += stride
        return targets

    def bound_symbol(self, slot):
        return self.binds.get(slot, '')


class FirmwareImage(dc.Image):
    '''An RTKit Mach-O whose header precedes its file-backed segments.'''

    def __init__(self, data, path, arch):
        self.buf = data
        header = kc.parse_image(data, 0)
        text = next((seg for seg in header['segments'] if seg['name'] == '__TEXT'), None)
        if text is None:
            raise dc.CacheError(f'{path}: firmware image has no __TEXT segment')
        super().__init__(self, path, text['vmaddr'])
        if (self.cputype, self.cpusubtype & 0xffffff) != SLICE_TYPES[arch]:
            raise dc.CacheError(f'{path}: expected {arch} firmware image')

    def _read_header(self, offset, size):
        if offset + size > len(self.buf):
            raise dc.CacheError(f'{self.path}: firmware load commands exceed the image')
        return self.buf[offset:offset + size]

    def read(self, addr, size):
        for segment in self.segments:
            offset = addr - segment.vmaddr
            if 0 <= offset < segment.filesize and offset + size <= segment.filesize:
                start = segment.fileoff + offset
                return self.buf[start:start + size]
        raise dc.CacheError(f'{self.path}: unmapped firmware range {addr:#x}+{size:#x}')

    def _linkedit_file(self):
        return self, 0


def rtkit_images(data):
    if len(data) < 48 or data[32:40] != b'rkosftab':
        raise dc.CacheError('expected an rkosftab payload')
    count, = struct.unpack_from('<I', data, 40)
    table_end = 48 + count * RTKIT_ENTRY.size
    if not count or table_end > len(data):
        raise dc.CacheError('invalid rkosftab record count')
    spans = []
    tags = set()
    for tag, offset, size, _ in RTKIT_ENTRY.iter_unpack(data[48:table_end]):
        if not re.fullmatch(rb'[a-zA-Z0-9]{4}', tag) or tag in tags:
            raise dc.CacheError(f'invalid or duplicate rkosftab tag {tag!r}')
        tags.add(tag)
        if offset < table_end or size < 32 or offset + size > len(data):
            raise dc.CacheError(f'rkosftab entry {tag!r} exceeds the payload')
        spans.append((offset, size, tag.decode('ascii')))
    previous_end = table_end
    for offset, size, tag in sorted(spans):
        if offset < previous_end:
            raise dc.CacheError(f'overlapping rkosftab entry {tag}')
        previous_end = offset + size
    return spans


def select_slice(data, arch):
    magic, count = struct.unpack_from('>II', data)
    if magic not in (0xcafebabe, 0xcafebabf):
        return data
    fields = struct.Struct('>5I' if magic == 0xcafebabe else '>2I2Q2I')
    if count > (len(data) - 8) // fields.size:
        raise dc.CacheError('truncated universal Mach-O slice table')
    for index in range(count):
        cpu, subtype, offset, size, *_ = fields.unpack_from(data, 8 + index * fields.size)
        if (cpu, subtype & 0xffffff) == SLICE_TYPES[arch]:
            if offset + size > len(data):
                raise dc.CacheError('truncated universal Mach-O slice')
            return data[offset:offset + size]
    raise dc.CacheError(f'universal Mach-O has no {arch} slice')


def capture(args):
    args.out.mkdir(parents=True, exist_ok=True)
    report = dict(version=args.version, build=args.build, architecture=args.arch,
                  source=str(args.cache or args.kc or args.firmware or args.bundles), images=[], errors=[])
    expression = re.compile(args.match, re.IGNORECASE) if args.match else (
        KERNEL_ENTRY if args.kc else USER_IMAGE)

    def add(name, open_image, cache, symbols=None, **metadata):
        try:
            entry = collect(open_image(), args.out, args.disassemble, cache, symbols)
            entry.update(metadata)
            report['images'].append(entry)
            print(f'{name}: {entry["named_symbols"]} named symbols, '
                  f'{sum(s["size"] for s in entry["sections"]):,} instruction-section bytes', flush=True)
        except (dc.CacheError, kc.MachOError, ValueError, KeyError, struct.error) as exc:
            report['errors'].append(dict(image=name, error=str(exc)))
            print(f'{name}: {exc}', file=sys.stderr, flush=True)

    if args.cache:
        cache = dc.CacheSet(args.cache, args.stem)
        try:
            if cache.main.arch != args.arch:
                raise SystemExit(f'cache architecture is {cache.main.arch}, expected {args.arch}')
            report['source_uuid'] = str(uuid.UUID(bytes=cache.main.uuid)).upper()
            report['cache_files'] = [file.path.name for file in cache.files]
            images = cache.images()
            report['total_images'] = len(images)
            for image in images:
                if expression.search(image.path):
                    add(image.path, lambda: image, True)
        finally:
            cache.close()
    elif args.kc:
        with args.kc.open('rb') as source, mmap.mmap(source.fileno(), 0, access=mmap.ACCESS_READ) as buffer:
            top, records = kc.load_images(buffer)
            cpu = int.from_bytes(buffer[4:8], 'little')
            if PROCESSOR[cpu] != args.arch.removesuffix('e').removesuffix('h'):
                raise SystemExit(f'collection processor is {PROCESSOR[cpu]}, expected {args.arch}')
            report['total_images'] = len(top['entries'])
            header_record = dict(id=args.kc.name, image=top, vmaddr=kc.header_vmaddr(top), base=0)
            report['source_uuid'] = CollectionImage(buffer, header_record).uuid
            for record in records:
                if record['vmaddr'] is None or not expression.search(record['id']):
                    continue
                name = record['id']
                if record['error']:
                    report['errors'].append(dict(image=name, error=record['error']))
                    continue
                raw = kc.read_symbols(buffer, record, [(record['image']['segments'], record['base'])], False, False)
                add(name, lambda: CollectionImage(buffer, record), False,
                    [(item['name'], item['value']) for item in raw])
    elif args.firmware:
        for path in sorted(args.firmware.glob('*.bin')):
            if args.match and not expression.search(path.name):
                continue
            data = path.read_bytes()
            try:
                entries = rtkit_images(data)
            except dc.CacheError as exc:
                report['errors'].append(dict(image=path.name, error=str(exc)))
                print(f'{path.name}: {exc}', file=sys.stderr, flush=True)
                continue
            for offset, size, tag in entries:
                name = f'{path.name}/{tag}'
                image = data[offset:offset + size]
                add(name, lambda: FirmwareImage(image, name, args.arch), False,
                    payload_offset=offset, payload_size=size, sha256=hashlib.sha256(image).hexdigest())
    if args.bundles:
        report['standalone_source'] = str(args.bundles)
        cached = {item['image'] for item in report['images']}
        for path in sorted(args.bundles.glob('System/Library/Extensions/*.bundle/Contents/MacOS/*')):
            name = '/' + path.relative_to(args.bundles).as_posix()
            if path.is_file() and name not in cached and expression.search(name):
                add(name, lambda: StandaloneImage(select_slice(path.read_bytes(), args.arch), name, args.arch), False)
    write_json(args.out / 'inventory.json', report)
    print(f'{len(report["images"])} images, {len(report["errors"])} errors', flush=True)
    return int(bool(report['errors']) or not report['images'])


def abi_items(directory, image):
    payload = json.loads((directory / image['objc']).read_text(encoding='utf-8'))
    items = defaultdict(set)
    for cls in payload['classes']:
        owner = 'class ' + cls['name']
        items[owner].add((cls['superclass'], cls['instance_start'], cls['instance_size']))
        for name, encoding, offset, size in cls['ivars']:
            items[f'{owner} ivar {name}'].add((encoding, offset, size))
    groups = ((payload['classes'], 'class', ('methods', 'class_methods')),
              (payload['categories'], 'category', ('methods', 'class_methods')),
              (payload['protocols'], 'protocol', ('required_instance', 'required_class',
                                                'optional_instance', 'optional_class')))
    for owners, kind, keys in groups:
        for owner in owners:
            name = owner['name'] if kind != 'category' else f'{owner["cls"]}({owner["name"]})'
            items[f'{kind} {name}'].add(())
            for key in keys:
                for selector, encoding, _ in owner[key]:
                    items[f'{kind} {name} {key} {selector}'].add((encoding,))
            for prop, attributes in owner.get('properties', []):
                items[f'{kind} {name} property {prop}'].add((attributes,))
    return {name: sorted(values, key=repr) for name, values in items.items()}


def compare(args):
    reports = [json.loads(path.read_text(encoding='utf-8')) for path in (args.left, args.right)]
    old, new = reports
    if old['architecture'] != new['architecture']:
        raise SystemExit('compare requires the same architecture on both sides')
    a, b = ({image['image']: image for image in report['images']} for report in reports)
    result = dict(architecture=old['architecture'], left=old['build'], right=new['build'],
                  left_errors=old['errors'], right_errors=new['errors'],
                  only_left=sorted(a.keys() - b.keys()), only_right=sorted(b.keys() - a.keys()), shared={})
    for name in sorted(a.keys() & b.keys()):
        before, after = a[name], b[name]
        old_sections, new_sections = ({sec['section']: sec['sha256'] for sec in image['sections']}
                                      for image in (before, after))
        old_names, new_names = ({symbol for symbol, _ in json.loads(
            (path.parent / image['symbols']).read_text(encoding='utf-8'))['symbols']}
            for path, image in ((args.left, before), (args.right, after)))
        change = dict(left_uuid=before['uuid'], right_uuid=after['uuid'],
                      same_instruction_bytes=old_sections == new_sections,
                      added_symbols=sorted(new_names - old_names), removed_symbols=sorted(old_names - new_names))
        if 'objc' in before and 'objc' in after:
            x, y = abi_items(args.left.parent, before), abi_items(args.right.parent, after)
            change['objc'] = dict(added={key: y[key] for key in sorted(y.keys() - x.keys())},
                                  removed={key: x[key] for key in sorted(x.keys() - y.keys())},
                                  changed={key: [x[key], y[key]] for key in sorted(x.keys() & y.keys())
                                           if x[key] != y[key]},
                                  left_stats=before['objc_stats'], right_stats=after['objc_stats'])
        result['shared'][name] = change
    args.out.parent.mkdir(parents=True, exist_ok=True)
    write_json(args.out, result)
    print(f'{len(result["shared"])} shared paths, {len(result["only_left"])} left only, '
          f'{len(result["only_right"])} right only')
    return int(bool(old['errors'] or new['errors']) or not result['shared'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    dump = commands.add_parser('capture')
    source = dump.add_mutually_exclusive_group()
    source.add_argument('--cache', type=Path)
    source.add_argument('--kc', type=Path)
    source.add_argument('--firmware', type=Path, help='directory of rkosftab payloads extracted from IM4P')
    dump.add_argument('--bundles', type=Path, help='filesystem root with standalone GPU bundles')
    dump.add_argument('--stem', help='dyld cache filename stem')
    dump.add_argument('--version', required=True)
    dump.add_argument('--build', required=True)
    dump.add_argument('--arch', required=True, choices=('x86_64', 'x86_64h', 'arm64', 'arm64e'))
    dump.add_argument('--out', type=Path, required=True)
    dump.add_argument('--match', help='regular expression to select image paths or bundle IDs')
    dump.add_argument('--disassemble', action='store_true', help='write assembly with Capstone 5')
    diff = commands.add_parser('compare')
    diff.add_argument('left', type=Path)
    diff.add_argument('right', type=Path)
    diff.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    if args.command == 'capture' and not (args.cache or args.kc or args.firmware or args.bundles):
        parser.error('capture requires --cache, --kc, --firmware or --bundles')
    if args.command == 'capture' and (args.kc or args.firmware) and args.bundles:
        parser.error('--bundles may be used with --cache or by itself')
    return capture(args) if args.command == 'capture' else compare(args)


if __name__ == '__main__':
    sys.exit(main())
