"""Checks for the distinction between physical bytes and decompiler evidence."""

import gzip
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from compiler_coverage import lookup, ROSETTA


class CompilerLookupTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.report = self.root / 'coverage.json'
        self.source = self.root / 'original' / 'full.gz'
        self.source.parent.mkdir()
        self.info = dict(sha256=ROSETTA, arch='x86_64', inputs=['old/original/full.gz'],
                         displaced=[dict(source='full.gz', entry=0x3000, address=0x3001, raw='fe03')],
                         repaired=[dict(row=[0x3000, '83fe03', 'cmp', 'esi, 3', 0x3000, []])],
                         tables=[dict(table=0x3010, branch=0x3004, targets=[0x3000, 0x3003])],
                         padding=[[0x3006, 0x3010]])
        self.report.write_text(json.dumps(self.info), encoding='utf8')
        self.header = dict(format='metal-map-v1', sha256=ROSETTA, scope='all-functions', selected=1)
        self.record = dict(entry=0x3000, chunks=[[0x3000, 0x3004]], name='test', code=['return;'],
                           rows=[[0x3001, 'fe03', 'inc', 'byte ptr [rbx]', 0x3001, [1]],
                                 [0x3003, 'c3', 'ret', '', 0x3003, [1]]])
        self.write_map(self.header, self.record, dict(totals=dict(functions=1)))

    def write_map(self, *records):
        with gzip.open(self.source, 'wt', encoding='utf8') as stream:
            for record in records:
                stream.write(json.dumps(record) + '\n')

    def test_repair_does_not_inherit_displaced_line(self):
        result = lookup(self.report, 0x3002, self.root)
        self.assertEqual(result['instruction'], 'cmp esi, 3')
        self.assertEqual(result['owners'], [])
        self.assertEqual(result['displaced'][0]['raw'], 'fe03')
        self.assertEqual(lookup(self.report, 0x3003, self.root)['owners'][0]['lines'], {1: 'return;'})

    def test_table_and_padding_boundaries(self):
        self.assertEqual(lookup(self.report, 0x300f, self.root)['kind'], 'padding')
        self.assertEqual(lookup(self.report, 0x3010, self.root)['target'], '0x3000')
        self.assertEqual(lookup(self.report, 0x3017, self.root)['target'], '0x3003')
        with self.assertRaisesRegex(ValueError, 'outside'):
            lookup(self.report, 0x3018, self.root)

    def test_truncated_evidence_is_rejected_even_after_hit(self):
        self.write_map(self.header, self.record)
        with self.assertRaisesRegex(ValueError, 'incomplete map'):
            lookup(self.report, 0x3003, self.root)

    def test_switch_preview_keeps_line_numbers_and_full_output(self):
        self.record['code'] = [f'case {i}:' for i in range(35)]
        self.record['rows'][-1][-1] = list(range(1, 36))
        self.write_map(self.header, self.record, dict(totals=dict(functions=1)))
        preview = lookup(self.report, 0x3003, self.root, 3)['owners'][0]
        self.assertEqual(preview['lines'], {1: 'case 0:', 2: 'case 1:', 35: 'case 34:'})
        self.assertEqual(preview['omitted'], 32)
        full = lookup(self.report, 0x3003, self.root, 0)['owners'][0]
        self.assertEqual(list(full['lines'].values()), self.record['code'])
        self.assertEqual(full['omitted'], 0)
