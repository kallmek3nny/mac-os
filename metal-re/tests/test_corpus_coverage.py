"""Unit controls for deduplicated multi-map byte and line coverage aggregation."""

import gzip
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import corpus_coverage as cc


class CoverageAccumulatorTests(unittest.TestCase):
    def _write_map(self, path, key, records):
        with gzip.open(path, 'wt', encoding='utf8') as fp:
            fp.write(json.dumps(dict(format='metal-map-v1', sha256=key, scope='selected')) + '\n')
            for rec in records:
                fp.write(json.dumps(rec) + '\n')
            fp.write(json.dumps(dict(totals=dict(functions=len(records)))) + '\n')

    def test_deduplicates_overlapping_maps_and_upgrades_line_status(self):
        key = 'a' * 64
        acc = cc.ImageAccumulator(key, '26B131-arm64e/Metal.macho', [(0x1000, 0x1010, 0, '__TEXT,__text')])
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m1 = root / 'base.jsonl.gz'
            m2 = root / 'retry.jsonl.gz'
            # Entry 0x1000 succeeds without lines (4B); entry 0x1004 fails (4B).
            self._write_map(m1, key, [
                dict(entry=0x1000, code=['return;'], rows=[[0x1000, '90909090', 'nop', '', 0x1000, []]]),
                dict(entry=0x1004, error='failed', rows=[[0x1004, '90909090', 'nop', '', 0x1004, []]]),
            ])
            # Retry supplies lines for 0x1000 and recovers 0x1004 with lines (overlapping 0x1000 must not double count).
            self._write_map(m2, key, [
                dict(entry=0x1000, code=['return;'], rows=[[0x1000, '90909090', 'nop', '', 0x1000, [1]]]),
                dict(entry=0x1004, code=['return;'], rows=[[0x1004, '90909090', 'nop', '', 0x1004, [1]]]),
            ])
            acc.add_map(m1)
            mid = acc.summary()
            self.assertEqual((mid['listing_bytes'], mid['line_bytes'], mid['failed_only_entries']), (4, 0, 1))
            acc.add_map(m2)
            end = acc.summary()
            self.assertEqual((end['listing_bytes'], end['line_bytes'], end['failed_only_entries']), (8, 8, 0))
            self.assertEqual(end['listing_pct'], 50.0)

    def test_rejects_missing_trailer_and_wrong_hash(self):
        key = 'b' * 64
        acc = cc.ImageAccumulator(key, 'test', [(0x1000, 0x1010, 0, '__TEXT,__text')])
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            torn = root / 'torn.jsonl.gz'
            with gzip.open(torn, 'wt', encoding='utf8') as fp:
                fp.write(json.dumps(dict(sha256=key)) + '\n')
            with self.assertRaisesRegex(ValueError, 'trailer'):
                acc.add_map(torn)
            wrong = root / 'wrong.jsonl.gz'
            self._write_map(wrong, 'c' * 64, [])
            with self.assertRaisesRegex(ValueError, 'hash mismatch'):
                acc.add_map(wrong)


if __name__ == '__main__':
    unittest.main()
