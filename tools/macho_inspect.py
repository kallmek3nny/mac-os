#!/usr/bin/env python3
'''macho_inspect.py - minimal, dependency-free Mach-O validator.

Answers one question about a file, or about a slice of a larger buffer:
is this a complete Mach-O image? It walks the load commands and reports
the magic, CPU type, file type, ncmds/sizeofcmds, the furthest byte any
segment or __LINKEDIT blob references versus the bytes actually present,
and whether LC_SYMTAB is present. Fat (universal) files are split into
their thin slices; macOS 11+ ships kexts as x86_64 + arm64e fat files.

    python tools/macho_inspect.py FILE [FILE ...] [--json]

tools/extract-gpu-kexts.py imports this module so carved binaries are
sized from their own load commands instead of a guessed length.

Statuses:
  complete   every byte the load commands reference is present
  truncated  the load commands reference bytes past the end of the data
  embedded   no segment maps file offset 0, so the segment offsets belong
             to an enclosing prelinked kernel or kext collection and the
             image cannot be sized on its own
  malformed  Mach-O magic, but the header or load commands are inconsistent
  not-macho  no Mach-O or fat magic at the start of the data
'''

import argparse
import hashlib
import json
import mmap
import os
import re
import struct
import sys

# First four bytes of the file -> (magic name, struct byte order, 64-bit?).
# x86_64 and arm64 are little-endian, so their files start CF FA ED FE.
THIN_MAGICS = {
    bytes.fromhex('cffaedfe'): ('MH_MAGIC_64', '<', True),
    bytes.fromhex('cefaedfe'): ('MH_MAGIC', '<', False),
    bytes.fromhex('feedfacf'): ('MH_MAGIC_64 (big-endian)', '>', True),
    bytes.fromhex('feedface'): ('MH_MAGIC (big-endian)', '>', False),
}
# Fat headers are always big-endian. 0xCAFEBABE is also the Java class
# file magic, so a fat header is only accepted with a small nfat_arch.
FAT_MAGICS = {
    bytes.fromhex('cafebabe'): ('FAT_MAGIC', False),
    bytes.fromhex('cafebabf'): ('FAT_MAGIC_64', True),
}
MAX_FAT_ARCHS = 32
MAX_NCMDS = 65536
MAX_SIZEOFCMDS = 16 << 20

CPU_ARCH_ABI64 = 0x01000000
CPU_TYPES = {
    7: 'i386',
    7 | CPU_ARCH_ABI64: 'x86_64',
    12: 'arm',
    12 | CPU_ARCH_ABI64: 'arm64',
    12 | 0x02000000: 'arm64_32',
    18: 'ppc',
    18 | CPU_ARCH_ABI64: 'ppc64',
}
MH_OBJECT = 0x1
MH_DSYM = 0xA
FILE_TYPES = {
    0x1: 'MH_OBJECT', 0x2: 'MH_EXECUTE', 0x3: 'MH_FVMLIB', 0x4: 'MH_CORE',
    0x5: 'MH_PRELOAD', 0x6: 'MH_DYLIB', 0x7: 'MH_DYLINKER', 0x8: 'MH_BUNDLE',
    0x9: 'MH_DYLIB_STUB', 0xA: 'MH_DSYM', 0xB: 'MH_KEXT_BUNDLE',
    0xC: 'MH_FILESET',
}

LC_SEGMENT = 0x1
LC_SYMTAB = 0x2
LC_SEGMENT_64 = 0x19
LC_UUID = 0x1B
LC_DYLD_INFO = 0x22
LC_DYLD_INFO_ONLY = 0x80000022
LC_ID_DYLIB = 0xD
# Commands laid out as dylib_command {cmd, cmdsize, name offset, timestamp,
# current_version, compatibility_version}; the install name is a C string
# stored inside the command at the name offset.
DYLIB_CMDS = {
    0xC: 'LC_LOAD_DYLIB',
    0xD: 'LC_ID_DYLIB',
    0x20: 'LC_LAZY_LOAD_DYLIB',
    0x80000018: 'LC_LOAD_WEAK_DYLIB',
    0x8000001F: 'LC_REEXPORT_DYLIB',
    0x80000023: 'LC_LOAD_UPWARD_DYLIB',
}
# Commands laid out as linkedit_data_command {cmd, cmdsize, dataoff, datasize}.
LINKEDIT_DATA_CMDS = {
    0x1D: 'LC_CODE_SIGNATURE',
    0x1E: 'LC_SEGMENT_SPLIT_INFO',
    0x26: 'LC_FUNCTION_STARTS',
    0x29: 'LC_DATA_IN_CODE',
    0x2B: 'LC_DYLIB_CODE_SIGN_DRS',
    0x2E: 'LC_LINKER_OPTIMIZATION_HINT',
    0x36: 'LC_ATOM_INFO',
    0x80000033: 'LC_DYLD_EXPORTS_TRIE',
    0x80000034: 'LC_DYLD_CHAINED_FIXUPS',
}

STATUS_RANK = {'complete': 0, 'embedded': 1, 'truncated': 2,
               'malformed': 3, 'not-macho': 4}

# Little-endian thin headers and fat headers. Big-endian (PowerPC) images
# are not searched for.
_HEADER_RE = re.compile(b'|'.join(
    re.escape(bytes.fromhex(h))
    for h in ('cffaedfe', 'cefaedfe', 'cafebabe', 'cafebabf')))

# (offset, signature, label) for recognising data that is not Mach-O.
SIGNATURES = (
    (0, b'complzss', 'compressed prelinkedkernel/kernelcache (comp+lzss)'),
    (0, b'complzvn', 'compressed prelinkedkernel/kernelcache (comp+lzvn)'),
    (0, b'bvx2', 'LZFSE stream'),
    (0, b'bvxn', 'LZVN stream'),
    (0, b'bvx-', 'LZFSE stored block'),
    (0, b'fpmc', 'decmpfs header (HFS+/APFS transparent compression)'),
    (0, b'pbzx', 'pbzx stream'),
    (0, b'xar!', 'xar archive'),
    (0, b'<?xml', 'XML text (plist?)'),
    (0, b'bplist', 'binary plist'),
    (0, bytes.fromhex('504b0304'), 'zip archive'),
    (32, b'NXSB', 'APFS container superblock'),
    (1024, bytes.fromhex('482b0004'), 'HFS+ volume header'),
    (1024, bytes.fromhex('48580005'), 'HFSX volume header'),
)


def _bounds(buf, offset, end):
    end = len(buf) if end is None else min(end, len(buf))
    return end, max(0, end - offset)


def _dylib_version(packed):
    '''Format a packed dylib version (xxxx.yy.zz) as text.'''
    return f'{packed >> 16}.{(packed >> 8) & 0xFF}.{packed & 0xFF}'


def _thin_info(available):
    return {
        'kind': 'thin', 'status': 'not-macho', 'magic': None,
        'endian': None, 'bits': None,
        'cputype': None, 'cputype_name': None, 'cpusubtype': None,
        'filetype': None, 'filetype_name': None,
        'ncmds': None, 'sizeofcmds': None, 'flags': None,
        'segments': [], 'has_symtab': False, 'symtab': None, 'uuid': None,
        'dylib_id': None, 'dylibs': [],
        'max_segment_end': None, 'required_size': None,
        'available': available, 'trailing': None, 'problems': [],
    }


def parse_macho(buf, offset=0, end=None):
    '''Validate the thin Mach-O image whose header starts at buf[offset].

    end bounds the bytes that belong to the image (default: end of buf).
    Segment and linkedit file offsets are relative to offset, which is how
    standalone binaries and fat slices are laid out. Returns a dict; see
    the module docstring for the statuses.
    '''
    end, available = _bounds(buf, offset, end)
    info = _thin_info(available)

    def fail(status, problem, required=None):
        info['status'] = status
        info['problems'].append(problem)
        if required is not None:
            info['required_size'] = required
        return info

    magic = bytes(buf[offset:offset + 4])
    if magic not in THIN_MAGICS:
        return fail('not-macho', 'no Mach-O magic at the start')
    name, order, is64 = THIN_MAGICS[magic]
    info.update(magic=name, endian='little' if order == '<' else 'big',
                bits=64 if is64 else 32)
    header_size = 32 if is64 else 28
    if available < header_size:
        return fail('truncated', f'{available} bytes present, mach_header '
                    f'needs {header_size}', header_size)

    (_, cputype, cpusubtype, filetype, ncmds, sizeofcmds,
     flags) = struct.unpack_from(order + '7I', buf, offset)
    info.update(
        cputype=cputype,
        cputype_name=CPU_TYPES.get(cputype, f'unknown(0x{cputype:x})'),
        cpusubtype=cpusubtype & 0x00FFFFFF,
        filetype=filetype,
        filetype_name=FILE_TYPES.get(filetype, f'unknown(0x{filetype:x})'),
        ncmds=ncmds, sizeofcmds=sizeofcmds, flags=flags)
    if cputype not in CPU_TYPES:
        return fail('malformed', f'unknown cputype 0x{cputype:x}')
    if filetype not in FILE_TYPES:
        return fail('malformed', f'unknown filetype 0x{filetype:x}')
    if not (0 < ncmds <= MAX_NCMDS
            and 8 * ncmds <= sizeofcmds <= MAX_SIZEOFCMDS):
        return fail('malformed',
                    f'implausible ncmds={ncmds} sizeofcmds={sizeofcmds}')
    commands_end = header_size + sizeofcmds
    if commands_end > available:
        return fail('truncated', f'load commands end at {commands_end}, '
                    f'only {available} bytes present', commands_end)

    nlist_size = 16 if is64 else 12
    blob_ends = []  # symtab/linkedit blobs, normally inside __LINKEDIT
    pos = offset + header_size
    stop = offset + commands_end
    for index in range(ncmds):
        if pos + 8 > stop:
            return fail('malformed',
                        f'load command {index} starts past sizeofcmds')
        cmd, cmdsize = struct.unpack_from(order + '2I', buf, pos)
        if cmdsize < 8 or cmdsize % 4 or pos + cmdsize > stop:
            return fail('malformed', f'load command {index} (0x{cmd:x}) '
                        f'has bad cmdsize {cmdsize}')
        if cmd in (LC_SEGMENT, LC_SEGMENT_64):
            if cmd == LC_SEGMENT_64:
                fmt, need = order + '16s4Q', 72
            else:
                fmt, need = order + '16s4I', 56
            if cmdsize < need:
                return fail('malformed', f'segment command {index} is only '
                            f'{cmdsize} bytes')
            segname, vmaddr, vmsize, fileoff, filesize = struct.unpack_from(
                fmt, buf, pos + 8)
            info['segments'].append({
                'name': segname.split(bytes(1), 1)[0].decode('ascii',
                                                             'replace'),
                'vmaddr': vmaddr, 'vmsize': vmsize,
                'fileoff': fileoff, 'filesize': filesize,
            })
        elif cmd == LC_SYMTAB and cmdsize >= 24:
            symoff, nsyms, stroff, strsize = struct.unpack_from(
                order + '4I', buf, pos + 8)
            info['has_symtab'] = True
            info['symtab'] = {'symoff': symoff, 'nsyms': nsyms,
                              'stroff': stroff, 'strsize': strsize}
            if nsyms:
                blob_ends.append(symoff + nsyms * nlist_size)
            if strsize:
                blob_ends.append(stroff + strsize)
        elif cmd in LINKEDIT_DATA_CMDS and cmdsize >= 16:
            dataoff, datasize = struct.unpack_from(order + '2I', buf, pos + 8)
            if datasize:
                blob_ends.append(dataoff + datasize)
        elif cmd in (LC_DYLD_INFO, LC_DYLD_INFO_ONLY) and cmdsize >= 48:
            fields = struct.unpack_from(order + '10I', buf, pos + 8)
            blob_ends.extend(off + size for off, size
                             in zip(fields[0::2], fields[1::2]) if size)
        elif cmd in DYLIB_CMDS and cmdsize >= 24:
            name_off, timestamp, current, compat = struct.unpack_from(
                order + '4I', buf, pos + 8)
            if not 24 <= name_off < cmdsize:
                return fail('malformed', f'{DYLIB_CMDS[cmd]} command {index} '
                            f'has name offset {name_off} outside its '
                            f'{cmdsize} bytes')
            raw = bytes(buf[pos + name_off:pos + cmdsize])
            dylib = {
                'command': DYLIB_CMDS[cmd],
                'name': raw.split(bytes(1), 1)[0].decode('utf-8', 'replace'),
                'timestamp': timestamp,
                'current_version': _dylib_version(current),
                'compatibility_version': _dylib_version(compat),
            }
            if cmd == LC_ID_DYLIB:
                info['dylib_id'] = dylib
            else:
                info['dylibs'].append(dylib)
        elif cmd == LC_UUID and cmdsize >= 24:
            info['uuid'] = bytes(buf[pos + 8:pos + 24]).hex()
        pos += cmdsize

    mapped = [seg for seg in info['segments'] if seg['filesize']]
    info['max_segment_end'] = max(
        (seg['fileoff'] + seg['filesize'] for seg in mapped), default=0)
    required = max([commands_end, info['max_segment_end']] + blob_ends)
    info['required_size'] = required
    if (mapped and filetype not in (MH_OBJECT, MH_DSYM)
            and min(seg['fileoff'] for seg in mapped) != 0):
        return fail('embedded', 'no segment maps file offset 0; segment '
                    'offsets are relative to an enclosing prelinked kernel '
                    'or kext collection')
    if required > available:
        return fail('truncated', f'load commands reference {required} bytes, '
                    f'only {available} present '
                    f'({required - available} missing)')
    info['status'] = 'complete'
    info['trailing'] = available - required
    return info


def parse_fat(buf, offset=0, end=None):
    '''Validate a fat (universal) header and each thin slice it lists.'''
    end, available = _bounds(buf, offset, end)
    name, is64 = FAT_MAGICS[bytes(buf[offset:offset + 4])]
    info = {'kind': 'fat', 'status': 'malformed', 'magic': name,
            'nfat_arch': None, 'slices': [], 'required_size': None,
            'available': available, 'trailing': None, 'problems': []}
    if available < 8:
        info.update(status='truncated', required_size=8)
        info['problems'].append('fat header truncated')
        return info
    nfat = struct.unpack_from('>I', buf, offset + 4)[0]
    info['nfat_arch'] = nfat
    if not 0 < nfat <= MAX_FAT_ARCHS:
        info['status'] = 'not-macho'
        info['problems'].append(f'nfat_arch={nfat} is implausible '
                                '(Java class file?)')
        return info
    entry_size, fmt = (32, '>2I2Q2I') if is64 else (20, '>5I')
    required = 8 + nfat * entry_size
    if required > available:
        info.update(status='truncated', required_size=required)
        info['problems'].append(f'fat_arch table needs {required} bytes, '
                                f'only {available} present')
        return info
    for index in range(nfat):
        fields = struct.unpack_from(fmt, buf, offset + 8 + index * entry_size)
        slice_off, slice_size = fields[2], fields[3]
        start = offset + slice_off
        sub = parse_macho(buf, start, min(end, start + slice_size))
        sub['fat_offset'] = slice_off
        sub['fat_size'] = slice_size
        if slice_off + slice_size > available:
            sub['problems'].append(f'fat slice {index} ends at '
                                   f'{slice_off + slice_size}, past the '
                                   f'{available} bytes present')
            if STATUS_RANK[sub['status']] < STATUS_RANK['truncated']:
                sub['status'] = 'truncated'
        required = max(required, slice_off + slice_size)
        info['slices'].append(sub)
    info['required_size'] = required
    info['status'] = max((sub['status'] for sub in info['slices']),
                         key=STATUS_RANK.get)
    if info['status'] == 'complete':
        info['trailing'] = available - required
    return info


def inspect(buf, offset=0, end=None):
    '''Classify the image at buf[offset] as thin Mach-O, fat, or neither.'''
    if bytes(buf[offset:offset + 4]) in FAT_MAGICS:
        return parse_fat(buf, offset, end)
    return parse_macho(buf, offset, end)


def find_macho_headers(buf, start=0, stop=None, end=None):
    '''Yield (offset, info) for each plausible Mach-O or fat header.

    Only magics that begin in buf[start:stop] are considered; the image
    itself may extend up to end (default: end of buf). Byte matches that
    fail the header sanity checks are skipped as coincidences.
    '''
    limit = len(buf) if stop is None else min(stop, len(buf))
    for match in _HEADER_RE.finditer(buf, start, min(len(buf), limit + 3)):
        if match.start() >= limit:
            break
        info = inspect(buf, match.start(), end)
        if info['status'] not in ('malformed', 'not-macho'):
            yield match.start(), info


def sniff(buf, offset=0, end=None):
    '''Best-effort label for data that does not start with a Mach-O header.'''
    end, available = _bounds(buf, offset, end)
    if not available:
        return 'empty'
    head = bytes(buf[offset:offset + min(available, 4096)])
    for at, signature, label in SIGNATURES:
        if head[at:at + len(signature)] == signature:
            return label
    if b'IM4P' in head[:16]:
        return 'IMG4 payload (IM4P)'
    sample = bytes(buf[offset:offset + min(available, 1 << 20)])
    if not sample.strip(bytes(1)):
        if len(sample) == available:
            return 'all bytes zero'
        return f'first {len(sample)} bytes zero'
    return 'unrecognized; starts ' + head[:16].hex(' ')


def describe_file(path, inner_limit=5):
    '''Inspect one file and return a JSON-serialisable record.'''
    size = os.path.getsize(path)
    record = {'path': path, 'size': size}
    with open(path, 'rb') as handle:
        buf = (mmap.mmap(handle.fileno(), 0, access=mmap.ACCESS_READ)
               if size else b'')
        try:
            record['sha256'] = hashlib.sha256(buf).hexdigest()
            record.update(inspect(buf))
            record['sniff'] = (sniff(buf) if record['status'] == 'not-macho'
                               else None)
            first, count = [], 0
            for off, sub in find_macho_headers(buf, 1):
                count += 1
                if len(first) < inner_limit:
                    first.append({'offset': off, 'kind': sub['kind'],
                                  'status': sub['status'],
                                  'filetype_name': sub.get('filetype_name'),
                                  'cputype_name': sub.get('cputype_name'),
                                  'required_size': sub['required_size']})
            record['inner_headers'] = {'count': count, 'first': first}
        finally:
            if size:
                buf.close()
    return record


def _thin_lines(info, pad):
    get = info.get
    lines = []
    if get('cputype_name') is not None:
        lines.append('{}magic {}  cpu {}  filetype {}  ncmds {}  '
                     'sizeofcmds {}'.format(
                         pad, get('magic'), get('cputype_name'),
                         get('filetype_name'), get('ncmds'),
                         get('sizeofcmds')))
        trailing = get('trailing')
        lines.append('{}max segment end {}  required {}  available {}{}'.format(
            pad, get('max_segment_end'), get('required_size'),
            get('available'),
            '  (+{} trailing)'.format(trailing) if trailing else ''))
        symtab = get('symtab')
        lines.append('{}LC_SYMTAB {}'.format(
            pad, 'yes, nsyms {}'.format(symtab['nsyms']) if symtab
            else 'missing'))
        if get('uuid'):
            lines.append('{}uuid {}'.format(pad, get('uuid')))
        dylib_id = get('dylib_id')
        if dylib_id:
            lines.append('{}LC_ID_DYLIB {}  current {}  compat {}'.format(
                pad, dylib_id.get('name'), dylib_id.get('current_version'),
                dylib_id.get('compatibility_version')))
        for dylib in get('dylibs') or []:
            lines.append('{}{} {}  current {}  compat {}'.format(
                pad, dylib.get('command'), dylib.get('name'),
                dylib.get('current_version'),
                dylib.get('compatibility_version')))
    lines.extend(pad + 'problem: ' + problem
                 for problem in get('problems', []))
    return lines


def format_record(record):
    '''Render one describe_file() record as text lines.'''
    lines = [record['path'],
             '  size {}  sha256 {}'.format(record['size'], record['sha256'])]
    status = record['status']
    if record.get('sniff'):
        status += '  ({})'.format(record['sniff'])
    lines.append('  status ' + status)
    if record['kind'] == 'fat':
        lines.append('  {} nfat_arch {}  required {}  available {}'.format(
            record['magic'], record['nfat_arch'], record['required_size'],
            record['available']))
        lines.extend('  problem: ' + problem
                     for problem in record['problems'])
        for sub in record['slices']:
            lines.append('  slice @{} size {}: {}'.format(
                sub['fat_offset'], sub['fat_size'], sub['status']))
            lines.extend(_thin_lines(sub, '    '))
    else:
        lines.extend(_thin_lines(record, '  '))
    inner = record['inner_headers']
    if inner['count']:
        lines.append('  inner Mach-O headers: {} (first: {})'.format(
            inner['count'], ', '.join(
                '0x{:x} {} {}'.format(hit['offset'],
                                      hit['filetype_name'] or hit['kind'],
                                      hit['status'])
                for hit in inner['first'])))
    return lines


def main(argv=None):
    parser = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('files', nargs='+', help='files to inspect')
    parser.add_argument('--json', action='store_true',
                        help='print one JSON array instead of text')
    parser.add_argument('--inner-limit', type=int, default=5,
                        help='inner headers listed per file (default 5)')
    args = parser.parse_args(argv)
    records, failed = [], False
    for path in args.files:
        try:
            records.append(describe_file(path, args.inner_limit))
        except OSError as exc:
            failed = True
            print('error: {}: {}'.format(path, exc), file=sys.stderr)
    if args.json:
        json.dump(records, sys.stdout, indent=2)
        print()
    else:
        for record in records:
            for line in format_record(record):
                print(line)
            print()
    return 2 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
