#!/usr/bin/env python3
'''Write one image out of a dyld shared cache, or one entry out of a kernel collection,
as a standalone Mach-O file that ordinary tools (llvm-objdump, IDA, radare2) can open.

Why this is needed
------------------
Neither container is a Mach-O file. A dyld shared cache holds every image's segments
in shared mappings, and the Mach-O headers inside it carry file offsets from the
*original* binaries, which do not name anything in the cache file. A kernel collection
is an MH_FILESET whose entries overlap one address space. So both have to be rebuilt
before a disassembler can be pointed at them.

What this rebuilds
------------------
A flat file: a header page, then every segment placed at a fresh page-aligned offset,
with each LC_SEGMENT_64's fileoff/filesize and every section's offset rewritten to
match. Load commands that name file offsets this tool cannot reconstruct (code
signature, original symtab) are dropped; the symbol table is rebuilt from the cache's
own LC_SYMTAB when it survives. Contents of code and data sections are copied
verbatim, so chained-fixup pointer values stay encoded -- fine for static analysis,
wrong for executing.

Usage:
  python metal-re/tools/macho_splice.py --cache-dir D:/metalre-scratch/dyld/System/Library/dyld \\
      --image Metal --out D:/metalre-scratch/macho/Metal.macho
  python metal-re/tools/macho_splice.py --kc "reference/apple-kexts/.../SystemKernelExtensions.kc" \\
      --entry com.apple.iokit.IOGPUFamily --out D:/metalre-scratch/macho/IOGPUFamily.macho
'''

import argparse
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import dyldcache as dc  # noqa: E402

B_ZERO = bytes(1)
PAGE = 0x1000
MH_MAGIC_64 = 0xFEEDFACF
MH_FILESET = 0xC
LC_SEGMENT_64 = 0x19
LC_SYMTAB = 0x2
LC_CODE_SIGNATURE = 0x1D
LC_DYLD_INFO = 0x22
LC_DYLD_INFO_ONLY = 0x80000022
LC_FUNCTION_STARTS = 0x26
LC_DATA_IN_CODE = 0x29
LC_DYLIB_CODE_SIGN_DRS = 0x2B
LC_LINKER_OPTIMIZATION_HINT = 0x2E
LC_DYLD_EXPORTS_TRIE = 0x80000033
LC_DYLD_CHAINED_FIXUPS = 0x80000034
LC_FILESET_ENTRY = 0x80000035

LC_DYSYMTAB = 0xB
LC_SEGMENT_SPLIT_INFO = 0x1E

DROP = {LC_SYMTAB, LC_DYSYMTAB, LC_SEGMENT_SPLIT_INFO, LC_CODE_SIGNATURE, LC_DYLD_INFO, LC_DYLD_INFO_ONLY, LC_FUNCTION_STARTS,
        LC_DATA_IN_CODE, LC_DYLIB_CODE_SIGN_DRS, LC_LINKER_OPTIMIZATION_HINT,
        LC_DYLD_EXPORTS_TRIE, LC_DYLD_CHAINED_FIXUPS}


class SpliceError(Exception):
    pass


def _align(value, align=PAGE):
    return (value + align - 1) // align * align


def splice(reader, base, out_path, label='', symbols=None, compact_linkedit=False):
    '''Rebuild the Mach-O whose mach header sits at `base`; reader.read_vm(addr, len) supplies bytes.'''
    header = reader.read_vm(base, 0x20)
    if struct.unpack_from('<I', header, 0)[0] != MH_MAGIC_64:
        raise SpliceError(f'{label}: no MH_MAGIC_64 at 0x{base:x}')
    cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, _r = struct.unpack_from(
        '<IIIIIII', header, 4)
    cmds_raw = reader.read_vm(base + 0x20, sizeofcmds)

    segments = []
    pos = 0
    for _ in range(ncmds):
        cmd, size = struct.unpack_from('<II', cmds_raw, pos)
        if cmd == LC_SEGMENT_64:
            segname = cmds_raw[pos + 8:pos + 24].rstrip(B_ZERO).decode('ascii', 'replace')
            vmaddr, vmsize, fileoff, filesize = struct.unpack_from('<QQQQ', cmds_raw, pos + 24)
            maxprot, initprot, nsects, segflags = struct.unpack_from('<IIII', cmds_raw, pos + 56)
            sections = []
            for i in range(nsects):
                sect = pos + 72 + i * 80
                addr, ssize = struct.unpack_from('<QQ', cmds_raw, sect + 32)
                sflags = struct.unpack_from('<I', cmds_raw, sect + 64)[0]
                sections.append(dict(addr=addr, size=ssize, flags=sflags,
                                     zerofill=(sflags & 0xFF) in (0x1, 0xC, 0x12)))
            # dyld shrinks a segment's vmsize to what the cache actually holds, which can
            # be smaller than the sections it declares. Grow both extents so the rebuilt
            # image is self-consistent: a disassembler refuses one where a section runs
            # past its segment.
            file_end = max([vmaddr + filesize] + [s2['addr'] + s2['size'] for s2 in sections
                                                  if not s2['zerofill']])
            vm_end = max([vmaddr + vmsize] + [s2['addr'] + s2['size'] for s2 in sections])
            if compact_linkedit and segname == '__LINKEDIT' and not sections:
                file_end = vm_end = vmaddr
            segments.append(dict(cmd_pos=pos, name=segname, vmaddr=vmaddr,
                                 vmsize=vm_end - vmaddr, fileoff=fileoff,
                                 filesize=file_end - vmaddr, maxprot=maxprot,
                                 initprot=initprot, nsects=nsects, flags=segflags,
                                 sect_pos=pos + 72, sections=sections))
        pos += size
    if not segments:
        raise SpliceError(f'{label}: no LC_SEGMENT_64')

    # New layout: header page, then segments in vmaddr order, each page aligned.
    place = _align(0x20 + sizeofcmds + 24)
    placed = []
    for seg in sorted(segments, key=lambda s: s['vmaddr']):
        size = _align(seg['filesize']) if seg['filesize'] else 0
        seg['new_fileoff'] = place
        seg['new_filesize'] = seg['filesize']
        if size:
            place += size
        placed.append(seg)

    # New load commands: keep everything except the dropped ones; rewrite segment fields.
    new_cmds = bytearray()
    kept = 0
    pos = 0
    seg_by_cmdpos = {seg['cmd_pos']: seg for seg in segments}
    for _ in range(ncmds):
        cmd, size = struct.unpack_from('<II', cmds_raw, pos)
        block = bytearray(cmds_raw[pos:pos + size])
        if cmd in DROP or cmd == LC_FILESET_ENTRY:
            pos += size
            continue
        if cmd == LC_SEGMENT_64:
            seg = seg_by_cmdpos[pos]
            # segment_command_64: vmaddr@24 vmsize@32 fileoff@40 filesize@48
            struct.pack_into('<QQQ', block, 32, seg['vmsize'],
                             seg['new_fileoff'], seg['new_filesize'])
            for i, sect_info in enumerate(seg['sections']):
                # section_64: sectname@0 segname@16 addr@32 size@40 offset@48 ... flags@64
                sect = seg['sect_pos'] - pos + i * 80
                offset = (0 if sect_info['zerofill']
                          else seg['new_fileoff'] + (sect_info['addr'] - seg['vmaddr']))
                struct.pack_into('<I', block, sect + 48, offset)
        new_cmds += block
        kept += 1
        pos += size

    # Header page + segment payloads.
    out = bytearray(place)
    struct.pack_into('<7I', out, 0, MH_MAGIC_64, cputype, cpusubtype, filetype,
                     kept, len(new_cmds), flags)
    struct.pack_into('<I', out, 28, 0)
    out[0x20:0x20 + len(new_cmds)] = new_cmds
    for seg in placed:
        if not seg['filesize']:
            continue
        data = reader.read_vm(seg['vmaddr'], seg['filesize'])
        start = seg['new_fileoff']
        if len(data) != seg['filesize']:
            raise SpliceError(f'{label}: {seg["name"]} read {len(data)} of {seg["filesize"]}')
        out[start:start + len(data)] = data
        print(f'  {seg["name"]:16s} vmaddr=0x{seg["vmaddr"]:012x} '
              f'size=0x{seg["filesize"]:08x} -> file 0x{start:08x}')

    # Rebuild a symbol table when the caller can supply names: a spliced image with no
    # LC_SYMTAB is anonymous to a disassembler, which turns every function into sub_XXXX.
    if symbols:
        command_count = kept + 1
        new_cmds, out = _append_symtab(out, new_cmds, segments, symbols, command_count)
        kept = struct.unpack_from('<I', out, 16)[0]

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(bytes(out))
    print(f'wrote {out_path} ({len(out):,} bytes, {kept} load commands)')
    return len(out)


def _section_index(segments, addr):
    """1-based index into the flattened section list for an address, or 0."""
    index = 0
    for seg in segments:
        for sect in seg['sections']:
            index += 1
            if sect['addr'] <= addr < sect['addr'] + sect['size']:
                return index
    return 0


def _append_symtab(out, cmds, segments, symbols, kept):
    """Append an LC_SYMTAB + nlist_64 array + string table, and rewrite the header."""
    nlist = struct.Struct('<IBBHQ')
    strings = bytearray(b' ')          # strtab[0] must be a NUL-ish pad byte
    entries = []
    lookup = {}
    ordered = sorted((value, name) for name, value in symbols if value)
    for value, name in ordered:
        sect = _section_index(segments, value)
        if not sect:
            continue
        if name in lookup:
            continue
        lookup[name] = len(entries)
        strx = len(strings)
        strings += name.encode('utf-8', 'replace') + B_ZERO
        entries.append(nlist.pack(strx, 0x0E | 0x01, sect & 0xFF, 0, value))
    print(f'  symtab    : {len(entries)} named symbols, {len(lookup)} kept')
    if not entries:
        return cmds, out

    print(f'  symtab    : len(out) before append = {len(out)}')
    file_align = _align(len(out))
    if file_align > len(out):
        out.extend(B_ZERO * (file_align - len(out)))
    symoff = len(out)
    out.extend(b''.join(entries))
    stroff = len(out)
    out.extend(strings)

    print(f'  symtab    : len(out) after append = {len(out)}')
    lc = struct.pack('<IIIIII', LC_SYMTAB, 24, symoff, len(entries), stroff, len(strings))
    cmds = bytes(cmds) + lc
    header_len = 0x20 + len(cmds)
    if header_len > min(seg['new_fileoff'] for seg in segments):
        raise SpliceError('load commands plus LC_SYMTAB overlap the first segment')
    struct.pack_into('<I', out, 16, kept)                 # ncmds
    struct.pack_into('<I', out, 20, len(cmds))            # sizeofcmds
    out[0x20:header_len] = cmds
    return cmds, out


class CacheReader:
    '''read_vm over a cache set, so splice() can be handed either container.'''

    def __init__(self, cache):
        self.cache = cache

    def read_vm(self, addr, length):
        return self.cache.read(addr, length)


class KCReader:
    '''read_vm over one MH_FILESET entry of a kernel collection.'''

    def __init__(self, path, entry_name):
        self.path = path
        self.buf = open(path, 'rb').read()
        self.entry = self._find_entry(entry_name)
        self.base = self.entry['vmaddr']
        self.lo = min(seg['vmaddr'] for seg in self.entry['segments'])
        self.hi = max(seg['vmaddr'] + seg['vmsize'] for seg in self.entry['segments'])

    def _header(self, offset):
        buf = self.buf
        magic, cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, _r = struct.unpack_from(
            '<IiiIIIII', buf, offset)
        if magic != MH_MAGIC_64:
            raise SpliceError(f'no Mach-O at 0x{offset:x}')
        return dict(offset=offset, filetype=filetype, ncmds=ncmds, sizeofcmds=sizeofcmds)

    def _find_entry(self, name):
        top = self._header(0)
        pos = 0x20
        for _ in range(top['ncmds']):
            cmd, size = struct.unpack_from('<II', self.buf, pos)
            if cmd == LC_FILESET_ENTRY:
                vmaddr, fileoff = struct.unpack_from('<QQ', self.buf, pos + 8)
                strx = struct.unpack_from('<I', self.buf, pos + 24)[0]
                end = self.buf.find(b'\x00', pos + strx)
                entry_name = self.buf[pos + strx:end].decode('utf-8', 'replace')
                if entry_name == name or entry_name.endswith(name):
                    return self._describe(fileoff, vmaddr, entry_name)
            pos += size
        raise SpliceError(f'entry {name!r} not found in the kernel collection')

    def _describe(self, fileoff, vmaddr, name):
        head = self._header(fileoff)
        pos = fileoff + 0x20
        segments = []
        for _ in range(head['ncmds']):
            cmd, size = struct.unpack_from('<II', self.buf, pos)
            if cmd == LC_SEGMENT_64:
                segname = self.buf[pos + 8:pos + 24].rstrip(b'\x00').decode('ascii', 'replace')
                seg_vmaddr, seg_vmsize, seg_fileoff, seg_filesize = struct.unpack_from(
                    '<QQQQ', self.buf, pos + 24)
                nsects = struct.unpack_from('<I', self.buf, pos + 64)[0]
                sections = []
                for i in range(nsects):
                    sect = pos + 72 + i * 80
                    s_addr, s_size = struct.unpack_from('<QQ', self.buf, sect + 32)
                    s_flags = struct.unpack_from('<I', self.buf, sect + 64)[0]
                    sections.append(dict(addr=s_addr, size=s_size, flags=s_flags,
                                         zerofill=(s_flags & 0xFF) in (0x1, 0xC, 0x12)))
                # in a kernel collection the offsets are relative to the collection
                segments.append(dict(name=segname, vmaddr=seg_vmaddr, vmsize=seg_vmsize,
                                     fileoff=seg_fileoff, filesize=seg_filesize,
                                     sections=sections))
            pos += size
        return dict(name=name, fileoff=fileoff, vmaddr=vmaddr, segments=segments,
                    ncmds=head['ncmds'], sizeofcmds=head['sizeofcmds'])

    def symbols(self):
        """[(name, vmaddr)] from the collection's own symbol table for this entry."""
        try:
            import mmap
            sys.path.insert(0, str(HERE.parent.parent / 'tools'))
            import kc_symbols as kc
            with open(self.path, 'rb') as fh, mmap.mmap(fh.fileno(), 0,
                                                       access=mmap.ACCESS_READ) as buf:
                _top, records = kc.load_images(buf)
                record = next((r for r in records
                               if r['id'] == self.entry['name'] and r['image']), None)
                if record is None:
                    return None
                image = record['image']
                syms = kc.read_symbols(buf, record, [(image['segments'], 0)], False, False)
                return [(sym['name'], sym['value']) for sym in syms if sym.get('value')]
        except Exception as exc:  # noqa: BLE001 -- symbols are a bonus, not a requirement
            print(f'  symbols unavailable: {exc.__class__.__name__}: {exc}')
            return None

    def read_vm(self, addr, length):
        for seg in self.entry['segments']:
            if seg['vmaddr'] <= addr < seg['vmaddr'] + seg['vmsize']:
                start = seg['fileoff'] + (addr - seg['vmaddr'])
                return self.buf[start:start + length]
        raise SpliceError(f'address 0x{addr:x} is outside entry {self.entry["name"]}')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--cache-dir', type=Path, default=Path('D:/metalre-scratch/dyld/System/Library/dyld'))
    ap.add_argument('--stem', help='dyld cache filename stem')
    ap.add_argument('--image', help='image path substring inside the cache')
    ap.add_argument('--kc', type=Path, help='kernel collection to read an entry from')
    ap.add_argument('--entry', help='fileset entry name inside the kernel collection')
    ap.add_argument('--base', type=lambda v: int(v, 0), help='explicit mach header address')
    ap.add_argument('--out', required=True, type=Path)
    args = ap.parse_args(argv)

    if args.kc:
        if not args.entry:
            ap.error('--kc needs --entry')
        reader = KCReader(args.kc, args.entry)
        print(f'entry     : {reader.entry["name"]} at vmaddr 0x{reader.entry["vmaddr"]:x}')
        base = reader.entry['vmaddr']
        symbols = reader.symbols()
    else:
        if not args.image:
            ap.error('--image or --kc is required')
        reader = CacheReader(dc.CacheSet(args.cache_dir, args.stem))
        image = reader.cache.image(args.image)
        print(f'image     : {image.path} at 0x{image.base:x}')
        base = args.base if args.base is not None else image.base
        symbols = image.symbols()
    splice(reader, base, args.out, label=args.image or args.entry, symbols=symbols,
           compact_linkedit=not args.kc)
    return 0


if __name__ == '__main__':
    sys.exit(main())
