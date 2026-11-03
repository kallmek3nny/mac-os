#!/usr/bin/env python3
'''Read-only export/import summary and symbol-set diff for Mach-O dylibs.

Built for METAL-9 (libigdmd.dylib in the ICL/KBL GL and MTL driver
bundles), but works on any thin or fat Mach-O image.

Usage:
  python tools/dylib_exports.py PATH [PATH ...]
      [--name libigdmd.dylib] [--keyword KW ...] [--ignore-case]
      [--list N] [--baseline N] [--arch ARCH] [--json OUT] [--full]

PATH may be a Mach-O file or a directory. Directories are searched
recursively for files named --name (case-insensitive). Inputs are only
opened for reading; --json writes the report to OUT and refuses to
overwrite an input.

Exports come from the export trie (LC_DYLD_INFO[_ONLY] or
LC_DYLD_EXPORTS_TRIE), falling back to external defined symtab entries.
Imports are the union of undefined external symtab entries, chained-fixup
imports and bind/lazy-bind opcode symbols. Weak-bind (coalescing) names
are counted separately because the image may define them itself.
'''

import argparse
import collections
import hashlib
import json
import os
import struct
import sys
import zlib

FAT_MAGIC = 0xCAFEBABE
FAT_MAGIC_64 = 0xCAFEBABF
MH_MAGIC = 0xFEEDFACE
MH_MAGIC_64 = 0xFEEDFACF
MH_CIGAM = 0xCEFAEDFE
MH_CIGAM_64 = 0xCFFAEDFE

LC_REQ_DYLD = 0x80000000
LC_SYMTAB = 0x2
LC_LOAD_DYLIB = 0xC
LC_ID_DYLIB = 0xD
LC_UUID = 0x1B
LC_LOAD_WEAK_DYLIB = 0x18 | LC_REQ_DYLD
LC_REEXPORT_DYLIB = 0x1F | LC_REQ_DYLD
LC_LAZY_LOAD_DYLIB = 0x20
LC_DYLD_INFO = 0x22
LC_DYLD_INFO_ONLY = 0x22 | LC_REQ_DYLD
LC_LOAD_UPWARD_DYLIB = 0x23 | LC_REQ_DYLD
LC_DYLD_EXPORTS_TRIE = 0x33 | LC_REQ_DYLD
LC_DYLD_CHAINED_FIXUPS = 0x34 | LC_REQ_DYLD

DYLIB_LOAD_CMDS = {
    LC_LOAD_DYLIB: 'load',
    LC_LOAD_WEAK_DYLIB: 'weak',
    LC_REEXPORT_DYLIB: 'reexport',
    LC_LAZY_LOAD_DYLIB: 'lazy',
    LC_LOAD_UPWARD_DYLIB: 'upward',
}

CPU_NAMES = {
    7: 'i386',
    0x01000007: 'x86_64',
    12: 'arm',
    0x0100000C: 'arm64',
    0x0200000C: 'arm64_32',
    18: 'ppc',
    0x01000012: 'ppc64',
}

FILETYPES = {1: 'object', 2: 'execute', 6: 'dylib', 7: 'dylinker',
             8: 'bundle', 9: 'dylib_stub', 11: 'kext_bundle'}

N_STAB = 0xE0
N_PEXT = 0x10
N_TYPE = 0x0E
N_EXT = 0x01
N_UNDF = 0x0
N_ABS = 0x2
N_INDR = 0xA
N_SECT = 0xE

EXPORT_KIND_MASK = 0x03
EXPORT_WEAK = 0x04
EXPORT_REEXPORT = 0x08
EXPORT_STUB_AND_RESOLVER = 0x10
EXPORT_KINDS = {0: 'regular', 1: 'thread_local', 2: 'absolute'}

BIND_NON_WEAK_DEFINITION = 0x08

SPECIAL_ORDINALS = {0: '<self>', -1: '<main-executable>',
                    -2: '<flat-lookup>', -3: '<weak-lookup>'}

CONTAINER_EXTS = ('.bundle', '.framework', '.kext', '.app', '.plugin')

DEFAULT_KEYWORDS = [
    'MTL', 'Metal', 'IGAccel', 'IOAccel', 'IGC', 'Shader', 'Compiler',
    'Pushbuffer', 'CommandBuffer', 'Texture', 'Sampler', 'Kernel',
    'Gen9', 'Gen11', 'Gen12', 'SKL', 'KBL', 'CFL', 'ICL', 'GLK', 'TGL',
]

DIFF_KEYS = (
    ('+export', 'exports_added'), ('-export', 'exports_removed'),
    ('+import', 'imports_added'), ('-import', 'imports_removed'),
    ('+dylib', 'dylibs_added'), ('-dylib', 'dylibs_removed'),
)


class MachOError(Exception):
    pass


def read_uleb(buf, pos, end):
    result = 0
    shift = 0
    while True:
        if pos >= end:
            raise MachOError('ULEB128 runs past end of table')
        byte = buf[pos]
        pos += 1
        result |= (byte & 0x7F) << shift
        if byte < 0x80:
            return result, pos
        shift += 7
        if shift > 70:
            raise MachOError('ULEB128 too long')


def read_sleb(buf, pos, end):
    result = 0
    shift = 0
    while True:
        if pos >= end:
            raise MachOError('SLEB128 runs past end of table')
        byte = buf[pos]
        pos += 1
        result |= (byte & 0x7F) << shift
        shift += 7
        if byte < 0x80:
            if byte & 0x40:
                result -= 1 << shift
            return result, pos
        if shift > 70:
            raise MachOError('SLEB128 too long')


def read_cbytes(buf, pos, end):
    stop = buf.find(0, pos, end)
    if stop < 0:
        raise MachOError('unterminated string at %#x' % pos)
    return buf[pos:stop], stop + 1


def read_cstr(buf, pos, end):
    raw, pos = read_cbytes(buf, pos, end)
    return raw.decode('utf-8', 'replace'), pos


def arch_name(cputype, cpusubtype):
    sub = cpusubtype & 0x00FFFFFF
    if cputype == 0x0100000C and sub == 2:
        return 'arm64e'
    if cputype == 0x01000007 and sub == 8:
        return 'x86_64h'
    return CPU_NAMES.get(cputype, 'cpu%#x' % cputype)


def fmt_version(v):
    return '%d.%d.%d' % (v >> 16, (v >> 8) & 0xFF, v & 0xFF)


def fmt_uuid(raw):
    h = raw.hex().upper()
    return '-'.join((h[0:8], h[8:12], h[12:16], h[16:20], h[20:32]))


def lib_name(ordinal, dylibs, short=False):
    if ordinal in SPECIAL_ORDINALS:
        return SPECIAL_ORDINALS[ordinal]
    if ordinal is not None and 1 <= ordinal <= len(dylibs):
        name = dylibs[ordinal - 1]['name']
        return name.rsplit('/', 1)[-1] if short else name
    return '<ordinal %s>' % ordinal


def table_range(base, end, off, size, what, warnings):
    if not size:
        return None
    start = base + off
    stop = start + size
    if off == 0 or stop > end:
        warnings.append('%s table out of bounds (off %#x, size %#x)' % (what, off, size))
        return None
    return start, stop


def parse_trie(buf, start, stop, warnings):
    exports = {}
    stack = [(0, b'')]
    seen = set()
    try:
        while stack:
            node, prefix = stack.pop()
            if node in seen:
                continue
            seen.add(node)
            p = start + node
            if p >= stop:
                warnings.append('export trie node %#x out of bounds' % node)
                continue
            term_size, p = read_uleb(buf, p, stop)
            children = p + term_size
            if term_size:
                term_end = min(children, stop)
                name = prefix.decode('utf-8', 'replace')
                flags, q = read_uleb(buf, p, term_end)
                kind = flags & EXPORT_KIND_MASK
                entry = {'kind': EXPORT_KINDS.get(kind, str(kind))}
                if flags & EXPORT_WEAK:
                    entry['weak'] = True
                if flags & EXPORT_REEXPORT:
                    ordinal, q = read_uleb(buf, q, term_end)
                    imported, q = read_cstr(buf, q, term_end)
                    entry['kind'] = 'reexport'
                    entry['ordinal'] = ordinal
                    entry['import_name'] = imported or name
                else:
                    address, q = read_uleb(buf, q, term_end)
                    entry['address'] = address
                    if flags & EXPORT_STUB_AND_RESOLVER:
                        resolver, q = read_uleb(buf, q, term_end)
                        entry['resolver'] = resolver
                exports[name] = entry
            if children >= stop:
                continue
            count = buf[children]
            p = children + 1
            for _ in range(count):
                edge, p = read_cbytes(buf, p, stop)
                child, p = read_uleb(buf, p, stop)
                stack.append((child, prefix + edge))
    except MachOError as exc:
        warnings.append('export trie: %s' % exc)
    return exports


def parse_symtab(data, base, end, e, is64, symtab, warnings):
    symoff, nsyms, stroff, strsize = symtab
    entsize = 16 if is64 else 12
    fmt = e + ('IBBHQ' if is64 else 'IBBHI')
    sym_start = base + symoff
    sym_stop = sym_start + nsyms * entsize
    str_start = base + stroff
    str_stop = str_start + strsize
    defined = {}
    undefined = {}
    if not nsyms:
        return defined, undefined
    if sym_stop > end or str_stop > end:
        warnings.append('symtab out of bounds')
        return defined, undefined
    for strx, ntype, _nsect, ndesc, nvalue in struct.iter_unpack(fmt, data[sym_start:sym_stop]):
        if ntype & N_STAB or not ntype & N_EXT:
            continue
        if strx == 0 or strx >= strsize:
            continue
        try:
            name, _ = read_cstr(data, str_start + strx, str_stop)
        except MachOError as exc:
            warnings.append('symtab: %s' % exc)
            continue
        kind = ntype & N_TYPE
        if kind == N_UNDF:
            if nvalue:
                continue  # common symbol, not an import
            ordinal = (ndesc >> 8) & 0xFF
            if ordinal == 0xFE:
                ordinal = -2
            elif ordinal == 0xFF:
                ordinal = -1
            undefined[name] = ordinal
        elif not ntype & N_PEXT and kind in (N_SECT, N_ABS, N_INDR):
            defined[name] = nvalue
    return defined, undefined


def parse_chained_imports(data, start, stop, e, warnings):
    imports = {}
    if stop - start < 28:
        warnings.append('chained fixups header truncated')
        return imports
    (_version, _starts, imports_off, symbols_off, count,
     imports_format, symbols_format) = struct.unpack_from(e + '7I', data, start)
    sizes = {1: 4, 2: 8, 3: 16}
    if imports_format not in sizes:
        warnings.append('unknown chained imports format %d' % imports_format)
        return imports
    entsize = sizes[imports_format]
    first = start + imports_off
    if first + count * entsize > stop:
        warnings.append('chained imports table out of bounds')
        return imports
    pool_start = start + symbols_off
    if symbols_format == 0:
        pool, pool_base, pool_stop = data, pool_start, stop
    elif symbols_format == 1:
        try:
            pool = zlib.decompress(data[pool_start:stop])
        except zlib.error as exc:
            warnings.append('chained symbol pool: %s' % exc)
            return imports
        pool_base, pool_stop = 0, len(pool)
    else:
        warnings.append('unknown chained symbols format %d' % symbols_format)
        return imports
    for i in range(count):
        p = first + i * entsize
        if imports_format == 3:
            raw = struct.unpack_from(e + 'Q', data, p)[0]
            ordinal = raw & 0xFFFF
            if ordinal >= 0xFFF0:
                ordinal -= 0x10000
            name_off = raw >> 32
        else:
            raw = struct.unpack_from(e + 'I', data, p)[0]
            ordinal = raw & 0xFF
            if ordinal >= 0xF0:
                ordinal -= 0x100
            name_off = raw >> 9
        try:
            name, _ = read_cstr(pool, pool_base + name_off, pool_stop)
        except MachOError as exc:
            warnings.append('chained import %d: %s' % (i, exc))
            continue
        imports.setdefault(name, ordinal)
    return imports


def parse_bind(data, start, stop, kind, warnings):
    found = {}
    p = start
    ordinal = 0
    name = None
    flags = 0
    try:
        while p < stop:
            byte = data[p]
            p += 1
            op = byte & 0xF0
            imm = byte & 0x0F
            if op == 0x00:
                if kind != 'lazy_bind':
                    break
            elif op == 0x10:
                ordinal = imm
            elif op == 0x20:
                ordinal, p = read_uleb(data, p, stop)
            elif op == 0x30:
                ordinal = (imm | 0xF0) - 0x100 if imm else 0
            elif op == 0x40:
                raw, p = read_cbytes(data, p, stop)
                name = raw.decode('utf-8', 'replace')
                flags = imm
            elif op == 0x50:
                pass
            elif op == 0x60:
                _, p = read_sleb(data, p, stop)
            elif op in (0x70, 0x80):
                _, p = read_uleb(data, p, stop)
            elif op in (0x90, 0xA0, 0xB0, 0xC0):
                if op == 0xA0:
                    _, p = read_uleb(data, p, stop)
                elif op == 0xC0:
                    _, p = read_uleb(data, p, stop)
                    _, p = read_uleb(data, p, stop)
                if name is not None:
                    if kind == 'weak_bind':
                        if not flags & BIND_NON_WEAK_DEFINITION:
                            found.setdefault(name, None)
                    else:
                        found.setdefault(name, ordinal)
            elif op == 0xD0:
                if imm == 0:
                    _, p = read_uleb(data, p, stop)
                elif imm != 1:
                    raise MachOError('unknown threaded bind sub-opcode %d' % imm)
            else:
                raise MachOError('unknown bind opcode %#x at +%#x' % (byte, p - 1 - start))
    except MachOError as exc:
        warnings.append('%s: %s' % (kind, exc))
    return found


def parse_slice(data, base, size):
    end = base + size
    warnings = []
    if size < 28:
        raise MachOError('slice too small for a Mach-O header')
    magic = struct.unpack_from('<I', data, base)[0]
    if magic in (MH_MAGIC, MH_MAGIC_64):
        e = '<'
    elif magic in (MH_CIGAM, MH_CIGAM_64):
        e = '>'
    else:
        raise MachOError('not a Mach-O image (magic %#010x)' % magic)
    is64 = magic in (MH_MAGIC_64, MH_CIGAM_64)
    cputype, cpusubtype, filetype, ncmds, sizeofcmds, _flags = struct.unpack_from(e + '6I', data, base + 4)
    pos = base + (32 if is64 else 28)
    lc_end = pos + sizeofcmds
    if lc_end > end:
        raise MachOError('load commands run past end of image')
    info = {
        'arch': arch_name(cputype, cpusubtype),
        'filetype': FILETYPES.get(filetype, str(filetype)),
        'install_name': None,
        'current_version': None,
        'compat_version': None,
        'uuid': None,
        'dylibs': [],
    }
    symtab = None
    chained = None
    tries = []
    binds = []
    for index in range(ncmds):
        if pos + 8 > lc_end:
            warnings.append('load command %d truncated' % index)
            break
        cmd, cmdsize = struct.unpack_from(e + 'II', data, pos)
        if cmdsize < 8 or pos + cmdsize > lc_end:
            warnings.append('load command %d has bad size %d' % (index, cmdsize))
            break
        try:
            if cmd in DYLIB_LOAD_CMDS or cmd == LC_ID_DYLIB:
                name_off, _stamp, cur, compat = struct.unpack_from(e + '4I', data, pos + 8)
                name, _ = read_cstr(data, pos + name_off, pos + cmdsize)
                if cmd == LC_ID_DYLIB:
                    info['install_name'] = name
                    info['current_version'] = fmt_version(cur)
                    info['compat_version'] = fmt_version(compat)
                else:
                    info['dylibs'].append({'name': name, 'kind': DYLIB_LOAD_CMDS[cmd],
                                           'current_version': fmt_version(cur)})
            elif cmd == LC_UUID and cmdsize >= 24:
                info['uuid'] = fmt_uuid(data[pos + 8:pos + 24])
            elif cmd == LC_SYMTAB and cmdsize >= 24:
                symtab = struct.unpack_from(e + '4I', data, pos + 8)
            elif cmd in (LC_DYLD_INFO, LC_DYLD_INFO_ONLY) and cmdsize >= 48:
                f = struct.unpack_from(e + '10I', data, pos + 8)
                binds.extend([('bind', f[2], f[3]), ('weak_bind', f[4], f[5]),
                              ('lazy_bind', f[6], f[7])])
                tries.append(('dyld_info', f[8], f[9]))
            elif cmd == LC_DYLD_EXPORTS_TRIE and cmdsize >= 16:
                off, sz = struct.unpack_from(e + '2I', data, pos + 8)
                tries.append(('exports_trie', off, sz))
            elif cmd == LC_DYLD_CHAINED_FIXUPS and cmdsize >= 16:
                chained = struct.unpack_from(e + '2I', data, pos + 8)
        except (MachOError, struct.error) as exc:
            warnings.append('load command %d: %s' % (index, exc))
        pos += cmdsize

    defined, undefined = {}, {}
    if symtab:
        defined, undefined = parse_symtab(data, base, end, e, is64, symtab, warnings)

    exports = {}
    export_sources = []
    for src, off, sz in tries:
        rng = table_range(base, end, off, sz, src, warnings)
        if rng:
            exports.update(parse_trie(data, rng[0], rng[1], warnings))
            export_sources.append(src)
    if not exports and defined:
        exports = {n: {'kind': 'symtab', 'address': v} for n, v in defined.items()}
        export_sources.append('symtab')

    imports = dict(undefined)
    import_sources = {'symtab': len(undefined)}
    if chained:
        rng = table_range(base, end, chained[0], chained[1], 'chained fixups', warnings)
        found = parse_chained_imports(data, rng[0], rng[1], e, warnings) if rng else {}
        import_sources['chained_fixups'] = len(found)
        for n, o in found.items():
            imports.setdefault(n, o)
    weak_binds = {}
    for kind, off, sz in binds:
        rng = table_range(base, end, off, sz, kind, warnings)
        if not rng:
            continue
        found = parse_bind(data, rng[0], rng[1], kind, warnings)
        if kind == 'weak_bind':
            weak_binds.update(found)
            continue
        import_sources[kind] = len(found)
        for n, o in found.items():
            imports.setdefault(n, o)

    info['exports'] = exports
    info['export_sources'] = export_sources
    info['imports'] = imports
    info['import_sources'] = import_sources
    info['weak_binds'] = sorted(weak_binds)
    info['warnings'] = warnings
    return info


def fat_slices(data):
    if len(data) < 8:
        return []
    magic, nfat = struct.unpack_from('>II', data, 0)
    if magic not in (FAT_MAGIC, FAT_MAGIC_64) or not 0 < nfat < 64:
        return []
    wide = magic == FAT_MAGIC_64
    step = 32 if wide else 20
    if 8 + nfat * step > len(data):
        return []
    slices = []
    for i in range(nfat):
        p = 8 + i * step
        if wide:
            cputype, cpusub, off, size = struct.unpack_from('>IIQQ', data, p)
        else:
            cputype, cpusub, off, size = struct.unpack_from('>IIII', data, p)
        slices.append((arch_name(cputype, cpusub), off, size))
    return slices


def collect_files(paths, name):
    want = name.lower()
    found = []
    missing = []
    seen = set()
    for p in paths:
        if os.path.isdir(p):
            candidates = []
            for root, dirs, files in os.walk(p):
                dirs.sort()
                for f in sorted(files):
                    if f.lower() == want:
                        candidates.append(os.path.join(root, f))
        elif os.path.isfile(p):
            candidates = [p]
        else:
            missing.append(p)
            continue
        for c in candidates:
            key = os.path.normcase(os.path.realpath(c))
            if key not in seen:
                seen.add(key)
                found.append(c)
    return found, missing


def make_label(path):
    parts = os.path.normpath(os.path.abspath(path)).replace(os.sep, '/').split('/')
    for part in reversed(parts[:-1]):
        if part.lower().endswith(CONTAINER_EXTS):
            return os.path.splitext(part)[0]
    return parts[-1]


def build_entries(files, arch_filter):
    entries = []
    for path in files:
        try:
            with open(path, 'rb') as fh:
                data = fh.read()
        except OSError as exc:
            entries.append({'path': path, 'size': None, 'sha256': None, 'slice': None,
                            'error': 'read failed: %s' % exc})
            continue
        digest = hashlib.sha256(data).hexdigest()
        slices = fat_slices(data)
        fat = bool(slices)
        if not fat:
            slices = [(None, 0, len(data))]
        for arch, off, size in slices:
            ent = {'path': path, 'size': len(data), 'sha256': digest,
                   'slice': arch if fat else None}
            try:
                if off + size > len(data):
                    raise MachOError('fat slice %s runs past end of file' % arch)
                ent['info'] = parse_slice(data, off, size)
            except (MachOError, struct.error, IndexError, ValueError) as exc:
                ent['error'] = str(exc)
            if arch_filter and ent.get('info') and ent['info']['arch'] != arch_filter:
                continue
            entries.append(ent)
    return entries


def keyword_hits(names, keywords, ignore_case):
    if ignore_case:
        pairs = [(n.lower(), n) for n in names]
    else:
        pairs = [(n, n) for n in names]
    out = {}
    for kw in keywords:
        k = kw.lower() if ignore_case else kw
        out[kw] = sorted(orig for key, orig in pairs if k in key)
    return out


def print_entry(x):
    print('== %s' % x['label'])
    print('   path: %s' % x['path'])
    if x['size'] is not None:
        print('   file: %s bytes  sha256 %s' % (format(x['size'], ','), x['sha256']))
    if 'info' not in x:
        print('   ERROR: %s' % x.get('error', 'unknown'))
        return
    info = x['info']
    print('   %s %s  uuid %s' % (info['arch'], info['filetype'], info['uuid'] or '-'))
    if info['install_name']:
        print('   install name: %s (current %s, compat %s)' % (
            info['install_name'], info['current_version'], info['compat_version']))
    kinds = collections.Counter(v['kind'] for v in info['exports'].values())
    print('   exports: %d via %s (%s)' % (
        len(info['exports']), '+'.join(info['export_sources']) or 'none',
        ', '.join('%s %d' % kv for kv in sorted(kinds.items()))))
    srcs = ', '.join('%s %d' % kv for kv in info['import_sources'].items())
    print('   imports: %d (%s); weak-bind names: %d' % (
        len(info['imports']), srcs, len(info['weak_binds'])))
    names = [d['name'].rsplit('/', 1)[-1] for d in info['dylibs']]
    print('   dependent dylibs: %d%s' % (len(names), (': ' + ', '.join(names)) if names else ''))
    libs = collections.Counter(lib_name(o, info['dylibs'], short=True)
                               for o in info['imports'].values())
    if libs:
        print('   imports by library: ' + ', '.join('%s %d' % kv for kv in libs.most_common(10)))
    for w in info['warnings'][:10]:
        print('   warning: %s' % w)
    if len(info['warnings']) > 10:
        print('   ... %d more warnings' % (len(info['warnings']) - 10))


def print_keywords(ok, keywords, ignore_case):
    print()
    print('== keyword hits, exports/imports%s' % (' (ignore case)' if ignore_case else ''))
    print('%-16s%s' % ('keyword', ''.join('%12s' % ('#%d' % x['index']) for x in ok)))
    for kw in keywords:
        cells = ''.join('%12s' % ('%d/%d' % (len(x['hits']['exports'][kw]),
                                             len(x['hits']['imports'][kw]))) for x in ok)
        print('%-16s%s' % (kw, cells))
    for kw in keywords:
        names = sorted(set().union(*(x['hits']['exports'][kw] for x in ok)))
        if names:
            more = len(names) - 3
            print('  %s e.g. %s%s' % (kw, ', '.join(names[:3]),
                                       ' (+%d more)' % more if more > 0 else ''))


def print_diffs(ok, base, limit):
    print()
    print('== diff vs %s' % base['label'])
    for x in ok:
        if x is base:
            continue
        d = x['diff']
        print('%s: exports +%d -%d, imports +%d -%d, dylibs +%d -%d%s' % (
            x['label'], len(d['exports_added']), len(d['exports_removed']),
            len(d['imports_added']), len(d['imports_removed']),
            len(d['dylibs_added']), len(d['dylibs_removed']),
            ' [identical file]' if d['identical_file'] else ''))
        for tag, key in DIFF_KEYS:
            names = d[key]
            for n in names[:limit]:
                print('   %s %s' % (tag, n))
            if len(names) > limit:
                print('   %s ... %d more' % (tag, len(names) - limit))
    for kind in ('export', 'import'):
        sets = [x[kind + '_names'] for x in ok]
        print('%ss common to all %d: %d; union: %d' % (
            kind, len(ok), len(set.intersection(*sets)), len(set.union(*sets))))


def write_json(out_path, files, entries, base, keywords, args):
    out = os.path.realpath(out_path)
    inputs = set(os.path.normcase(os.path.realpath(p)) for p in files)
    if os.path.normcase(out) in inputs:
        print('refusing to overwrite input %s' % out, file=sys.stderr)
        return False
    limit = None if args.full else args.list
    report = {
        'tool': 'tools/dylib_exports.py',
        'keywords': keywords,
        'ignore_case': args.ignore_case,
        'baseline': base['index'] if base else None,
        'entries': [],
    }
    for x in entries:
        rec = {k: x.get(k) for k in ('index', 'label', 'path', 'size', 'sha256', 'slice')}
        if 'info' not in x:
            rec['error'] = x.get('error')
            report['entries'].append(rec)
            continue
        info = x['info']
        libs = collections.Counter(lib_name(o, info['dylibs']) for o in info['imports'].values())
        rec.update({
            'arch': info['arch'],
            'filetype': info['filetype'],
            'install_name': info['install_name'],
            'current_version': info['current_version'],
            'compat_version': info['compat_version'],
            'uuid': info['uuid'],
            'dylibs': info['dylibs'],
            'export_count': len(info['exports']),
            'export_sources': info['export_sources'],
            'export_kinds': dict(collections.Counter(v['kind'] for v in info['exports'].values())),
            'import_count': len(info['imports']),
            'import_sources': info['import_sources'],
            'imports_by_library': dict(libs.most_common()),
            'weak_bind_count': len(info['weak_binds']),
            'warnings': info['warnings'],
            'keyword_hits': {
                kw: {
                    'export_count': len(x['hits']['exports'][kw]),
                    'import_count': len(x['hits']['imports'][kw]),
                    'exports': x['hits']['exports'][kw][:limit],
                    'imports': x['hits']['imports'][kw][:limit],
                } for kw in keywords
            },
            'diff_vs_baseline': x.get('diff'),
        })
        if args.full:
            rec['exports'] = {n: info['exports'][n] for n in sorted(info['exports'])}
            rec['imports'] = {n: lib_name(o, info['dylibs']) for n, o in sorted(info['imports'].items())}
            rec['weak_binds'] = info['weak_binds']
        report['entries'].append(rec)
    parent = os.path.dirname(out)
    if parent:
        os.makedirs(parent, exist_ok=True)
    with open(out, 'w', encoding='utf-8') as fh:
        json.dump(report, fh, indent=2)
        print(file=fh)
    print()
    print('wrote %s' % out)
    return True


def main(argv=None):
    for stream in (sys.stdout, sys.stderr):
        try:
            stream.reconfigure(errors='replace')
        except (AttributeError, ValueError):
            pass
    ap = argparse.ArgumentParser(
        description='Read-only Mach-O export/import summary and symbol-set diff.')
    ap.add_argument('paths', nargs='+', help='Mach-O files or directories to search')
    ap.add_argument('--name', default='libigdmd.dylib',
                    help='file name to find inside directories (default: %(default)s)')
    ap.add_argument('--keyword', action='append', dest='keywords',
                    help='keyword to count in symbol names; repeatable, replaces the default list')
    ap.add_argument('--ignore-case', action='store_true',
                    help='match keywords case-insensitively')
    ap.add_argument('--list', type=int, default=10,
                    help='max names printed per diff list (default: %(default)s)')
    ap.add_argument('--baseline', type=int, default=1,
                    help='1-based entry number to diff against (default: %(default)s)')
    ap.add_argument('--arch', help='only keep slices of this architecture, e.g. x86_64')
    ap.add_argument('--json', dest='json_out', help='write the report to this JSON file')
    ap.add_argument('--full', action='store_true',
                    help='include complete name lists in the JSON report')
    args = ap.parse_args(argv)

    files, missing = collect_files(args.paths, args.name)
    for p in missing:
        print('warning: no such file or directory: %s' % p, file=sys.stderr)
    if not files:
        print('no inputs found (looked for %s)' % args.name, file=sys.stderr)
        return 1
    entries = build_entries(files, args.arch)
    if not entries:
        print('no slices matched --arch %s' % args.arch, file=sys.stderr)
        return 1
    keywords = args.keywords or list(DEFAULT_KEYWORDS)
    args.list = max(args.list, 0)

    for i, x in enumerate(entries, 1):
        x['index'] = i
        x['label'] = '#%d %s' % (i, make_label(x['path']))
        if x['slice']:
            x['label'] += ' [%s]' % x['slice']
    ok = [x for x in entries if 'info' in x]
    for x in ok:
        info = x['info']
        x['export_names'] = set(info['exports'])
        x['import_names'] = set(info['imports'])
        x['dylib_names'] = set(d['name'] for d in info['dylibs'])
        x['hits'] = {
            'exports': keyword_hits(x['export_names'], keywords, args.ignore_case),
            'imports': keyword_hits(x['import_names'], keywords, args.ignore_case),
        }

    base = None
    if 1 <= args.baseline <= len(entries) and 'info' in entries[args.baseline - 1]:
        base = entries[args.baseline - 1]
    elif ok:
        base = ok[0]
        print('note: baseline #%d unusable; using %s' % (args.baseline, base['label']),
              file=sys.stderr)
    for x in ok:
        if x is base:
            continue
        x['diff'] = {
            'baseline': base['index'],
            'identical_file': x['sha256'] == base['sha256'] and x['slice'] == base['slice'],
            'exports_added': sorted(x['export_names'] - base['export_names']),
            'exports_removed': sorted(base['export_names'] - x['export_names']),
            'imports_added': sorted(x['import_names'] - base['import_names']),
            'imports_removed': sorted(base['import_names'] - x['import_names']),
            'dylibs_added': sorted(x['dylib_names'] - base['dylib_names']),
            'dylibs_removed': sorted(base['dylib_names'] - x['dylib_names']),
        }

    for x in entries:
        print_entry(x)
    if ok:
        print_keywords(ok, keywords, args.ignore_case)
    if len(ok) > 1:
        print_diffs(ok, base, args.list)
    if args.json_out and not write_json(args.json_out, files, entries, base, keywords, args):
        return 1
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
