#!/usr/bin/env python3
"""Dump symbol tables from the entries of an x86_64 kernel collection.

Read-only. A kernel collection (*.kc) is an MH_FILESET Mach-O: a top-level
header whose LC_FILESET_ENTRY commands each point at a nested Mach-O, one
per kext plus the kernel. This tool parses each entry's header, segments,
sections and LC_SYMTAB, then either lists the symbols or groups the C++
ones by class.

Class mode (--classes) works from symbol names only. For each class it
reports the OSMetaClass statics (gMetaClass, metaClass, superClass), the
vtable symbol (__ZTV) with its address, file offset and span to the next
symbol in its section, and the member functions in address order, which is
not vtable order. This version reads no pointer values. In a kernel
collection, vtable slots and superClass are chained fixups, which this tool
does not decode yet, so it reports neither the superclass nor the virtual
method order.

An entry's load commands may give file offsets from the start of the
collection or from the start of the entry. The tool decides which from the
segment that maps the entry's own header, and reports the choice per entry
as 'collection' or 'entry'.

Names are demangled with llvm-cxxfilt when one is found (--cxxfilt, then
PATH, then the LLVM bundled with Visual Studio 2022). Otherwise they stay
mangled. A 64-bit Mach-O that is not a fileset is read as one image.

Exit status: 0 on success, 1 if the file or any selected entry could not be
read.

Examples:
  python tools/kc_symbols.py BootKernelExtensions.kc --list-entries
  python tools/kc_symbols.py SystemKernelExtensions.kc --entry com.apple.iokit.IOGPUFamily --match IOGPU
  python tools/kc_symbols.py SystemKernelExtensions.kc --classes --match IOAccel --match IOGPU --json
"""

import argparse
import bisect
import glob
import json
import mmap
import os
import shutil
import struct
import subprocess
import sys

MH_MAGIC_64 = 0xFEEDFACF
MH_FILESET = 0xC
LC_SYMTAB = 0x2
LC_SEGMENT_64 = 0x19
LC_FILESET_ENTRY = 0x80000035

N_STAB = 0xE0
N_PEXT = 0x10
N_TYPE = 0x0E
N_EXT = 0x01
N_TYPE_NAMES = {0x0: 'UNDF', 0x2: 'ABS', 0xA: 'INDR', 0xC: 'PBUD', 0xE: 'SECT'}

HEADER_64 = struct.Struct('<IiiIIIII')
LOAD_COMMAND = struct.Struct('<II')
SEGMENT_64 = struct.Struct('<II16sQQQQiiII')
SECTION_64 = struct.Struct('<16s16sQQIIIIIIII')
SYMTAB_COMMAND = struct.Struct('<IIIIII')
FILESET_ENTRY = struct.Struct('<IIQQII')
NLIST_64 = struct.Struct('<IBBHQ')
LINKEDIT_DATA = struct.Struct('<IIII')
U16 = struct.Struct('<H')
U32 = struct.Struct('<I')
POINTER = struct.Struct('<Q')

# Chained fixups, from dyld's include/mach-o/fixup-chains.h.
LC_DYLD_CHAINED_FIXUPS = 0x80000034
CHAINED_FIXUPS_HEADER = struct.Struct('<IIIIIII')  # dyld_chained_fixups_header
CHAINED_STARTS_IN_SEGMENT = struct.Struct('<IHHQIH')  # through page_count; page_start[] follows
CHAINED_PTR_START_NONE = 0xFFFF
CHAINED_PTR_START_MULTI = 0x8000
# pointer_format -> (name, bytes per unit of 'next'). Both use
# dyld_chained_ptr_64_kernel_cache_rebase. The header gives stride 1 for
# format 11; stride 4 for format 8 comes from dyld's strideSize(). No other
# format is decoded.
KERNEL_CACHE_FORMATS = {
    8: ('DYLD_CHAINED_PTR_64_KERNEL_CACHE', 4),
    11: ('DYLD_CHAINED_PTR_X86_64_KERNEL_CACHE', 1),
}
VTABLE_HEADER = 16  # offset-to-top and typeinfo words before the address point
VTABLE_SLOT_CAP = 4096  # slot bound for a vtable symbol that has no span

NUL = bytes(1)
COLLECTION_ID = '(collection)'
FILE_ID = '(file)'

CXXFILT_NAMES = ('llvm-cxxfilt', 'c++filt')
VS2022_CXXFILT_GLOBS = (
    'C:/Program Files/Microsoft Visual Studio/2022/*/VC/Tools/Llvm/x64/bin/llvm-cxxfilt.exe',
    'C:/Program Files/Microsoft Visual Studio/2022/*/VC/Tools/Llvm/bin/llvm-cxxfilt.exe',
    'C:/Program Files (x86)/Microsoft Visual Studio/2022/*/VC/Tools/Llvm/x64/bin/llvm-cxxfilt.exe',
)

# Constructor and destructor codes that can end an Itanium nested name.
STRUCTOR_CODES = frozenset(('C1', 'C2', 'C3', 'C4', 'C5', 'D0', 'D1', 'D2', 'D4', 'D5'))
METACLASS_STATICS = ('gMetaClass', 'metaClass', 'superClass')
CLASS_ROLES = (
    ('gMetaClass', 'gMetaClass'),
    ('metaClass', 'metaClass'),
    ('superClass', 'superClass'),
    ('vtable', 'vtable'),
    ('metaclass_vtable', 'MetaClass vtable'),
)
ROW = '{:<18}  {:<12}  {:<10}  {:>8}  {}'


class MachOError(Exception):
    """A structure is malformed or points outside the file."""


def fail(message):
    print('kc_symbols: ' + message, file=sys.stderr)
    return 1


def hx(value):
    return None if value is None else '0x{:x}'.format(value)


def _unpack(buf, offset, layout):
    if offset < 0 or offset + layout.size > len(buf):
        raise MachOError('{}-byte read at 0x{:x} is outside the file'.format(layout.size, offset))
    return layout.unpack_from(buf, offset)


def _fixed_name(raw):
    return raw.split(NUL, 1)[0].decode('ascii', 'replace')


def _cstring(buf, start, limit):
    if start >= limit:
        return ''
    stop = buf.find(NUL, start, limit)
    if stop < 0:
        stop = limit
    return buf[start:stop].decode('utf-8', 'replace')


def parse_image(buf, offset):
    """Parse the 64-bit Mach-O header at offset and the load commands used here."""
    magic, cputype, _, filetype, ncmds, sizeofcmds, flags, _ = _unpack(buf, offset, HEADER_64)
    if magic != MH_MAGIC_64:
        raise MachOError('no little-endian 64-bit Mach-O header at 0x{:x} (magic 0x{:08x})'.format(offset, magic))
    image = {
        'offset': offset, 'cputype': cputype, 'filetype': filetype, 'flags': flags,
        'segments': [], 'sections': [], 'symtab': None, 'entries': [],
    }
    pos = offset + HEADER_64.size
    end = pos + sizeofcmds
    if end > len(buf):
        raise MachOError('load commands at 0x{:x} run past the end of the file'.format(pos))
    for index in range(ncmds):
        if pos + LOAD_COMMAND.size > end:
            raise MachOError('load command {} at 0x{:x} is past sizeofcmds'.format(index, pos))
        cmd, cmdsize = LOAD_COMMAND.unpack_from(buf, pos)
        if cmdsize < LOAD_COMMAND.size or pos + cmdsize > end:
            raise MachOError('load command {} at 0x{:x} has bad cmdsize {}'.format(index, pos, cmdsize))
        if cmd == LC_SEGMENT_64:
            if cmdsize < SEGMENT_64.size:
                raise MachOError('LC_SEGMENT_64 at 0x{:x} is only {} bytes'.format(pos, cmdsize))
            fields = SEGMENT_64.unpack_from(buf, pos)
            image['segments'].append({
                'name': _fixed_name(fields[2]), 'vmaddr': fields[3], 'vmsize': fields[4],
                'fileoff': fields[5], 'filesize': fields[6],
            })
            spos = pos + SEGMENT_64.size
            for _ in range(fields[9]):
                if spos + SECTION_64.size > pos + cmdsize:
                    raise MachOError('sections of the segment at 0x{:x} overrun its command'.format(pos))
                sect = SECTION_64.unpack_from(buf, spos)
                image['sections'].append({
                    'name': '{},{}'.format(_fixed_name(sect[1]), _fixed_name(sect[0])),
                    'addr': sect[2], 'size': sect[3],
                })
                spos += SECTION_64.size
        elif cmd == LC_SYMTAB:
            _, _, symoff, nsyms, stroff, strsize = _unpack(buf, pos, SYMTAB_COMMAND)
            image['symtab'] = {'symoff': symoff, 'nsyms': nsyms, 'stroff': stroff, 'strsize': strsize}
        elif cmd == LC_DYLD_CHAINED_FIXUPS:
            _, _, dataoff, datasize = _unpack(buf, pos, LINKEDIT_DATA)
            image['fixups'] = {'dataoff': dataoff, 'datasize': datasize}
        elif cmd == LC_FILESET_ENTRY:
            _, _, vmaddr, fileoff, id_offset, _ = _unpack(buf, pos, FILESET_ENTRY)
            entry_id = _cstring(buf, pos + id_offset, pos + cmdsize) if 0 < id_offset < cmdsize else ''
            image['entries'].append({'id': entry_id, 'vmaddr': vmaddr, 'fileoff': fileoff})
        pos += cmdsize
    return image


def offset_base(image, entry_fileoff):
    """Return (base, kind): the value to add to the image's own file offsets.

    The segment that maps the image's header has fileoff equal to the
    entry's position in the collection when offsets are collection-relative,
    and 0 when they are entry-relative.
    """
    mapped = [seg for seg in image['segments'] if seg['filesize']]
    if any(seg['fileoff'] == entry_fileoff for seg in mapped):
        return 0, 'collection'
    if any(seg['fileoff'] == 0 for seg in mapped):
        return entry_fileoff, 'entry'
    if any(seg['fileoff'] <= entry_fileoff < seg['fileoff'] + seg['filesize'] for seg in mapped):
        return 0, 'collection'
    return 0, 'unknown'


def load_images(buf):
    """Return (top image, records): one record per image that can own a symbol table."""
    top = parse_image(buf, 0)
    if top['filetype'] != MH_FILESET:
        return top, [{'id': FILE_ID, 'vmaddr': None, 'fileoff': 0, 'image': top,
                      'base': 0, 'base_kind': 'file', 'error': None}]
    records = []
    if top['symtab'] is not None:
        records.append({'id': COLLECTION_ID, 'vmaddr': None, 'fileoff': 0, 'image': top,
                        'base': 0, 'base_kind': 'collection', 'error': None})
    for entry in top['entries']:
        record = {'id': entry['id'], 'vmaddr': entry['vmaddr'], 'fileoff': entry['fileoff'],
                  'image': None, 'base': 0, 'base_kind': None, 'error': None}
        try:
            image = parse_image(buf, entry['fileoff'])
        except MachOError as exc:
            record['error'] = str(exc)
        else:
            record['image'] = image
            record['base'], record['base_kind'] = offset_base(image, entry['fileoff'])
        records.append(record)
    return top, records


def vm_to_fileoff(addr, layouts):
    """Map a VM address to a file offset through (segments, base) pairs, or None."""
    for segments, base in layouts:
        for seg in segments:
            mapped = min(seg['vmsize'], seg['filesize'])
            if seg['vmaddr'] <= addr < seg['vmaddr'] + mapped:
                return base + seg['fileoff'] + addr - seg['vmaddr']
    return None


def read_symbols(buf, record, layouts, include_undefined, include_stabs):
    """Return the record's symbols as dicts, or [] when it has no LC_SYMTAB."""
    image = record['image']
    symtab = image['symtab']
    if symtab is None:
        return []
    symoff = record['base'] + symtab['symoff']
    stroff = record['base'] + symtab['stroff']
    symend = symoff + symtab['nsyms'] * NLIST_64.size
    strend = stroff + symtab['strsize']
    if symend > len(buf) or strend > len(buf):
        raise MachOError('LC_SYMTAB points outside the file (symbols end 0x{:x}, strings end 0x{:x}, '
                         'file ends 0x{:x})'.format(symend, strend, len(buf)))
    sections = image['sections']
    symbols = []
    for index, (strx, ntype, nsect, ndesc, value) in enumerate(NLIST_64.iter_unpack(buf[symoff:symend])):
        if ntype & N_STAB:
            if not include_stabs:
                continue
            kind = 'STAB'
        else:
            kind = N_TYPE_NAMES.get(ntype & N_TYPE, 'type 0x{:x}'.format(ntype & N_TYPE))
            if kind == 'UNDF' and not include_undefined:
                continue
        section = None
        fileoff = None
        if kind == 'SECT':
            if 1 <= nsect <= len(sections):
                section = sections[nsect - 1]['name']
            fileoff = vm_to_fileoff(value, layouts)
        symbols.append({
            'index': index,
            'name': _cstring(buf, stroff + strx, strend) if strx < symtab['strsize'] else '',
            'type': kind, 'external': bool(ntype & N_EXT), 'private_external': bool(ntype & N_PEXT),
            'sect': nsect, 'section': section, 'desc': ndesc, 'value': value, 'fileoff': fileoff,
        })
    return symbols


def find_cxxfilt(explicit):
    """Return a demangler path: --cxxfilt, then PATH, then Visual Studio 2022, else None."""
    if explicit:
        if not os.path.isfile(explicit):
            raise SystemExit('kc_symbols: --cxxfilt {} does not exist'.format(explicit))
        return explicit
    for name in CXXFILT_NAMES:
        found = shutil.which(name)
        if found:
            return found
    for pattern in VS2022_CXXFILT_GLOBS:
        hits = sorted(glob.glob(pattern))
        if hits:
            return hits[-1]
    return None


def demangle(names, tool):
    """Return {mangled: demangled} for the Mach-O C++ names (__Z...) in names."""
    wanted = sorted(set(name for name in names if name.startswith('__Z')))
    if tool is None or not wanted:
        return {}
    proc = subprocess.run([tool, '-_'], input='\n'.join(wanted) + '\n', capture_output=True, text=True)
    if proc.returncode != 0:
        raise SystemExit('kc_symbols: {} failed: {}'.format(tool, proc.stderr.strip()))
    lines = proc.stdout.splitlines()
    if len(lines) != len(wanted):
        raise SystemExit('kc_symbols: {} returned {} lines for {} names'.format(tool, len(lines), len(wanted)))
    return {name: text for name, text in zip(wanted, lines) if text != name}


def _source_name(text, pos):
    """Parse an Itanium source-name (decimal length, then identifier) at pos."""
    stop = pos
    while stop < len(text) and text[stop].isdigit():
        stop += 1
    if stop == pos:
        return None, pos
    length = int(text[pos:stop])
    if length == 0 or stop + length > len(text):
        return None, pos
    return text[stop:stop + length], stop + length


def _nested_parts(text, pos):
    """Parse the body of an Itanium nested name at pos, through its closing E.

    Returns (parts, end), or (None, pos) for forms not handled here:
    substitutions, templates, local names and conversion operators.
    """
    parts = []
    while pos < len(text):
        code = text[pos:pos + 2]
        if text[pos].isdigit():
            name, pos = _source_name(text, pos)
            if name is None:
                return None, pos
            parts.append(name)
        elif text[pos] == 'E':
            return parts, pos + 1
        elif parts and code in STRUCTOR_CODES:
            parts.append(code)
            pos += 2
        elif parts and len(code) == 2 and code.isalpha() and code.islower() and code != 'cv':
            parts.append('operator ' + code)
            pos += 2
        else:
            return None, pos
    return None, pos


def classify(name):
    """Return (class, role, member) for a C++ symbol that belongs to a class, else None.

    Roles: vtable, metaclass_vtable, gMetaClass, metaClass, superClass,
    method, data and metaclass_member (members of Class::MetaClass).
    """
    if not name.startswith('__Z'):
        return None
    text = name[3:]
    if text.startswith('TV'):
        if text.startswith('TVN'):
            parts, end = _nested_parts(text, 3)
        else:
            single, end = _source_name(text, 2)
            parts = [single] if single else None
        if not parts or end != len(text):
            return None
        if len(parts) > 1 and parts[-1] == 'MetaClass':
            return '::'.join(parts[:-1]), 'metaclass_vtable', None
        return '::'.join(parts), 'vtable', None
    if not text.startswith('N'):
        return None
    pos = 1
    while pos < len(text) and text[pos] in 'rVK':
        pos += 1
    parts, end = _nested_parts(text, pos)
    if not parts or len(parts) < 2:
        return None
    owner, member = parts[:-1], parts[-1]
    if len(owner) > 1 and owner[-1] == 'MetaClass':
        return '::'.join(owner[:-1]), 'metaclass_member', member
    if end < len(text):
        return '::'.join(owner), 'method', member
    return '::'.join(owner), (member if member in METACLASS_STATICS else 'data'), member


def span_finder(symbols, sections):
    """Return a function giving the bytes from a symbol to the next one in its section."""
    values = {}
    for sym in symbols:
        if sym['type'] == 'SECT':
            values.setdefault(sym['sect'], set()).add(sym['value'])
    ordered = {sect: sorted(found) for sect, found in values.items()}

    def span(sym):
        if sym['type'] != 'SECT':
            return None
        addrs = ordered.get(sym['sect'], [])
        nxt = bisect.bisect_right(addrs, sym['value'])
        if nxt < len(addrs):
            return addrs[nxt] - sym['value']
        if 1 <= sym['sect'] <= len(sections):
            sect = sections[sym['sect'] - 1]
            if sect['addr'] + sect['size'] > sym['value']:
                return sect['addr'] + sect['size'] - sym['value']
        return None

    return span


def symbol_ref(sym, span):
    return {
        'name': sym['name'], 'demangled': None, 'value': hx(sym['value']), 'fileoff': hx(sym['fileoff']),
        'section': sym['section'], 'span': hx(span(sym)), 'external': sym['external'],
    }


def group_classes(symbols, patterns, span):
    """Group defined C++ symbols by owning class; keep classes matching any pattern."""
    classes = {}
    for sym in sorted(symbols, key=lambda item: item['value']):
        if sym['type'] != 'SECT':
            continue
        found = classify(sym['name'])
        if found is None:
            continue
        owner, role, _ = found
        if patterns and not any(pattern in owner for pattern in patterns):
            continue
        cls = classes.get(owner)
        if cls is None:
            cls = classes[owner] = {
                'class': owner, 'gMetaClass': None, 'metaClass': None, 'superClass': None,
                'vtable': None, 'metaclass_vtable': None, 'methods': [], 'data': [], 'metaclass_members': 0,
            }
        if role == 'metaclass_member':
            cls['metaclass_members'] += 1
        elif role == 'method':
            cls['methods'].append(symbol_ref(sym, span))
        elif role == 'data':
            cls['data'].append(symbol_ref(sym, span))
        else:
            cls[role] = symbol_ref(sym, span)
    return [classes[name] for name in sorted(classes)]


# --- Pointers ---------------------------------------------------------------
#
# Class mode follows three kinds of pointer. Class::metaClass must reach the
# class's own gMetaClass, so it calibrates the decoding. Class::superClass
# reaches the superclass's gMetaClass. The vtable slots after the address
# point reach the virtual methods, in vtable order.

OWN = 'own'
VTABLE_END = {
    'non-pointer': 'the first word that is not a pointer',
    'span': 'the end of the symbol span',
    'cap': 'the {}-slot cap, as the symbol has no span'.format(VTABLE_SLOT_CAP),
    'unmapped': 'nothing, as the vtable symbol has no file offset',
    'not decoded': 'nothing, as pointers were not decoded',
}


def header_vmaddr(image, fileoff=0):
    """Return the VM address of the image header at the given file offset."""
    for seg in image['segments']:
        if seg['fileoff'] <= fileoff < seg['fileoff'] + seg['filesize']:
            return seg['vmaddr'] + fileoff - seg['fileoff']
    raise MachOError('no segment maps the header at file offset 0x{:x}'.format(fileoff))


def level_label(level):
    return 'raw' if level is None else str(level)


class PointerReader:
    """Read the pointer stored at a file offset of a collection.

    Modes, chosen from the load commands:
      chained  the selected image has LC_DYLD_CHAINED_FIXUPS. A word is a
               pointer only if a chain visits it, and its value is a cache
               level plus an offset from that level's header. Chains are
               walked one page at a time, only for pages a read touches.
      raw      nothing in the file has chained fixups. The stored eight bytes
               are taken as an unslid vmaddr if they land in a mapped segment.
      none     only entries have chained fixups. Those are not decoded, and
               every read returns None.
    """

    def __init__(self, buf, top, records, *, header_fileoff=0):
        self.buf = buf
        self.segments = top['segments']
        self.base = header_vmaddr(top, header_fileoff)
        self.formats = {}
        self.notes = []
        self.pages = {}
        self.starts = []
        if top.get('fixups') is not None:
            self.mode = 'chained'
            self.starts = self._load_starts(top['fixups'])
        elif any(record['image'] is not None and record['image'] is not top
                 and record['image'].get('fixups') is not None for record in records):
            self.mode = 'none'
            self.note('chained fixups appear only inside entries; only a top-level table is decoded')
        else:
            self.mode = 'raw'

    def note(self, text):
        if text not in self.notes:
            self.notes.append(text)

    def _load_starts(self, fixups):
        buf = self.buf
        data = fixups['dataoff']
        end = data + fixups['datasize']
        if end > len(buf):
            raise MachOError('LC_DYLD_CHAINED_FIXUPS data at 0x{:x} runs past the end of the file'.format(data))
        version, starts_offset = _unpack(buf, data, CHAINED_FIXUPS_HEADER)[:2]
        if version != 0:
            raise MachOError('chained fixups version {} is not 0'.format(version))
        image_starts = data + starts_offset
        (seg_count,) = _unpack(buf, image_starts, U32)
        if seg_count != len(self.segments):
            raise MachOError('chained starts list {} segments, the header has {}'.format(
                seg_count, len(self.segments)))
        starts = []
        for index, seg in enumerate(self.segments):
            (info,) = _unpack(buf, image_starts + U32.size * (index + 1), U32)
            if info == 0:
                starts.append(None)
                continue
            pos = image_starts + info
            _, page_size, fmt, seg_offset, _, page_count = _unpack(buf, pos, CHAINED_STARTS_IN_SEGMENT)
            first = pos + CHAINED_STARTS_IN_SEGMENT.size
            if page_size == 0 or first + U16.size * page_count > end:
                raise MachOError('chained starts for segment {} are malformed'.format(seg['name']))
            starts.append({'page_size': page_size, 'format': fmt,
                           'page_starts': struct.unpack_from('<{}H'.format(page_count), buf, first)})
            self.formats[fmt] = self.formats.get(fmt, 0) + 1
            if fmt not in KERNEL_CACHE_FORMATS:
                self.note('segment {} uses pointer_format {}, which is not decoded'.format(seg['name'], fmt))
            if seg_offset != seg['vmaddr'] - self.base:
                self.note('segment {}: chained starts give vm offset {}, the header gives {}'.format(
                    seg['name'], hx(seg_offset), hx(seg['vmaddr'] - self.base)))
        return starts

    def read(self, fileoff):
        """Return {'level', 'target'} for the pointer stored at fileoff, or None."""
        if fileoff is None or fileoff < 0 or fileoff + POINTER.size > len(self.buf):
            return None
        if self.mode == 'raw':
            (value,) = POINTER.unpack_from(self.buf, fileoff)
            if value == 0 or vm_to_fileoff(value, [(self.segments, 0)]) is None:
                return None
            return {'level': None, 'target': value - self.base}
        if self.mode != 'chained':
            return None
        for index, seg in enumerate(self.segments):
            if seg['filesize'] and seg['fileoff'] <= fileoff < seg['fileoff'] + seg['filesize']:
                break
        else:
            return None
        starts = self.starts[index]
        if starts is None:
            return None
        page = (fileoff - seg['fileoff']) // starts['page_size']
        fixups = self.pages.get((index, page))
        if fixups is None:
            fixups = self.pages[(index, page)] = self._walk_page(seg, starts, page)
        return fixups.get(fileoff)

    def _walk_page(self, seg, starts, page):
        """Return {fileoff: pointer} for the chain that starts on one page."""
        fixups = {}
        if starts['format'] not in KERNEL_CACHE_FORMATS or page >= len(starts['page_starts']):
            return fixups
        start = starts['page_starts'][page]
        if start == CHAINED_PTR_START_NONE:
            return fixups
        if start & CHAINED_PTR_START_MULTI:
            self.note('segment {} page {} has multiple chain starts, which are not decoded'.format(
                seg['name'], page))
            return fixups
        stride = KERNEL_CACHE_FORMATS[starts['format']][1]
        page_file = seg['fileoff'] + page * starts['page_size']
        limit = page_file + starts['page_size']
        loc = page_file + start
        while True:
            if loc >= limit or loc + POINTER.size > len(self.buf):
                self.note('a chain in segment {} leaves page {} at 0x{:x}; the rest of it was dropped'.format(
                    seg['name'], page, loc))
                return fixups
            (raw,) = POINTER.unpack_from(self.buf, loc)
            # dyld_chained_ptr_64_kernel_cache_rebase: target 30 bits,
            # cacheLevel 2, diversity 16, addrDiv 1, key 2, next 12, isAuth 1.
            fixups[loc] = {'level': (raw >> 30) & 0x3, 'target': raw & 0x3FFFFFFF}
            step = (raw >> 51) & 0xFFF
            if step == 0:
                return fixups
            loc += step * stride


def _fileoff(ref):
    return None if ref is None or ref['fileoff'] is None else int(ref['fileoff'], 16)


def read_class_pointers(reader, cls):
    """Return a class's (metaClass, superClass, vtable slots, end reason) as raw pointers."""
    vtable = cls['vtable']
    if reader.mode == 'none':
        return None, None, [], ('not decoded' if vtable is not None else None)
    meta = reader.read(_fileoff(cls['metaClass']))
    sup = reader.read(_fileoff(cls['superClass']))
    if vtable is None:
        return meta, sup, [], None
    start = _fileoff(vtable)
    if start is None:
        return meta, sup, [], 'unmapped'
    span = vtable['span']
    count = (int(span, 16) - VTABLE_HEADER) // POINTER.size if span else VTABLE_SLOT_CAP
    slots, end = [], ('span' if span else 'cap')
    for index in range(max(count, 0)):
        ptr = reader.read(start + VTABLE_HEADER + index * POINTER.size)
        if ptr is None:
            end = 'non-pointer'
            break
        slots.append(ptr)
    return meta, sup, slots, end


def symbols_at(buf, records, wanted):
    """Return {address: [(name, entry id)]} for defined symbols whose value is in wanted."""
    found = {}
    if not wanted:
        return found
    for record in records:
        image = record['image']
        if image is None or image['symtab'] is None:
            continue
        symtab = image['symtab']
        symoff = record['base'] + symtab['symoff']
        stroff = record['base'] + symtab['stroff']
        symend = symoff + symtab['nsyms'] * NLIST_64.size
        strend = stroff + symtab['strsize']
        if symend > len(buf) or strend > len(buf):
            continue
        for strx, ntype, _, _, value in NLIST_64.iter_unpack(buf[symoff:symend]):
            if value in wanted and not (ntype & N_STAB) and (ntype & N_TYPE) == 0xE:
                name = _cstring(buf, stroff + strx, strend) if strx < symtab['strsize'] else ''
                found.setdefault(value, []).append((name, record['id']))
    return found


def best_symbol(candidates):
    """Return (name, entry id, distinct names) for one address, preferring C++ names."""
    unique = {}
    for name, entry in candidates:
        if name:
            unique.setdefault(name, entry)
    if not unique:
        return None, None, 0
    name = min(unique, key=lambda text: (not text.startswith('__Z'), text))
    return name, unique[name], len(unique)


def target_ref(ptr, where, addr, found):
    """Describe one decoded pointer and the symbol at its target, if any."""
    if where is None:
        resolved_in = None
    else:
        resolved_in = 'this file' if where == OWN else 'peer level {}'.format(where)
    name, entry, count = best_symbol(found.get(where, {}).get(addr, ())) if addr is not None else (None, None, 0)
    return {'level': ptr['level'], 'target': hx(ptr['target']), 'addr': hx(addr), 'resolved_in': resolved_in,
            'symbol': name, 'demangled': None, 'entry': entry, 'aliases': max(count - 1, 0)}


def superclass_ref(cls, reader, ptr, where, addr, found):
    """Name the superclass from the class's superClass pointer, or say why it can't be named."""
    if cls['superClass'] is None:
        return {'name': None, 'status': 'no superClass symbol', 'pointer': None}
    if reader.mode == 'none':
        return {'name': None, 'status': 'pointers not decoded', 'pointer': None}
    if ptr is None:
        return {'name': None, 'status': 'no pointer at superClass', 'pointer': None}
    ref = target_ref(ptr, where, addr, found)
    owner = classify(ref['symbol']) if ref['symbol'] else None
    if ref['addr'] is None:
        status = 'unresolved: nothing loaded is at level {}'.format(ptr['level'])
    elif ref['symbol'] is None:
        status = 'no symbol at the target'
    elif owner is None or owner[1] != 'gMetaClass':
        status = 'the target is not a gMetaClass'
    else:
        return {'name': owner[0], 'status': 'resolved', 'pointer': ref}
    return {'name': None, 'status': status, 'pointer': ref}


def peer_spec(text):
    """argparse type for --peer LEVEL=PATH."""
    level, sep, path = text.partition('=')
    if not sep or not path or level not in ('0', '1', '2', '3'):
        raise argparse.ArgumentTypeError('expected LEVEL=PATH with LEVEL 0 to 3, got {!r}'.format(text))
    return int(level), path


def annotate_pointers(args, buf, top, classes):
    """Decode the metaClass, superClass and vtable pointers of classes, in place.

    Each class gains 'superclass', 'vtable_slots' and 'vtable_end'. The
    returned summary says where pointers came from, which cache level this
    file was taken to be and why, and how many targets were named.
    """
    summary = {'mode': None, 'formats': {}, 'header_vmaddr': None, 'self_level': None, 'level_basis': None,
               'calibration': None, 'levels': {}, 'slots': 0, 'named': 0, 'unresolved': 0,
               'own_targets': 0, 'own_named': 0, 'peers': [], 'notes': [], 'error': None}
    for cls in classes:
        cls['superclass'] = None
        cls['vtable_slots'] = []
        cls['vtable_end'] = None
    reader = None
    peers = []
    try:
        _, all_records = load_images(buf)
        reader = PointerReader(buf, top, all_records)
        summary['mode'] = reader.mode
        summary['header_vmaddr'] = hx(reader.base)
        summary['formats'] = {
            (KERNEL_CACHE_FORMATS[fmt][0] if fmt in KERNEL_CACHE_FORMATS else 'pointer_format {}'.format(fmt)): count
            for fmt, count in sorted(reader.formats.items())}
        decoded = [(cls,) + read_class_pointers(reader, cls) for cls in classes]

        votes, checked = {}, 0
        for cls, meta, _, _, _ in decoded:
            if meta is None or cls['gMetaClass'] is None:
                continue
            checked += 1
            if reader.base + meta['target'] == int(cls['gMetaClass']['value'], 16):
                votes[meta['level']] = votes.get(meta['level'], 0) + 1
        summary['calibration'] = {'checked': checked,
                                  'agree': {level_label(level): count for level, count in votes.items()}}
        if len(votes) > 1:
            reader.note('metaClass pointers reach their own gMetaClass at more than one level: ' + ', '.join(
                '{} x{}'.format(level_label(level), count) for level, count in votes.items()))
        if args.level is not None:
            self_level, basis = args.level, 'set by --level'
        elif reader.mode == 'raw':
            self_level = None
            basis = ('no chained fixups, so stored words are read as vmaddrs; '
                     '{} of {} metaClass pointers equal their gMetaClass'.format(sum(votes.values()), checked))
        elif votes:
            self_level = max(votes, key=votes.get)
            basis = '{} of {} metaClass pointers reach their own gMetaClass at level {}'.format(
                votes[self_level], checked, self_level)
        else:
            self_level = None
            basis = 'UNKNOWN: none of {} metaClass pointers reaches its gMetaClass; pass --level'.format(checked)
        summary['self_level'] = self_level
        summary['level_basis'] = basis
        own_known = reader.mode == 'raw' or self_level is not None

        for level, path in args.peer:
            handle = open(path, 'rb')
            peer = {'level': level, 'file': path, 'handle': handle, 'buf': None, 'records': [], 'base': None}
            peers.append(peer)
            peer['buf'] = mmap.mmap(handle.fileno(), 0, access=mmap.ACCESS_READ)
            peer_top, peer['records'] = load_images(peer['buf'])
            peer['base'] = header_vmaddr(peer_top)
            if own_known and level == self_level:
                reader.note('--peer {} is at the level of this file, so it is not used'.format(path))
        by_level = {peer['level']: peer for peer in peers if not (own_known and peer['level'] == self_level)}
        wanted = {OWN: set()}
        for level in by_level:
            wanted[level] = set()

        def locate(ptr):
            if ptr['level'] is None or (own_known and ptr['level'] == self_level):
                where, base = OWN, reader.base
            elif ptr['level'] in by_level:
                where, base = ptr['level'], by_level[ptr['level']]['base']
            else:
                return None, None
            addr = base + ptr['target']
            wanted[where].add(addr)
            return where, addr

        placed = []
        for cls, meta, sup, slots, end in decoded:
            for ptr in [meta, sup] + slots:
                if ptr is not None:
                    label = level_label(ptr['level'])
                    summary['levels'][label] = summary['levels'].get(label, 0) + 1
            sup_place = locate(sup) if sup is not None else (None, None)
            placed.append((cls, sup, sup_place, [(ptr, locate(ptr)) for ptr in slots], end))

        found = {OWN: symbols_at(buf, all_records, wanted[OWN])}
        for level, peer in by_level.items():
            found[level] = symbols_at(peer['buf'], peer['records'], wanted[level])
        summary['own_targets'] = len(wanted[OWN])
        summary['own_named'] = len(found[OWN])

        for cls, sup, (where, addr), slot_places, end in placed:
            cls['superclass'] = superclass_ref(cls, reader, sup, where, addr, found)
            cls['vtable_end'] = end
            for index, (ptr, (slot_where, slot_addr)) in enumerate(slot_places):
                slot = {'slot': index, 'offset': hx(index * POINTER.size)}
                slot.update(target_ref(ptr, slot_where, slot_addr, found))
                owner = classify(slot['symbol']) if slot['symbol'] else None
                slot['class'] = owner[0] if owner else None
                cls['vtable_slots'].append(slot)
                summary['slots'] += 1
                if slot['symbol'] is not None:
                    summary['named'] += 1
                if slot['addr'] is None:
                    summary['unresolved'] += 1
        for peer in peers:
            used = peer['level'] in by_level and by_level[peer['level']] is peer
            summary['peers'].append({
                'level': peer['level'], 'file': peer['file'], 'header_vmaddr': hx(peer['base']), 'used': used,
                'targets': len(wanted[peer['level']]) if used else 0,
                'named': len(found[peer['level']]) if used else 0})
        if summary['slots'] and not summary['named']:
            reader.note('VACUOUS: no vtable slot target matched a symbol, so no slot below is named')
    except (MachOError, OSError, ValueError) as exc:
        summary['error'] = str(exc)
    finally:
        for peer in peers:
            if peer['buf'] is not None:
                peer['buf'].close()
            peer['handle'].close()
    if reader is not None:
        summary['notes'] = list(reader.notes)
    return summary


def pointer_refs(cls):
    """Yield a class's decoded-pointer refs, each of which may name a symbol."""
    sup = cls.get('superclass')
    if sup is not None and sup['pointer'] is not None:
        yield sup['pointer']
    for slot in cls.get('vtable_slots', ()):
        yield slot


def describe_target(ref):
    text = '{} +{}'.format('raw' if ref['level'] is None else 'level {}'.format(ref['level']), ref['target'])
    if ref['addr'] is not None:
        text += ' = ' + ref['addr']
    if ref['symbol'] is not None:
        text += '  ' + (ref['demangled'] or ref['symbol'])
    return text


def pointer_lines(cls, show_slots):
    """Return the text lines for a class's decoded superclass and vtable."""
    sup = cls.get('superclass')
    if sup is None:
        return []
    detail = '' if sup['pointer'] is None else '  [{}]'.format(describe_target(sup['pointer']))
    lines = ['  {:<17} {} ({}){}'.format('superclass', sup['name'] or 'UNKNOWN', sup['status'], detail)]
    if cls['vtable'] is not None:
        slots = cls['vtable_slots']
        lines.append('  {:<17} {} from the address point, {} named; stopped at {}'.format(
            'vtable slots', len(slots), sum(1 for slot in slots if slot['symbol']),
            VTABLE_END.get(cls['vtable_end'], cls['vtable_end'])))
        if show_slots:
            for slot in slots:
                lines.append('    {:>4}  {:>6}  {}'.format(slot['slot'], slot['offset'], describe_target(slot)))
    return lines


def print_pointer_summary(summary):
    if summary is None:
        return
    if summary['error']:
        print('pointers: error: ' + summary['error'])
    if summary['mode'] is not None:
        formats = ', '.join('{} in {} segments'.format(name, count) for name, count in summary['formats'].items())
        print('pointers: {}{}, header vmaddr {}'.format(
            summary['mode'], ' ({})'.format(formats) if formats else '', summary['header_vmaddr']))
        print('cache level of this file: {} ({})'.format(
            '-' if summary['self_level'] is None else summary['self_level'], summary['level_basis'] or 'not decided'))
        levels = ', '.join('{} x{}'.format(level, count) for level, count in summary['levels'].items())
        print('pointer levels read: {}'.format(levels or 'none'))
        print('vtable slots: {} decoded, {} named, {} at a level nothing loaded covers'.format(
            summary['slots'], summary['named'], summary['unresolved']))
        print('targets in this file: {} looked up, {} named'.format(summary['own_targets'], summary['own_named']))
        for peer in summary['peers']:
            print('peer level {}: {}, header vmaddr {}: {} targets looked up, {} named{}'.format(
                peer['level'], peer['file'], peer['header_vmaddr'], peer['targets'], peer['named'],
                '' if peer['used'] else ' (not used)'))
    for note in summary['notes']:
        print('note: ' + note)


def class_refs(cls):
    for role, _ in CLASS_ROLES:
        if cls[role] is not None:
            yield cls[role]
    for ref in cls['methods'] + cls['data']:
        yield ref


def matches(name, demangled, patterns):
    if not patterns:
        return True
    return any(pattern in name or (demangled is not None and pattern in demangled) for pattern in patterns)


def symbol_json(sym, names):
    out = dict(sym)
    out['value'] = hx(sym['value'])
    out['fileoff'] = hx(sym['fileoff'])
    out['demangled'] = names.get(sym['name'])
    return out


def describe_ref(ref):
    return '{}  file {}  span {}  {}  {}'.format(
        ref['value'], ref['fileoff'] or '-', ref['span'] or '-', ref['section'] or '-', ref['name'])


def print_symbols(reports):
    for report in reports:
        if report['error']:
            print('== {}: error: {}'.format(report['entry'], report['error']))
            continue
        if report['nsyms'] is None:
            print('== {}: no LC_SYMTAB'.format(report['entry']))
            continue
        print('== {}: {} shown, {} matched, LC_SYMTAB has {} (offsets: {})'.format(
            report['entry'], len(report['symbols']), report['matched'], report['nsyms'], report['offsets']))
        for sym in report['symbols']:
            scope = ('pext' if sym['private_external'] else 'ext') if sym['external'] else 'loc'
            name = sym['name'] if sym['demangled'] is None else '{}  [{}]'.format(sym['demangled'], sym['name'])
            print('{:>18}  {:>12}  {:<4} {:<4} {:<28} {}'.format(
                sym['value'], sym['fileoff'] or '-', sym['type'], scope, sym['section'] or '-', name))


def print_classes(reports, show_methods):
    for report in reports:
        if report['error']:
            print('== {}: error: {}'.format(report['entry'], report['error']))
            continue
        if report['nsyms'] is None:
            print('== {}: no LC_SYMTAB'.format(report['entry']))
            continue
        print('== {}: {} classes, LC_SYMTAB has {} (offsets: {})'.format(
            report['entry'], len(report['classes']), report['nsyms'], report['offsets']))
        for cls in report['classes']:
            print(cls['class'])
            for role, label in CLASS_ROLES:
                if cls[role] is not None:
                    print('  {:<17} {}'.format(label, describe_ref(cls[role])))
            print('  {:<17} {} in address order (not vtable order); {} data; {} MetaClass members'.format(
                'methods', len(cls['methods']), len(cls['data']), cls['metaclass_members']))
            if show_methods:
                for ref in cls['methods']:
                    print('    {}  {}'.format(ref['value'], ref['demangled'] or ref['name']))


def list_entries(args, size, top, records):
    rows = []
    status = 0
    for record in records:
        image = record['image']
        symtab = image['symtab'] if image else None
        row = {'id': record['id'], 'vmaddr': hx(record['vmaddr']), 'fileoff': hx(record['fileoff']),
               'offsets': record['base_kind'], 'error': record['error'], 'segments': [], 'symtab': None}
        if record['error']:
            status = 1
        if image:
            row['segments'] = [{'name': seg['name'], 'vmaddr': hx(seg['vmaddr']), 'vmsize': hx(seg['vmsize']),
                                'fileoff': hx(seg['fileoff']), 'filesize': hx(seg['filesize'])}
                               for seg in image['segments']]
        if symtab:
            base = record['base']
            in_file = (base + symtab['symoff'] + symtab['nsyms'] * NLIST_64.size <= size
                       and base + symtab['stroff'] + symtab['strsize'] <= size)
            row['symtab'] = {'symoff': hx(symtab['symoff']), 'nsyms': symtab['nsyms'],
                             'stroff': hx(symtab['stroff']), 'strsize': hx(symtab['strsize']),
                             'in_file': in_file}
        rows.append(row)
    if args.json:
        json.dump({'file': args.kc, 'size': size, 'fileset': top['filetype'] == MH_FILESET,
                   'filetype': hx(top['filetype']), 'entries': rows}, sys.stdout, indent=1)
        print()
        return status
    kind = 'MH_FILESET' if top['filetype'] == MH_FILESET else 'filetype 0x{:x}'.format(top['filetype'])
    print('{}: {}, {} fileset entries, {} bytes'.format(args.kc, kind, len(top['entries']), size))
    print(ROW.format('vmaddr', 'fileoff', 'offsets', 'nsyms', 'id'))
    for row in rows:
        symtab = row['symtab']
        if symtab is None:
            nsyms = '-'
        else:
            nsyms = str(symtab['nsyms']) + ('' if symtab['in_file'] else '!')
        print(ROW.format(row['vmaddr'] or '-', row['fileoff'] or '-', row['offsets'] or '-', nsyms, row['id']))
        if row['error']:
            print('    error: ' + row['error'])
    if any(row['symtab'] and not row['symtab']['in_file'] for row in rows):
        print('! = LC_SYMTAB points outside the file')
    return status


def run(args, buf):
    try:
        top, records = load_images(buf)
    except MachOError as exc:
        return fail('{}: {}'.format(args.kc, exc))
    if args.entry:
        known = set(record['id'] for record in records)
        missing = [name for name in args.entry if name not in known]
        if missing:
            return fail('{} has no entry {} (see --list-entries)'.format(args.kc, ', '.join(missing)))
        records = [record for record in records if record['id'] in args.entry]
    if args.list_entries:
        return list_entries(args, len(buf), top, records)

    tool = None if args.no_demangle else find_cxxfilt(args.cxxfilt)
    key = 'classes' if args.classes else 'symbols'
    status = 0
    reports = []
    for record in records:
        report = {'entry': record['id'], 'offsets': record['base_kind'], 'error': record['error'],
                  'nsyms': None, key: []}
        reports.append(report)
        image = record['image']
        if image is None:
            status = 1
            continue
        layouts = [(image['segments'], record['base']), (top['segments'], 0)]
        try:
            symbols = read_symbols(buf, record, layouts,
                                   args.undefined and not args.classes, args.stabs and not args.classes)
        except MachOError as exc:
            report['error'] = str(exc)
            status = 1
            continue
        if image['symtab'] is not None:
            report['nsyms'] = image['symtab']['nsyms']
        if args.classes:
            report[key] = group_classes(symbols, args.match, span_finder(symbols, image['sections']))
        else:
            report[key] = symbols

    if args.classes:
        refs = [ref for report in reports for cls in report[key] for ref in class_refs(cls)]
        names = demangle([ref['name'] for ref in refs], tool)
        for ref in refs:
            ref['demangled'] = names.get(ref['name'])
    else:
        names = demangle([sym['name'] for report in reports for sym in report[key]], tool)
        for report in reports:
            kept = [sym for sym in report[key] if matches(sym['name'], names.get(sym['name']), args.match)]
            report['matched'] = len(kept)
            if args.limit > 0:
                kept = kept[:args.limit]
            report[key] = [symbol_json(sym, names) for sym in kept]

    if args.match:
        reports = [report for report in reports if report['error'] or report[key]]
    if args.json:
        json.dump({'file': args.kc, 'size': len(buf), 'fileset': top['filetype'] == MH_FILESET,
                   'mode': key, 'cxxfilt': tool, 'entries': reports}, sys.stdout, indent=1)
        print()
    elif args.classes:
        print_classes(reports, args.methods)
    else:
        print_symbols(reports)
    if tool is None and not args.no_demangle:
        fail('no llvm-cxxfilt found, so names are mangled (pass --cxxfilt PATH)')
    return status


def build_parser():
    parser = argparse.ArgumentParser(
        description='Dump symbol tables from the entries of a kernel collection (*.kc). Read-only.')
    parser.add_argument('kc', help='kernel collection, or any little-endian 64-bit Mach-O')
    parser.add_argument('--list-entries', action='store_true',
                        help='list entries, their offset convention and symbol counts, then stop')
    parser.add_argument('--entry', action='append', default=[], metavar='ID',
                        help='only this bundle ID, repeatable; (collection) selects the top-level table')
    parser.add_argument('--match', action='append', default=[], metavar='TEXT',
                        help='keep symbols, or with --classes classes, whose name contains TEXT; '
                             'repeatable, any may match')
    parser.add_argument('--classes', action='store_true', help='group defined C++ symbols by class')
    parser.add_argument('--methods', action='store_true',
                        help='with --classes, print member functions in text output')
    parser.add_argument('--undefined', action='store_true', help='also list undefined (imported) symbols')
    parser.add_argument('--stabs', action='store_true', help='also list debug (STAB) entries')
    parser.add_argument('--limit', type=int, default=0, metavar='N',
                        help='symbol mode: at most N symbols per entry (default 0, no limit)')
    parser.add_argument('--cxxfilt', metavar='PATH', help='llvm-cxxfilt to use for demangling')
    parser.add_argument('--no-demangle', action='store_true', help='keep names mangled')
    parser.add_argument('--json', action='store_true', help='print JSON instead of text')
    return parser


def main(argv=None):
    args = build_parser().parse_args(argv)
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(errors='replace')
    try:
        handle = open(args.kc, 'rb')
    except OSError as exc:
        return fail(str(exc))
    with handle:
        if os.fstat(handle.fileno()).st_size < HEADER_64.size:
            return fail('{} is too small to be a Mach-O file'.format(args.kc))
        buf = mmap.mmap(handle.fileno(), 0, access=mmap.ACCESS_READ)
        try:
            return run(args, buf)
        finally:
            buf.close()


if __name__ == '__main__':
    sys.exit(main())
