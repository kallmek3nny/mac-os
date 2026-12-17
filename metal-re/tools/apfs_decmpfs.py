#!/usr/bin/env python3
'''APFS decmpfs reader for the metal-re workspace: correct LZBITMAP, via libzbitmap.

Why this exists
---------------
The dyld shared cache in the OS cryptex is stored APFS-compressed (decmpfs /
LZBITMAP). dissect 1.1 decompresses it with a pure-Python LZBITMAP decoder that
raises ``StopIteration`` partway through the main cache file (the token stream
ends one nibble early), so tools/apfs_pull.py cannot copy the cache at all.

dissect's decoder is also unverified: for the chunks it *does* decode, nothing
says the bytes are right. Rather than patch a heuristic into it, this module
calls Corellium's libzbitmap (MIT), built here as zblz.dll from
metal-re/sources/zblz. libzbitmap is the reference implementation used by
apfs-fuse and written by the APFS-on-Linux author, so a chunk either decodes to
exactly what macOS wrote or it is rejected -- there is no "best effort" path.

Everything else in the decmpfs layout (the header xattr, the resource-fork
chunk table, the 64 KiB block size) is thin enough to read directly.

Usage:
    import apfs_decmpfs
    stream = apfs_decmpfs.open_node(node)     # DecmpfsStream or None
'''

import ctypes
import struct
from pathlib import Path

import os

BLOCK = 0x10000
DECMPFS_MAGIC = b'fpmc'  # 0x636d7066 ('cmpf') as a little-endian dword

ZLIB_ATTR, ZLIB_RSRC = 3, 4
LZVN_ATTR, LZVN_RSRC = 7, 8
PLAIN_ATTR, PLAIN_RSRC = 9, 10
LZFSE_ATTR, LZFSE_RSRC = 11, 12
LZBITMAP_ATTR, LZBITMAP_RSRC = 13, 14

ATTR_TYPES = {ZLIB_ATTR, LZVN_ATTR, PLAIN_ATTR, LZFSE_ATTR, LZBITMAP_ATTR}
LZBITMAP_TYPES = {LZBITMAP_ATTR, LZBITMAP_RSRC}

DLL_PATH = Path(__file__).resolve().parent.parent / 'sources' / 'zblz' / 'zblz.dll'
_lib = None


class DecmpfsError(Exception):
    pass


def _load():
    global _lib
    if _lib is None:
        if not DLL_PATH.is_file():
            raise DecmpfsError(f'{DLL_PATH} missing; rebuild it from sources/zblz/libzbitmap.c')
        lib = ctypes.CDLL(str(DLL_PATH))
        lib.zbm_decompress.argtypes = [ctypes.c_void_p, ctypes.c_size_t,
                                       ctypes.c_void_p, ctypes.c_size_t,
                                       ctypes.POINTER(ctypes.c_size_t)]
        lib.zbm_decompress.restype = ctypes.c_int
        _lib = lib
    return _lib


def lzbitmap_decompress(src, expect=None):
    '''Decompress one LZBITMAP buffer with libzbitmap. Raises on any inconsistency.'''
    lib = _load()
    out_len = ctypes.c_size_t(0)
    # Ask for the exact output length first, then decode into it and require a match.
    rc = lib.zbm_decompress(None, 0, src, len(src), ctypes.byref(out_len))
    if rc != 0:
        raise DecmpfsError(f'zbm_decompress size probe failed rc={rc}')
    if expect is not None and out_len.value != expect:
        raise DecmpfsError(f'chunk decompresses to {out_len.value} but the block size is {expect}')
    buf = ctypes.create_string_buffer(out_len.value)
    got = ctypes.c_size_t(0)
    rc = lib.zbm_decompress(buf, out_len.value, src, len(src), ctypes.byref(got))
    if rc != 0:
        raise DecmpfsError(f'zbm_decompress failed rc={rc}')
    if got.value != out_len.value:
        raise DecmpfsError(f'zbm_decompress returned {got.value} of {out_len.value} bytes')
    return buf.raw[:got.value]


def _xattr_bytes(node, name):
    try:
        attr = node.xattr[name]
    except (KeyError, AttributeError):
        return None
    opener = getattr(attr, 'open', None)
    if callable(opener):
        with opener() as fh:
            return fh.read()
    value = getattr(attr, 'data', None)
    if isinstance(value, (bytes, bytearray)):
        return bytes(value)
    raise DecmpfsError(f'xattr {name} has no readable value')


class DecmpfsStream:
    '''A read-only, seekable view of one decmpfs-compressed file.'''

    def __init__(self, header, resource, original_size=None):
        if len(header) < 16 or header[:4] != DECMPFS_MAGIC:
            raise DecmpfsError('not a com.apple.decmpfs header')
        self.type = struct.unpack_from('<I', header, 4)[0]
        self.size = struct.unpack_from('<Q', header, 8)[0]
        self._chunks = []
        self._cache = {}
        self._data_inline = self.type in ATTR_TYPES

        if self.type in LZBITMAP_TYPES:
            if self._data_inline:
                self._chunks = None
                self._inline = header[16:]
            else:
                if not resource or len(resource) < 4:
                    raise DecmpfsError('LZBITMAP resource fork missing')
                count = struct.unpack_from('<I', resource, 0)[0] // 4
                offsets = struct.unpack_from(f'<{count}I', resource, 0)
                self._chunks = [(offsets[i], offsets[i + 1] - offsets[i]) for i in range(count - 1)]
                self._resource = resource
        else:
            raise DecmpfsError(f'unsupported decmpfs algorithm {self.type} (this module decodes LZBITMAP only)')
        self._pos = 0

    # -- block level -------------------------------------------------------
    def _block(self, index):
        cached = self._cache.get(index)
        if cached is not None:
            return cached
        expect = min(BLOCK, self.size - index * BLOCK)
        if expect <= 0:
            return b''
        if self._chunks is None:
            # Whole-payload-in-xattr variant is not what APFS writes for large files.
            raw = self._inline
        else:
            if index >= len(self._chunks):
                raise DecmpfsError(f'block {index} past the {len(self._chunks)}-entry chunk table')
            off, length = self._chunks[index]
            raw = self._resource[off:off + length]
        # A leading 0xF0 nibble byte means the block is stored uncompressed.
        if raw and raw[0] & 0x0F == 0x0F:
            data = raw[1:]
        else:
            data = lzbitmap_decompress(raw, expect=expect)
        if len(data) != expect:
            raise DecmpfsError(f'block {index}: {len(data)} bytes, expected {expect}')
        self._cache[index] = data
        return data

    # -- stream protocol ---------------------------------------------------
    def seek(self, offset, whence=0):
        base = {0: 0, 1: self._pos, 2: self.size}[whence]
        self._pos = max(0, base + offset)
        return self._pos

    def tell(self):
        return self._pos

    def read(self, length=-1):
        if length is None or length < 0:
            length = self.size - self._pos
        length = min(length, max(0, self.size - self._pos))
        out = []
        remaining = length
        while remaining:
            index = self._pos // BLOCK
            within = self._pos % BLOCK
            block = self._block(index)
            take = min(remaining, BLOCK - within)
            out.append(block[within:within + take])
            self._pos += take
            remaining -= take
        return b''.join(out)

    def close(self):
        self._cache.clear()

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()


def open_node(node):
    '''Return a DecmpfsStream for a compressed inode, or None if it is not compressed.'''
    header = _xattr_bytes(node, 'com.apple.decmpfs')
    if header is None:
        return None
    resource = _xattr_bytes(node, 'com.apple.ResourceFork')
    return DecmpfsStream(header, resource)
