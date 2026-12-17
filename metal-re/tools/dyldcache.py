#!/usr/bin/env python3
'''Read images out of a dyld shared cache set (main file + subcaches), read-only.

What this gives you
-------------------
A dyld shared cache is not a file you can hand to objdump: it is a set of files
whose mapping tables together describe one sparse 64-bit address space, and the
Mach-O headers inside them have had their pointers rewritten into chained
fixups. This module merges the mapping tables of a whole cache set into one
address space and hands out bytes by virtual address, plus per-image Mach-O load
commands and a chained-fixup pointer decoder.

It is deliberately version tolerant: rather than depend on ``subCacheArray``
field offsets, which move between dyld releases, it reads each file's own
``dyld_cache_mapping_info`` table and merges them by address range. That is the
only structure dyld has never moved, and it is enough to map every address the
in-file metadata can name.

Layouts used (dyld_cache_format.h, stable across releases):
  header          magic[16] @0x00, mappingOffset u32 @0x10, mappingCount u32 @0x14,
                  imagesOffsetOld u32 @0x18, imagesCountOld u32 @0x1C
  mapping          u64 address, u64 size, u64 fileOffset, u32 maxProt, u32 initProt  (32 B)
  image_info       u64 address, u64 modTime, u64 inode, u32 pathFileOffset, u32 pad (32 B)

Chained fixups: a 64-bit rebase pointer is (format 64) ``value & 0xFFFFFFFFF`` =
an unslid vmaddr, or (format 64_OFFSET) that field added to the image's base
address. This module tries the formats and pins the one that decodes the image's
own metadata, so a corrupt read cannot pass as a decode.

Usage:
  python metal-re/tools/dyldcache.py --dir D:/metalre-scratch/dyld/System/Library/dyld --list Metal
  python metal-re/tools/dyldcache.py --dir ... --sections /System/Library/Frameworks/Metal.framework/Versions/A/Metal
'''

import argparse
import bisect
import mmap
import os
import struct
import sys
import uuid
from pathlib import Path

MAGIC_PREFIX = b'dyld_v1 '
MAPPING = struct.Struct('<QQQII')
IMAGE_INFO = struct.Struct('<QQQII')
MAPPING_STRIDE = MAPPING.size  # 32
IMAGE_STRIDE = IMAGE_INFO.size  # 32
OBJC_OPT_HEADER = struct.Struct('<II6Q')  # Version 1 prefix, retained by later versions.
OBJC_SELECTOR_MAGIC = b'\xf0\x9f\xa4\xaf\0'  # dyld puts this selector at offset zero.

MH_MAGIC_64 = 0xFEEDFACF
MH_MAGIC = 0xFEEDFACE
FAT_MAGIC = 0xCAFEBABE

LC_SEGMENT_64 = 0x19
LC_SYMTAB = 0x2
LC_DYSYMTAB = 0xB
LC_UUID = 0x1B
LC_FUNCTION_STARTS = 0x26
DYLIB_LOAD_COMMANDS = {0xC, 0x80000018, 0x8000001F, 0x20, 0x80000023}
LC_DYLD_CHAINED_FIXUPS = 0x80000034
LC_DYLD_INFO_ONLY = 0x80000022

SECTION_TYPE_ZEROFILL = {0x1, 0xC, 0x12}

# chained fixup pointer formats (dyld_chained_fixups.h)
DYLD_CHAINED_PTR_64 = 1
DYLD_CHAINED_PTR_64_OFFSET = 2

PTR_FORMAT_NAMES = {
    DYLD_CHAINED_PTR_64: '64',
    DYLD_CHAINED_PTR_64_OFFSET: '64_OFFSET',
}


class PtrScheme:
    '''How this cache encodes a rebase pointer: a 36-bit target plus the base to add it to.

    dyld has more than one answer. dyld_chained_fixups.h says a chained ptr_64 target is
    an absolute vmaddr (format ``64``) or an offset from the *image* base (``64_OFFSET``),
    but a build can also store it relative to dyld_cache_header.sharedRegionStart, which
    no header field announces. This cache does exactly that. Rather than assume, CacheSet
    calibrates the base against the ObjC class lists that every Metal and driver image is
    full of: a decode counts only when it lands in a mapped segment *and* names a class,
    and the winning base is printed in every report.
    '''

    __slots__ = ('base', 'name')

    def __init__(self, base, name):
        self.base = base
        self.name = name

    def decode(self, raw, slot=None):
        if raw == 0 or (raw >> 63) & 1:
            return None
        return self.base + (raw & 0xFFFFFFFFF)

    def __repr__(self):
        return f'<{self.name} base=0x{self.base:x}>'


class SlidePointers:
    '''Decode a pointer slot by the slide format of its cache mapping.'''

    def __init__(self, cache):
        self.cache = cache
        self.formats = {addr: data for cache_file in cache.files
                        for addr, data in cache_file.slide_info()}
        self.versions = sorted({struct.unpack_from('<I', data)[0] for data in self.formats.values()})

    def __repr__(self):
        return f'<cache slide formats {self.versions}>'

    def decode(self, raw, slot):
        if raw == 0:
            return None
        mapping = self.cache.mapping_for(slot)
        data = self.formats.get(mapping.start) if mapping else None
        if data is None:
            target = raw
        else:
            version = struct.unpack_from('<I', data)[0]
            if version == 2:
                delta_mask, value_add = struct.unpack_from('<QQ', data, 24)
                value = raw & ~delta_mask
                target = value + value_add if value else 0
            elif version == 3:
                value_add = struct.unpack_from('<Q', data, 16)[0]
                if raw >> 63:
                    target = value_add + (raw & 0xffffffff)
                else:
                    target = raw & ((1 << 43) - 1)
            elif version == 5:
                value_add = struct.unpack_from('<Q', data, 16)[0]
                target = value_add + (raw & ((1 << 34) - 1))
            else:
                raise CacheError(f'unsupported cache slide version {version} at {slot:#x}')
        return target if self.cache.mapping_for(target) else None


def _names_a_class(cache, target):
    '''True if target looks like an objc class whose ro->name is a printable C string.'''
    try:
        bits = struct.unpack('<Q', cache.read(target + 32, 8))[0]
        for scheme in (cache.scheme() if cache._scheme else None, PtrScheme(cache.main.shared_region_start, 's')):
            if scheme is None:
                continue
            ro = scheme.decode(bits)
            if ro is None or cache.mapping_for(ro) is None:
                continue
            name_ptr = struct.unpack('<Q', cache.read(ro + 24, 8))[0]
            name_addr = scheme.decode(name_ptr)
            if name_addr is None or cache.mapping_for(name_addr) is None:
                continue
            name = cache.cstring(name_addr, 128)
            if name and name[0].isalpha() and all(32 <= ord(ch) < 127 for ch in name):
                return True
    except Exception:  # noqa: BLE001 -- a bad decode is simply not evidence
        return False
    return False


class CacheError(Exception):
    pass


class Mapping:
    __slots__ = ('start', 'end', 'file_index', 'file_offset', 'max_prot', 'init_prot')

    def __init__(self, start, size, file_offset, max_prot, init_prot, file_index):
        self.start = start
        self.end = start + size
        self.file_offset = file_offset
        self.max_prot = max_prot
        self.init_prot = init_prot
        self.file_index = file_index

    def __repr__(self):
        return (f'<mapping 0x{self.start:012x}-0x{self.end:012x} '
                f'file#{self.file_index}+0x{self.file_offset:x} prot={self.init_prot:x}/{self.max_prot:x}>')


class CacheFile:
    def __init__(self, path):
        self.path = Path(path)
        self.fh = open(self.path, 'rb')
        self.buf = mmap.mmap(self.fh.fileno(), 0, access=mmap.ACCESS_READ)
        head = self.buf[:0x20]
        if head[:8] != MAGIC_PREFIX:
            raise CacheError(f'{self.path.name}: not a dyld shared cache (magic {head[:16]!r})')
        self.arch = head[8:16].strip(b' \x00').decode('ascii', 'replace')
        self.mapping_offset, self.mapping_count = struct.unpack_from('<II', self.buf, 0x10)
        self.images_offset, self.images_count = struct.unpack_from('<II', self.buf, 0x18)
        # macOS 14+ caches zero the old images array and publish dyld_cache_image_text_info
        # instead (uuid, loadAddress, textSegmentSize, pathFileOffset). Read whichever exists.
        self.images_text_offset, self.images_text_count = struct.unpack_from('<QQ', self.buf, 0x88)
        self.images_text_count &= 0xFFFFFFFF
        self.cache_type = struct.unpack_from('<Q', self.buf, 0x68)[0] if len(self.buf) > 0x70 else 0
        self.platform = struct.unpack_from('<I', self.buf, 0xd8)[0] if len(self.buf) > 0xdc else 0
        self.shared_region_start = struct.unpack_from('<Q', self.buf, 0xe0)[0] if len(self.buf) > 0xe8 else 0
        self.shared_region_size = struct.unpack_from('<Q', self.buf, 0xe8)[0] if len(self.buf) > 0xf0 else 0
        self.max_slide = struct.unpack_from('<Q', self.buf, 0xf0)[0] if len(self.buf) > 0xf8 else 0
        self.uuid = self.buf[0x58:0x68]
        self.mapping_slide_offset, self.mapping_slide_count = (0, 0)
        if self.mapping_offset >= 0x140:
            self.mapping_slide_offset, self.mapping_slide_count = struct.unpack_from('<II', self.buf, 0x138)
        self.mappings = []
        for i in range(self.mapping_count):
            off = self.mapping_offset + i * MAPPING_STRIDE
            if off + MAPPING_STRIDE > len(self.buf):
                raise CacheError(f'{self.path.name}: mapping {i} past end of file')
            address, size, file_offset, max_prot, init_prot = MAPPING.unpack_from(self.buf, off)
            if file_offset + size > len(self.buf):
                raise CacheError(f'{self.path.name}: mapping {i} exceeds file size')
            self.mappings.append(Mapping(address, size, file_offset, max_prot, init_prot, 0))

    def read_at_file_offset(self, off, length):
        return self.buf[off:off + length]

    def slide_info(self):
        records = struct.Struct('<6Q2I')
        for i in range(self.mapping_slide_count):
            address, _, _, offset, size, _, _, _ = records.unpack_from(
                self.buf, self.mapping_slide_offset + i * records.size)
            if size and offset + size <= len(self.buf):
                yield address, self.buf[offset:offset + min(size, 40)]

    def close(self):
        self.buf.close()
        self.fh.close()


class CacheSet:
    '''One dyld shared cache: the main file plus every numbered subcache beside it.'''

    def __init__(self, directory, stem=None):
        directory = Path(directory)
        if stem is None:
            stems = sorted(p.name for p in directory.iterdir() if p.is_file()
                           and p.name.startswith('dyld_shared_cache_') and '.' not in p.name)
            if not stems:
                raise CacheError(f'{directory}: no dyld_shared_cache_* files')
            if len(stems) != 1:
                raise CacheError(f'{directory}: choose a cache with --stem ({", ".join(stems)})')
            stem, = stems
        self.stem = stem
        self.files = []
        names = sorted(p.name for p in directory.iterdir()
                       if p.is_file() and (p.name == stem or p.name.startswith(stem + '.')))
        if not names or names[0] != stem:
            raise CacheError(f'{directory}: missing cache main file {stem}')
        for name in names:
            if name.endswith(('.map', '.atlas', '.symbols', '.part')):
                continue
            cf = CacheFile(directory / name)
            for mapping in cf.mappings:
                mapping.file_index = len(self.files)
            self.files.append(cf)
        self.main = self.files[0]
        self._check_subcaches()
        self.mappings = sorted((m for f in self.files for m in f.mappings), key=lambda m: m.start)
        self._starts = [m.start for m in self.mappings]
        self._images = None
        self._scheme = None
        self._relative_selector_base = None

    def close(self):
        for cache_file in self.files:
            cache_file.close()

    def _check_subcaches(self):
        if self.main.mapping_offset < 0x190:
            return
        offset, count = struct.unpack_from('<II', self.main.buf, 0x188)
        if not count:
            return
        # dyld uses 24-byte entries before cacheSubType was introduced, then
        # adds a 32-byte filename suffix. UUIDs are the identity in both formats.
        stride = 56 if self.main.mapping_offset > 0x1c8 else 24
        if offset == 0 or offset + stride * count > len(self.main.buf):
            raise CacheError(f'{self.stem}: subcache inventory extends past the file')
        supplied = {file.uuid for file in self.files[1:]}
        expected = {self.main.buf[offset + i * stride:offset + i * stride + 16]
                    for i in range(count)}
        if expected != supplied:
            missing = ', '.join(str(uuid.UUID(bytes=data)) for data in sorted(expected - supplied))
            extra = ', '.join(str(uuid.UUID(bytes=data)) for data in sorted(supplied - expected))
            raise CacheError(f'{self.stem}: subcache UUID mismatch (missing {missing or "none"}, '
                             f'extra {extra or "none"})')

    # -- address space -----------------------------------------------------
    def mapping_for(self, addr):
        i = bisect.bisect_right(self._starts, addr) - 1
        if i < 0:
            return None
        m = self.mappings[i]
        return m if addr < m.end else None

    def relative_selector_base(self):
        '''Resolve the selector buffer through dyld's optimization header or legacy libobjc.'''
        if self._relative_selector_base is not None:
            return self._relative_selector_base or None
        if self.main.mapping_offset >= 0x1e0:
            offset, size = struct.unpack_from('<QQ', self.main.buf, 0x1d0)
            if offset and size >= OBJC_OPT_HEADER.size:
                base = self.main.mappings[0].start
                version, *_, selector_offset = OBJC_OPT_HEADER.unpack(
                    self.read(base + offset, OBJC_OPT_HEADER.size))
                if version and selector_offset:
                    address = base + selector_offset
                    if self.read(address, len(OBJC_SELECTOR_MAGIC)) != OBJC_SELECTOR_MAGIC:
                        raise CacheError(f'{self.stem}: invalid ObjC selector buffer at {address:#x}')
                    self._relative_selector_base = address
                    return self._relative_selector_base
        try:
            libobjc = self.image('/usr/lib/libobjc.A.dylib')
            sect = libobjc.section('__objc_opt_ro')
        except CacheError:
            self._relative_selector_base = 0
            return None
        if sect is None or sect.size < 48:
            self._relative_selector_base = 0
            return None
        offset = struct.unpack('<q', self.read(sect.addr + 40, 8))[0]
        base = sect.addr + offset
        self._relative_selector_base = base if offset and self.mapping_for(base) else 0
        return self._relative_selector_base or None

    def scheme(self):
        '''The rebase-pointer scheme for this cache set, calibrated once against ObjC metadata.'''
        if self._scheme is not None:
            return self._scheme
        if self.main.arch.startswith('arm64'):
            self._scheme = SlidePointers(self)
            return self._scheme
        candidates = [PtrScheme(self.main.shared_region_start, 'sharedRegionStart'),
                      PtrScheme(0, 'absolute')]
        scores = {scheme.name: 0 for scheme in candidates}
        tested = 0
        for img in self.images():
            sect = img.section('__objc_classlist')
            if sect is None or sect.size < 8:
                continue
            tested += 1
            for i in range(min(16, sect.size // 8)):
                raw = struct.unpack_from('<Q', self.read(sect.addr + i * 8, 8), 0)[0]
                for scheme in candidates:
                    target = scheme.decode(raw)
                    if target is None or self.mapping_for(target) is None:
                        continue
                    self._scheme = scheme
                    if _names_a_class(self, target):
                        scores[scheme.name] += 1
                self._scheme = None
            if tested >= 12:
                break
        if not tested:
            self._scheme = candidates[0]
            return self._scheme
        best = max(candidates, key=lambda s: scores[s.name])
        if scores[best.name] == 0:
            raise CacheError(f'no rebase-pointer scheme decodes any class list: {scores}')
        self._scheme = best
        return best

    def decode_at(self, slot, raw, clear_low=0):
        return self.scheme().decode(raw & ~clear_low, slot)

    def read(self, addr, length):
        out = []
        done = 0
        while done < length:
            m = self.mapping_for(addr + done)
            if m is None:
                raise CacheError(f'address 0x{addr + done:x} is not mapped by this cache set')
            take = min(length - done, m.end - (addr + done))
            cf = self.files[m.file_index]
            pos = m.file_offset + (addr + done - m.start)
            out.append(cf.buf[pos:pos + take])
            done += take
        return b''.join(out)

    def cstring(self, addr, limit=4096):
        chunks = []
        while len(chunks) < limit:
            m = self.mapping_for(addr + len(chunks))
            if m is None:
                break
            cf = self.files[m.file_index]
            pos = m.file_offset + (addr + len(chunks) - m.start)
            bound = min(pos + limit - len(chunks), m.file_offset + (m.end - m.start))
            end = cf.buf.find(b'\x00', pos, bound)
            stop = end if end >= 0 else bound
            chunks.append(cf.buf[pos:stop])
            if end >= 0:
                break
        raw = b''.join(chunks)
        return raw.decode('utf-8', 'replace')

    # -- images ------------------------------------------------------------
    def images(self):
        '''[(path, vmaddr)] for every image in the cache, straight from the main file.'''
        if self._images is not None:
            return self._images
        out = []
        if self.main.images_text_count:
            image_text = struct.Struct('<16sQII')
            for i in range(self.main.images_text_count):
                off = self.main.images_text_offset + i * image_text.size
                if off + image_text.size > len(self.main.buf):
                    raise CacheError(f'image_text entry {i} past end of the main file')
                _uuid, address, _text_size, path_offset = image_text.unpack_from(self.main.buf, off)
                end = self.main.buf.find(b'\x00', path_offset)
                path = self.main.buf[path_offset:end].decode('utf-8', 'replace')
                out.append(Image(self, path, address))
        else:
            for i in range(self.main.images_count):
                off = self.main.images_offset + i * IMAGE_STRIDE
                address, _mod_time, _inode, path_offset, _pad = IMAGE_INFO.unpack_from(self.main.buf, off)
                end = self.main.buf.find(b'\x00', path_offset)
                path = self.main.buf[path_offset:end].decode('utf-8', 'replace')
                out.append(Image(self, path, address))
        self._images = out
        return out

    def image(self, needle):
        matches = [img for img in self.images() if needle in img.path]
        if not matches:
            raise CacheError(f'no image path contains {needle!r}')
        if len(matches) > 1:
            for image in matches:
                if image.path == needle:
                    return image
            exact = [img for img in matches if img.path.endswith(needle)]
            if len(exact) == 1:
                return exact[0]
            raise CacheError(f'{len(matches)} images contain {needle!r}: '
                             + ', '.join(img.path for img in matches[:8]))
        return matches[0]


class Section:
    __slots__ = ('segname', 'name', 'addr', 'size', 'offset', 'flags', 'seg_index',
                 'reserved1', 'reserved2')

    def __init__(self, segname, name, addr, size, offset, flags, seg_index,
                 reserved1=0, reserved2=0):
        self.segname = segname
        self.name = name
        self.addr = addr
        self.size = size
        self.offset = offset
        self.flags = flags
        self.seg_index = seg_index
        self.reserved1 = reserved1
        self.reserved2 = reserved2

    @property
    def zerofill(self):
        return (self.flags & 0xFF) in SECTION_TYPE_ZEROFILL

    def __repr__(self):
        return f'<{self.segname},{self.name} 0x{self.addr:x}+0x{self.size:x}>'


class Segment:
    __slots__ = ('name', 'vmaddr', 'vmsize', 'fileoff', 'filesize', 'init_prot', 'max_prot', 'nsects')

    def __init__(self, name, vmaddr, vmsize, fileoff, filesize, init_prot, max_prot, nsects):
        self.name = name
        self.vmaddr = vmaddr
        self.vmsize = vmsize
        self.fileoff = fileoff
        self.filesize = filesize
        self.init_prot = init_prot
        self.max_prot = max_prot
        self.nsects = nsects

    def __repr__(self):
        return f'<{self.name} vmaddr=0x{self.vmaddr:x} vmsize=0x{self.vmsize:x}>'


class Image:
    '''One Mach-O image inside a cache set: load commands, sections, pointer decoder.'''

    def __init__(self, cache, path, address):
        self.cache = cache
        self.path = path
        self.base = address
        self.header = None
        self.segments = []
        self.sections = []
        self.symtab = None
        self.dysymtab = None
        self.ptr_format = None
        self.uuid = None
        self.dependencies = []
        self.function_starts_data = None
        self._parse()

    def _read_header(self, offset, size):
        return self.cache.read(self.base + offset, size)

    def _parse(self):
        header = self._read_header(0, 0x20)
        magic = struct.unpack_from('<I', header, 0)[0]
        if magic != MH_MAGIC_64:
            raise CacheError(f'{self.path}: expected MH_MAGIC_64 at 0x{self.base:x}, got 0x{magic:08x}')
        cputype, cpusubtype, filetype, ncmds, sizeofcmds, flags, _res = struct.unpack_from('<IIIIIII', header, 4)
        self.cputype = cputype
        self.cpusubtype = cpusubtype
        self.filetype = filetype
        self.flags = flags
        self.header = dict(cputype=cputype, cpusubtype=cpusubtype, filetype=filetype,
                           ncmds=ncmds, sizeofcmds=sizeofcmds, flags=flags)
        cmds = self._read_header(0x20, sizeofcmds)
        pos = 0
        for _ in range(ncmds):
            cmd, size = struct.unpack_from('<II', cmds, pos)
            if size < 8 or pos + size > len(cmds):
                raise CacheError(f'{self.path}: malformed load command {cmd:#x}')
            if cmd == LC_SEGMENT_64:
                segname = cmds[pos + 8:pos + 24].rstrip(b'\x00').decode('ascii', 'replace')
                vmaddr, vmsize, fileoff, filesize = struct.unpack_from('<QQQQ', cmds, pos + 24)
                max_prot, init_prot, nsects, _flags = struct.unpack_from('<IIII', cmds, pos + 56)
                seg = Segment(segname, vmaddr, vmsize, fileoff, filesize, init_prot, max_prot, nsects)
                self.segments.append(seg)
                sect_pos = pos + 72
                for _i in range(nsects):
                    sectname = cmds[sect_pos:sect_pos + 16].rstrip(b'\x00').decode('ascii', 'replace')
                    segn = cmds[sect_pos + 16:sect_pos + 32].rstrip(b'\x00').decode('ascii', 'replace')
                    addr, size_ = struct.unpack_from('<QQ', cmds, sect_pos + 32)
                    offset, _align, _reloff, _nreloc, sflags = struct.unpack_from('<IIIII', cmds, sect_pos + 48)
                    res1, res2 = struct.unpack_from('<II', cmds, sect_pos + 68)
                    self.sections.append(Section(segn, sectname, addr, size_, offset, sflags,
                                                 len(self.segments) - 1, res1, res2))
                    sect_pos += 80
            elif cmd == LC_DYSYMTAB:
                fields = struct.unpack_from('<18I', cmds, pos + 8)
                self.dysymtab = dict(indirectsymoff=fields[12], nindirectsyms=fields[13],
                                     iundefsym=fields[4], nundefsym=fields[5])
            elif cmd == LC_SYMTAB:
                symoff, nsyms, stroff, strsize = struct.unpack_from('<IIII', cmds, pos + 8)
                self.symtab = dict(symoff=symoff, nsyms=nsyms, stroff=stroff, strsize=strsize)
            elif cmd == LC_UUID:
                self.uuid = str(uuid.UUID(bytes=cmds[pos + 8:pos + 24])).upper()
            elif cmd in DYLIB_LOAD_COMMANDS:
                name_offset = struct.unpack_from('<I', cmds, pos + 8)[0]
                name = cmds[pos + name_offset:pos + size].split(b'\0', 1)[0]
                self.dependencies.append(name.decode('utf-8', 'replace'))
            elif cmd == LC_FUNCTION_STARTS:
                self.function_starts_data = struct.unpack_from('<II', cmds, pos + 8)
            pos += size

    # -- data access -------------------------------------------------------
    def read_vm(self, addr, length):
        return self.cache.read(addr, length)

    def cstring(self, addr):
        return self.cache.cstring(addr)

    @property
    def image_base(self):
        '''The address objc/pointer decoding treats as base: the mach header address.'''
        return self.base

    def section(self, name, segname=None):
        for sect in self.sections:
            if sect.name == name and (segname is None or sect.segname == segname):
                return sect
        return None

    def in_image(self, addr):
        for seg in self.segments:
            if seg.vmaddr <= addr < seg.vmaddr + seg.vmsize:
                return True
        return False

    # -- chained fixups ----------------------------------------------------
    def guess_pointer_format(self):
        '''Deprecated shim: the pointer scheme is a property of the cache, not of one image.'''
        return self.cache.scheme()

    def decode_pointer(self, raw):
        '''Decode one rebase pointer in this image to an address, or None if it is a bind/zero.'''
        if self.cache.main.arch.startswith('arm64'):
            raise CacheError('arm64 cache pointers require a slot address; use pointer_at')
        return self.cache.scheme().decode(raw)

    def pointer_at(self, addr):
        raw = struct.unpack_from('<Q', self.read_vm(addr, 8), 0)[0]
        return self.cache.decode_at(addr, raw)

    def pointer_table(self, sect):
        '''Every decoded pointer in a section, skipping the ones that do not decode.'''
        out = []
        for i in range(sect.size // 8):
            addr = sect.addr + i * 8
            target = self.pointer_at(addr)
            if target is not None:
                out.append((addr, target))
        return out

    def _linkedit_file(self):
        segment = next((s for s in self.segments if s.name == '__LINKEDIT'), None)
        if segment is None:
            return None
        mapping = self.cache.mapping_for(segment.vmaddr)
        if mapping is None:
            return None
        cache_offset = mapping.file_offset + segment.vmaddr - mapping.start
        return self.cache.files[mapping.file_index], cache_offset - segment.fileoff

    def function_starts(self):
        '''Unslid addresses from the ULEB128 delta stream in LC_FUNCTION_STARTS.'''
        linkedit = self._linkedit_file()
        if not self.function_starts_data or not linkedit:
            return []
        cache_file, adjustment = linkedit
        offset, size = self.function_starts_data
        offset += adjustment
        if offset < 0 or offset + size > len(cache_file.buf):
            raise CacheError(f'{self.path}: function starts exceed linkedit file')
        starts = []
        address, delta, shift = self.base, 0, 0
        for byte in cache_file.buf[offset:offset + size]:
            delta |= (byte & 0x7f) << shift
            if byte & 0x80:
                shift += 7
                if shift >= 64:
                    raise CacheError(f'{self.path}: invalid function-start delta')
                continue
            if delta == 0:
                break
            address += delta
            starts.append(address)
            delta, shift = 0, 0
        if shift:
            raise CacheError(f'{self.path}: truncated function-start delta')
        return starts

    def indirect_symbols(self):
        '''{stub/slot address: imported symbol name} from LC_DYSYMTAB's indirect table.

        Section.reserved1 is the starting index into that table for __stubs, __got and
        __la_symbol_ptr, so a stub's own address maps to the import it jumps to. For a splice
        where the imports were dropped, this is what names the call.
        '''
        linkedit = self._linkedit_file()
        if not linkedit or self.symtab is None or self.dysymtab is None:
            return {}
        f, adjustment = linkedit
        base = self.symtab['stroff'] + adjustment
        str_end = base + self.symtab['strsize']
        count = self.dysymtab['nindirectsyms']
        nlist = struct.Struct('<IBBHQ')
        out = {}
        for sect in self.sections:
            if sect.name not in ('__stubs', '__got', '__la_symbol_ptr', '__auth_stubs'):
                continue
            stride = sect.reserved2 if sect.name in ('__stubs', '__auth_stubs') else 8
            if not stride:
                continue
            entries = min(sect.size // stride, max(0, count - sect.reserved1))
            for i in range(entries):
                idx_pos = adjustment + self.dysymtab['indirectsymoff'] + (sect.reserved1 + i) * 4
                if idx_pos < 0 or idx_pos + 4 > len(f.buf):
                    break
                index = struct.unpack_from('<I', f.buf, idx_pos)[0]
                if index >= self.symtab['nsyms']:
                    continue
                pos = adjustment + self.symtab['symoff'] + index * nlist.size
                if pos < 0 or pos + nlist.size > len(f.buf):
                    continue
                strx, ntype, _nsect, _ndesc, _nval = nlist.unpack_from(f.buf, pos)
                # Some optimized caches leave zeros in the indirect table. Index zero
                # can name a defined symbol, which would give unrelated stubs its name.
                if ntype != 0x01 or not 0 < strx < self.symtab['strsize']:  # N_UNDF | N_EXT
                    continue
                end = f.buf.find(b'\0', base + strx, str_end)
                if end < 0:
                    continue
                out[sect.addr + i * stride] = f.buf[base + strx:end].decode('utf-8', 'replace')
        return out

    def symbols(self, limit=None):
        '''(name, n_value) for the image, from its LC_SYMTAB when one survives in the cache.'''
        linkedit = self._linkedit_file()
        if not self.symtab or not linkedit:
            return []
        cache_file, adjustment = linkedit
        out = []
        symoff = self.symtab['symoff'] + adjustment
        stroff = self.symtab['stroff'] + adjustment
        str_end = stroff + self.symtab['strsize']
        nsyms = self.symtab['nsyms']
        nlist = struct.Struct('<IBBHQ')
        if not (0 <= symoff <= len(cache_file.buf) - nsyms * nlist.size
                and 0 <= stroff <= str_end <= len(cache_file.buf)):
            return []
        if limit:
            nsyms = min(nsyms, limit)
        for i in range(nsyms):
            pos = symoff + i * nlist.size
            strx, ntype, nsect, ndesc, nvalue = nlist.unpack_from(cache_file.buf, pos)
            if not 0 < strx < self.symtab['strsize']:
                continue
            name_pos = stroff + strx
            end = cache_file.buf.find(b'\x00', name_pos, str_end)
            if end > name_pos:
                out.append((cache_file.buf[name_pos:end].decode('utf-8', 'replace'), nvalue))
        return out


def describe(cache):
    print(f'cache set : {cache.stem}')
    print(f'files     : {len(cache.files)}')
    total = 0
    for f in cache.files:
        span = sum(m.end - m.start for m in f.mappings)
        total += span
        print(f'  {f.path.name:34s} arch={f.arch:8s} maps={f.mapping_count:2d} '
              f'vm={span / 1e6:8.1f} MB file={len(f.buf) / 1e6:8.1f} MB')
    print(f'address   : {sum(m.end - m.start for m in cache.mappings) / 1e6:.1f} MB across {len(cache.mappings)} mappings')
    print(f'images    : {len(cache.images())}')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--dir', required=True, type=Path, help='directory holding the cache files')
    ap.add_argument('--stem', help='cache file stem (default: discovered)')
    ap.add_argument('--list', metavar='SUBSTR', nargs='?', const='', help='list image paths')
    ap.add_argument('--sections', metavar='SUBSTR', help='print segments/sections of one image')
    ap.add_argument('--symbols', metavar='SUBSTR', help='print symbols of one image')
    args = ap.parse_args(argv)

    cache = CacheSet(args.dir, args.stem)
    describe(cache)
    if args.list is not None:
        needle = args.list.lower()
        for img in cache.images():
            if needle in img.path.lower():
                print(f'  0x{img.base:012x}  {img.path}')
    if args.sections:
        img = cache.image(args.sections)
        print()
        print(f'image     : {img.path}')
        print(f'base      : 0x{img.base:x}')
        print(f'header    : ' + ' '.join(f'{k}=0x{v:x}' for k, v in img.header.items()))
        for seg in img.segments:
            print(f'  {seg.name:12s} vmaddr=0x{seg.vmaddr:012x} vmsize=0x{seg.vmsize:08x} '
                  f'fileoff=0x{seg.fileoff:08x} filesize=0x{seg.filesize:08x} prot={seg.init_prot:x}/{seg.max_prot:x}')
        for sect in img.sections:
            print(f'    {sect.segname:12s} {sect.name:24s} addr=0x{sect.addr:012x} size=0x{sect.size:08x} flags=0x{sect.flags:08x}')
        try:
            print(f'pointers  : {img.cache.scheme()!r}')
        except CacheError as exc:
            print(f'pointers  : unknown ({exc})')
    if args.symbols:
        img = cache.image(args.symbols)
        syms = img.symbols()
        print()
        print(f'symbols   : {len(syms)} in {img.path}')
        for name, value in syms:
            print(f'  0x{value:012x}  {name}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
