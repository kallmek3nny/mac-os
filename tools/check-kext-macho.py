#!/usr/bin/env python3
"""
check-kext-macho.py -- is this BUILT kext executable something a loader can
start? Answered by reading the Mach-O, on any host, before anybody reboots.

Why this exists
---------------
Every gate in this project stops at source. ``check-kext-bundle.py`` proves the
plist, the Makefile and the C++ agree about names; the syntax gate proves the
sources parse; the guest build proves they compile and link. None of them opens
the linked executable, and the first two boots of the Intel bring-up kext on the
real laptop (intel-handoff66.md) were spent discovering what a symbol table
would have said in a second:

    OpenCore 1.0.7: injection "Invalid Parameter", before any relocation line

``llvm-nm`` over ``artifacts/gt-build/native-20261115T232051Z.tar.gz`` prints no
``_kmod_info``, no ``__start`` and no ``__stop``. The bundle had no module
record. OpenCore looks that symbol up before it links anything and answers
EFI_INVALID_PARAMETER; XNU's own loader refuses the same file. The link had
exited 0, because ``-lkmod`` is an archive and an archive that resolves nothing
contributes nothing.

A reboot of the laptop costs minutes of the operator's time and a manual boot
picker. This check costs nothing and runs on the Windows host against the
archive the guest build produced.

What it checks
--------------
Hard failures (the kext cannot load, on any loader):

* the file is a thin 64-bit x86_64 Mach-O of type MH_KEXT_BUNDLE;
* ``_kmod_info`` is an EXTERNAL, DEFINED symbol;
* ``__start`` and ``__stop`` are defined (libkmod.a actually contributed);
* the kmod_info record's name equals ``CFBundleIdentifier`` and its version
  equals ``CFBundleVersion`` -- read out of the executable's own ``__DATA``
  bytes at the symbol's address, not out of the source that was meant to
  produce them;
* ``CFBundleExecutable`` names the file that was checked;
* no ``LC_DYLD_CHAINED_FIXUPS`` / ``LC_DYLD_INFO`` (a userspace-style link;
  kernel loaders read the classic relocation tables of an x86_64 kext);
* every personality's ``IOClass`` has a metaclass in the executable
  (``__ZN<len><name>10gMetaClassE``), so a personality cannot name a class the
  binary does not contain.

``--opencore`` adds the injection constraint measured on the laptop:

* ``OSBundleLibraries`` may name only bundles that live in the BOOT kernel
  collection. The refusal list is explicit and short (IOGraphicsFamily is the
  measured one) rather than an allow-list of everything Apple ships, because a
  wrong allow-list refuses a correct kext and a gate that cries wolf is deleted.

What it does NOT prove
----------------------
That the undefined symbols resolve against the target kernel (that is
``kextlibs`` / the KDK check), that the kext matches hardware, or that
``start()`` does anything. A PASS here means "a loader will get as far as
linking it", which is exactly the step that failed twice.

Usage
-----
    python tools/check-kext-macho.py PATH/TO/Some.kext [--opencore]
    python tools/check-kext-macho.py PATH/TO/executable --info Info.plist

Exit status 0 on PASS, 1 on FAIL, 2 on a usage or read error.
"""

import os
import plistlib
import struct
import sys

MH_MAGIC_64 = 0xFEEDFACF
FAT_MAGIC = 0xCAFEBABE
FAT_CIGAM = 0xBEBAFECA
CPU_TYPE_X86_64 = 0x01000007
MH_KEXT_BUNDLE = 0xB

LC_REQ_DYLD = 0x80000000
LC_SEGMENT_64 = 0x19
LC_SYMTAB = 0x2
LC_DYSYMTAB = 0xB
LC_DYLD_INFO = 0x22
LC_DYLD_INFO_ONLY = 0x22 | LC_REQ_DYLD
LC_DYLD_CHAINED_FIXUPS = 0x34 | LC_REQ_DYLD
LC_DYLD_EXPORTS_TRIE = 0x33 | LC_REQ_DYLD

N_STAB = 0xE0
N_TYPE = 0x0E
N_EXT = 0x01
N_UNDF = 0x0
N_SECT = 0xE

# kmod_info_t, 64-bit layout (mach/kmod.h). Everything before `name` is
# next(8) + info_version(4) + id(4). The header declares the structure under
# `#pragma pack(push, 4)`, so reference_count(4) is followed DIRECTLY by the
# 8-byte reference_list pointer: 196 bytes, not the 200 natural alignment
# would give. tests/test_check_kext_macho.py pins both numbers.
KMOD_NAME_OFFSET = 16
KMOD_MAX_NAME = 64
KMOD_VERSION_OFFSET = KMOD_NAME_OFFSET + KMOD_MAX_NAME
KMOD_INFO_SIZE = 8 + 4 + 4 + 64 + 64 + 4 + 8 + 8 + 8 + 8 + 8 + 8

# Bundles a kext may depend on that are NOT in the boot kernel collection of
# the macOS this project boots, so OpenCore cannot link an injected kext
# against them. Measured entries only; each carries its evidence.
NOT_IN_BOOT_KC = {
    # intel-handoff66.md: "OpenCore rejected it because IOGraphicsFamily is
    # absent from the boot collection", macOS build 25G342.
    "com.apple.iokit.IOGraphicsFamily": "intel-handoff66.md, build 25G342",
}


class MachOError(Exception):
    """The file is not a Mach-O this checker can read."""


class Image(object):
    """The parts of a 64-bit Mach-O this checker needs."""

    def __init__(self, data):
        self.data = data
        self.cputype = 0
        self.filetype = 0
        self.commands = []          # (cmd, offset, size)
        self.segments = []          # (name, vmaddr, vmsize, fileoff, filesize)
        self.symbols = []           # (name, n_type, n_sect, n_value)
        self._parse()

    def _parse(self):
        data = self.data
        if len(data) < 32:
            raise MachOError("file is %d bytes; a Mach-O header is 32" % len(data))
        magic = struct.unpack_from("<I", data, 0)[0]
        if magic in (FAT_MAGIC, FAT_CIGAM):
            raise MachOError(
                "fat (universal) file; kernel loaders want a thin x86_64 slice")
        if magic != MH_MAGIC_64:
            raise MachOError("magic 0x%08X is not MH_MAGIC_64" % magic)
        (_, self.cputype, _, self.filetype, ncmds, sizeofcmds, _, _) = \
            struct.unpack_from("<IiiIIIII", data, 0)
        self.cputype &= 0xFFFFFFFF
        offset = 32
        end = 32 + sizeofcmds
        if end > len(data):
            raise MachOError("load commands run past the end of the file")
        symtab = None
        for _ in range(ncmds):
            if offset + 8 > end:
                raise MachOError("load command table is truncated")
            cmd, cmdsize = struct.unpack_from("<II", data, offset)
            if cmdsize < 8 or offset + cmdsize > end:
                raise MachOError("load command 0x%X has bad size %d" % (cmd, cmdsize))
            self.commands.append((cmd, offset, cmdsize))
            if cmd == LC_SEGMENT_64:
                name = data[offset + 8:offset + 24].split(b"\0", 1)[0].decode(
                    "ascii", "replace")
                vmaddr, vmsize, fileoff, filesize = struct.unpack_from(
                    "<QQQQ", data, offset + 24)
                self.segments.append((name, vmaddr, vmsize, fileoff, filesize))
            elif cmd == LC_SYMTAB:
                symtab = struct.unpack_from("<IIII", data, offset + 8)
            offset += cmdsize
        if symtab is not None:
            self._parse_symbols(*symtab)

    def _parse_symbols(self, symoff, nsyms, stroff, strsize):
        data = self.data
        if symoff + nsyms * 16 > len(data) or stroff + strsize > len(data):
            raise MachOError("symbol or string table runs past the end of the file")
        strings = data[stroff:stroff + strsize]
        for index in range(nsyms):
            n_strx, n_type, n_sect, _, n_value = struct.unpack_from(
                "<IBBHQ", data, symoff + index * 16)
            if n_type & N_STAB:
                continue
            if n_strx >= len(strings):
                raise MachOError("symbol %d names a string outside the table" % index)
            stop = strings.find(b"\0", n_strx)
            if stop < 0:
                stop = len(strings)
            name = strings[n_strx:stop].decode("ascii", "replace")
            self.symbols.append((name, n_type, n_sect, n_value))

    def has_command(self, *commands):
        return any(cmd in commands for cmd, _, _ in self.commands)

    def defined(self, name):
        """The (n_type, n_value) of a DEFINED symbol called ``name``, or None."""
        for sym_name, n_type, _, n_value in self.symbols:
            if sym_name == name and (n_type & N_TYPE) == N_SECT:
                return n_type, n_value
        return None

    def undefined(self):
        return sorted(name for name, n_type, _, _ in self.symbols
                      if (n_type & N_TYPE) == N_UNDF and (n_type & N_EXT))

    def read_vm(self, vmaddr, size):
        """``size`` file bytes at virtual address ``vmaddr``, or None."""
        for _, seg_vm, _, fileoff, filesize in self.segments:
            if seg_vm <= vmaddr and vmaddr + size <= seg_vm + filesize:
                start = fileoff + (vmaddr - seg_vm)
                return self.data[start:start + size]
        return None


def _c_string(raw):
    return raw.split(b"\0", 1)[0].decode("ascii", "replace")


def metaclass_symbol(class_name):
    """The Itanium-mangled name of ``ClassName::gMetaClass``."""
    return "__ZN%d%s10gMetaClassE" % (len(class_name), class_name)


def check_image(data, info, executable_name=None, opencore=False):
    """Every reason ``data`` is not a loadable kext for ``info``, as strings.

    ``info`` is the parsed Info.plist dictionary. An empty list is a PASS.
    Raises ``MachOError`` when the bytes are not a readable 64-bit Mach-O.
    """
    image = Image(data)
    problems = []

    if image.cputype != CPU_TYPE_X86_64:
        problems.append("cputype 0x%08X is not x86_64" % image.cputype)
    if image.filetype != MH_KEXT_BUNDLE:
        problems.append(
            "filetype 0x%X is not MH_KEXT_BUNDLE (0xB); was -Xlinker -kext "
            "dropped from the link line?" % image.filetype)
    if image.has_command(LC_DYLD_CHAINED_FIXUPS):
        problems.append("LC_DYLD_CHAINED_FIXUPS present: a userspace-style link")
    if image.has_command(LC_DYLD_INFO, LC_DYLD_INFO_ONLY):
        problems.append("LC_DYLD_INFO present: a userspace-style link")

    kmod = image.defined("_kmod_info")
    if kmod is None:
        problems.append(
            "no _kmod_info symbol: the bundle has no module record, so no "
            "loader can start it (OpenCore reports Invalid Parameter). "
            "NV3050Probe_info.c was not compiled into this link")
    else:
        n_type, n_value = kmod
        if not n_type & N_EXT:
            problems.append(
                "_kmod_info is a LOCAL symbol; loaders find it by name and "
                "need it external (visibility default)")
        record = image.read_vm(n_value, KMOD_INFO_SIZE)
        if record is None:
            problems.append(
                "_kmod_info at 0x%X is not backed by file bytes" % n_value)
        else:
            name = _c_string(record[KMOD_NAME_OFFSET:
                                    KMOD_NAME_OFFSET + KMOD_MAX_NAME])
            version = _c_string(record[KMOD_VERSION_OFFSET:
                                       KMOD_VERSION_OFFSET + KMOD_MAX_NAME])
            want_name = info.get("CFBundleIdentifier")
            want_version = info.get("CFBundleVersion")
            if name != want_name:
                problems.append(
                    "kmod_info name %r != CFBundleIdentifier %r"
                    % (name, want_name))
            if version != want_version:
                problems.append(
                    "kmod_info version %r != CFBundleVersion %r"
                    % (version, want_version))

    for glue in ("__start", "__stop"):
        if image.defined(glue) is None:
            problems.append(
                "no %s: libkmod.a contributed nothing to this link" % glue)

    if executable_name is not None:
        declared = info.get("CFBundleExecutable")
        if declared != executable_name:
            problems.append(
                "CFBundleExecutable %r does not name the checked file %r"
                % (declared, executable_name))

    personalities = info.get("IOKitPersonalities") or {}
    for key in sorted(personalities):
        io_class = personalities[key].get("IOClass")
        if not io_class:
            problems.append("personality %s has no IOClass" % key)
        elif image.defined(metaclass_symbol(io_class)) is None:
            problems.append(
                "personality %s names IOClass %s, which has no metaclass in "
                "the executable" % (key, io_class))
        owner = personalities[key].get("CFBundleIdentifier")
        if owner != info.get("CFBundleIdentifier"):
            problems.append(
                "personality %s is owned by %r, not this bundle %r"
                % (key, owner, info.get("CFBundleIdentifier")))

    if opencore:
        libraries = info.get("OSBundleLibraries") or {}
        for bundle in sorted(libraries):
            if bundle in NOT_IN_BOOT_KC:
                problems.append(
                    "OSBundleLibraries names %s, which is not in the boot "
                    "kernel collection (%s); OpenCore cannot inject this kext. "
                    "Build the GT-only bundle (make gt-kext) or install to "
                    "/Library/Extensions instead" % (bundle, NOT_IN_BOOT_KC[bundle]))

    return problems


def summarize(data):
    """A short human-readable description of the image, for the report."""
    image = Image(data)
    lines = [
        "cputype 0x%08X, filetype 0x%X, %d load commands, %d symbols, "
        "%d undefined" % (image.cputype, image.filetype, len(image.commands),
                          len(image.symbols), len(image.undefined())),
    ]
    for name, vmaddr, vmsize, _, filesize in image.segments:
        lines.append("segment %-10s vm 0x%08X size 0x%X file 0x%X"
                     % (name, vmaddr, vmsize, filesize))
    return lines


def resolve_paths(target, info_path):
    """(executable_path, info_plist_path) for a bundle directory or a file."""
    if os.path.isdir(target):
        contents = os.path.join(target, "Contents")
        plist = info_path or os.path.join(contents, "Info.plist")
        with open(plist, "rb") as handle:
            info = plistlib.load(handle)
        name = info.get("CFBundleExecutable") or ""
        return os.path.join(contents, "MacOS", name), plist
    if info_path is None:
        raise MachOError("checking a bare executable needs --info Info.plist")
    return target, info_path


def main(argv):
    args = [a for a in argv[1:] if not a.startswith("--")]
    opencore = "--opencore" in argv[1:]
    info_path = None
    if "--info" in argv[1:]:
        index = argv.index("--info")
        if index + 1 >= len(argv):
            print("usage: --info needs a path")
            return 2
        info_path = argv[index + 1]
        args = [a for a in args if a != info_path]
    if len(args) != 1:
        print(__doc__.split("Usage\n-----\n", 1)[1])
        return 2
    try:
        executable, plist = resolve_paths(args[0], info_path)
        with open(plist, "rb") as handle:
            info = plistlib.load(handle)
        with open(executable, "rb") as handle:
            data = handle.read()
        problems = check_image(data, info, os.path.basename(executable), opencore)
        report = summarize(data)
    except (OSError, MachOError, plistlib.InvalidFileException, ValueError) as exc:
        print("check-kext-macho: cannot read: %s" % exc)
        return 2
    print("executable : %s" % executable)
    print("Info.plist : %s" % plist)
    for line in report:
        print("  " + line)
    if problems:
        for problem in problems:
            print("FAIL: " + problem)
        print("VERDICT: FAIL (%d problem%s) -- do not boot this bundle"
              % (len(problems), "" if len(problems) == 1 else "s"))
        return 1
    print("VERDICT: PASS -- module record, start/stop glue and identity agree%s"
          % (" (OpenCore-injectable)" if opencore else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
