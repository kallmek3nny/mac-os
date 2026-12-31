#!/usr/bin/env python3
"""Exercise the locked-session runner on hosts without Metal or a GUI."""
import contextlib
import csv
import io
from pathlib import Path
import plistlib
import runpy
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import Mock, patch


HERE = Path(__file__).resolve().parent
runner = runpy.run_path(str(HERE / 'verify-locked.py'))
sampler = runpy.run_path(str(HERE / 'sample-native.py'))
changes = runner['changes']
BASE = dict(DisplayPipePresented=12, Render3DPasses=25, ComputeShaders=10,
            SubmitRejects=3, ExecFails=0, AllocFails=0)


def minute_log(counts=(301, 300, 300, 300, 300, 300)):
    log = 'Wake 60.001s: presented=1801 flips=1801 execution failures=0\n'
    return log + ''.join(f'Window {10*i}..{10*(i+1)} s: {n} presentations, {n/10:.2f}/s\n'
                         for i, n in enumerate(counts))


class CounterTests(unittest.TestCase):
    def test_window_evidence(self):
        check = runner['sustained_minute']
        text = minute_log()
        self.assertTrue(check(text, 30))
        for bad in ('', text + text, text.replace('10..20', '0..10'), text.replace('60.001', '59.999'),
                    text.replace('flips=1801', 'flips=1800'), text.replace('failures=0', 'failures=1'),
                    minute_log([301]*6), minute_log([302, 299, 300, 300, 300, 300])):
            self.assertFalse(check(bad, 30))

    def test_old_driver_and_missing_required_fields(self):
        delta, failed = changes(BASE, dict(BASE, Render3DPasses=28))
        self.assertFalse(failed)
        self.assertEqual(delta['Render3DPasses'], 3)
        self.assertIsNone(delta['BackingCompleteErrors'])
        self.assertIsNone(delta['PairedPlaneReads'])
        for key in BASE:
            with self.subTest(key=key):
                missing = BASE.copy()
                del missing[key]
                self.assertTrue(changes(missing, missing)[1])

    def test_monotonic_counters_and_diagnostic_loss(self):
        values = dict.fromkeys((key for key, _ in runner['METRICS']), 5)
        for key in values:
            with self.subTest(key=key):
                missing = dict(values, **{key: None})
                self.assertTrue(changes(values, missing)[1])
                self.assertTrue(changes(missing, values)[1])
                self.assertTrue(changes(values, dict(values, **{key: 4}))[1])
                delta, failed = changes(values, dict(values, **{key: 8}))
                self.assertEqual(delta[key], 3)
                self.assertEqual(failed, key not in ('DisplayPipePresented', 'Render3DPasses',
                                                      'ComputeShaders', 'PairedPlaneReads', 'PairedPlaneBytes',
                                                      'BackingPrepared', 'BackingCompleted', 'DisplayPipeTimed',
                                                      'DisplayPipeWaitTicks', 'DisplayPipeCopyTicks',
                                                      'DisplayPipeRunTicks', 'DisplayPipePresentTicks'))

    def test_paired_read_must_be_observed_when_available(self):
        self.assertFalse(changes(BASE, BASE, paired=True)[1])
        partial = dict(BASE, PairedPlaneReads=5)
        self.assertTrue(changes(partial, dict(partial, PairedPlaneReads=6), paired=True)[1])
        before = dict(partial, PairedPlaneBytes=100)
        self.assertFalse(changes(before, before)[1])
        self.assertTrue(changes(before, before, paired=True)[1])
        for count, size in ((6, 100), (5, 200), (6, 200)):
            after = dict(before, PairedPlaneReads=count, PairedPlaneBytes=size)
            self.assertEqual(changes(before, after, paired=True)[1], count == 5 or size == 100)

    def test_sample_scalars_only(self):
        names = sampler['COUNTERS']
        self.assertEqual(len(names), len(set(names)))
        self.assertTrue({key for key, _ in runner['METRICS']} <= set(names))
        record = dict(NativeSubmissions=15, NativeBackingCompleted=16, NativeBackingPrepared=19,
                      NativePairedPlaneBytes=2**34, NativePairedPlaneReads=7, NativeLastRejectProc='omit',
                       NativePairedPlaneTrials=8, NativePairedPlaneMapActive=True,
                       NativePairedDrawLayout=b'not a scalar', NativeComputeShaders=b'non-numeric')
        with patch.object(subprocess, 'check_output', return_value=plistlib.dumps([record])):
            data = dict(zip(names, sampler['sample']()))
        self.assertEqual(data['BackingCompleted'], 16)
        self.assertEqual(data['BackingPrepared'], 19)
        self.assertEqual(data['PairedPlaneBytes'], 2**34)
        self.assertEqual(data['PairedPlaneReads'], 7)
        self.assertEqual(data['PairedPlaneTrials'], 8)
        self.assertEqual(data['PairedPlaneMapActive'], 1)
        self.assertNotIn('PairedDrawLayout', data)
        self.assertIsNone(data['ComputeShaders'])
        self.assertNotIn('LastRejectProc', data)
        for records in ([], [{}], [record, record]):
            with patch.object(subprocess, 'check_output', return_value=plistlib.dumps(records)):
                with self.assertRaises(RuntimeError):
                    sampler['sample']()


class RunnerTests(unittest.TestCase):
    def invoke(self, *options, timeout=False, unlock=False, error=False, stalled=False, minute=None, maps=False,
               readback=None):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        out = Path(temp.name) / 'result'
        self.report = out / 'results.csv'
        self.calls = []
        record = {'Native' + key: value for key, value in BASE.items()}
        record.update(NativeSubmissions=1, NativeBackingPrepareErrors=0,
                      NativePairedPlaneReads=0, NativePairedPlaneBytes=0,
                      NativeDisplayPipeTimed=0, NativeDisplayPipePresentTicks=0)

        def registry(cmd, timeout):
            if 'Root' in cmd:
                return plistlib.dumps({'IOConsoleUsers': [{'kCGSessionLoginDoneKey': True,
                    'CGSSessionScreenIsLocked': not (unlock and self.calls)}]})
            self.assertIn('IntelGtNativeTest', cmd)
            return plistlib.dumps([record])

        def probe(cmd, **kwargs):
            self.calls.append((cmd[0].name, cmd[1]))
            if cmd[1] in ('--wake-active', '--wake-minute'):
                long_wake = cmd[1] == '--wake-minute'
                self.assertEqual(cmd[2], '30.0')
                self.assertEqual(kwargs['timeout'], 80 if long_wake else 60)
                if not stalled:
                    record['NativeDisplayPipePresented'] += 1801 if long_wake else 166
                    record['NativeDisplayPipeTimed'] += 1792 if long_wake else 160
                    record['NativeDisplayPipePresentTicks'] += record['NativeDisplayPipeTimed'] * 3000000
                if long_wake:
                    kwargs['stdout'].write(minute_log() if minute is None else minute)
            if cmd[1] == '--map-frames':
                self.assertEqual(kwargs['timeout'], 115)
            if timeout:
                raise subprocess.TimeoutExpired(cmd, kwargs['timeout'])
            if cmd[1] in ('--two-plane-video', '--plane-rows', '--plane-blits', '--plane-readback',
                          '--plane-system-readback'):
                record['NativePairedPlaneReads'] += 16
                record['NativePairedPlaneBytes'] += 414709760
            if cmd[1] in ('--plane-readback', '--plane-system-readback'):
                label = 'Checked' if cmd[1] == '--plane-readback' else 'System'
                kwargs['stdout'].write(readback if readback is not None else
                                       f'{label} plane readback: 66 checked regions\n33177600 exact pixels\n')
            if error and len(self.calls) == 1:
                record['NativeBackingPrepareErrors'] += 1
            return subprocess.CompletedProcess(cmd, 0)

        # Mock only the runner's console checks; pathlib still needs the host's os.stat.
        console = Mock()
        console.geteuid.return_value = console.stat.return_value.st_uid = 501
        with patch.dict(runner['main'].__globals__, os=console), \
                patch.object(sys, 'argv', ['verify-locked', str(out), *([] if maps else ['--skip-map']), *options]), \
                patch.object(subprocess, 'check_output', side_effect=registry), \
                patch.object(subprocess, 'run', side_effect=probe), contextlib.redirect_stdout(io.StringIO()):
            return runner['main']()

    def rows(self):
        with self.report.open(newline='', encoding='ascii') as f:
            return list(csv.DictReader(f))

    def test_opt_in_and_csv(self):
        self.assertEqual(self.invoke(), 0)
        self.assertEqual([r['test'] for r in self.rows()], ['00-web', '00-layers', '00-surface', '00-planes'])
        self.assertEqual(self.invoke('--array-views', '--two-plane-video'), 0)
        self.assertEqual(self.calls[4:], [('verify-atlas', '--array-views'),
                                        ('verify-web-surfaces', '--padded-video'),
                                        ('verify-web-surfaces', '--two-plane-video')])
        rows = self.rows()
        self.assertEqual(rows[-1]['paired_plane_reads'], '16')
        self.assertEqual(rows[-1]['paired_plane_bytes'], '414709760')
        self.assertEqual(rows[-2]['paired_plane_reads'], '0')
        self.assertEqual(rows[-1]['completion_failures'], '')
        self.assertEqual(self.invoke('--plane-uploads', '--array-transfers'), 0)
        self.assertEqual(self.calls[4:], [('verify-atlas', '--array-transfers'),
                                        ('verify-web-surfaces', '--plane-uploads')])
        self.assertEqual(self.invoke('--plane-rows', '--plane-blits'), 0)
        self.assertEqual(self.calls[4:], [('verify-web-surfaces', '--plane-rows'),
                                        ('verify-web-surfaces', '--plane-blits')])
        self.assertEqual([r['paired_plane_reads'] for r in self.rows()[-2:]], ['16', '16'])

    def test_system_error_with_successful_probe(self):
        self.assertEqual(self.invoke(error=True), 1)
        self.assertEqual(self.rows()[0]['prepare_failures'], '1')
        self.assertEqual(self.rows()[0]['exit'], '0')

    def test_map_motion_is_explicit_and_does_not_open_a_live_map(self):
        self.assertEqual(self.invoke('--map-frames', maps=True), 0)
        self.assertEqual(self.calls[-2:], [('verify-compositor', '--map-snapshot'),
                                         ('verify-compositor', '--map-frames')])
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            self.invoke('--map-frames')
        self.assertFalse(self.calls)

    def test_plane_readback_requires_independent_cpu_and_gpu_evidence(self):
        self.assertEqual(self.invoke('--plane-readback', '--plane-system-readback'), 0)
        self.assertEqual(self.calls[-2:], [('verify-web-surfaces', '--plane-readback'),
                                          ('verify-web-surfaces', '--plane-system-readback')])
        self.assertEqual([r['paired_plane_reads'] for r in self.rows()[-2:]], ['16', '16'])
        for report in ('', '33177600 exact pixels', 'Checked plane readback: 66 checked regions',
                       'System plane readback: 66 checked regions\n33177600 exact pixels'):
            self.assertEqual(self.invoke('--plane-readback', readback=report), 1)
            self.assertEqual(self.rows()[-1]['exit'], '7')

    def test_slow_window_cannot_hide_in_passing_average(self):
        for report in ('', minute_log([302, 299, 300, 300, 300, 300])):
            self.assertEqual(self.invoke('--wake-fps', '30', '--wake-minute', minute=report), 1)
            self.assertEqual(self.rows()[0]['exit'], '9')

    def test_wake_uses_actual_presentations_and_batched_timings(self):
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            self.invoke('--wake-minute')
        self.assertFalse(self.calls)
        self.assertEqual(self.invoke('--wake-fps', '30', stalled=True), 1)
        self.assertEqual(self.calls[0], ('verify-compositor', '--wake-active'))
        self.assertEqual(self.invoke('--wake-fps', '30', '--wake-minute'), 0)
        self.assertEqual(self.calls[0], ('verify-compositor', '--wake-minute'))
        row = self.rows()[0]
        self.assertEqual(row['presentations'], '1801')
        self.assertEqual(row['timed_presentations'], '1792')
        self.assertEqual(int(row['present_total_ticks']), 1792 * 3000000)

    def test_stops_on_timeout_or_unlock(self):
        with self.assertRaisesRegex(SystemExit, 'timed out'):
            self.invoke(timeout=True)
        self.assertEqual([r['exit'] for r in self.rows()], ['124'])
        with self.assertRaisesRegex(SystemExit, 'unlocked'):
            self.invoke(unlock=True)
        self.assertEqual(len(self.calls), 1)


if __name__ == '__main__':
    unittest.main()
