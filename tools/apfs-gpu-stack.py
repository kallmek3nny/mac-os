#!/usr/bin/env python3
"""List the Apple GPU-stack bundles on an installed macOS system volume, read-only.

Why this exists
---------------
Task t-f0aad1 (METAL-2) needs the real Apple GPU stack binaries. The BaseSystem
image already mined (reference/apple-kexts/sonoma-basesystem/MANIFEST.md) is a
Sequoia 15.4.1 recovery image. It prelinks IOAcceleratorFamily2 and
AppleIntelICLLPGraphicsFramebuffer into BaseSystemKernelExtensions.kc, and its
IOAcceleratorFamily2.kext holds plists and signatures but no executable.
IOGPUFamily, the ICL accelerator kext and the MTL/GL driver bundles appear in
it only as names, never as files. They belong to the installed system volume
(role SYSTEM) inside Sonoma.vmdk.

No existing tool reaches that volume's files. 7-Zip 24.09 lists Sonoma.vmdk
only down to the GPT layer (`1.apfs`), and `-tapfs.gpt.vmdk` reports "Not
implemented". tools/apfs-volumes.py names the volumes by walking the object map
but does not walk a file-system tree. This tool walks the tree with
dissect.apfs and dissect.hypervisor, installed in a separate venv outside the
repo.

What it prints
--------------
1. The container's volumes: name, role and snapshot names.
2. SystemVersion.plist of the walked volume, so nothing gets filed under the
   wrong OS version. The `sonoma` VM directory already held a Sequoia image.
3. Every entry in /System/Library/KernelCollections with its size. For each
   MH_FILESET collection it also prints the LC_FILESET_ENTRY ids that match the
   targets, because a prelinked kext has no executable of its own on disk.
4. Every target bundle in /System/Library/Extensions with its identifier,
   version and CFBundleExecutable. It says whether that executable exists, with
   its size and Mach-O magic. A bundle holding only plists is not a driver.

Read-only
---------
dissect's VMDK reader opens the descriptor and every extent with open("rb").
This tool opens nothing else and, without --extract, writes nothing. VMware
may have the VM open (Sonoma.vmdk.lck). The guest mounts the sealed system
volume read-only, but the container's checkpoints and the other volumes keep
changing. If a read fails partway through, rerun with the VM shut down before
treating the failure as a property of the image.

--extract copies one file off the walked volume to a new host file, --out. It
writes FILE.part first and renames it to FILE only once every byte has
arrived; it refuses to start when either path already exists. Before copying
it names the file's image format from its first and last bytes (AEA1, raw
APFS NXSB, GPT, UDIF koly trailer). The OS cryptex os.dmg in Preboot should
hold the dyld shared cache, and the dissect venv has no DMG reader, so the
format decides what can open the copy.

Usage (run with the dissect venv's python, not the project python):
    C:/Users/Kentl/.venvs/dissect-ro/Scripts/python.exe tools/apfs-gpu-stack.py --vmdk C:/Users/Kentl/macos-vm/sonoma/Sonoma.vmdk --lba 409640
    ... --snapshot NAME            walk a snapshot instead of the live tree
    ... --volume Preboot --ls /    list any directory on any volume
    ... --volume Preboot --extract /VGUUID/cryptex1/current/os.dmg --out FILE
                                   copy one file off the volume to a new host file

Exit codes: 2 for a malformed invocation, an ambiguous volume, an --out path
that already exists or missing dissect; 1 when the container cannot be read,
the volume or snapshot is not found, an item on the walked volume hit a read
error or --extract did not complete; 0 only when the full listing (and any
extraction) was produced.
"""

import argparse
import hashlib
import inspect
import plistlib
import re
import struct
import sys
from pathlib import Path

SECTOR_SIZE = 512
EXTRACT_CHUNK_SIZE = 8 * 1024 * 1024
IMAGE_HEAD_SIZE = 1024
AEA_MAGIC = b"AEA1"
APFS_NXSB_OFF = 32  # nx_magic follows the 32-byte obj_phys_t header
GPT_HEADER_OFF = 512  # LBA 1 with 512-byte sectors
UDIF_TRAILER_SIZE = 512  # a UDIF image ends with its 512-byte koly block
DISSECT_PYTHON = "C:/Users/Kentl/.venvs/dissect-ro/Scripts/python.exe"

SYSTEM_VERSION = "/System/Library/CoreServices/SystemVersion.plist"
KERNEL_COLLECTIONS = "/System/Library/KernelCollections"
EXTENSIONS = "/System/Library/Extensions"

APFS_VOL_ROLE_SYSTEM = 0x0001

# The targets named by t-f0aad1. The ICL accelerator kext's exact bundle name
# is not assumed: every AppleIntelICL* kext or bundle is reported.
TARGET_BUNDLE_RE = re.compile(
    r"^(?:IOAcceleratorFamily2|IOGPUFamily|AppleIntelICL[^/]*"
    r"|AppleIntel[^/]*(?:MTL|GL)Driver)[.](?:kext|bundle)$",
    re.IGNORECASE,
)
# The same kexts as bundle ids, the way LC_FILESET_ENTRY names them.
TARGET_ID_RE = re.compile(r"[.](?:IOAcceleratorFamily2|IOGPUFamily|AppleIntelICL[A-Za-z0-9_]*)$")
# Reported as absent by name when /System/Library/Extensions lacks them.
EXPECTED_BUNDLES = (
    "IOAcceleratorFamily2.kext",
    "IOGPUFamily.kext",
    "AppleIntelICLLPGraphicsFramebuffer.kext",
)

MH_MAGIC_64 = 0xFEEDFACF
MH_FILESET = 0xC
LC_FILESET_ENTRY = 0x80000035  # LC_REQ_DYLD | 0x35
MACH_HEADER_64_SIZE = 32
FILESET_ENTRY_ID_OFF = 24  # cmd, cmdsize, vmaddr, fileoff, then entry_id.offset
FILESET_ENTRY_MIN_SIZE = 32
MAX_SIZEOFCMDS = 16 * 1024 * 1024
MAX_BUNDLE_DEPTH = 8
MAX_SNAPSHOT_NAMES = 4

MACHO_MAGICS = {
    bytes.fromhex("cffaedfe"): "Mach-O 64-bit",
    bytes.fromhex("cefaedfe"): "Mach-O 32-bit",
    bytes.fromhex("cafebabe"): "Mach-O universal",
    bytes.fromhex("cafebabf"): "Mach-O universal, 64-bit offsets",
}


def _get(obj, attr):
    """Read a dissect attribute that is a property in some classes and a method in others."""
    value = getattr(obj, attr)
    return value() if inspect.ismethod(value) else value


def _name(fs):
    try:
        return str(_get(fs, "name"))
    except Exception:  # noqa: BLE001 -- a volume we cannot name is still listed
        return None


def _role_value(fs):
    try:
        return int(_get(fs, "role"))
    except Exception:  # noqa: BLE001
        return None


def _role_name(fs):
    try:
        role = _get(fs, "role")
    except Exception as exc:  # noqa: BLE001
        return f"?({exc.__class__.__name__})"
    name = getattr(role, "name", None)
    if name:
        return str(name).removeprefix("APFS_VOL_ROLE_")
    value = _role_value(fs)
    return f"0x{value:04X}" if value is not None else str(role)


def _kind(node):
    if _get(node, "is_dir"):
        return "dir"
    if _get(node, "is_symlink"):
        return "link"
    return "file"


def _size(node, kind):
    return _get(node, "size") if kind == "file" else 0


def _open(node):
    """Open an inode's data stream read-only, looking a clone's extents up under its private_id.

    dissect's INode.open() keys the file-extent lookup on the inode number, but APFS keys file
    extents on the inode's private_id, which differs from the inode number for a cloned file.
    """
    from dissect.apfs.stream import FileStream  # lazy: dissect is only importable in its venv

    stream = node.open()
    private_id = _get(node, "private_id")
    if isinstance(stream, FileStream) and stream.oid != private_id:
        return FileStream(node.volume, private_id, stream.size)
    return stream


def _read(node, length=-1):
    return _open(node).read(length)


def _children(node):
    """Yield (name, inode) for a directory, sorted by name."""
    for name, entry in sorted(node.listdir().items()):
        if name in (".", ".."):
            continue
        yield name, _get(entry, "inode")


def _walk(node, prefix="", depth=0):
    """Yield (relative path, kind, size) for everything under a directory."""
    for name, child in _children(node):
        rel = f"{prefix}/{name}" if prefix else name
        kind = _kind(child)
        if kind == "dir" and depth < MAX_BUNDLE_DEPTH:
            yield from _walk(child, rel, depth + 1)
        else:
            yield rel, kind, _size(child, kind)


def _magic(node):
    head = _read(node, 4)
    return MACHO_MAGICS.get(head, f"not Mach-O (first bytes {head.hex() or 'none'})")


class ReadErrors:
    """Counts read failures on the walked volume; each one is printed."""

    def __init__(self):
        self.count = 0

    def report(self, what, exc):
        self.count += 1
        print(f"  READ ERROR {what}: {exc.__class__.__name__}: {exc}")


def _fileset_ids(node):
    """Return (ids or None, note) from a kernel collection's load commands."""
    fh = node.open()
    head = fh.read(MACH_HEADER_64_SIZE)
    if len(head) < MACH_HEADER_64_SIZE:
        return None, f"short Mach-O header ({len(head)} bytes)"
    magic, _cpu, _sub, filetype, ncmds, sizeofcmds = struct.unpack_from("<6I", head)
    if magic != MH_MAGIC_64:
        return None, f"not a 64-bit Mach-O (magic 0x{magic:08X})"
    if filetype != MH_FILESET:
        return None, f"Mach-O filetype 0x{filetype:X}, not MH_FILESET"
    if sizeofcmds > MAX_SIZEOFCMDS:
        return None, f"sizeofcmds {sizeofcmds:,} is implausible"
    cmds = fh.read(sizeofcmds)
    if len(cmds) < sizeofcmds:
        return None, f"short read of load commands ({len(cmds)} of {sizeofcmds})"
    ids = []
    off = 0
    for index in range(ncmds):
        if off + 8 > len(cmds):
            return None, f"load command {index} starts past sizeofcmds"
        cmd, cmdsize = struct.unpack_from("<2I", cmds, off)
        if cmdsize < 8 or off + cmdsize > len(cmds):
            return None, f"load command {index} has bad cmdsize {cmdsize}"
        if cmd == LC_FILESET_ENTRY and cmdsize >= FILESET_ENTRY_MIN_SIZE:
            (name_off,) = struct.unpack_from("<I", cmds, off + FILESET_ENTRY_ID_OFF)
            raw = cmds[off + name_off:off + cmdsize]
            ids.append(raw.split(bytes(1), 1)[0].decode("utf-8", "replace"))
        off += cmdsize
    return ids, f"MH_FILESET, {ncmds} load commands, {len(ids)} fileset entries"


def print_volumes(volumes):
    print()
    print("== volumes")
    for index, vol in enumerate(volumes):
        try:
            snaps = [str(_get(snap, "name")) for snap in _get(vol, "snapshots")]
        except Exception as exc:  # noqa: BLE001 -- not the walked volume; shown, not counted
            snap_text = f"snapshots unreadable ({exc.__class__.__name__}: {exc})"
        else:
            shown = ", ".join(snaps[:MAX_SNAPSHOT_NAMES])
            more = f", +{len(snaps) - MAX_SNAPSHOT_NAMES} more" if len(snaps) > MAX_SNAPSHOT_NAMES else ""
            snap_text = f"{len(snaps)} snapshot(s)" + (f": {shown}{more}" if snaps else "")
        print(f"  [{index}] {_name(vol)!r:26} {_role_name(vol):10} {snap_text}")


def print_system_version(fs, errors):
    print()
    print(f"== {SYSTEM_VERSION}")
    try:
        plist = plistlib.loads(_read(fs.get(SYSTEM_VERSION)))
    except FileNotFoundError:
        print("  not present on this volume")
        return
    except Exception as exc:  # noqa: BLE001
        errors.report(SYSTEM_VERSION, exc)
        return
    for key in ("ProductName", "ProductVersion", "ProductBuildVersion"):
        print(f"  {key:20} {plist.get(key, '(absent)')}")


def print_kernel_collections(fs, errors):
    print()
    print(f"== {KERNEL_COLLECTIONS}")
    try:
        entries = list(_children(fs.get(KERNEL_COLLECTIONS)))
    except FileNotFoundError:
        print("  not present on this volume")
        return
    except Exception as exc:  # noqa: BLE001
        errors.report(KERNEL_COLLECTIONS, exc)
        return
    pad = " " * 24
    for name, node in entries:
        path = f"{KERNEL_COLLECTIONS}/{name}"
        try:
            kind = _kind(node)
            print(f"  {_size(node, kind):>14,}  {kind:4}  {name}")
            if kind != "file" or not name.endswith(".kc"):
                continue
            ids, note = _fileset_ids(node)
        except Exception as exc:  # noqa: BLE001
            errors.report(path, exc)
            continue
        print(f"{pad}{note}")
        if ids is None:
            continue
        hits = [entry_id for entry_id in ids if TARGET_ID_RE.search(entry_id)]
        for hit in hits:
            print(f"{pad}  prelinked: {hit}")
        if not hits:
            print(f"{pad}  prelinked: none of the targets")


def print_bundle(fs, path, errors, all_files):
    print(f"  -- {path.rsplit('/', 1)[-1]}")
    try:
        files = list(_walk(fs.get(path)))
    except Exception as exc:  # noqa: BLE001
        errors.report(path, exc)
        return
    file_sizes = [size for _rel, kind, size in files if kind == "file"]
    print(f"     {len(file_sizes)} file(s), {sum(file_sizes):,} bytes")
    info_path = f"{path}/Contents/Info.plist"
    try:
        info = plistlib.loads(_read(fs.get(info_path)))
    except FileNotFoundError:
        print("     Contents/Info.plist: absent")
        info = None
    except Exception as exc:  # noqa: BLE001
        errors.report(info_path, exc)
        info = None
    if info is not None:
        version = info.get("CFBundleShortVersionString") or info.get("CFBundleVersion")
        print(f"     id {info.get('CFBundleIdentifier')}  version {version}")
        exe = info.get("CFBundleExecutable")
        if not exe:
            print("     CFBundleExecutable: not declared")
        else:
            exe_path = f"{path}/Contents/MacOS/{exe}"
            try:
                node = fs.get(exe_path)
                print(f"     executable Contents/MacOS/{exe}: {_get(node, 'size'):,} bytes, {_magic(node)}")
            except FileNotFoundError:
                print(f"     executable Contents/MacOS/{exe}: ABSENT on disk")
            except Exception as exc:  # noqa: BLE001
                errors.report(exe_path, exc)
    for rel, kind, size in files:
        if all_files or rel.startswith("Contents/MacOS/"):
            print(f"     {size:>14,}  {kind:4}  {rel}")


def print_target_bundles(fs, errors, all_files):
    print()
    print(f"== target bundles in {EXTENSIONS}")
    try:
        names = sorted(fs.get(EXTENSIONS).listdir())
    except FileNotFoundError:
        print("  not present on this volume")
        return
    except Exception as exc:  # noqa: BLE001
        errors.report(EXTENSIONS, exc)
        return
    targets = [name for name in names if TARGET_BUNDLE_RE.match(name)]
    print(f"  {len(names)} entries, {len(targets)} match the targets")
    for name in targets:
        print_bundle(fs, f"{EXTENSIONS}/{name}", errors, all_files)
    for driver in ("MTLDriver", "GLDriver"):
        suffix = f"{driver}.bundle".lower()
        count = sum(1 for name in targets if name.lower().endswith(suffix))
        print(f"  AppleIntel*{driver}.bundle: {count}")
    present = {name.lower() for name in names}
    absent = [name for name in EXPECTED_BUNDLES if name.lower() not in present]
    print(f"  absent by name: {', '.join(absent) if absent else 'none'}")


def print_listing(fs, path, errors):
    print()
    print(f"== ls {path}")
    try:
        entries = list(_children(fs.get(path)))
    except FileNotFoundError:
        print("  not present on this volume")
        return
    except Exception as exc:  # noqa: BLE001
        errors.report(path, exc)
        return
    for name, node in entries:
        try:
            kind = _kind(node)
            size = _size(node, kind)
        except Exception as exc:  # noqa: BLE001
            errors.report(f"{path.rstrip('/')}/{name}", exc)
            continue
        print(f"  {size:>14,}  {kind:4}  {name}")


def _part_path(out):
    return out.with_name(out.name + ".part")


def _image_format(head, tail):
    """Name a disk image's format from its first KiB and its last 512 bytes."""
    found = []
    if head[:4] == AEA_MAGIC:
        found.append("Apple Encrypted Archive (AEA1 at byte 0)")
    if head[APFS_NXSB_OFF:APFS_NXSB_OFF + 4] == b"NXSB":
        found.append("raw APFS container (NXSB at byte 32)")
    if head[GPT_HEADER_OFF:GPT_HEADER_OFF + 8] == b"EFI PART":
        found.append("GPT (EFI PART at byte 512)")
    if len(tail) == UDIF_TRAILER_SIZE and tail[:4] == b"koly":
        found.append("UDIF (koly trailer in the last 512 bytes)")
    if not found:
        return f"unrecognised (first bytes {head[:8].hex() or 'none'})"
    return "; ".join(found)


def _remove_partial(part):
    try:
        part.unlink(missing_ok=True)
    except OSError as exc:
        print(f"  error: cannot remove the partial copy {part}: {exc}")
    else:
        print(f"  removed the partial copy {part}")


def extract_file(fs, path, out, errors):
    """Copy one file off the walked volume to the new host file out; True only when complete."""
    print()
    print(f"== extract {path}")
    try:
        node = fs.get(path)
        kind = _kind(node)
        if kind != "file":
            print(f"  error: {path} is a {kind}, not a file")
            return False
        size = _get(node, "size")
        stream = _open(node)
        head = stream.read(IMAGE_HEAD_SIZE)
        stream.seek(max(size - UDIF_TRAILER_SIZE, 0))
        tail = stream.read(UDIF_TRAILER_SIZE)
        stream.seek(0)
    except FileNotFoundError:
        print("  error: not present on this volume")
        return False
    except Exception as exc:  # noqa: BLE001
        errors.report(path, exc)
        return False
    print(f"  size    {size:,} bytes")
    print(f"  format  {_image_format(head, tail)}")

    part = _part_path(out)
    try:
        dst = open(part, "xb")
    except OSError as exc:
        print(f"  error: cannot create {part}: {exc}")
        return False
    digest = hashlib.sha256()
    copied = 0
    write_error = None
    try:
        with dst:
            while copied < size:
                try:
                    chunk = stream.read(min(EXTRACT_CHUNK_SIZE, size - copied))
                except Exception as exc:  # noqa: BLE001
                    errors.report(f"{path} at byte {copied:,}", exc)
                    break
                if not chunk:
                    break
                dst.write(chunk)
                digest.update(chunk)
                copied += len(chunk)
    except OSError as exc:
        write_error = exc
    if write_error is not None or copied != size:
        if write_error is not None:
            print(f"  error: writing {part} failed after {copied:,} bytes: {write_error}")
        else:
            print(f"  error: copied {copied:,} of {size:,} bytes")
        _remove_partial(part)
        return False
    try:
        part.rename(out)
    except OSError as exc:
        print(f"  error: cannot rename {part} to {out}: {exc}; the complete copy stays there")
        return False
    print(f"  wrote   {out}")
    print(f"  sha256  {digest.hexdigest()}")
    return True


def main(argv=None):
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(errors="backslashreplace")
    parser = argparse.ArgumentParser(
        description=__doc__.strip().splitlines()[0],
        epilog=f"Run with {DISSECT_PYTHON}; the module docstring says why.",
    )
    parser.add_argument("--vmdk", required=True, type=Path,
                        help="VMDK descriptor; its extents are opened read-only next to it")
    parser.add_argument("--lba", required=True, type=int,
                        help="first 512-byte sector of the APFS container")
    parser.add_argument("--volume",
                        help="volume name to walk (default: the one volume whose role is SYSTEM)")
    parser.add_argument("--snapshot",
                        help="walk this snapshot of the volume instead of its live tree")
    parser.add_argument("--ls", action="append", default=[], metavar="PATH",
                        help="also list this directory on the walked volume; repeatable")
    parser.add_argument("--all-files", action="store_true",
                        help="print every file in each target bundle, not only Contents/MacOS")
    parser.add_argument("--extract", metavar="PATH",
                        help="copy this file off the walked volume to --out, naming its image format first")
    parser.add_argument("--out", type=Path, metavar="FILE",
                        help="new host file for --extract; neither FILE nor FILE.part may exist")
    args = parser.parse_args(argv)
    if args.lba < 0:
        parser.error("--lba must not be negative")
    if not args.vmdk.is_file():
        parser.error(f"--vmdk {args.vmdk} is not a file")
    if (args.extract is None) != (args.out is None):
        parser.error("--extract and --out must be given together")
    if args.out is not None:
        if not args.out.parent.is_dir():
            parser.error(f"--out directory {args.out.parent} does not exist")
        for existing in (args.out, _part_path(args.out)):
            if existing.exists():
                parser.error(f"{existing} already exists; --extract never overwrites")

    try:
        from dissect.apfs import APFS
        from dissect.hypervisor.disk.vmdk import VMDK
        from dissect.util.stream import RelativeStream
    except ImportError as exc:
        print(f"error: dissect is not importable ({exc}); run this with {DISSECT_PYTHON}", file=sys.stderr)
        return 2

    offset = args.lba * SECTOR_SIZE
    print(f"image     : {args.vmdk}")
    print(f"container : LBA {args.lba}, byte offset {offset:,}")
    try:
        disk = VMDK(args.vmdk)
        container = APFS(RelativeStream(disk, offset))
        volumes = list(_get(container, "volumes"))
    except Exception as exc:  # noqa: BLE001 -- any failure here means no readable container
        print(f"error: cannot read an APFS container at LBA {args.lba}: {exc.__class__.__name__}: {exc}",
              file=sys.stderr)
        return 1
    print(f"volumes   : {len(volumes)}")
    print_volumes(volumes)

    if args.volume:
        chosen = [vol for vol in volumes if _name(vol) == args.volume]
        wanted = f"named {args.volume!r}"
    else:
        chosen = [vol for vol in volumes if _role_value(vol) == APFS_VOL_ROLE_SYSTEM]
        wanted = "with role SYSTEM"
    if not chosen:
        print(f"error: no volume {wanted}", file=sys.stderr)
        return 1
    if len(chosen) > 1:
        print(f"error: {len(chosen)} volumes {wanted}; choose one with --volume", file=sys.stderr)
        return 2
    fs = chosen[0]
    tree = "live tree"
    if args.snapshot:
        try:
            snaps = [snap for snap in _get(fs, "snapshots") if str(_get(snap, "name")) == args.snapshot]
            fs = snaps[0].open() if snaps else None
        except Exception as exc:  # noqa: BLE001
            print(f"error: cannot open snapshot {args.snapshot!r}: {exc.__class__.__name__}: {exc}",
                  file=sys.stderr)
            return 1
        if fs is None:
            print(f"error: volume {_name(chosen[0])!r} has no snapshot {args.snapshot!r}", file=sys.stderr)
            return 1
        tree = f"snapshot {args.snapshot!r}"

    print()
    print(f"walking   : {_name(chosen[0])!r}, {tree}")
    errors = ReadErrors()
    print_system_version(fs, errors)
    print_kernel_collections(fs, errors)
    print_target_bundles(fs, errors, args.all_files)
    for path in args.ls:
        print_listing(fs, path, errors)
    extracted = True
    if args.extract is not None:
        extracted = extract_file(fs, args.extract, args.out, errors)

    print()
    print(f"read errors on the walked volume: {errors.count}")
    if not extracted:
        print("extraction: did not complete")
    return 1 if errors.count or not extracted else 0


if __name__ == "__main__":
    sys.exit(main())
