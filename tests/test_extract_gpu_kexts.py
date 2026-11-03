#!/usr/bin/env python3
"""Host tests for tools/extract-gpu-kexts.py (METAL-1, t-625ae0).

Every input is a synthetic Mach-O built in memory, so no Apple binary is
needed. Run from the repo root: python tests/test_extract_gpu_kexts.py
"""

import hashlib
import importlib.util
import io
import os
import plistlib
import struct
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
_SPEC = importlib.util.spec_from_file_location(
    'extract_gpu_kexts', os.path.join(ROOT, 'tools', 'extract-gpu-kexts.py'))
egk = importlib.util.module_from_spec(_SPEC)
_SPEC.loader.exec_module(egk)

CPU_TYPE_X86_64 = 0x01000007
CPU_SUBTYPE_X86_64_ALL = 3
MH_KEXT_BUNDLE = 0xB
FLAGS = 0x85  # MH_NOUNDEFS | MH_DYLDLINK | MH_TWOLEVEL
PLIST = (b'<?xml version=1.0?>\n<plist><dict><key>CFBundleExecutable</key>'
         b'<string>X</string></dict></plist>\n') * 40


def build_macho(text_size=0x1000, linkedit_size=0x400, nsyms=4, strsize=0x40,
                endian='<', is64=True, with_symtab=True):
    """Minimal thin Mach-O: __TEXT at 0, __LINKEDIT after it, optional LC_SYMTAB.

    The symbol table starts at __LINKEDIT and the string table follows it, so
    a string table bigger than __LINKEDIT runs past the last segment. The body
    is a step-7 byte pattern, which never contains a Mach-O magic.
    """
    header_size = 32 if is64 else 28
    seg_cmd = egk.LC_SEGMENT_64 if is64 else egk.LC_SEGMENT
    seg_fmt = endian + ('II16sQQQQiiII' if is64 else 'II16sIIIIiiII')
    seg_size = struct.calcsize(seg_fmt)
    symoff = text_size
    stroff = symoff + nsyms * (16 if is64 else 12)
    ncmds = 3 if with_symtab else 2
    sizeofcmds = 2 * seg_size + (24 if with_symtab else 0)
    total = text_size + linkedit_size
    if with_symtab:
        total = max(total, stroff + strsize)
    data = bytearray((i * 7 + 3) & 0xFF for i in range(total))
    magic = egk.MH_MAGIC_64 if is64 else egk.MH_MAGIC
    struct.pack_into(endian + 'IIIIIII', data, 0, magic, CPU_TYPE_X86_64,
                     CPU_SUBTYPE_X86_64_ALL, MH_KEXT_BUNDLE, ncmds, sizeofcmds, FLAGS)
    if is64:
        struct.pack_into(endian + 'I', data, 28, 0)
    off = header_size
    for name, fileoff, filesize in ((b'__TEXT', 0, text_size),
                                    (b'__LINKEDIT', text_size, linkedit_size)):
        struct.pack_into(seg_fmt, data, off, seg_cmd, seg_size, name, 0x1000 + fileoff,
                         filesize, fileoff, filesize, 7, 5, 0, 0)
        off += seg_size
    if with_symtab:
        struct.pack_into(endian + 'IIIIII', data, off, egk.LC_SYMTAB, 24,
                         symoff, nsyms, stroff, strsize)
    return bytes(data)


class HeaderTests(unittest.TestCase):
    def test_x86_64_kext_fields(self):
        data = build_macho()
        self.assertEqual(data[:4], b'\xcf\xfa\xed\xfe')
        info = egk.parse_macho(data)
        self.assertEqual(info['magic'], egk.MH_MAGIC_64)
        self.assertTrue(info['is64'])
        self.assertEqual(info['endian'], 'little')
        self.assertEqual(info['cputype'], CPU_TYPE_X86_64)
        self.assertEqual(info['filetype'], MH_KEXT_BUNDLE)
        self.assertEqual(info['ncmds'], 3)
        self.assertEqual(info['sizeofcmds'], 2 * 72 + 24)
        self.assertEqual(info['flags'], FLAGS)
        self.assertEqual([s[0] for s in info['segments']], ['__TEXT', '__LINKEDIT'])
        self.assertEqual(info['symtab'], (0x1000, 4, 0x1040, 0x40))
        self.assertEqual(info['extent'], 0x1400)
        self.assertEqual(info['available'], len(data))
        self.assertTrue(info['complete'])

    def test_ncmds_comes_from_offset_16_not_20(self):
        # Negative control for the old header[20:24] read: offset 20 is sizeofcmds.
        data = build_macho()
        self.assertEqual(struct.unpack_from('<I', data, 16)[0], 3)
        self.assertEqual(struct.unpack_from('<I', data, 20)[0], 168)
        self.assertEqual(egk.parse_macho(data)['ncmds'], 3)

    def test_other_widths_and_byte_orders(self):
        cases = (('<', False, b'\xce\xfa\xed\xfe', 2 * 56 + 24),
                 ('>', True, b'\xfe\xed\xfa\xcf', 2 * 72 + 24),
                 ('>', False, b'\xfe\xed\xfa\xce', 2 * 56 + 24))
        for endian, is64, magic, sizeofcmds in cases:
            with self.subTest(endian=endian, is64=is64):
                data = build_macho(endian=endian, is64=is64)
                self.assertEqual(data[:4], magic)
                info = egk.parse_macho(data)
                self.assertEqual(info['is64'], is64)
                self.assertEqual(info['ncmds'], 3)
                self.assertEqual(info['sizeofcmds'], sizeofcmds)
                self.assertEqual(info['extent'], len(data))
                self.assertTrue(info['complete'])

    def test_without_symtab(self):
        info = egk.parse_macho(build_macho(with_symtab=False))
        self.assertIsNone(info['symtab'])
        self.assertEqual(info['ncmds'], 2)

    def test_extent_covers_string_table_past_last_segment(self):
        data = build_macho(linkedit_size=0x100, strsize=0x400)
        info = egk.parse_macho(data)
        self.assertEqual(info['extent'], 0x1040 + 0x400)
        self.assertGreater(info['extent'], 0x1000 + 0x100)
        self.assertEqual(info['extent'], len(data))


class RejectTests(unittest.TestCase):
    def test_plist_text_is_not_macho(self):
        with self.assertRaises(egk.MachOError):
            egk.parse_macho(PLIST)
        self.assertIsNone(egk.find_macho(PLIST))

    def test_magic_followed_by_garbage_is_rejected(self):
        for magic, _endian, _is64 in egk.MAGICS:
            with self.subTest(magic=magic):
                data = magic + b'\xff' * 60
                with self.assertRaises(egk.MachOError):
                    egk.parse_macho(data)
                self.assertIsNone(egk.find_macho(b'\x00' * 16 + data))

    def test_zero_cmdsize_is_rejected(self):
        data = bytearray(build_macho())
        struct.pack_into('<I', data, 32 + 4, 0)  # first load command's cmdsize
        with self.assertRaises(egk.MachOError) as cm:
            egk.parse_macho(bytes(data))
        self.assertNotIsInstance(cm.exception, egk.MachOTruncated)

    def test_misaligned_or_oversized_cmdsize_is_rejected(self):
        for cmdsize in (0x44, 0x10000):
            with self.subTest(cmdsize=cmdsize):
                data = bytearray(build_macho())
                struct.pack_into('<I', data, 32 + 4, cmdsize)
                with self.assertRaises(egk.MachOError):
                    egk.parse_macho(bytes(data))

    def test_cut_load_commands_raise_truncated(self):
        with self.assertRaises(egk.MachOTruncated):
            egk.parse_macho(build_macho()[:100])

    def test_cut_body_parses_as_incomplete(self):
        full = build_macho()
        info = egk.parse_macho(full[:0xA00])
        self.assertFalse(info['complete'])
        self.assertEqual(info['extent'], len(full))
        self.assertEqual(info['available'], 0xA00)


class ExtractTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = tmp.name

    def path(self, name):
        return os.path.join(self.dir, name)

    def test_carves_whole_binary_bigger_than_old_500k(self):
        macho = build_macho(text_size=600 * 1024)
        image = PLIST + macho + b'\x5a' * 4096
        out = self.path('k.macho')
        written, info = egk.extract_region(image, 0, len(PLIST) + 16, out)
        self.assertEqual(info['offset'], len(PLIST))
        self.assertEqual(written, len(macho))
        self.assertGreater(written, 500 * 1024)
        with open(out, 'rb') as f:
            self.assertEqual(f.read(), macho)

    def test_stray_big_endian_magic_does_not_shadow_real_header(self):
        # The old search matched FE ED FA CF first; garbage after it must be skipped.
        image = b'\xfe\xed\xfa\xcf' + b'\xff' * 60 + build_macho()
        info = egk.find_macho(image)
        self.assertEqual(info['offset'], 64)
        self.assertTrue(info['complete'])

    def test_window_without_header_writes_nothing(self):
        out = self.path('none.macho')
        self.assertEqual(egk.extract_region(PLIST, 0, len(PLIST), out), (0, None))
        self.assertFalse(os.path.exists(out))

    def test_header_outside_window_is_not_found(self):
        image = b'\x00' * 256 + build_macho()
        out = self.path('outside.macho')
        self.assertEqual(egk.extract_region(image, 0, 256, out), (0, None))
        self.assertFalse(os.path.exists(out))

    def test_truncated_binary_writes_nothing(self):
        macho = build_macho()
        out = self.path('cut.macho')
        written, info = egk.extract_region(b'\x00' * 32 + macho[:-1], 0, 64, out)
        self.assertEqual(written, 0)
        self.assertEqual(info['extent'], len(macho))
        self.assertFalse(info['complete'])
        self.assertFalse(os.path.exists(out))

    def test_cli_extract(self):
        macho = build_macho()
        image_path = self.path('disk.img')
        with open(image_path, 'wb') as f:
            f.write(b'\x00' * 512 + macho)
        outdir = self.path('out')
        with redirect_stdout(io.StringIO()):
            rc_ok = egk.main([image_path, outdir, '--region', 'Good:0x100:0x300'])
            rc_bad = egk.main([image_path, outdir, '--region', 'Missing:0:0x100'])
        self.assertEqual(rc_ok, 0)
        self.assertEqual(rc_bad, 1)
        with open(os.path.join(outdir, 'Good.macho'), 'rb') as f:
            self.assertEqual(f.read(), macho)
        self.assertFalse(os.path.exists(os.path.join(outdir, 'Missing.macho')))
        self.assertFalse(os.path.exists(os.path.join(outdir, 'Missing.bin')))


class InventoryTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = tmp.name

    def write(self, rel, data):
        path = os.path.join(self.root, *rel.split('/'))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'wb') as f:
            f.write(data)

    def test_classifies_each_kind(self):
        macho = build_macho()
        self.write('good.bin', macho)
        self.write('cut.bin', b'\x00' * 0x40 + macho[:0x800])
        self.write('plist.bin', PLIST)
        self.write('Codeless.kext/Contents/Info.plist',
                   plistlib.dumps({'CFBundleExecutable': 'Codeless'}))
        self.write('Full.kext/Contents/MacOS/Full', macho)
        self.write('notes.txt', b'ignored')
        rows = egk.inventory(self.root)
        by = {os.path.relpath(r['path'], self.root).replace(os.sep, '/'): r for r in rows}
        self.assertEqual(sorted(by), ['Codeless.kext', 'Full.kext/Contents/MacOS/Full',
                                      'cut.bin', 'good.bin', 'plist.bin'])
        self.assertEqual(by['good.bin']['status'], 'complete')
        self.assertEqual(by['good.bin']['sha256'], hashlib.sha256(macho).hexdigest())
        self.assertEqual(by['cut.bin']['status'], 'truncated')
        self.assertEqual(by['cut.bin']['info']['offset'], 0x40)
        self.assertEqual(by['plist.bin']['status'], 'not Mach-O')
        self.assertIn('plist', by['plist.bin']['note'])
        self.assertEqual(by['Codeless.kext']['status'], 'no executable')
        self.assertIn('Codeless', by['Codeless.kext']['note'])
        self.assertEqual(by['Full.kext/Contents/MacOS/Full']['status'], 'complete')
        table = egk.format_inventory(rows, self.root)
        self.assertIn(hashlib.sha256(macho).hexdigest(), table)
        for rel in by:
            self.assertIn('| %s |' % rel, table)

    def test_flat_kext_file_gets_a_row(self):
        # reference/apple-kexts holds some *.kext entries as regular files, not bundles.
        self.write('Flat.kext', PLIST)
        self.write('Wrangler.kext', build_macho())
        self.write('notes.txt', b'ignored')
        rows = egk.inventory(self.root)
        by = {os.path.relpath(r['path'], self.root).replace(os.sep, '/'): r for r in rows}
        self.assertEqual(sorted(by), ['Flat.kext', 'Wrangler.kext'])
        self.assertEqual(by['Flat.kext']['status'], 'not Mach-O')
        self.assertIn('not a .kext bundle', by['Flat.kext']['note'])
        self.assertEqual(by['Wrangler.kext']['status'], 'complete')
        self.assertIn('not a .kext bundle', by['Wrangler.kext']['note'])
        table = egk.format_inventory(rows, self.root)
        self.assertIn('| Flat.kext |', table)
        self.assertIn('| Wrangler.kext |', table)

    def test_cli_inventory(self):
        self.write('good.bin', build_macho())
        out = io.StringIO()
        with redirect_stdout(out):
            rc = egk.main(['--inventory', self.root])
        self.assertEqual(rc, 0)
        self.assertIn('| good.bin |', out.getvalue())

    def test_cli_needs_image_and_output_without_inventory(self):
        with redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            egk.main([])


if __name__ == '__main__':
    unittest.main()
