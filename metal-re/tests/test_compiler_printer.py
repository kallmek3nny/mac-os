"""Physical control flow, dispatch ownership and two-architecture reflection replay."""

import csv
import json
import os
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import compiler_printer as printer


def insn(pc, op, arg='', head=None):
    return [pc, '00000000', op, arg, pc if head is None else head, []]


class GraphTests(unittest.TestCase):
    def test_partial_switch_destinations_are_separate_regions(self):
        rows = [insn(0, 'br', 'x16'), insn(4, 'bl', '#0x80'), insn(8, 'ret'), insn(12, 'ret')]
        cfg = printer.graph(rows, 16, {0: [4, 4, 12]})
        self.assertEqual(printer.partition(cfg, 0, limit=2, arm=True), {0: [0], 4: [4], 12: [12]})
        self.assertEqual(printer.partition(cfg, 0, limit=4, arm=True), {0: [0, 4, 12]})
        with self.assertRaisesRegex(ValueError, 'missing dispatch'):
            printer.graph(rows, 16, {})

    def test_reject_entry_into_second_half_of_macro(self):
        rows = [insn(0, 'cbz', 'x9, #0x8'), insn(4, 'adrp'), insn(8, 'add', head=4), insn(12, 'ret')]
        with self.assertRaisesRegex(ValueError, 'macro interior'):
            printer.graph(rows, 16, {})

    def test_successful_listing_can_hide_entire_call_path(self):
        rows = [insn(0, 'cbz', 'x0, #0x8'), insn(4, 'ret'), insn(8, 'bl', '#0x100'), insn(12, 'ret')]
        cfg = printer.graph(rows, 16, {})
        with patch.object(printer, 'snippet', return_value=(['return;'], {4: [1]})):
            with self.assertRaisesRegex(ValueError, 'anchor at 0x8'):
                printer.contextual_listing(cfg, 0, [0, 4, 8], rows, True)


@unittest.skipUnless(os.environ.get('METAL_AIRR_ARCHIVE'), 'requires the 26B131 compiler exports')
class ReplayTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.archive = Path(os.environ['METAL_AIRR_ARCHIVE'])
        cls.root = cls.archive/'Instruction-maps-20261214'/'Decompiled'

    def test_both_switch_trees_and_all_payload_slots(self):
        from compiler_printer_replay import printers, schema
        kinds, fields, missing = schema(self.archive, printers(self.archive))
        self.assertEqual((len(kinds), len(fields), len(missing)), (256, 1093, 1177))
        self.assertEqual(kinds[0x4200e]['node_type'], 'AmplificationCountArg')
        self.assertEqual(kinds[0x40004]['node']['address_space'], 'Global')
        self.assertIn('0x4200b', missing)
        self.assertIn('0x8202e', missing)
        self.assertEqual({hex(k): v for k, v in kinds.items()},
                         json.loads((self.root/'26B131-AIRR'/'defaults.json').read_bytes()))
        with (self.root/'26B131-AIRR'/'fields.tsv').open(encoding='utf8', newline='') as fp:
            self.assertEqual(list(csv.reader(fp, delimiter='\t'))[1:], [list(map(str, row)) for row in fields])

    def test_saved_field_statements_have_real_file_lines(self):
        wanted = {}
        with (self.root/'26B131-AIRR-lines'/'fields.tsv').open(encoding='utf8', newline='') as fp:
            rows = list(csv.DictReader(fp, delimiter='\t'))
        self.assertEqual(len({(r['tag'], r['slot']) for r in rows}), 1093)
        for r in rows:
            for label in ('arm', 'rosetta'):
                lines = json.loads(r[label+'_lines'])
                self.assertTrue(lines)
                path = self.root/r[label+'_file']
                for number, text in zip(lines, json.loads(r[label+'_statements']), strict=True):
                    existing = wanted.setdefault(path, {}).setdefault(number, text)
                    self.assertEqual(existing, text)
        self.assertEqual(len(wanted), 4)
        for path, pending in wanted.items():
            with path.open(encoding='utf8') as fp:
                for i, line in enumerate(fp, 1):
                    if i in pending:
                        self.assertEqual(line.rstrip('\n'), pending.pop(i))
            self.assertFalse(pending)

    def test_interior_lookup_and_post_call_boundary(self):
        from metal_coverage import lookup
        db = self.root/'26B131-Compiler-rosetta.sqlite'
        self.assertEqual(lookup(db, 0x7ffb15ae47d7)['kind'], 'padding')
        self.assertEqual(lookup(db, 0x7ffb15ae47d6)['pc'], '0x7ffb15ae47d2')
        self.assertEqual(lookup(db, 0x7ffb15ae47d8)['pc'], '0x7ffb15ae47d8')
        self.assertEqual(lookup(db, 0x7ffb169716cf)['owners'][0]['source'], 'rosetta-stubs.jsonl.gz')
        for arch, pc in [('arm64e', 0x22862640c), ('rosetta', 0x7ffb15cf3f6d)]:
            hit = lookup(self.root/f'26B131-Compiler-{arch}.sqlite', pc+1)
            self.assertEqual(hit['pc'], hex(pc))
            self.assertTrue(any(x['error'] for x in hit['owners']))
            self.assertTrue(any(x['lines'] and not x['error'] for x in hit['owners']))
