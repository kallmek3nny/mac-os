#!/usr/bin/env python3
"""extract-gpu-kexts.py - carve GPU kext Mach-O binaries out of a raw macOS
disk image, sized from their load commands, and inventory extracted files.

  extract:   extract-gpu-kexts.py IMAGE OUTPUT_DIR [--region NAME:START:END ...]
  inventory: extract-gpu-kexts.py --inventory DIR

Extraction writes OUTPUT_DIR/NAME.macho only when a well-formed Mach-O header
starts inside the NAME search window and every byte its load commands
reference is present in the image. Otherwise it writes nothing for that name
and the run exits 1. The previous version dumped the raw window as NAME.bin
instead, which is how reference/apple-kexts ended up with .bin files that hold
Info.plist text or a cut-off binary.

Fixed for METAL-1 (t-625ae0):
  * magic: x86_64 and arm64 Mach-O files are little-endian on disk, so
    MH_MAGIC_64 is the bytes CF FA ED FE and MH_MAGIC is CE FA ED FE. The old
    search only matched big-endian FE ED FA CF/CE and swapped the 32/64 labels.
  * header: mach_header ncmds is at offset 16 and sizeofcmds at 20. The old
    code read offsets 20 and 24.
  * size: the binary ends at the furthest byte any segment, section
    relocation, LC_SYMTAB, LC_DYSYMTAB or linkedit-data command references,
    instead of a fixed 500 KB carve.

Limits: a carve from a raw APFS image is only right if the file's extents are
contiguous and uncompressed. Fat (universal) files are reported, not split.
A kernel collection (MH_FILESET, such as SystemKernelExtensions.kc) parses as
one image; its LC_FILESET_ENTRY members are listed but not carved.
"""

import argparse
import hashlib
import mmap
import os
import plistlib
import struct
import sys

MH_MAGIC = 0xFEEDFACE
MH_MAGIC_64 = 0xFEEDFACF

# On-disk magic bytes -> (struct byte-order prefix, 64-bit?)
MAGICS = (
    (b'\xcf\xfa\xed\xfe', '<', True),   # MH_MAGIC_64, little-endian: x86_64, arm64
    (b'\xce\xfa\xed\xfe', '<', False),  # MH_MAGIC, little-endian: i386
    (b'\xfe\xed\xfa\xcf', '>', True),   # MH_MAGIC_64, big-endian: ppc64
    (b'\xfe\xed\xfa\xce', '>', False),  # MH_MAGIC, big-endian: ppc
)
FAT_MAGICS = (b'\xca\xfe\xba\xbe', b'\xca\xfe\xba\xbf')  # FAT_MAGIC, FAT_MAGIC_64

LC_SEGMENT = 0x1
LC_SYMTAB = 0x2
LC_DYSYMTAB = 0xB
LC_SEGMENT_64 = 0x19
LC_FILESET_ENTRY = 0x80000035
# Commands laid out as linkedit_data_command: cmd, cmdsize, dataoff, datasize.
LINKEDIT_DATA_CMDS = (
    0x1D,        # LC_CODE_SIGNATURE
    0x1E,        # LC_SEGMENT_SPLIT_INFO
    0x26,        # LC_FUNCTION_STARTS
    0x29,        # LC_DATA_IN_CODE
    0x2B,        # LC_DYLIB_CODE_SIGN_DRS
    0x2E,        # LC_LINKER_OPTIMIZATION_HINT
    0x80000033,  # LC_DYLD_EXPORTS_TRIE
    0x80000034,  # LC_DYLD_CHAINED_FIXUPS
)

CPU_NAMES = {
    7: 'i386', 0x01000007: 'x86_64',
    12: 'arm', 0x0100000C: 'arm64',
    18: 'ppc', 0x01000012: 'ppc64',
}
FILETYPE_NAMES = {
    0x1: 'MH_OBJECT', 0x2: 'MH_EXECUTE', 0x3: 'MH_FVMLIB', 0x4: 'MH_CORE',
    0x5: 'MH_PRELOAD', 0x6: 'MH_DYLIB', 0x7: 'MH_DYLINKER', 0x8: 'MH_BUNDLE',
    0x9: 'MH_DYLIB_STUB', 0xA: 'MH_DSYM', 0xB: 'MH_KEXT_BUNDLE',
    0xC: 'MH_FILESET',
}

INVENTORY_SUFFIXES = ('.bin', '.ext', '.macho')

# Search windows from the original scan of the image. A header only has to
# start inside its window; the binary is sized from its load commands.
DEFAULT_REGIONS = (
    # AMD Radeon X6000 (AMD GPU Metal driver - best ABI reference)
    ('AMDRadeonX6000Framebuffer', 1778766295, 1779016295),
    # IOAcceleratorFamily (base GPU acceleration framework)
    ('IOAcceleratorFamily', 793525795, 793775795),
    # AppleGPUWrangler (Apple's GPU wrapper)
    ('AppleGPUWrangler', 1778817000, 1778917000),
)


class MachOError(ValueError):
    """The bytes are not a well-formed thin Mach-O header and load commands."""


class MachOTruncated(MachOError):
    """A Mach-O magic is present but the header or load commands are cut off."""


def _reach(extent, offset, size):
    """Extend extent to cover [offset, offset + size) when size is non-zero."""
    return max(extent, offset + size) if size else extent


def parse_macho(buf, base=0):
    """Parse the thin Mach-O whose header starts at buf[base].

    Only the header and load commands have to be present. 'extent' is how many
    bytes from base the binary needs (the furthest byte any load command
    references), 'available' is how many bytes buf holds from base, and
    'complete' is extent <= available. File offsets are taken relative to
    base, which is right for a standalone binary.
    """
    head = bytes(buf[base:base + 4])
    for magic, endian, is64 in MAGICS:
        if head == magic:
            break
    else:
        raise MachOError('no Mach-O magic at 0x%x' % base)
    available = len(buf) - base
    header_size = 32 if is64 else 28
    if available < header_size:
        raise MachOTruncated('mach_header at 0x%x cut off after %d bytes'
                             % (base, available))
    cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags = struct.unpack_from(
        endian + 'IIIIII', buf, base + 4)
    if filetype not in FILETYPE_NAMES:
        raise MachOError('filetype 0x%x at 0x%x is not a Mach-O file type'
                         % (filetype, base))
    if ncmds == 0 or sizeofcmds < 8 * ncmds:
        raise MachOError('ncmds %d and sizeofcmds 0x%x at 0x%x are inconsistent'
                         % (ncmds, sizeofcmds, base))
    cmds_end = header_size + sizeofcmds
    if cmds_end > available:
        raise MachOTruncated('load commands at 0x%x need 0x%x bytes, 0x%x present'
                             % (base, cmds_end, available))

    align = 8 if is64 else 4
    seg_cmd = LC_SEGMENT_64 if is64 else LC_SEGMENT
    seg_fmt = endian + ('16sQQQQiiII' if is64 else '16sIIIIiiII')
    sect_fmt = endian + ('16s16sQQIIIIIIII' if is64 else '16s16sIIIIIIIII')
    seg_size = 8 + struct.calcsize(seg_fmt)
    sect_size = struct.calcsize(sect_fmt)
    nlist_size = 16 if is64 else 12

    extent = cmds_end
    segments = []
    symtab = None
    fileset_entries = []
    off = base + header_size
    end = base + cmds_end
    for index in range(ncmds):
        if off + 8 > end:
            raise MachOError('load command %d at 0x%x runs past sizeofcmds'
                             % (index, off))
        cmd, cmdsize = struct.unpack_from(endian + 'II', buf, off)
        if cmdsize < 8 or cmdsize % align or off + cmdsize > end:
            raise MachOError('load command %d (cmd 0x%x) at 0x%x has bad cmdsize 0x%x'
                             % (index, cmd, off, cmdsize))
        if cmd in (LC_SEGMENT, LC_SEGMENT_64):
            if cmd != seg_cmd or cmdsize < seg_size:
                raise MachOError('segment command 0x%x at 0x%x does not fit a %d-bit header'
                                 % (cmd, off, 64 if is64 else 32))
            (segname, _vmaddr, _vmsize, fileoff, filesize,
             _maxprot, _initprot, nsects, _flags) = struct.unpack_from(seg_fmt, buf, off + 8)
            if seg_size + nsects * sect_size > cmdsize:
                raise MachOError('segment at 0x%x declares %d sections past its cmdsize'
                                 % (off, nsects))
            segments.append((segname.split(b'\0', 1)[0].decode('ascii', 'replace'),
                             fileoff, filesize))
            extent = _reach(extent, fileoff, filesize)
            for sect in range(nsects):
                fields = struct.unpack_from(sect_fmt, buf, off + seg_size + sect * sect_size)
                extent = _reach(extent, fields[6], fields[7] * 8)  # reloff, nreloc
        elif cmd == LC_SYMTAB:
            if cmdsize < 24:
                raise MachOError('LC_SYMTAB at 0x%x is too short' % off)
            symoff, nsyms, stroff, strsize = struct.unpack_from(endian + 'IIII', buf, off + 8)
            symtab = (symoff, nsyms, stroff, strsize)
            extent = _reach(extent, symoff, nsyms * nlist_size)
            extent = _reach(extent, stroff, strsize)
        elif cmd == LC_DYSYMTAB:
            if cmdsize < 80:
                raise MachOError('LC_DYSYMTAB at 0x%x is too short' % off)
            d = struct.unpack_from(endian + '18I', buf, off + 8)
            # external refs, indirect symbols, external and local relocations
            for table, count, entry in ((d[10], d[11], 4), (d[12], d[13], 4),
                                        (d[14], d[15], 8), (d[16], d[17], 8)):
                extent = _reach(extent, table, count * entry)
        elif cmd in LINKEDIT_DATA_CMDS:
            if cmdsize < 16:
                raise MachOError('linkedit data command 0x%x at 0x%x is too short'
                                 % (cmd, off))
            dataoff, datasize = struct.unpack_from(endian + 'II', buf, off + 8)
            extent = _reach(extent, dataoff, datasize)
        elif cmd == LC_FILESET_ENTRY:
            if cmdsize < 32:
                raise MachOError('LC_FILESET_ENTRY at 0x%x is too short' % off)
            _vmaddr, entry_fileoff, id_off = struct.unpack_from(endian + 'QQI', buf, off + 8)
            raw = bytes(buf[off + id_off:off + cmdsize]) if 32 <= id_off < cmdsize else b''
            fileset_entries.append((raw.split(b'\0', 1)[0].decode('ascii', 'replace'),
                                    entry_fileoff))
        off += cmdsize

    return {
        'offset': base,
        'magic': MH_MAGIC_64 if is64 else MH_MAGIC,
        'is64': is64,
        'endian': 'little' if endian == '<' else 'big',
        'cputype': cputype,
        'cpusubtype': cpusubtype,
        'filetype': filetype,
        'ncmds': ncmds,
        'sizeofcmds': sizeofcmds,
        'flags': flags,
        'segments': segments,
        'symtab': symtab,
        'fileset_entries': fileset_entries,
        'extent': extent,
        'available': available,
        'complete': extent <= available,
    }


def find_macho(buf, start=0, end=None):
    """parse_macho() of the first well-formed header starting in buf[start:end].

    Candidates are tried in file order and any that fail to parse are skipped,
    so stray magic bytes do not hide a real header behind them. Returns None
    when no candidate parses.
    """
    end = len(buf) if end is None else min(end, len(buf))
    search_end = min(end + 3, len(buf))  # a header may start up to end - 1
    hits = []
    for magic, _endian, _is64 in MAGICS:
        pos = buf.find(magic, start, search_end)
        while pos >= 0:
            hits.append(pos)
            pos = buf.find(magic, pos + 1, search_end)
    for pos in sorted(hits):
        try:
            return parse_macho(buf, pos)
        except MachOError:
            continue
    return None


def extract_region(image_data, start, end, output_path):
    """Carve the first well-formed Mach-O whose header starts in image_data[start:end].

    The size comes from the load commands, so the binary may run past end.
    Returns (bytes_written, info). Writes nothing and returns (0, None) when no
    header parses in the window, or (0, info) when the image does not hold
    every byte the binary needs.
    """
    info = find_macho(image_data, start, end)
    if info is None or not info['complete']:
        return 0, info
    pos = info['offset']
    with open(output_path, 'wb') as f:
        f.write(image_data[pos:pos + info['extent']])
    return info['extent'], info


def _sniff(data):
    """Say what a file that holds no parseable Mach-O looks like instead."""
    if not data:
        return 'empty file'
    if data[:4] in FAT_MAGICS:
        return 'fat (universal) header; slices not parsed'
    hits = [data.find(magic) for magic, _endian, _is64 in MAGICS if magic in data]
    if hits:
        return 'Mach-O magic at 0x%x but no well-formed header' % min(hits)
    if data.startswith(b'bplist'):
        return 'binary plist'
    window = data[:65536]
    if any(tag in window for tag in (b'<?xml', b'<plist', b'<dict>', b'<key>')):
        return 'XML / Info.plist text'
    if not data.strip(b'\0'):
        return 'all zero bytes'
    return 'no Mach-O magic'


def describe_file(path):
    """Inventory row for one file: size, SHA-256, status and header fields."""
    with open(path, 'rb') as f:
        data = f.read()
    row = {'path': path, 'size': len(data), 'sha256': hashlib.sha256(data).hexdigest(),
           'status': 'not Mach-O', 'info': None, 'note': ''}
    try:
        info = parse_macho(data, 0)
    except MachOTruncated as exc:
        row.update(status='truncated', note=str(exc))
        return row
    except MachOError:
        info = find_macho(data)
    if info is None:
        row['note'] = _sniff(data)
        return row
    notes = []
    if info['offset']:
        notes.append('header at 0x%x, not at file start' % info['offset'])
    if info['complete']:
        trailing = info['available'] - info['extent']
        if trailing:
            notes.append('%d bytes past the end of the binary' % trailing)
    else:
        notes.append('needs %d bytes from its header, file holds %d'
                     % (info['extent'], info['available']))
    if info['fileset_entries']:
        notes.append('%d LC_FILESET_ENTRY' % len(info['fileset_entries']))
    row.update(status='complete' if info['complete'] else 'truncated', info=info,
               note='; '.join(notes))
    return row


def describe_kext(path):
    """Inventory rows for the Contents/MacOS binaries of one .kext bundle."""
    macos = os.path.join(path, 'Contents', 'MacOS')
    names = []
    if os.path.isdir(macos):
        names = sorted(n for n in os.listdir(macos) if os.path.isfile(os.path.join(macos, n)))
    if names:
        return [describe_file(os.path.join(macos, n)) for n in names]
    executable = None
    try:
        with open(os.path.join(path, 'Contents', 'Info.plist'), 'rb') as f:
            executable = plistlib.load(f).get('CFBundleExecutable')
    except Exception:  # missing or malformed Info.plist: no executable name to report
        executable = None
    if executable:
        note = 'Info.plist names CFBundleExecutable %r but Contents/MacOS has no file' % executable
    else:
        note = 'no Contents/MacOS binary and no CFBundleExecutable'
    return [{'path': path, 'size': None, 'sha256': None, 'status': 'no executable',
             'info': None, 'note': note}]


def inventory(root):
    """Inventory rows for every .bin/.ext/.macho file and .kext bundle under root."""
    rows, seen = [], set()

    def add(new_rows):
        for row in new_rows:
            if row['path'] not in seen:
                seen.add(row['path'])
                rows.append(row)

    for dirpath, dirnames, filenames in os.walk(root):
        dirnames.sort()
        for name in sorted(filenames):
            lower = name.lower()
            if lower.endswith('.kext'):
                # A regular file named *.kext (e.g. reference/apple-kexts/AmdGpuWrangler.kext)
                # is a flattened copy, not a bundle directory: report it instead of skipping it.
                row = describe_file(os.path.join(dirpath, name))
                flat = 'regular file, not a .kext bundle directory'
                row['note'] = '%s; %s' % (flat, row['note']) if row['note'] else flat
                add([row])
            elif lower.endswith(INVENTORY_SUFFIXES):
                add([describe_file(os.path.join(dirpath, name))])
        for name in dirnames:
            if name.lower().endswith('.kext'):
                add(describe_kext(os.path.join(dirpath, name)))
    return rows


def format_inventory(rows, root):
    """Markdown table of inventory rows, paths relative to root."""
    lines = [
        '| File | Bytes | SHA-256 | Status | Magic | CPU | Filetype | ncmds | Needs (bytes) | LC_SYMTAB | Note |',
        '|---|---:|---|---|---|---|---|---:|---:|---|---|',
    ]
    for row in rows:
        info = row['info']
        cells = [os.path.relpath(row['path'], root).replace(os.sep, '/'),
                 '-' if row['size'] is None else '{:,}'.format(row['size']),
                 row['sha256'] or '-',
                 row['status']]
        if info:
            cells += ['0x%08X %s' % (info['magic'], 'LE' if info['endian'] == 'little' else 'BE'),
                      CPU_NAMES.get(info['cputype'], '0x%x' % info['cputype']),
                      FILETYPE_NAMES.get(info['filetype'], '0x%x' % info['filetype']),
                      str(info['ncmds']),
                      '{:,}'.format(info['extent']),
                      'yes' if info['symtab'] else 'no']
        else:
            cells += ['-'] * 6
        cells.append(row['note'] or '')
        lines.append('| ' + ' | '.join(c.replace('|', '\\|') for c in cells) + ' |')
    return '\n'.join(lines) + '\n'


def parse_region(text):
    """argparse type for NAME:START:END (START and END decimal or 0x hex)."""
    try:
        name, start, end = text.rsplit(':', 2)
        start, end = int(start, 0), int(end, 0)
    except ValueError:
        raise argparse.ArgumentTypeError('expected NAME:START:END, got %r' % text)
    if not name or start < 0 or end <= start:
        raise argparse.ArgumentTypeError('bad region %r' % text)
    return name, start, end


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('image', nargs='?', help='raw macOS disk image to carve from')
    parser.add_argument('output_dir', nargs='?', help='directory for NAME.macho files')
    parser.add_argument('--region', action='append', type=parse_region, metavar='NAME:START:END',
                        help='search window for one binary; repeatable; replaces the built-in windows')
    parser.add_argument('--inventory', metavar='DIR',
                        help='print a Markdown inventory of every .bin/.ext/.macho file and .kext binary under DIR, then exit')
    args = parser.parse_args(argv)

    if args.inventory:
        if args.image or args.output_dir or args.region:
            parser.error('--inventory takes no IMAGE, OUTPUT_DIR or --region')
        if not os.path.isdir(args.inventory):
            parser.error('not a directory: ' + args.inventory)
        sys.stdout.write(format_inventory(inventory(args.inventory), args.inventory))
        return 0
    if not (args.image and args.output_dir):
        parser.error('IMAGE and OUTPUT_DIR are required unless --inventory is given')

    regions = args.region or DEFAULT_REGIONS
    image_size = os.path.getsize(args.image)
    print(f'Loading image: {args.image} ({image_size:,} bytes)')
    if image_size == 0:
        print('Image is empty; nothing extracted.')
        return 1
    os.makedirs(args.output_dir, exist_ok=True)
    print('Extracting GPU kexts:')
    failures = 0
    with open(args.image, 'rb') as f:
        with mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as data:
            for name, start, end in regions:
                out = os.path.join(args.output_dir, name + '.macho')
                written, info = extract_region(data, start, end, out)
                if written:
                    pos = info['offset']
                    print(f'  {name}: {written:,} bytes from image offset 0x{pos:x} -> {out}')
                    continue
                failures += 1
                if info is None:
                    print(f'  {name}: no well-formed Mach-O header in [0x{start:x}, 0x{end:x}); nothing written')
                else:
                    pos, need, have = info['offset'], info['extent'], info['available']
                    print(f'  {name}: Mach-O at 0x{pos:x} needs {need:,} bytes, image holds {have:,}; nothing written')
    print(f'{len(regions) - failures} of {len(regions)} extracted.')
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
