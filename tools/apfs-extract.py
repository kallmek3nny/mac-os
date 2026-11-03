#!/usr/bin/env python3
"""Copy files and bundles out of an APFS volume in a VMDK, read-only, with SHA-256.

Why this exists
---------------
Task t-f0aad1 (METAL-2) needs the Apple GPU stack binaries from the installed
system volume of Sonoma.vmdk. tools/apfs-gpu-stack.py finds them, and by
design it writes nothing. Its 2026-11-03 run (macOS 15.7.9, build 24G830) found:

  * IOAcceleratorFamily2, IOGPUFamily, AppleIntelICLGraphics and
    AppleIntelICLLPGraphicsFramebuffer have no executable on disk. Their code
    is prelinked into /System/Library/KernelCollections/SystemKernelExtensions.kc.
  * The AppleIntel*MTLDriver and *GLDriver bundles hold plists, resources and
    libigdmd.dylib, but not their CFBundleExecutable.

This tool copies the paths named on the command line so they can be filed
under reference/apple-kexts/ with a manifest. It does not choose what to copy.

What it does
------------
For each --path (a file or a directory on the walked volume) it copies every
regular file to OUT/<volume name>/<path> and keeps the in-image path. While
copying, it computes the SHA-256 and checks that the number of bytes read
equals the inode size. At the end it prints one line per file in
`sha256sum -c` format, relative to OUT:

    <sha256> *<volume name>/<path>

Symlinks are reported with their targets but not created. A name that Windows
cannot store safely is reported as an error and skipped.

Read-only, and nothing is overwritten
-------------------------------------
The descriptor and extents are opened only by dissect's VMDK reader, with
open("rb"). The tool writes only under OUT. OUT must not be inside the VMDK's
directory, so nothing is ever written next to the VM's files. An existing
destination file is never replaced. If its SHA-256 matches the source, it is
reported as identical; otherwise it is an error. Each file is first written to
<name>.part with exclusive create, then renamed only after the size check
passes. A failed copy removes its own .part file. A .part file left by an
interrupted run is reported as an error and left in place.

VMware may have the VM open, as tools/apfs-gpu-stack.py notes. If a read fails
partway through, rerun with the VM shut down before treating the failure as a
property of the image.

Usage: run with the dissect venv's python, not the project python. From Git
Bash, prefix the command with MSYS_NO_PATHCONV=1. Otherwise /System/... is
rewritten into a Windows path, and --path rejects it.
    C:/Users/Kentl/.venvs/dissect-ro/Scripts/python.exe tools/apfs-extract.py
        --vmdk C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk --lba 409640
        --out reference/apple-kexts/macos-15.7.9-24G830-system
        --path /System/Library/Extensions/IOGPUFamily.kext
        --path /System/Library/KernelCollections/SystemKernelExtensions.kc
    ... --volume NAME, --snapshot NAME   pick the volume and tree as in apfs-gpu-stack.py

Exit codes: 2 for a malformed invocation, an ambiguous volume or missing
dissect; 1 when the container cannot be read, the volume, snapshot or a --path
is not found, or any file failed to copy or verify; 0 only when every file was
copied or was already present and identical.
"""

import argparse
import hashlib
import importlib.util
import os
import sys
from pathlib import Path, PurePosixPath

HERE = Path(__file__).resolve().parent
CHUNK_SIZE = 8 * 1024 * 1024
MAX_DEPTH = 16

# Names Windows refuses or misreads: separators, reserved punctuation, control
# characters, a trailing dot or space, and device names. A device name is
# reserved even with an extension: CON.plist would open the console, not a
# file. chr(34) and chr(92) are the double quote and the backslash.
BAD_NAME_CHARS = set('<>:|?*/') | {chr(34), chr(92)} | {chr(code) for code in range(32)}
RESERVED_STEMS = {'CON', 'PRN', 'AUX', 'NUL'} | {f'{dev}{num}' for dev in ('COM', 'LPT') for num in range(1, 10)}


def _load_lister():
    """Load apfs-gpu-stack.py's dissect helpers by path, because its hyphenated name can't be imported."""
    spec = importlib.util.spec_from_file_location('apfs_gpu_stack', HERE / 'apfs-gpu-stack.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


lister = _load_lister()
_get = lister._get


class CopyError(Exception):
    """A file was read, but its bytes can't be trusted or stored."""


def _safe_name(name):
    if name in ('', '.', '..') or name.endswith(('.', ' ')):
        return False
    if set(name) & BAD_NAME_CHARS:
        return False
    return name.split('.', 1)[0].upper() not in RESERVED_STEMS


def _image_path(text):
    """argparse type for --path: an absolute in-image path below the volume root."""
    path = PurePosixPath(text)
    parts = path.parts[1:]
    if not path.is_absolute() or not parts:
        raise argparse.ArgumentTypeError(f'{text!r} is not an absolute path below the volume root')
    bad = [part for part in parts if not _safe_name(part)]
    if bad:
        raise argparse.ArgumentTypeError(f'{text!r}: component {bad[0]!r} cannot be stored safely on Windows')
    return str(path)


class Run:
    """Collects results; every problem is printed and counted."""

    def __init__(self, out_root, volume_name):
        self.volume_name = volume_name
        self.volume_root = out_root / volume_name
        self.counts = {'copied': 0, 'identical': 0, 'symlink': 0}
        self.hashes = []
        self.total_bytes = 0
        self.errors = 0

    def dest(self, image_path):
        return self.volume_root.joinpath(*PurePosixPath(image_path).parts[1:])

    def error(self, image_path, message):
        self.errors += 1
        print(f'  ERROR     {image_path}: {message}')

    def file_done(self, image_path, status, sha, size):
        self.counts[status] += 1
        self.total_bytes += size
        self.hashes.append((sha, f'{self.volume_name}{image_path}'))
        print(f'  {status:9} {size:>14,}  {image_path}')

    def symlink(self, image_path, target):
        self.counts['symlink'] += 1
        blank = ' ' * 14
        print(f'  symlink   {blank}  {image_path} -> {target} (not created)')


def _stream(node, sink=None):
    """Read node to its end and return (SHA-256 hex, byte count). If sink is given, also copy into it."""
    digest = hashlib.sha256()
    count = 0
    src = lister._open(node)  # reads a clone's extents under its private_id
    while True:
        chunk = src.read(CHUNK_SIZE)
        if not chunk:
            break
        digest.update(chunk)
        count += len(chunk)
        if sink is not None:
            sink.write(chunk)
    return digest.hexdigest(), count


def _hash_local(path):
    digest = hashlib.sha256()
    with open(path, 'rb') as fh:
        for chunk in iter(lambda: fh.read(CHUNK_SIZE), b''):
            digest.update(chunk)
    return digest.hexdigest()


def _check_size(node, count):
    expected = _get(node, 'size')
    if count != expected:
        raise CopyError(f'read {count:,} bytes but the inode size is {expected:,}')


def _write_new(node, dest):
    """Copy node to dest through an exclusively created dest.part and return (sha, size)."""
    part = dest.with_name(dest.name + '.part')
    out = open(part, 'xb')  # FileExistsError: an old .part, left alone
    try:
        with out:
            sha, count = _stream(node, out)
        _check_size(node, count)
        os.rename(part, dest)  # dest was checked absent; Windows also refuses to replace
    except BaseException:
        part.unlink(missing_ok=True)
        raise
    return sha, count


def copy_file(node, image_path, run):
    dest = run.dest(image_path)
    try:
        if dest.exists() or dest.is_symlink():
            sha, count = _stream(node)
            _check_size(node, count)
            if not dest.is_file() or _hash_local(dest) != sha:
                raise CopyError(f'{dest} already exists and is not identical to the image file; not overwritten')
            status = 'identical'
        else:
            dest.parent.mkdir(parents=True, exist_ok=True)
            sha, count = _write_new(node, dest)
            status = 'copied'
    except FileExistsError as exc:
        run.error(image_path, f'{exc.filename} already exists and was left in place. If an interrupted run left this .part file, remove it and rerun.')
        return
    except Exception as exc:  # noqa: BLE001 -- one bad file must not stop the others
        run.error(image_path, f'{exc.__class__.__name__}: {exc}')
        return
    run.file_done(image_path, status, sha, count)


def extract(node, image_path, run, depth=0):
    """Copy one file, or every file under one directory."""
    try:
        kind = lister._kind(node)
    except Exception as exc:  # noqa: BLE001
        run.error(image_path, f'{exc.__class__.__name__}: {exc}')
        return
    if kind == 'file':
        copy_file(node, image_path, run)
        return
    if kind == 'link':
        try:
            target = node.readlink()
        except Exception as exc:  # noqa: BLE001
            run.error(image_path, f'unreadable symlink: {exc.__class__.__name__}: {exc}')
            return
        run.symlink(image_path, target)
        return
    if depth >= MAX_DEPTH:
        run.error(image_path, f'more than {MAX_DEPTH} directories deep; not descended')
        return
    try:
        children = list(lister._children(node))
    except Exception as exc:  # noqa: BLE001
        run.error(image_path, f'{exc.__class__.__name__}: {exc}')
        return
    for name, child in children:
        child_path = f'{image_path}/{name}'
        if not _safe_name(name):
            run.error(child_path, 'name cannot be stored safely on Windows; skipped')
            continue
        extract(child, child_path, run, depth + 1)


def main(argv=None):
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(errors='backslashreplace')
    parser = argparse.ArgumentParser(
        description=__doc__.strip().splitlines()[0],
        epilog=f'Run with {lister.DISSECT_PYTHON}. The module docstring explains why.',
    )
    parser.add_argument('--vmdk', required=True, type=Path,
                        help='VMDK descriptor; its extents are opened read-only next to it')
    parser.add_argument('--lba', required=True, type=int,
                        help='first 512-byte sector of the APFS container')
    parser.add_argument('--out', required=True, type=Path,
                        help='directory to copy into; files land in OUT/<volume name>/<path>')
    parser.add_argument('--path', required=True, action='append', type=_image_path, metavar='PATH',
                        help='absolute file or directory path on the walked volume; repeatable')
    parser.add_argument('--volume',
                        help='volume name to walk (default: the one volume whose role is SYSTEM)')
    parser.add_argument('--snapshot',
                        help='walk this snapshot of the volume instead of its live tree')
    args = parser.parse_args(argv)
    if args.lba < 0:
        parser.error('--lba must not be negative')
    if not args.vmdk.is_file():
        parser.error(f'--vmdk {args.vmdk} is not a file')
    vm_dir = args.vmdk.resolve().parent
    out_root = args.out.resolve()
    if out_root == vm_dir or vm_dir in out_root.parents:
        parser.error(f'--out {out_root} is inside the VM directory {vm_dir}; this tool never writes there')

    try:
        from dissect.apfs import APFS
        from dissect.hypervisor.disk.vmdk import VMDK
        from dissect.util.stream import RelativeStream
    except ImportError as exc:
        print(f'error: dissect is not importable ({exc}); run this with {lister.DISSECT_PYTHON}', file=sys.stderr)
        return 2

    offset = args.lba * lister.SECTOR_SIZE
    print(f'image     : {args.vmdk}')
    print(f'container : LBA {args.lba}, byte offset {offset:,}')
    try:
        disk = VMDK(args.vmdk)
        container = APFS(RelativeStream(disk, offset))
        volumes = list(_get(container, 'volumes'))
    except Exception as exc:  # noqa: BLE001 -- any failure here means no readable container
        print(f'error: cannot read an APFS container at LBA {args.lba}: {exc.__class__.__name__}: {exc}',
              file=sys.stderr)
        return 1

    if args.volume:
        chosen = [vol for vol in volumes if lister._name(vol) == args.volume]
        wanted = f'named {args.volume!r}'
    else:
        chosen = [vol for vol in volumes if lister._role_value(vol) == lister.APFS_VOL_ROLE_SYSTEM]
        wanted = 'with role SYSTEM'
    if not chosen:
        print(f'error: no volume {wanted}', file=sys.stderr)
        return 1
    if len(chosen) > 1:
        print(f'error: {len(chosen)} volumes {wanted}; choose one with --volume', file=sys.stderr)
        return 2
    fs = chosen[0]
    volume_name = lister._name(fs)
    if not volume_name or not _safe_name(volume_name):
        print(f'error: volume name {volume_name!r} cannot be used as a directory name', file=sys.stderr)
        return 1
    tree = 'live tree'
    if args.snapshot:
        try:
            snaps = [snap for snap in _get(fs, 'snapshots') if str(_get(snap, 'name')) == args.snapshot]
            fs = snaps[0].open() if snaps else None
        except Exception as exc:  # noqa: BLE001
            print(f'error: cannot open snapshot {args.snapshot!r}: {exc.__class__.__name__}: {exc}',
                  file=sys.stderr)
            return 1
        if fs is None:
            print(f'error: volume {volume_name!r} has no snapshot {args.snapshot!r}', file=sys.stderr)
            return 1
        tree = f'snapshot {args.snapshot!r}'

    run = Run(out_root, volume_name)
    print(f'volume    : {volume_name!r}, {tree}')
    print(f'out       : {run.volume_root}')
    print()
    for path in args.path:
        try:
            node = fs.get(path)
        except FileNotFoundError:
            run.error(path, 'not found on the walked volume')
            continue
        except Exception as exc:  # noqa: BLE001
            run.error(path, f'{exc.__class__.__name__}: {exc}')
            continue
        extract(node, path, run)

    print()
    print('== SHA-256, relative to OUT (sha256sum -c accepts these lines)')
    for sha, rel in run.hashes:
        print(f'{sha} *{rel}')
    print()
    summary = ', '.join(f'{status} {count}' for status, count in run.counts.items())
    print(f'files     : {summary}; {run.total_bytes:,} bytes in copied and identical files')
    print(f'errors    : {run.errors}')
    return 1 if run.errors else 0


if __name__ == '__main__':
    sys.exit(main())
