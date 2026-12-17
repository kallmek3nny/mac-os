#!/usr/bin/env python3
"""test_check_kext_macho.py -- ``tools/check-kext-macho.py`` against synthetic
images and against the one real bundle that failed on hardware.

The checker is an evidence producer: when it is wrong it does not crash, it
prints a confident verdict. So every hard failure it can report is driven here
by a separating input -- a synthetic MH_KEXT_BUNDLE that is correct except for
exactly one thing -- and each control asserts WHICH problem was reported, not
merely that something was.

The synthetic image is built by ``build_image()`` below rather than by a
linker, because there is no ld64 on any host this gate runs on. It is a real
64-bit Mach-O as far as the checker's reader is concerned: a header, one
``__TEXT`` and one ``__DATA`` LC_SEGMENT_64, an LC_SYMTAB, a string table and a
kmod_info_t in ``__DATA`` at the address ``_kmod_info`` names.

``RealArtifactTests`` is the reason the tool exists. The native build archived
at ``artifacts/gt-build/native-20261115T232051Z.tar.gz`` is the bundle OpenCore
refused with "Invalid Parameter" (intel-handoff66.md). The checker must fail it
for the missing module record -- read out of the tarball in memory, with
nothing extracted to disk. It skips, with a reason, when the archive is absent.
"""

import importlib.util
import io
import os
import plistlib
import struct
import tarfile
import unittest

_TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
_REPO = os.path.dirname(_TESTS_DIR)
TOOL = os.path.join(_REPO, "tools", "check-kext-macho.py")
ARCHIVE = os.path.join(_REPO, "artifacts", "gt-build",
                       "native-20261115T232051Z.tar.gz")


def load_tool():
    spec = importlib.util.spec_from_file_location("check_kext_macho", TOOL)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


TOOLMOD = load_tool()

N_EXT = 0x01
N_SECT = 0x0E
N_UNDF = 0x00
DATA_VM = 0x1000
KMOD_VM = DATA_VM + 0x40


def kmod_record(name, version):
    record = bytearray(TOOLMOD.KMOD_INFO_SIZE)
    struct.pack_into("<QiI", record, 0, 0, 1, 0xFFFFFFFF)
    encoded = name.encode("ascii")
    record[16:16 + len(encoded)] = encoded
    encoded = version.encode("ascii")
    record[80:80 + len(encoded)] = encoded
    return bytes(record)


def build_image(name="local.test.Kext", version="1.2.3", classes=("TestDriver",),
                filetype=0xB, cputype=0x01000007, kmod_external=True,
                with_kmod=True, with_start=True, with_stop=True,
                extra_commands=(), undefined=("_IOLog",), magic=0xFEEDFACF):
    """A minimal 64-bit Mach-O with the symbols a kext needs."""
    symbols = []
    if with_kmod:
        symbols.append(("_kmod_info", N_SECT | (N_EXT if kmod_external else 0),
                        2, KMOD_VM))
    if with_start:
        symbols.append(("__start", N_SECT, 1, 0x10))
    if with_stop:
        symbols.append(("__stop", N_SECT, 1, 0x20))
    for class_name in classes:
        symbols.append((TOOLMOD.metaclass_symbol(class_name), N_SECT | N_EXT, 2,
                        DATA_VM + 0x200))
    for symbol in undefined:
        symbols.append((symbol, N_UNDF | N_EXT, 0, 0))

    strings = b"\0"
    entries = b""
    for sym_name, n_type, n_sect, n_value in symbols:
        entries += struct.pack("<IBBHQ", len(strings), n_type, n_sect, 0, n_value)
        strings += sym_name.encode("ascii") + b"\0"

    text = b"\x90" * 0x1000
    data = bytearray(0x1000)
    record = kmod_record(name, version)
    data[0x40:0x40 + len(record)] = record

    seg = lambda segname, vm, size, off: struct.pack(
        "<II16sQQQQiiII", 0x19, 72, segname, vm, size, off, size, 7, 7, 0, 0)
    extras = b"".join(struct.pack("<II", cmd, 16) + b"\0" * 8
                      for cmd in extra_commands)
    ncmds = 3 + len(extra_commands)
    sizeofcmds = 72 + 72 + 24 + len(extras)
    text_off = 0x1000
    data_off = 0x2000
    sym_off = 0x3000
    str_off = sym_off + len(entries)
    header = struct.pack("<IiiIIIII", magic, cputype if cputype < 2 ** 31
                         else cputype - 2 ** 32, 3, filetype, ncmds,
                         sizeofcmds, 0, 0)
    commands = (seg(b"__TEXT", 0, 0x1000, text_off)
                + seg(b"__DATA", DATA_VM, 0x1000, data_off)
                + struct.pack("<IIIIII", 0x2, 24, sym_off, len(symbols),
                              str_off, len(strings))
                + extras)
    blob = header + commands
    blob += b"\0" * (text_off - len(blob))
    blob += text + bytes(data) + entries + strings
    return blob


def info(name="local.test.Kext", version="1.2.3", executable="Kext",
         classes=("TestDriver",), libraries=None, owner=None):
    return {
        "CFBundleIdentifier": name,
        "CFBundleVersion": version,
        "CFBundleExecutable": executable,
        "OSBundleLibraries": libraries if libraries is not None else {
            "com.apple.kpi.iokit": "19.0"},
        "IOKitPersonalities": {
            class_name: {"IOClass": class_name,
                         "CFBundleIdentifier": owner or name}
            for class_name in classes},
    }


def problems(image=None, plist=None, executable="Kext", opencore=False):
    return TOOLMOD.check_image(image if image is not None else build_image(),
                               plist if plist is not None else info(),
                               executable, opencore)


class SyntheticImageTests(unittest.TestCase):
    def test_a_correct_image_passes(self):
        self.assertEqual(problems(), [])

    def test_a_correct_image_passes_the_opencore_rule_too(self):
        self.assertEqual(problems(opencore=True), [])

    def assert_single(self, found, fragment):
        self.assertEqual(len(found), 1, found)
        self.assertIn(fragment, found[0])

    def test_missing_kmod_info(self):
        self.assert_single(problems(build_image(with_kmod=False)),
                           "no _kmod_info symbol")

    def test_local_kmod_info(self):
        self.assert_single(problems(build_image(kmod_external=False)),
                           "_kmod_info is a LOCAL symbol")

    def test_missing_start(self):
        self.assert_single(problems(build_image(with_start=False)), "no __start")

    def test_missing_stop(self):
        self.assert_single(problems(build_image(with_stop=False)), "no __stop")

    def test_name_mismatch(self):
        found = problems(build_image(name="local.test.Other"))
        self.assert_single(found, "kmod_info name 'local.test.Other'")

    def test_the_stringified_macro_name_is_a_mismatch(self):
        # What the record would contain if KEXT_BUNDLE_ID were passed straight
        # to KMOD_EXPLICIT_DECL.
        found = problems(build_image(name="KEXT_BUNDLE_ID"))
        self.assert_single(found, "kmod_info name 'KEXT_BUNDLE_ID'")

    def test_version_mismatch(self):
        self.assert_single(problems(build_image(version="9.9.9")),
                           "kmod_info version '9.9.9'")

    def test_wrong_filetype(self):
        self.assert_single(problems(build_image(filetype=0x8)),
                           "is not MH_KEXT_BUNDLE")

    def test_wrong_cpu(self):
        self.assert_single(problems(build_image(cputype=0x0100000C)),
                           "is not x86_64")

    def test_chained_fixups(self):
        image = build_image(extra_commands=(TOOLMOD.LC_DYLD_CHAINED_FIXUPS,))
        self.assert_single(problems(image), "LC_DYLD_CHAINED_FIXUPS")

    def test_dyld_info(self):
        image = build_image(extra_commands=(TOOLMOD.LC_DYLD_INFO_ONLY,))
        self.assert_single(problems(image), "LC_DYLD_INFO present")

    def test_personality_class_absent_from_the_binary(self):
        found = problems(plist=info(classes=("TestDriver", "GhostDriver")))
        self.assert_single(found, "names IOClass GhostDriver")

    def test_personality_owned_by_another_bundle(self):
        self.assert_single(problems(plist=info(owner="local.other")),
                           "is owned by 'local.other'")

    def test_executable_name_mismatch(self):
        self.assert_single(problems(executable="Renamed"),
                           "does not name the checked file 'Renamed'")

    def test_graphics_family_is_refused_only_under_opencore(self):
        plist = info(libraries={"com.apple.iokit.IOGraphicsFamily": "2.0",
                                "com.apple.kpi.iokit": "19.0"})
        self.assertEqual(problems(plist=plist), [])
        self.assert_single(problems(plist=plist, opencore=True),
                           "com.apple.iokit.IOGraphicsFamily")

    def test_two_defects_are_both_reported(self):
        found = problems(build_image(with_start=False, with_stop=False))
        self.assertEqual(len(found), 2, found)

    def test_a_fat_file_is_refused_not_misread(self):
        with self.assertRaises(TOOLMOD.MachOError):
            problems(build_image(magic=0xCAFEBABE))

    def test_a_truncated_file_is_refused_not_misread(self):
        with self.assertRaises(TOOLMOD.MachOError):
            problems(build_image()[:20])

    def test_a_kmod_address_outside_every_segment_is_reported(self):
        image = bytearray(build_image())
        # Rewrite _kmod_info's n_value (first symbol, 8 bytes at +8).
        struct.pack_into("<Q", image, 0x3000 + 8, 0x900000)
        self.assert_single(problems(bytes(image)), "is not backed by file bytes")

    def test_metaclass_symbol_mangling(self):
        self.assertEqual(TOOLMOD.metaclass_symbol("IntelGtBringup"),
                         "__ZN14IntelGtBringup10gMetaClassE")

    def test_undefined_symbols_are_listed(self):
        image = TOOLMOD.Image(build_image(undefined=("_b", "_a")))
        self.assertEqual(image.undefined(), ["_a", "_b"])


class LayoutTests(unittest.TestCase):
    """The kmod_info_t offsets, pinned against the structure's definition."""

    def test_the_record_size_is_the_64_bit_layout(self):
        # next, info_version, id, name[64], version[64], reference_count,
        # reference_list, address, size, hdr_size, start, stop.
        #
        # mach/kmod.h declares the structure under `#pragma pack(push, 4)`, so
        # there is NO padding between the 4-byte reference_count and the
        # pointer after it: 196 bytes, not the 200 natural alignment gives.
        # Witnessed independently of the header: in a clang-compiled
        # NV3050Probe_info.o the symbol after _kmod_info (__kext_apple_cc)
        # sits at 0xC4 = 196.
        self.assertEqual(struct.calcsize("<QiI64s64siQQQQQQ"), 196)
        self.assertEqual(struct.calcsize("@QiI64s64siQQQQQQ"), 200)
        self.assertEqual(TOOLMOD.KMOD_INFO_SIZE, 196)
        self.assertEqual(TOOLMOD.KMOD_NAME_OFFSET, 16)
        self.assertEqual(TOOLMOD.KMOD_VERSION_OFFSET, 80)


class RealArtifactTests(unittest.TestCase):
    """The bundle OpenCore actually refused."""

    def setUp(self):
        if not os.path.isfile(ARCHIVE):
            self.skipTest("native build archive absent: %s" % ARCHIVE)
        with tarfile.open(ARCHIVE, "r:gz") as archive:
            members = {m.name: m for m in archive.getmembers() if m.isfile()}
            binary = [n for n in members
                      if n.endswith("Contents/MacOS/NV3050Probe")]
            plist = [n for n in members if n.endswith("Contents/Info.plist")]
            self.assertEqual(len(binary), 1, sorted(members))
            self.assertEqual(len(plist), 1, sorted(members))
            self.data = archive.extractfile(members[binary[0]]).read()
            self.info = plistlib.load(
                io.BytesIO(archive.extractfile(members[plist[0]]).read()))

    def test_it_is_a_real_x86_64_kext_image(self):
        image = TOOLMOD.Image(self.data)
        self.assertEqual(image.filetype, TOOLMOD.MH_KEXT_BUNDLE)
        self.assertEqual(image.cputype, TOOLMOD.CPU_TYPE_X86_64)
        self.assertGreater(len(image.symbols), 500)

    def test_it_is_refused_for_the_missing_module_record(self):
        found = TOOLMOD.check_image(self.data, self.info, "NV3050Probe")
        joined = "\n".join(found)
        self.assertIn("no _kmod_info symbol", joined)
        self.assertIn("no __start", joined)
        self.assertIn("no __stop", joined)
        # ...and for nothing else: its identity and personalities were right,
        # which is why every earlier gate was green over it.
        self.assertEqual(len(found), 3, joined)

    def test_opencore_also_refuses_its_graphics_dependency(self):
        found = TOOLMOD.check_image(self.data, self.info, "NV3050Probe",
                                    opencore=True)
        self.assertEqual(len(found), 4, "\n".join(found))
        self.assertIn("com.apple.iokit.IOGraphicsFamily", found[-1])

    def test_its_metaclasses_are_visible_to_the_checker(self):
        # Non-vacuity for the personality rule on a real symbol table.
        image = TOOLMOD.Image(self.data)
        self.assertIsNotNone(
            image.defined(TOOLMOD.metaclass_symbol("IntelGtBringup")))
        self.assertIsNone(
            image.defined(TOOLMOD.metaclass_symbol("NoSuchDriverClass")))


if __name__ == "__main__":
    unittest.main()
