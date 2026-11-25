#!/usr/bin/env python3
"""List the GPU images in the dyld shared cache of a raw APFS container file, read-only, with SHA-256.

Why this exists
---------------
METAL-10 (t-bf41d6) needs the dyld shared cache of the 24G830 image that
METAL-2 (t-f0aad1) used. On macOS 13 and later the cache is not on the sealed
system volume. It ships in the OS cryptex, Preboot's
/<VGUUID>/cryptex1/current/os.dmg, which macOS mounts at /System/Cryptexes/OS.
apfs-gpu-stack.py found no cache on that image's system volume. It named the
cryptex os.dmg a raw APFS container (NXSB at byte 32) and copied it with
--extract to a host scratch file outside the repo. apfs-gpu-stack.py and
apfs-extract.py open only a VMDK at an LBA, so this tool opens a raw container
file directly.

What it prints
--------------
For every file in the cache directory (default /System/Library/dyld on the
volume), it prints the size and a SHA-256 streamed out of the image. Nothing
is copied. For every main cache file (dyld_shared_cache_<arch>, with no
subcache or map suffix), it prints the dyld_cache_header fields it used, the
image count, and every image path that matches MTLDriver, GLDriver,
MTLCompiler, Metal.framework or IOAccel. Image paths come from the main file's
image array: imagesOffset/imagesCount, or the older
imagesOffsetOld/imagesCountOld when the header ends before the newer fields.
Subcache files are hashed but not parsed. If the directory is absent, the tool
says so and prints the measured listing of the volume root and of the
directory's parent.

Read-only
---------
The image is opened once, with open('rb'). Nothing else is opened, and nothing
is written. Run --self-test after any change to the parser. It checks both
header layouts and the malformed cases on synthetic caches built in memory, and
it needs neither an image nor dissect.

Usage (run with the dissect venv's python, not the project python):
    C:/Users/Kentl/.venvs/dissect-ro/Scripts/python.exe tools/dyld-cache-images.py
        --image C:/Users/Kentl/macos-vm/scratch/sonoma-24G830-preboot-cryptex1-os.dmg
    ... --volume NAME     walk this volume (default: the only volume in the container)
    ... --dir PATH        cache directory on the volume (default /System/Library/dyld)
    python tools/dyld-cache-images.py --self-test
In Git Bash, prefix a command that passes --dir with MSYS_NO_PATHCONV=1.
Otherwise the path is rewritten into a Windows path, and --dir rejects it.

Exit codes: 0 when every main cache file was hashed and parsed with no errors;
1 for a read or format error, or when no main cache file was found; 2 for a
malformed invocation, an ambiguous volume, or a missing dissect.
"""

import argparse
import hashlib
import importlib.util
import io
import posixpath
import re
import struct
import sys
import uuid
from pathlib import Path

HERE = Path(__file__).resolve().parent

CACHE_DIR = '/System/Library/dyld'
# A main cache has no suffix; subcaches (.01, .02, ...), maps and symbol files all carry one.
MAIN_CACHE_RE = re.compile(r'^dyld_shared_cache_[A-Za-z0-9_]+$')
GPU_IMAGE_TERMS = ('MTLDriver', 'GLDriver', 'MTLCompiler', 'Metal.framework', 'IOAccel')
GPU_IMAGE_RE = re.compile('|'.join(re.escape(term) for term in GPU_IMAGE_TERMS))

HASH_CHUNK_SIZE = 8 * 1024 * 1024
HEADER_READ_SIZE = 0x400  # longer than every dyld_cache_header field read below
NO_VALUE = '-'

# dyld_cache_header offsets, from dyld's dyld_cache_format.h. The header ends
# where the mapping array starts, so mappingOffset says which fields exist.
DYLD_MAGIC_PREFIX = b'dyld_v1'
MAGIC_SIZE = 16
OFF_MAPPING = 0x10     # uint32 mappingOffset, uint32 mappingCount
OFF_IMAGES_OLD = 0x18  # uint32 imagesOffsetOld, uint32 imagesCountOld
OFF_UUID = 0x58        # uint8 uuid[16]
OFF_SUBCACHES = 0x188  # uint32 subCacheArrayOffset, uint32 subCacheArrayCount
OFF_IMAGES = 0x1C0     # uint32 imagesOffset, uint32 imagesCount
UUID_SIZE = 16
MIN_HEADER_SIZE = OFF_IMAGES_OLD + 8
# dyld_cache_image_info: uint64 address, modTime, inode; uint32 pathFileOffset, pad.
IMAGE_INFO_FMT = '<QQQII'
IMAGE_INFO_SIZE = struct.calcsize(IMAGE_INFO_FMT)
PATH_OFFSET_FIELD = 24  # where pathFileOffset sits inside dyld_cache_image_info
MAX_IMAGES = 100_000
MAX_PATH_SIZE = 1024


class CacheFormatError(Exception):
    """A dyld cache header or image array that this parser will not trust."""


# LZBITMAP (decmpfs types 13 and 14). The OS cryptex stores the files in
# /System/Library/dyld LZBITMAP-compressed in their resource forks. dissect.util
# 3.24's lzbitmap.decompress raises StopIteration on some 64 KiB chunks: when a
# sub-chunk's last token index has no follower nibble, it calls next() on the
# spent nibble iterator. It failed on 5 of the 15 chunks of
# dyld_shared_cache_x86_64h.map (tools/lzbitmap-probe.py). lzbitmap_decompress
# decodes the same format, runs that last index once, and checks that every
# sub-chunk uses up its literal, distance and bitmap regions exactly and yields
# its stated size, so a wrong decode raises instead of being hashed. main()
# installs it in place of dissect's decoder.
LZBITMAP_MAGIC = b'ZBM\x09'
LZBITMAP_HEADER_SIZE = 15  # uint24 compressed size, uncompressed size and three region offsets
LZBITMAP_MAP_SIZE = 17     # the token map at the end of each compressed sub-chunk


def _lzbitmap_subchunk(buf, usize, out):
    """Decode one compressed LZBITMAP sub-chunk, header included, onto out."""
    distance_start = int.from_bytes(buf[6:9], 'little')
    bitmap_start = int.from_bytes(buf[9:12], 'little')
    token_start = int.from_bytes(buf[12:15], 'little')
    map_start = len(buf) - LZBITMAP_MAP_SIZE
    if not LZBITMAP_HEADER_SIZE <= distance_start <= bitmap_start <= token_start <= map_start:
        raise ValueError(f'LZBITMAP region offsets out of order: {distance_start}, {bitmap_start}, '
                         f'{token_start}, token map at {map_start}')
    bits = int.from_bytes(buf[map_start:], 'little')
    token_map = [(None, 0), (None, 1), (None, 2)]  # indexes 0-2 read their bitmap from the bitmap region
    for _ in range(12):
        token_map.append((bits & 0xFF, (bits >> 8) & 3))
        bits >>= 10
    nibbles = []
    for byte in buf[token_start:map_start]:
        nibbles.append(byte & 0xF)
        nibbles.append(byte >> 4)
    count = len(nibbles)
    start = len(out)
    append = out.append
    lit, dpos, bmp = LZBITMAP_HEADER_SIZE, distance_start, bitmap_start
    pos = 0
    prev = None
    distance = 8  # the initial match distance; it carries across tokens
    remaining = usize
    while remaining > 0:
        if prev is None:
            if pos >= count:
                raise ValueError(f'LZBITMAP tokens ended with {remaining} bytes still due')
            idx = nibbles[pos]
            pos += 1
        else:
            idx = prev
        if idx == 0xF:
            raise ValueError('LZBITMAP token index 0xF')
        if pos >= count:
            # The fix: the last index has no follower nibble, so it runs once.
            prev = None
            repeat = 1
        else:
            nibble = nibbles[pos]
            pos += 1
            if nibble != 0xF:
                prev = nibble
                repeat = 1
            else:
                prev = None
                repeat = 4
                while nibble == 0xF:
                    if pos >= count:
                        raise ValueError('LZBITMAP tokens ended inside a repeat count')
                    nibble = nibbles[pos]
                    pos += 1
                    repeat += nibble
        fixed_bitmap, token = token_map[idx]
        for _ in range(repeat):
            if remaining <= 0:
                break
            if fixed_bitmap is None:
                bitmap = buf[bmp]
                bmp += 1
            else:
                bitmap = fixed_bitmap
            if token == 1:
                distance = buf[dpos]
                dpos += 1
            elif token == 2:
                distance = buf[dpos] | buf[dpos + 1] << 8
                dpos += 2
            group = 8 if remaining >= 8 else remaining
            if group == 8 and bitmap == 0xFF:
                out += buf[lit:lit + 8]
                lit += 8
            elif group == 8 and bitmap == 0 and 8 <= distance <= len(out):
                base = len(out) - distance
                out += out[base:base + 8]
            else:
                for _ in range(group):
                    if bitmap & 1:
                        append(buf[lit])
                        lit += 1
                    elif 0 < distance <= len(out):
                        append(out[-distance])
                    else:
                        raise ValueError(f'LZBITMAP match distance {distance} with {len(out)} bytes produced')
                    bitmap >>= 1
            remaining -= group
    produced = len(out) - start
    if (lit, dpos, bmp) != (distance_start, bitmap_start, token_start) or count - pos > 1 or produced != usize:
        raise ValueError(
            f'LZBITMAP sub-chunk inconsistent: literals end at {lit} (want {distance_start}), '
            f'distances at {dpos} (want {bitmap_start}), bitmaps at {bmp} (want {token_start}), '
            f'{count - pos} of {count} nibbles unused, {produced} of {usize} bytes')


def lzbitmap_decompress(src):
    """Decode an LZBITMAP stream from bytes or a file object, as dissect.util's lzbitmap.decompress does."""
    data = src.read() if hasattr(src, 'read') else bytes(src)
    if data[:4] != LZBITMAP_MAGIC:
        raise ValueError('Not a valid LZBITMAP stream')
    out = bytearray()
    pos = len(LZBITMAP_MAGIC)
    while True:
        csize = int.from_bytes(data[pos:pos + 3], 'little')
        usize = int.from_bytes(data[pos + 3:pos + 6], 'little')
        if csize == usize + 6:  # stored, not compressed
            raw = data[pos + 6:pos + csize]
            if len(raw) != usize:
                raise ValueError(f'LZBITMAP stored sub-chunk at {pos} is short ({len(raw)} of {usize} bytes)')
            out += raw
        elif usize == 0:  # end of stream
            break
        elif csize < LZBITMAP_HEADER_SIZE + LZBITMAP_MAP_SIZE or pos + csize > len(data):
            raise ValueError(f'LZBITMAP sub-chunk at {pos}: size {csize} does not fit a {len(data)}-byte stream')
        else:
            _lzbitmap_subchunk(data[pos:pos + csize], usize, out)
        pos += csize
    return bytes(out)


def _lzbitmap_stream(literals, distances, bitmaps, tokens, usize):
    """Build a one-sub-chunk LZBITMAP stream for the self-test; tokens hold two nibbles a byte, low first."""
    distance_start = LZBITMAP_HEADER_SIZE + len(literals)
    bitmap_start = distance_start + len(distances)
    token_start = bitmap_start + len(bitmaps)
    csize = token_start + len(tokens) + LZBITMAP_MAP_SIZE
    fields = (csize, usize, distance_start, bitmap_start, token_start)
    head = b''.join(value.to_bytes(3, 'little') for value in fields)
    return LZBITMAP_MAGIC + head + literals + distances + bitmaps + tokens + bytes(LZBITMAP_MAP_SIZE) + bytes(6)


def _lzbitmap_cases():
    """(name, stream, expected output or None when the decoder must raise) for the self-test."""
    return [
        ('LZBITMAP last index with no follower nibble (dissect.util 3.24 raises StopIteration)',
         _lzbitmap_stream(b'ABCDEFGH', b'', b'\xff\x00', b'\x00', 16), b'ABCDEFGH' * 2),
        ('LZBITMAP repeat count',
         _lzbitmap_stream(b'ABCDEFGH', b'', b'\xff\x00\x00\x00', b'\xf0\x00', 32), b'ABCDEFGH' * 4),
        ('LZBITMAP 1-byte distance, overlapping match, short last group',
         _lzbitmap_stream(b'AB', b'\x02', b'\x03', b'\x01', 6), b'ABABAB'),
        ('LZBITMAP literal region overrun',
         _lzbitmap_stream(b'ABCDEFGH', b'', b'\xff\x01', b'\x00', 16), None),
        ('LZBITMAP tokens end with bytes still due',
         _lzbitmap_stream(b'ABCDEFGH', b'', b'\xff\x00', b'\x00', 24), None),
        ('LZBITMAP bad magic', b'ZBM\x08' + bytes(6), None),
    ]


def _load_lister():
    """Load apfs-gpu-stack.py's dissect helpers by path, because its hyphenated name can't be imported."""
    spec = importlib.util.spec_from_file_location('apfs_gpu_stack', HERE / 'apfs-gpu-stack.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


lister = _load_lister()
_get = lister._get
_open = lister._open
_kind = lister._kind
_children = lister._children


def is_main_cache(name):
    return MAIN_CACHE_RE.match(name) is not None


def is_gpu_image(path):
    return GPU_IMAGE_RE.search(path) is not None


def _has_field(head, mapping_offset, offset, size):
    """True when the header, which ends at mappingOffset, holds the field at offset."""
    if mapping_offset < offset + size:
        return False
    if len(head) < offset + size:
        raise CacheFormatError(f'the file ends at 0x{len(head):X}, inside its 0x{mapping_offset:X}-byte header')
    return True


def parse_header(head):
    """Return the dyld_cache_header fields this tool uses, from the first bytes of a cache file."""
    if len(head) < MIN_HEADER_SIZE:
        raise CacheFormatError(f'short header ({len(head)} bytes)')
    magic = head[:MAGIC_SIZE]
    if not magic.startswith(DYLD_MAGIC_PREFIX):
        raise CacheFormatError(f'no dyld_v1 magic (first bytes {magic.hex()})')
    mapping_offset, mapping_count = struct.unpack_from('<2I', head, OFF_MAPPING)
    if mapping_offset < MIN_HEADER_SIZE:
        raise CacheFormatError(f'mappingOffset 0x{mapping_offset:X} is inside the fixed header fields')
    header = {
        'magic': magic.split(bytes(1), 1)[0].decode('ascii', 'replace'),
        'mapping_offset': mapping_offset,
        'mapping_count': mapping_count,
        'uuid': None,
        'subcache_count': None,
    }
    if _has_field(head, mapping_offset, OFF_UUID, UUID_SIZE):
        header['uuid'] = str(uuid.UUID(bytes=head[OFF_UUID:OFF_UUID + UUID_SIZE])).upper()
    if _has_field(head, mapping_offset, OFF_SUBCACHES, 8):
        header['subcache_count'] = struct.unpack_from('<I', head, OFF_SUBCACHES + 4)[0]
    if _has_field(head, mapping_offset, OFF_IMAGES, 8):
        header['images_field'] = 'imagesOffset/imagesCount'
        images_offset, images_count = struct.unpack_from('<2I', head, OFF_IMAGES)
    else:
        header['images_field'] = 'imagesOffsetOld/imagesCountOld'
        images_offset, images_count = struct.unpack_from('<2I', head, OFF_IMAGES_OLD)
    if images_count > MAX_IMAGES:
        raise CacheFormatError(f'{images_count:,} images is more than {MAX_IMAGES:,}')
    header['images_offset'] = images_offset
    header['images_count'] = images_count
    return header


def read_images(stream, header, file_size):
    """Return [(address, path)] from the image array of a main cache file."""
    offset = header['images_offset']
    count = header['images_count']
    header_end = header['mapping_offset']
    table_size = count * IMAGE_INFO_SIZE
    if count and (offset < header_end or offset + table_size > file_size):
        raise CacheFormatError(
            f'image array at 0x{offset:X} (0x{table_size:X} bytes) is not between the '
            f'header end 0x{header_end:X} and the file end 0x{file_size:X}')
    stream.seek(offset)
    table = stream.read(table_size)
    if len(table) != table_size:
        raise CacheFormatError(f'short read of the image array ({len(table)} of {table_size} bytes)')
    images = []
    for index in range(count):
        address, _mtime, _inode, path_offset, _pad = struct.unpack_from(
            IMAGE_INFO_FMT, table, index * IMAGE_INFO_SIZE)
        if path_offset >= file_size:
            raise CacheFormatError(f'image {index}: pathFileOffset 0x{path_offset:X} is past the file end')
        stream.seek(path_offset)
        raw = stream.read(min(MAX_PATH_SIZE, file_size - path_offset))
        path, nul, _rest = raw.partition(bytes(1))
        if not nul:
            raise CacheFormatError(
                f'image {index}: no NUL in the {len(raw)} bytes at pathFileOffset 0x{path_offset:X}')
        images.append((address, path.decode('utf-8', 'replace')))
    return images


def hash_node(node):
    """Stream one file out of the image and return (SHA-256 hex, size). Nothing is written."""
    expected = _get(node, 'size')
    digest = hashlib.sha256()
    count = 0
    stream = _open(node)
    while True:
        chunk = stream.read(HASH_CHUNK_SIZE)
        if not chunk:
            break
        digest.update(chunk)
        count += len(chunk)
    if count != expected:
        raise OSError(f'read {count:,} of {expected:,} bytes')
    return digest.hexdigest(), count


def report_main_cache(path, node, size, errors):
    """Parse one main cache file and print its GPU image paths; True when it parsed."""
    print()
    print(f'== {path}')
    try:
        stream = _open(node)
        header = parse_header(stream.read(HEADER_READ_SIZE))
        images = read_images(stream, header, size)
    except Exception as exc:  # noqa: BLE001 -- counted and printed; the other caches still run
        errors.report(path, exc)
        return False
    magic = header['magic']
    cache_uuid = header['uuid'] or '(not in this header)'
    subcaches = header['subcache_count']
    subcache_text = '(not in this header)' if subcaches is None else f'{subcaches}'
    mapping_count = header['mapping_count']
    header_end = header['mapping_offset']
    field = header['images_field']
    images_offset = header['images_offset']
    matches = sorted((image_path, address) for address, image_path in images if is_gpu_image(image_path))
    print(f'  magic        {magic!r}')
    print(f'  uuid         {cache_uuid}')
    print(f'  mappings     {mapping_count} (header ends at 0x{header_end:X})')
    print(f'  subcaches    {subcache_text}')
    print(f'  images       {len(images):,} from {field} at 0x{images_offset:X}')
    print(f'  GPU matches  {len(matches)} for ' + ', '.join(GPU_IMAGE_TERMS))
    for image_path, address in matches:
        print(f'    0x{address:016X}  {image_path}')
    return True


def report_cache_dir(fs, path, errors):
    """Hash every file in path, then parse each main cache; return (parsed, main cache count)."""
    print()
    print(f'== files in {path} (size, SHA-256 streamed from the image)')
    try:
        entries = list(_children(fs.get(path)))
    except FileNotFoundError:
        print('  not present on this volume')
        parent = posixpath.dirname(path.rstrip('/')) or '/'
        for where in dict.fromkeys(('/', parent)):
            lister.print_listing(fs, where, errors)
        return 0, 0
    except Exception as exc:  # noqa: BLE001
        errors.report(path, exc)
        return 0, 0
    mains = []
    for name, node in entries:
        where = f'{path.rstrip("/")}/{name}' if False else path.rstrip('/') + '/' + name
        try:
            kind = _kind(node)
            if kind != 'file':
                print(f'  {NO_VALUE:>14}  {kind:4}  {NO_VALUE:64}  {name}')
                continue
            digest, size = hash_node(node)
        except Exception as exc:  # noqa: BLE001
            errors.report(where, exc)
            continue
        print(f'  {size:>14,}  file  {digest}  {name}')
        if is_main_cache(name):
            mains.append((where, node, size))
    if not mains:
        print(f'  no main dyld_shared_cache_<arch> file in {path}')
    parsed = sum(1 for where, node, size in mains if report_main_cache(where, node, size, errors))
    return parsed, len(mains)


def _parse_bytes(data):
    stream = io.BytesIO(data)
    header = parse_header(stream.read(HEADER_READ_SIZE))
    return header, read_images(stream, header, len(data))


def _synthetic_cache(paths, new_layout):
    """Build a main cache with no mappings, whose image array follows the header."""
    header_size = 0x200 if new_layout else 0x98
    blob = bytearray(header_size + len(paths) * IMAGE_INFO_SIZE)
    blob[:MAGIC_SIZE] = b'dyld_v1  x86_64h'
    struct.pack_into('<2I', blob, OFF_MAPPING, header_size, 0)
    struct.pack_into('<2I', blob, OFF_IMAGES if new_layout else OFF_IMAGES_OLD, header_size, len(paths))
    for index, path in enumerate(paths):
        struct.pack_into(IMAGE_INFO_FMT, blob, header_size + index * IMAGE_INFO_SIZE,
                         0x7FF800000000 + index * 0x1000, 0, 0, len(blob), 0)
        blob += path.encode('utf-8') + bytes(1)
    return bytes(blob)


def _patched(data, offset, value):
    blob = bytearray(data)
    struct.pack_into('<I', blob, offset, value)
    return bytes(blob)


def self_test():
    """Check the parser, the main-cache name filter and the GPU filter on synthetic inputs."""
    paths = [
        '/usr/lib/libSystem.B.dylib',
        '/System/Library/Frameworks/Metal.framework/Versions/A/Metal',
        '/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver',
    ]
    new = _synthetic_cache(paths, new_layout=True)
    old = _synthetic_cache(paths, new_layout=False)
    first_path_field = 0x200 + PATH_OFFSET_FIELD
    parse_cases = [
        ('imagesOffset layout', new, 'imagesOffset/imagesCount'),
        ('imagesOffsetOld layout', old, 'imagesOffsetOld/imagesCountOld'),
        ('bad magic', b'xxxx' + new[4:], None),
        ('short header', new[:0x10], None),
        ('mappingOffset inside the fixed fields', _patched(new, OFF_MAPPING, 0x10), None),
        ('pathFileOffset past the file end', _patched(new, first_path_field, len(new) + 16), None),
        ('path without a NUL', new[:-1], None),
        ('implausible image count', _patched(new, OFF_IMAGES + 4, MAX_IMAGES + 1), None),
        ('image array past the file end', _patched(new, OFF_IMAGES + 4, 1000), None),
    ]
    results = []
    for name, data, want_field in parse_cases:
        try:
            header, images = _parse_bytes(data)
        except CacheFormatError as exc:
            results.append((name, want_field is None, f'raised: {exc}'))
            continue
        got_paths = [image_path for _address, image_path in images]
        field = header['images_field']
        results.append((name, field == want_field and got_paths == paths, f'{field}, {len(images)} images'))
    for name, want in (
        ('dyld_shared_cache_x86_64h', True),
        ('dyld_shared_cache_x86_64', True),
        ('dyld_shared_cache_x86_64h.01', False),
        ('dyld_shared_cache_x86_64h.map', False),
        ('dyld_shared_cache_arm64e.symbols', False),
        ('aot_shared_cache', False),
    ):
        got = is_main_cache(name)
        results.append((f'main cache name {name}', got == want, f'is_main_cache -> {got}'))
    for path, want in (
        ('/System/Library/Extensions/AppleIntelICLGraphicsMTLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsMTLDriver', True),
        ('/System/Library/Extensions/AppleIntelICLGraphicsGLDriver.bundle/Contents/MacOS/AppleIntelICLGraphicsGLDriver', True),
        ('/System/Library/PrivateFrameworks/MTLCompiler.framework/Versions/A/MTLCompiler', True),
        ('/System/Library/Frameworks/Metal.framework/Versions/A/Metal', True),
        ('/System/Library/PrivateFrameworks/IOAccelerator.framework/Versions/A/IOAccelerator', True),
        ('/System/Library/Frameworks/MetalKit.framework/Versions/A/MetalKit', False),
        ('/usr/lib/libSystem.B.dylib', False),
    ):
        got = is_gpu_image(path)
        results.append((f'GPU filter {path}', got == want, f'is_gpu_image -> {got}'))
    for name, data, want in _lzbitmap_cases():
        try:
            got = lzbitmap_decompress(data)
        except (ValueError, IndexError) as exc:
            results.append((name, want is None, f'raised: {exc}'))
            continue
        results.append((name, got == want, f'decoded {got!r}'))
    for name, ok, detail in results:
        status = 'ok  ' if ok else 'FAIL'
        print(f'  {status}  {name}: {detail}')
    failed = [name for name, ok, _detail in results if not ok]
    print(f'self-test: {len(results) - len(failed)} of {len(results)} cases passed')
    return 1 if failed else 0


def main(argv=None):
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(errors='backslashreplace')
    parser = argparse.ArgumentParser(
        description=__doc__.strip().splitlines()[0],
        epilog=f'Run with {lister.DISSECT_PYTHON}; the module docstring says why.',
    )
    parser.add_argument('--image', type=Path,
                        help='raw APFS container file, such as a copied cryptex os.dmg; opened read-only')
    parser.add_argument('--volume',
                        help='volume name to walk (default: the only volume in the container)')
    parser.add_argument('--dir', default=CACHE_DIR,
                        help=f'cache directory on the volume (default {CACHE_DIR})')
    parser.add_argument('--self-test', action='store_true',
                        help='check the parser and filters on synthetic inputs; needs no image and no dissect')
    args = parser.parse_args(argv)
    if args.self_test:
        if args.image is not None:
            parser.error('--self-test takes no --image')
        return self_test()
    if args.image is None:
        parser.error('--image is required unless --self-test is given')
    if not args.image.is_file():
        parser.error(f'--image {args.image} is not a file')
    if not args.dir.startswith('/'):
        parser.error(f'--dir {args.dir} is not an absolute volume path; '
                     'in Git Bash, prefix the command with MSYS_NO_PATHCONV=1')

    try:
        from dissect.apfs import APFS
        from dissect.util.compression import lzbitmap as dissect_lzbitmap
    except ImportError as exc:
        print(f'error: dissect is not importable ({exc}); run this with {lister.DISSECT_PYTHON}', file=sys.stderr)
        return 2
    # dissect.apfs.stream calls lzbitmap.decompress through the module, so this swap covers
    # every LZBITMAP read below. The comment above lzbitmap_decompress says why.
    dissect_lzbitmap.decompress = lzbitmap_decompress
    print('lzbitmap  : dissect.util lzbitmap.decompress replaced by lzbitmap_decompress (end-of-token fix, region checks)')

    with open(args.image, 'rb') as fh:
        head = fh.read(lister.IMAGE_HEAD_SIZE)
        size = fh.seek(0, 2)
        fh.seek(max(0, size - lister.UDIF_TRAILER_SIZE))
        tail = fh.read(lister.UDIF_TRAILER_SIZE)
        fh.seek(0)
        print(f'image     : {args.image}')
        print(f'size      : {size:,} bytes')
        print(f'format    : {lister._image_format(head, tail)}')
        try:
            container = APFS(fh)
            volumes = list(_get(container, 'volumes'))
        except Exception as exc:  # noqa: BLE001 -- any failure here means no readable container
            print(f'error: cannot read an APFS container at byte 0 of {args.image}: '
                  f'{exc.__class__.__name__}: {exc}', file=sys.stderr)
            return 1
        print(f'volumes   : {len(volumes)}')
        lister.print_volumes(volumes)
        if args.volume:
            chosen = [vol for vol in volumes if lister._name(vol) == args.volume]
            wanted = f'named {args.volume!r}'
        else:
            chosen = volumes
            wanted = 'in the container'
        if not chosen:
            print(f'error: no volume {wanted}', file=sys.stderr)
            return 1
        if len(chosen) > 1:
            print(f'error: {len(chosen)} volumes {wanted}; choose one with --volume', file=sys.stderr)
            return 2
        fs = chosen[0]
        print()
        print(f'walking   : {lister._name(fs)!r}, live tree')
        errors = lister.ReadErrors()
        parsed, mains = report_cache_dir(fs, args.dir, errors)

    print()
    print(f'main cache files parsed: {parsed} of {mains}')
    print(f'read errors on the walked volume: {errors.count}')
    return 0 if mains and parsed == mains and not errors.count else 1


if __name__ == '__main__':
    sys.exit(main())
