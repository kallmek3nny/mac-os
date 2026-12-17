#!/usr/bin/env python3
'''List and pull files out of a RAW APFS container file (no VMDK, no mount), read-only.

This is the metal-re workspace's own extractor. The parent project's
tools/apfs-extract.py only opens a VMDK at an LBA; the artifact this workspace
needs is a bare APFS container: the OS cryptex ``os.dmg`` that macOS 13+
mounts at /System/Cryptexes/OS and that holds the dyld shared cache.

Run it with the dissect venv, not the project python:
    C:/Users/Kentl/.venvs/dissect-ro/Scripts/python.exe metal-re/tools/apfs_pull.py \
        --image C:/Users/Kentl/metal10-scratch/os.dmg --ls /System/Library/dyld

Exit codes: 0 ok, 1 read failure, 2 bad invocation.
'''

import argparse
import hashlib
import sys
from pathlib import Path

CHUNK = 8 * 1024 * 1024
NXSB_OFF = 32


def _get(obj, attr):
    '''dissect objects expose fields through __getattr__ in several shapes.'''
    try:
        return getattr(obj, attr)
    except Exception:  # noqa: BLE001
        pass
    for name in ('obj', 'record', 'fields'):
        inner = getattr(obj, name, None)
        if inner is not None:
            try:
                return getattr(inner, attr)
            except Exception:  # noqa: BLE001
                continue
    raise AttributeError(attr)


def _children(node):
    '''Yield (name, inode) for a directory, sorted by name.'''
    for name, entry in sorted(node.listdir().items()):
        if name in ('.', '..'):
            continue
        yield name, _get(entry, 'inode')


def _open_inode(node):
    '''Open an inode's data stream; clone extents are keyed on private_id, not the inode number.'''
    import apfs_decmpfs

    compressed = apfs_decmpfs.open_node(node)
    if compressed is not None:
        return compressed
    from dissect.apfs.stream import FileStream

    stream = node.open()
    private_id = _get(node, 'private_id')
    if isinstance(stream, FileStream) and stream.oid != private_id:
        return FileStream(node.volume, private_id, stream.size)
    return stream


def walk(node, path):
    '''Yield (path, node) pairs below a directory node.'''
    for name, child in _children(node):
        sub = path.rstrip('/') + '/' + name
        yield sub, child
        if child.is_dir() and not child.is_symlink():
            yield from walk(child, sub)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.strip().splitlines()[0])
    ap.add_argument('--image', required=True, type=Path, help='raw APFS container file')
    ap.add_argument('--volume', help='volume name (default: the SYSTEM role volume)')
    ap.add_argument('--ls', action='append', default=[], metavar='PATH')
    ap.add_argument('--extract', action='append', default=[], metavar='PATH',
                    help='file or directory inside the volume; repeatable')
    ap.add_argument('--out', type=Path, help='destination root for --extract')
    ap.add_argument('--stdout-sha', action='store_true', help='print a sha256 per copied file')
    args = ap.parse_args(argv)

    try:
        from dissect.apfs import APFS
        from dissect.util.stream import RelativeStream
    except ImportError as exc:
        print(f'error: dissect not importable ({exc})', file=sys.stderr)
        return 2

    if args.extract and args.out is None:
        ap.error('--extract needs --out')

    fh = open(args.image, 'rb')
    head = fh.read(64)
    fh.seek(0)
    if head[NXSB_OFF:NXSB_OFF + 4] != b'NXSB':
        print('error: no NXSB at byte 32; this is not a raw APFS container', file=sys.stderr)
        return 2
    container = APFS(RelativeStream(fh, 0))
    volumes = list(container.volumes)
    print(f'container : {args.image}')
    print(f'volumes   : {len(volumes)}')
    for vol in volumes:
        try:
            role = int(_get(vol, 'role'))
        except Exception:  # noqa: BLE001
            role = -1
        print(f'  - {_get(vol, "name")!r:40s} role={role}')
    if args.volume:
        picked = [v for v in volumes if str(_get(v, 'name')) == args.volume]
    else:
        picked = [v for v in volumes if int(_get(v, 'role')) == 1]
        if not picked:
            picked = volumes
    if not picked:
        print('error: no such volume', file=sys.stderr)
        return 2
    vol = picked[0]
    print(f'walking   : {_get(vol, "name")!r}')

    if args.ls:
        print()
    for path in args.ls:
        try:
            node = vol.get(path)
        except Exception as exc:  # noqa: BLE001
            print(f'{path}: cannot open: {exc.__class__.__name__}: {exc}')
            continue
        print(f'{path}:')
        if node.is_dir():
            for sub, child in walk(node, path):
                try:
                    size = child.size
                except Exception:  # noqa: BLE001
                    size = -1
                kind = 'd' if child.is_dir() else ('l' if child.is_symlink() else 'f')
                print(f'  {kind} {size:>14,}  {sub}')
        else:
            print(f'  f {node.size:>14,}  {path}')

    failures = 0
    for path in args.extract:
        try:
            node = vol.get(path)
        except Exception as exc:  # noqa: BLE001
            print(f'{path}: cannot open: {exc}', file=sys.stderr)
            failures += 1
            continue
        targets = [(path, node)] if node.is_file() else list(walk(node, path))
        for sub, child in targets:
            if not child.is_file():
                continue
            rel = sub.lstrip('/')
            dest = args.out / rel
            dest.parent.mkdir(parents=True, exist_ok=True)
            digest = hashlib.sha256()
            written = 0
            with _open_inode(child) as src, open(dest, 'wb') as out:
                while True:
                    chunk = src.read(CHUNK)
                    if not chunk:
                        break
                    digest.update(chunk)
                    out.write(chunk)
                    written += len(chunk)
            print(f'copied    : {sub} -> {dest} ({written:,} bytes)')
            if args.stdout_sha:
                print(f'            sha256 {digest.hexdigest()}')
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
