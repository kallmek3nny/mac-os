#!/usr/bin/env python3
"""Replay fault and disconnect sequences without changing the host."""
import importlib.util
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch


spec = importlib.util.spec_from_file_location('recovery', Path(__file__).with_name('iggt-recovery.py'))
rec = importlib.util.module_from_spec(spec)
spec.loader.exec_module(rec)


class RecoveryTest(unittest.TestCase):
    def setUp(self):
        self.guard = rec.Recovery()
        self.healthy = dict(age=90, locked=True, silence=5, quarantine=False, translator=True)

    def step(self, **changes):
        return self.guard.step(**dict(self.healthy, **changes))

    def test_unlocked_session_never_reboots(self):
        for _ in range(100):
            self.assertIsNone(self.step(locked=False, silence=400, quarantine=True, translator=False))
        self.assertIsNone(self.step(quarantine=True))

    def test_login_and_multiple_users(self):
        lock = {'kCGSessionLoginDoneKey': True, 'CGSSessionScreenIsLocked': True}
        for sessions, expected in (([], False), ([{}], False), ([lock], True),
                                   ([lock, dict(lock, CGSSessionScreenIsLocked=False)], False)):
            self.assertIs(rec.signed_in_locked({'IOConsoleUsers': sessions}), expected)

    def test_link_grace_and_reconnection(self):
        for seconds in (0, 119, 120, 125, 0, 120, 125):
            self.assertIsNone(self.step(silence=seconds))
        self.assertEqual(self.step(silence=130), 'lost-link')

    def test_quarantine_needs_consecutive_evidence(self):
        for flag in (True, True, False, True, None, True, True):
            self.assertIsNone(self.step(quarantine=flag))
        self.assertEqual(self.step(quarantine=True), 'quarantined')

    def test_translator_recovers_before_shutdown(self):
        actions = [self.step(translator=False) for _ in range(15)]
        self.assertEqual(actions[5], 'restart-translator')
        self.assertEqual(actions[-1], 'translator-offline')
        self.assertEqual(sum(bool(a) for a in actions), 2)
        self.assertIsNone(self.step())
        self.assertIsNone(self.step(translator=False))

    def test_expired_and_missing_readings(self):
        for _ in range(100):
            self.assertIsNone(self.step(age=rec.MAX_SESSION+1, quarantine=True, silence=300))
            self.assertIsNone(self.step(translator=None, quarantine=None))

    def test_only_the_next_boot_consumes_a_request(self):
        with tempfile.TemporaryDirectory() as d, patch.object(rec, 'ROOT', Path(d)), \
                patch.object(rec, 'arm') as arm, patch.object(rec, 'event'):
            rec.queue_next('A', 501)
            rec.consume_next('A')
            arm.assert_not_called()
            rec.consume_next('B')
            rec.consume_next('C')
            arm.assert_called_once_with('B', 501)
            with patch.object(rec.time, 'time', return_value=1):
                rec.queue_next('C', 501)
            rec.consume_next('D')
            self.assertEqual(arm.call_count, 1)


if __name__ == '__main__':
    unittest.main()
