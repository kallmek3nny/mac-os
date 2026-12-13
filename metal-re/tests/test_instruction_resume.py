"""Interrupted gzip exports retain only complete records matching the new selection."""

import gzip
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from instruction_map import saved_prefix


class ResumeTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.path = Path(tmp.name) / 'prefix.jsonl.gz'
        self.header = dict(format='metal-map-v1', sha256='123', arch='arm64', sections=[],
                           scope='selected', selected=2, available=4, ida='9.4', capstone='5', columns=[])
        self.first = dict(entry=12, rows=[], code=['return 1;'])
        payload = '\n'.join(map(json.dumps, (self.header, self.first))) + '\n{"entry":24,"rows":['
        self.path.write_bytes(gzip.compress(payload.encode())[:-8])

    def test_torn_stream(self):
        self.assertEqual(list(saved_prefix(self.path, self.header, [12, 24])), [self.first])

    def test_changed_image(self):
        with self.assertRaisesRegex(ValueError, 'different sha256'):
            list(saved_prefix(self.path, dict(self.header, sha256='456'), [12, 24]))

    def test_changed_function_list(self):
        with self.assertRaisesRegex(ValueError, 'function order'):
            list(saved_prefix(self.path, self.header, [13, 24]))
