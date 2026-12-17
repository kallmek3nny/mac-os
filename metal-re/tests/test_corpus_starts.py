"""Unit controls for x86-64 switch table recovery and interrupted prefix sealing."""

import gzip
from hashlib import sha256
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import corpus_starts as cs


class SwitchRecoveryTests(unittest.TestCase):
    def _row(self, pc, raw, op, args=''):
        return [pc, raw, op, args, pc, []]

    def test_direct_cmp_ja_and_predecessor_jbe_tables(self):
        # Text section: [0x1000, 0x1040), file offset 0.
        # Switch 1 at 0x1014 uses cmp/ja (count=2), table at 0x1028 -> targets 0x1000, 0x1004.
        # Switch 2 at 0x1022 uses predecessor cmp/jbe at 0x1000..0x1004 jumping to lea at 0x1018 (count=2),
        # table at 0x1030 -> targets 0x1004, 0x1008.
        buf = bytearray(0x40)
        struct.pack_into('<2i', buf, 0x28, 0x1000 - 0x1028, 0x1004 - 0x1028)
        struct.pack_into('<2i', buf, 0x30, 0x1004 - 0x1030, 0x1008 - 0x1030)
        rows = [
            self._row(0x1000, '83fe01', 'cmp', 'esi, 1'),
            self._row(0x1004, '7612', 'jbe', '0x1018'),
            self._row(0x1008, '83fe01', 'cmp', 'esi, 1'),
            self._row(0x100b, '7705', 'ja', '0x1000'),
            self._row(0x100d, '488d1514000000', 'lea', 'rdx, [rip + 0x14]'),  # 0x100d+7+0x14 = 0x1028
            self._row(0x1014, 'ffe6', 'jmp', 'rsi'),
            self._row(0x1018, '488d1511000000', 'lea', 'rdx, [rip + 0x11]'),  # 0x1018+7+0x11 = 0x1030
            self._row(0x1022, 'ffe6', 'jmp', 'rsi'),
        ]
        tables = cs.x86_switch_tables(bytes(buf), (0x1000, 0x1040, 0, '__TEXT,__text'), rows)
        self.assertEqual(tables, {0x1014: [0x1000, 0x1004], 0x1022: [0x1004, 0x1008]})

    def test_rejects_switch_target_outside_function(self):
        buf = bytearray(0x40)
        struct.pack_into('<2i', buf, 0x28, 0x1000 - 0x1028, 0x103c - 0x1028)
        rows = [
            self._row(0x1000, '83fe01', 'cmp', 'esi, 1'),
            self._row(0x1003, '7705', 'ja', '0x1000'),
            self._row(0x100d, '488d1514000000', 'lea', 'rdx, [rip + 0x14]'),
            self._row(0x1014, 'ffe6', 'jmp', 'rsi'),
        ]
        with self.assertRaisesRegex(ValueError, 'outside function'):
            cs.x86_switch_tables(bytes(buf), (0x1000, 0x1040, 0, '__TEXT,__text'), rows)


class SealPrefixTests(unittest.TestCase):
    def test_seals_only_complete_lines_and_rejects_finished_stream(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            img = root / 'sample.macho'
            raw = b'\x90\xc3\x90\xc3'
            img.write_bytes(raw)
            digest = sha256(raw).hexdigest()
            ranges = [(0x1000, 0x1004, 0, '__TEXT,__text')]
            hdr = dict(format='metal-map-v1', sha256=digest, arch='x86_64',
                       sections=[list(ranges[0])], scope='selected', selected=2, available=2)
            rec = dict(entry=0x1000, name='fn0', chunks=[[0x1000, 0x1002]],
                       code=['return;'], rows=[[0x1000, '90', 'nop', '', 0x1000, [1]],
                                               [0x1001, 'c3', 'ret', '', 0x1001, [1]]])
            snap = root / 'torn.jsonl.gz'
            with gzip.open(snap, 'wb') as fp:
                fp.write(json.dumps(hdr).encode() + b'\n')
                fp.write(json.dumps(rec).encode() + b'\n')
                fp.write(b'{"entry": 4098, "truncated":')  # torn record without newline
            out = root / 'sealed.jsonl.gz'
            fake_verify = dict(sha256=digest, scope='selected',
                               totals=dict(functions=1, decoded=2), effect_rows=dict(translated=2))
            with patch.object(cs, 'sections', return_value=('x86_64', ranges)), \
                    patch.object(cs, 'verify', return_value=fake_verify):
                res = cs.seal_selected_prefix(img, snap, out)
            self.assertEqual(res['totals']['functions'], 1)
            with gzip.open(out, 'rt', encoding='utf8') as fp:
                lines = [json.loads(line) for line in fp]
            self.assertEqual(len(lines), 3)
            self.assertEqual(lines[0]['selected'], 1)
            self.assertEqual(lines[2]['totals']['decoded'], 2)

            # A stream that already has a trailer must be rejected.
            with patch.object(cs, 'sections', return_value=('x86_64', ranges)):
                with self.assertRaisesRegex(ValueError, 'already has a trailer'):
                    cs.seal_selected_prefix(img, out, root / 'again.jsonl.gz')
            self.assertEqual(cs.map_entries([out]), {0x1000})


if __name__ == '__main__':
    unittest.main()
