"""Verify merged-exit evidence and the archived 26B131 tail-call comparison."""

import csv
import io
import json
import os
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from metal_tail_lines import compare, continuation, merged_exits


class MergedExitTests(unittest.TestCase):
    def setUp(self):
        # Two real epilogues from G13G listing 9950, with its intervening
        # statements shortened. The anchored B also points at a label.
        guard = 'if ( ((_18 ^ (2 * _18)) & 0x4000000000000000LL) != 0 )'
        trap = '__break(0xC471u);'
        self.code = ['if ( short_string )', '{', guard, trap, 'goto LABEL_6;', '}',
                     'free_buffer();', guard, trap, 'LABEL_6:', 'ext_objc_release(a1: v3);']
        self.rows = []
        for pc, raw, guard_line, lines in ((0x248b8b244, 'df87d215', 3, [10, 11]),
                                           (0x248b8b29c, 'c987d215', 8, [])):
            self.rows.extend([
                [pc-12, 'd0071eca', 'eor', 'x16, x30, x30, lsl #1', pc-12, [guard_line]],
                [pc-8, '5000f0b6', 'tbz', f'x16, #0x3e, #{pc:#x}', pc-8, [guard_line]],
                [pc-4, '208e38d4', 'brk', '#0xc471', pc-4, [guard_line+1]],
                [pc, raw, 'b', '#0x25002d1c0', pc, lines],
            ])
        self.direct = {0x248b8b244: [11], 0x248b8b29c: []}

    def resolve(self):
        return merged_exits(self.code, self.rows, 0x25002d1c0, 'ext_objc_release', self.direct)

    def test_label_is_not_the_callee_line(self):
        group = self.resolve()
        self.assertEqual(group['local_line'], 11)
        first, second = group['paths']
        self.assertEqual(first['continuation'], [5, 10, 11])
        self.assertEqual(second['continuation'], [10, 11])
        self.assertEqual(second['branch_anchors'], [])

    def test_both_levels_of_else_are_skipped(self):
        code = ['if ( a )', '{', 'if ( b )', '{', 'break_if_bad();', '}', 'else', '{',
                'outer_a();', '}', '}', 'else', '{', 'outer_b();', '}', 'cleanup();']
        self.assertEqual(continuation(code, 5), (16, [6, 11, 16]))
        self.assertEqual(continuation(code, 9), (16, [10, 11, 16]))
        self.assertEqual(continuation(code, 14), (16, [15, 16]))

    def test_matching_callee_but_wrong_continuation(self):
        # An early return on the otherwise unanchored path must defeat the
        # correlation even when the anchored peer can still jump to the call.
        self.code.insert(9, 'return;')
        self.direct[0x248b8b244] = [12]
        self.rows[3][-1] = [11, 12]
        with self.assertRaisesRegex(ValueError, 'does not corroborate'):
            self.resolve()

    def test_wrong_or_missing_label_on_peer_path(self):
        self.code[4] = 'return;'
        with self.assertRaisesRegex(ValueError, 'does not corroborate'):
            self.resolve()
        self.code[4] = 'goto LABEL_3;'
        with self.assertRaisesRegex(ValueError, 'missing or backward'):
            self.resolve()

    def test_duplicate_names_and_lost_peer(self):
        self.code.append('ext_objc_release(a1: v4);')
        with self.assertRaisesRegex(ValueError, 'unique anchored'):
            self.resolve()
        self.code.pop()
        self.direct[0x248b8b244] = []
        with self.assertRaisesRegex(ValueError, 'unique anchored'):
            self.resolve()

    def test_bytes_disagree_with_saved_assembly(self):
        for i, replacement in ((5, '7000f0b6'), (6, '200020d4'), (7, 'c987d295'), (7, 'ca87d215')):
            with self.subTest(index=i, replacement=replacement):
                old = self.rows[i][1]
                self.rows[i][1] = replacement
                with self.assertRaises(ValueError):
                    self.resolve()
                self.rows[i][1] = old

    def test_changed_guard_or_borrowed_anchor(self):
        self.rows[5][-1] = [3]
        with self.assertRaisesRegex(ValueError, 'guard anchors'):
            self.resolve()
        self.rows[5][-1] = [8]
        self.rows[5][-2] -= 4
        with self.assertRaisesRegex(ValueError, 'exit instruction'):
            self.resolve()

    def test_competing_incoming_edge(self):
        self.rows.append([0x248b8b28c, '04000014', 'b', '#0x248b8b29c', 0x248b8b28c, [7]])
        with self.assertRaisesRegex(ValueError, 'other branch into exit'):
            self.resolve()

    def test_additional_call_to_stub_is_ambiguous(self):
        self.rows.append([0x248b8b28c, 'cd87d295', 'bl', '#0x25002d1c0', 0x248b8b28c, [7]])
        with self.assertRaisesRegex(ValueError, 'other transfer'):
            self.resolve()


@unittest.skipUnless(os.environ.get('METAL_26B131_TAIL_ARCHIVE'), 'requires Instruction-maps-20261214')
class ArchiveTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.archive = Path(os.environ['METAL_26B131_TAIL_ARCHIVE'])
        cls.files = compare(cls.archive)

    def test_exact_sites_and_export_lines(self):
        rows = list(csv.DictReader(io.StringIO(self.files['recovered.tsv'].decode()), delimiter='\t'))
        self.assertEqual(len(rows), 11)
        self.assertEqual({int(r['pc'], 0): int(r['line']) for r in rows}, {
            0x193f9e4bc: 59149, 0x248590340: 426539, 0x248b6ccdc: 2172034,
            0x248b6ce7c: 2172162, 0x248b7ab48: 2185480, 0x248b85b04: 2197408,
            0x248b85b3c: 2197408, 0x248b8b29c: 2204446, 0x248b943cc: 2212537,
            0x248b94404: 2212537, 0x248b9443c: 2212537,
        })
        for r in rows:
            with (self.archive/'Decompiled'/r['image']/'pseudocode.c').open('rb') as stream:
                stream.seek(int(r['offset']))
                self.assertIn(r['callee']+'(', stream.readline().decode())

    def test_coverage_and_multiple_direct_lines(self):
        report = json.loads(self.files['report.json'])
        totals = report['totals']
        self.assertEqual((totals['wrappers'], totals['direct_sites'], totals['resolved_sites']), (4330, 4508, 4519))
        self.assertEqual(totals['merged_statements'], 8)
        rows = list(csv.DictReader(io.StringIO(self.files['tails.tsv'].decode()), delimiter='\t'))
        self.assertEqual(len({(r['image'], r['pc']) for r in rows}), 4519)
        self.assertEqual(sum(len(json.loads(r['lines'])) for r in rows), 4525)
        self.assertEqual({r['pc']: json.loads(r['direct_local_lines']) for r in rows
                          if len(json.loads(r['direct_local_lines'])) > 1}, {
            '0x193ff862c': [10, 15, 24, 27, 30], '0x19407229c': [7, 10], '0x193f36118': [7, 10],
        })
        for r in rows:
            if r['kind'] == 'direct':
                self.assertEqual(r['local_lines'], r['direct_local_lines'])
            else:
                self.assertEqual(r['direct_local_lines'], '[]')
                self.assertEqual(len(json.loads(r['local_lines'])), 1)
