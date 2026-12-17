"""Check ownership, helper return propagation and the two AIRNT calling conventions."""

import os
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import compiler_emit_image as emit


@unittest.skipUnless(os.environ.get('METAL_CORPUS_INPUTS'), 'requires archived compiler splices and symbols')
class EmitImageTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.root = Path(os.environ['METAL_CORPUS_INPUTS'])
        cls.report = emit.compare(cls.root)

    def test_dispatch_and_release(self):
        self.assertEqual(self.report['matching_cases'], 80)
        for arch in ('arm64e', 'rosetta'):
            cases = self.report[arch]['cases']
            self.assertEqual({(c['kind'], c['calls'][-1], c['status']) for c in cases}, {
                (0, 'cleanup', emit.STATUS), (0, 'emitExecutableImage', emit.STATUS),
                (1, 'diagnostic', None), (2, 'cleanup', emit.STATUS), (3, 'cleanup', 0)})
            self.assertEqual(sum(c['calls'][-1] == 'cleanup' for c in cases), 48)

    def test_dropped_owner_clear_is_visible(self):
        entry, code, methods = emit.wrapper(self.root, True)
        self.assertEqual(code[32:36], bytes.fromhex('3f0000f9'))
        missing_clear = code[:32] + bytes.fromhex('1f2003d5') + code[36:]
        with patch.object(emit, 'wrapper', return_value=(entry, missing_clear, methods)):
            with self.assertRaisesRegex(ValueError, 'source slot retained'):
                emit.replay(self.root, True)

    def test_changed_rosetta_table(self):
        entry, code, methods = emit.wrapper(self.root, False)
        # Route the executable entry to the valid but incorrect dylib arm.
        redirected = code[:-16] + code[-8:-4] + code[-12:]
        with patch.object(emit, 'wrapper', return_value=(entry, redirected, methods)):
            with self.assertRaisesRegex(ValueError, 'unexpected ownership path'):
                emit.replay(self.root, False)
