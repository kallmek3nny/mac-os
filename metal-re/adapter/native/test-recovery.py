#!/usr/bin/env python3
"""Replay fault and disconnect sequences without changing the host."""
import importlib.util
import os
from pathlib import Path
import subprocess
import tempfile
import threading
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

    def test_display_requires_a_working_session_and_consistent_counters(self):
        def sample(presented, failed, flips):
            return rec.display_sample(dict(NativeDisplayPipePresented=presented,
                                           NativeDisplayPipePresentFails=failed,
                                           NativeDisplayPipeFlips=flips))
        self.assertIsNone(rec.display_sample({}))
        for values in ((0, 8, 8), (1, None, 10), (1, True, 10), (5, 6, 10), (1, -1, 10)):
            self.assertIsNone(sample(*values))
        self.assertEqual(sample(5, 2, 10), (5, 2, 10))

    def test_idle_panel_flips_and_stale_failures_are_harmless(self):
        for i in range(30):
            self.assertIsNone(self.step(display=(100, 7, 107)))
        for i in range(30):
            self.assertIsNone(self.step(display=(100, 7, 107+i)))
        for i in range(30):
            self.assertIsNone(self.step(display=(101+i, 8+i, 140+2*i)))

    def test_repeated_display_failures_need_fresh_evidence(self):
        for interruption in (dict(display=None), dict(display=(101, 2, 103)),
                             dict(display=(100, 2, 102)), dict(display=(100, 4, 103)),
                             dict(display=(100, 0, 100)), dict(display=(100, 3, 103), locked=False)):
            self.guard = rec.Recovery()
            for i in range(3):
                self.assertIsNone(self.step(display=(100, i, 100+i)))
            self.assertIsNone(self.step(**interruption))
            self.assertIsNone(self.step(display=(100, 5, 105)))
        self.guard = rec.Recovery()
        actions = [self.step(display=(100, i, 100+i)) for i in range(4)]
        self.assertEqual(actions, [None, None, None, 'display-failed'])
        self.assertIsNone(self.step(display=(101, 3, 104)))
        for i in range(4):
            self.assertIsNone(self.step(display=(101, 4+i, 105+i), translator=False))

    def test_display_restart_checks_fresh_sample_lock_and_arm(self):
        sampler = rec.DeviceSampler()
        previous = (100, 3, 103)
        def attempt():
            return rec.return_to_default('A', 'display-failed', 0, 100, 0, sampler=sampler, display=previous)
        with tempfile.TemporaryDirectory() as d, patch.object(rec, 'ROOT', Path(d)), \
                patch.object(rec, 'boot_id', return_value='A'), patch.object(rec, 'event'), \
                patch.object(rec, 'locked', return_value=True) as locked, \
                patch.object(rec.os.path, 'lexists', return_value=False), \
                patch.object(rec.subprocess, 'run') as run:
            arm = Path(d) / 'armed-A'
            arm.touch()
            self.assertFalse(attempt())
            sampler.worker = unittest.mock.Mock()
            sampler.worker.is_alive.return_value = True
            sampler.result = (None, True, 100, 0, previous)
            self.assertFalse(attempt())
            sampler.worker.join.assert_called_once_with(timeout=1)
            sampler.worker.is_alive.return_value = False
            for latest in (None, (101, 3, 104), (100, 0, 100), (100, 4, 102)):
                sampler.result = (None, True, 100, 0, latest)
                self.assertFalse(attempt())
            sampler.result = (None, False, 100, 0, previous)
            self.assertFalse(attempt())
            sampler.result = (None, True, 100, 0, previous)
            locked.return_value = False
            self.assertFalse(attempt())
            locked.return_value = True
            run.assert_not_called()
            self.assertTrue(attempt())
            self.assertFalse(arm.exists())
            self.assertFalse(attempt())
            run.assert_called_once_with(['/sbin/shutdown', '-r', 'now'], check=True, timeout=10)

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

    def test_stuck_gpu_does_not_block_link_or_multiply_workers(self):
        release = threading.Event()
        entered = threading.Event()
        def stuck(name):
            entered.set()
            release.wait(2)
            return {}
        sampler = rec.DeviceSampler()
        with patch.object(rec, 'service', side_effect=stuck) as probe:
            try:
                self.assertIsNone(sampler.take())
                self.assertTrue(entered.wait(1))
                worker = sampler.worker
                actions = []
                for age in (120, 125, 130):
                    self.assertIsNone(sampler.take())
                    self.assertIs(worker, sampler.worker)
                    actions.append(self.step(silence=age, quarantine=None, translator=None))
                self.assertEqual(actions, [None, None, 'lost-link'])
                self.assertEqual(probe.call_count, 1)
            finally:
                release.set()
                sampler.worker.join(2)

    def test_reconnect_and_failed_shutdown_keep_protection(self):
        with tempfile.TemporaryDirectory() as d, patch.object(rec, 'ROOT', Path(d)), \
                patch.object(rec, 'boot_id', return_value='A'), patch.object(rec, 'event'), \
                patch.object(rec, 'locked', return_value=True) as locked, \
                patch.object(rec.os.path, 'lexists', return_value=False) as marker, \
                patch.object(rec.subprocess, 'run') as run:
            arm = Path(d) / 'armed-A'
            arm.touch()
            p = rec.pulse_path('A')
            p.touch()
            stamp = p.stat().st_mtime
            def reboot():
                return rec.return_to_default('A', 'lost-link', stamp, None, None)
            locked.return_value = False
            self.assertFalse(reboot())
            locked.return_value = True
            marker.return_value = True
            self.assertFalse(reboot())
            marker.return_value = False
            os.utime(p, (stamp+5, stamp+5))
            self.assertFalse(reboot())
            run.assert_not_called()
            stamp = p.stat().st_mtime
            run.side_effect = subprocess.CalledProcessError(1, '/sbin/shutdown')
            self.assertFalse(reboot())
            self.assertTrue(arm.is_file())
            run.side_effect = None
            self.assertTrue(reboot())
            self.assertFalse(arm.exists())
            self.assertFalse(reboot())
            self.assertEqual(run.call_count, 2)


if __name__ == '__main__':
    unittest.main()
