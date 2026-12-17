"""Check the offline listing index on high addresses, alternatives and partial exports."""

from collections import Counter
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import metal_corpus as corpus
from metal_listings import export_rows
from metal_retry import script_targets


class ExportTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.folder = self.root/'IOGPU'
        self.image = self.root/'test.macho'
        self.image.write_bytes(b'fixture')
        self.key = corpus.digest(self.image)
        self.inputs = self.root/'inputs.json'
        self.inputs.write_text(json.dumps({self.key: [self.image.name]}))
        self.entry = 0xfffffe000a6f9438
        out = export_rows([(1, self.entry, 'first', 'base', ['// à', 'JUMPOUT(7);']),
                           (2, self.entry, 'ret', 'retry', ['return 0;']),
                           (3, self.entry+4, 'ret', 'base', ['return 0;'])], self.folder, 'arm64', self.key)
        (self.folder/'failures.tsv').write_bytes(b'')
        hashes = {f.name: corpus.digest(f) for f in self.folder.iterdir()}
        (self.folder/'maps.json').write_text(json.dumps(dict(**out, maps=[dict(scope='all-functions')], sha256=hashes)))
        self.index = self.root/'catalog'

    def test_uint64_lookup_and_tamper(self):
        with patch.object(corpus, 'sections', return_value=('arm64', [(10,18,0,'text')])):
            totals = corpus.catalog(self.inputs, self.index, [self.folder])
        self.assertEqual((totals['entries'], totals['listings'], totals['only_jumpout']), (2,3,0))
        db = self.index/'listings.sqlite'
        records = corpus.lookup(db, 'IOGPU', self.entry)
        self.assertEqual([r['code'][0] for r in records], ['return 0;', '// à'])
        self.assertEqual(records[1]['line'], 4)
        with self.assertRaisesRegex(ValueError, 'no listing'):
            corpus.lookup(db, 'IOGPU', 0xa6f9438)
        f = self.folder/'pseudocode.c'
        f.write_bytes(f.read_bytes().replace(b'return 0;', b'return 1;'))
        with self.assertRaisesRegex(ValueError, 'changed pseudocode'):
            corpus.lookup(db, 'IOGPU', self.entry)

    def test_no_unaccounted_or_duplicate_image(self):
        with self.assertRaisesRegex(ValueError, 'unmatched'):
            corpus.catalog(self.inputs, self.index, [])
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            corpus.catalog(self.inputs, self.index, [self.folder, self.folder])

    def test_omitted_last_record(self):
        table = self.folder/'functions.tsv'
        table.write_bytes(b''.join(table.read_bytes().splitlines(True)[:-1]))
        with self.assertRaisesRegex(ValueError, 'unindexed'):
            list(corpus.checked_rows(self.folder, self.key, 'arm64'))

    def test_failure_must_have_same_entry_replacement(self):
        errors, counts = [], Counter()
        failed = dict(error='failed', rows=[])
        recovered = dict(code=['return;'], name='retry')
        streams = [[(8, 'base', failed), (12, 'base', failed)], [(4, 'new', recovered), (8, 'new', recovered)]]
        self.assertEqual([r[1] for r in corpus.merged(streams, errors, counts)], [4,8])
        self.assertEqual([r[-1] for r in errors], ['same-entry retry', 'unresolved'])

    def test_indexed_evidence_export_accepted_and_incomplete_rejected(self):
        indexed = self.root/'Compiler'
        out = export_rows([(1, self.entry, 'fn', 'base', ['return 0;'])], indexed, 'arm64', self.key)
        (indexed/'evidence.json').write_text(json.dumps(dict(sha256=self.key, export=out, no_listing=0)))
        with patch.object(corpus, 'sections', return_value=('arm64', [(10, 18, 0, 'text')])):
            totals = corpus.catalog(self.inputs, self.index, [], indexed=[indexed])
        self.assertEqual((totals['images'], totals['entries'], totals['listings']), (1, 1, 1))
        (indexed/'evidence.json').write_text(json.dumps(dict(sha256=self.key, export=out, no_listing=1)))
        with patch.object(corpus, 'sections', return_value=('arm64', [(10, 18, 0, 'text')])):
            with self.assertRaisesRegex(ValueError, 'incomplete indexed'):
                corpus.catalog(self.inputs, self.root/'cat2', [], indexed=[indexed])

    def test_script_table_end_and_signed_offsets(self):
        raw = bytes.fromhex('fcffffff')*35
        self.assertEqual(script_targets(raw, 200, 200, 35, 340, {196}), {196})
        for base, end, heads in [(204,340,{196}), (200,344,{196}), (200,340,{197})]:
            with self.assertRaises(ValueError):
                script_targets(raw, 200, base, 35, end, heads)
