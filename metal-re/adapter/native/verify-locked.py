#!/usr/bin/env python3
"""Run the offscreen Metal regressions as the console user, even while locked.

Run from an SSH login with `launchctl asuser` in the user's Aqua session.
Neither the user's desktop nor the physical lock screen is saved. Only the
synthetic test page, fixed map region, and scalar counters go into the report.
"""
import argparse
import csv
import os
from pathlib import Path
import plistlib
import re
import runpy
import subprocess
import sys
import time


METRICS = (
    ('DisplayPipePresented', 'presentations'), ('Render3DPasses', 'render_passes'),
    ('ComputeShaders', 'compute_shaders'), ('SubmitRejects', 'rejects'),
    ('ExecFails', 'execution_failures'), ('AllocFails', 'allocation_failures'),
    ('BackingUnmapErrors', 'unmap_failures'), ('BackingPrepareErrors', 'prepare_failures'),
    ('BackingCompleteErrors', 'completion_failures'), ('TotalSkippedDraws', 'skipped_draws'),
    ('ScaledTextures', 'scaled_textures'), ('PairedPlaneReads', 'paired_plane_reads'),
    ('PairedPlaneBytes', 'paired_plane_bytes'),
    ('BackingPrepared', 'backing_prepared'), ('BackingCompleted', 'backing_completed'),
    ('DisplayPipePresentFails', 'presentation_failures'),
    ('DisplayPipeTimed', 'timed_presentations'), ('DisplayPipeWaitTicks', 'present_wait_ticks'),
    ('DisplayPipeCopyTicks', 'present_copy_ticks'), ('DisplayPipeRunTicks', 'present_run_ticks'),
    ('DisplayPipePresentTicks', 'present_total_ticks'),
)
ERROR_COUNTERS = {'SubmitRejects', 'ExecFails', 'AllocFails', 'BackingUnmapErrors',
                  'BackingPrepareErrors', 'BackingCompleteErrors', 'TotalSkippedDraws', 'ScaledTextures',
                  'DisplayPipePresentFails'}


def changes(before, after, *, paired=False):
    # Older drivers lack some diagnostics. Keep their CSV cells empty,
    # but fail a disappearing counter or a reset during a measurement.
    delta = {}
    failed = False
    for key, _ in METRICS:
        a, b = before.get(key), after.get(key)
        value = None if a is None or b is None else b - a
        delta[key] = value
        if value is None:
            failed |= a != b or key in ('DisplayPipePresented', 'Render3DPasses', 'ComputeShaders',
                                        'SubmitRejects', 'ExecFails', 'AllocFails')
        else:
            failed |= value < 0 or (key in ERROR_COUNTERS and value != 0)
    # Legacy builds can still check pixels. Once the driver publishes either
    # counter, a fallback to two independent reads must be visible to the test.
    if paired:
        reads, size = delta['PairedPlaneReads'], delta['PairedPlaneBytes']
        if reads is not None or size is not None:
            failed |= not (reads and size)
    return delta, failed


def locked():
    data = subprocess.check_output(['ioreg', '-a', '-n', 'Root', '-d', '1'], timeout=5)
    users = plistlib.loads(data).get('IOConsoleUsers', [])
    return any(u.get('CGSSessionScreenIsLocked') and u.get('kCGSessionLoginDoneKey')
               for u in users)


def sustained_minute(log, minimum):
    # The registry counter outside the process also covers startup and teardown.
    # Check the exact measurement window and each bin against the probe itself.
    totals = re.findall(r'^Wake ([0-9]+\.[0-9]+)s: presented=(\d+) flips=(\d+) execution failures=0$', log, re.M)
    bins = re.findall(r'^Window (\d+)\.\.(\d+) s: (\d+) presentations,', log, re.M)
    if len(totals) != 1 or len(bins) != 6:
        return False
    seconds, frames, flips = totals[0]
    if not 60 <= float(seconds) < 61 or int(flips) < int(frames):
        return False
    for i, (start, end, count) in enumerate(bins):
        if (int(start), int(end)) != (10*i, 10*(i+1)) or int(count) < 10*minimum:
            return False
    return sum(int(count) for _, _, count in bins) == int(frames)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path, help='new private directory for this run')
    parser.add_argument('--bin', type=Path, default=Path('build'), help='directory with the four verify-* executables')
    parser.add_argument('--rounds', type=int, default=1, choices=range(1, 61), metavar='1..60')
    maps = parser.add_mutually_exclusive_group()
    maps.add_argument('--skip-map', action='store_true', help='omit the map request for offline testing')
    maps.add_argument('--map-frames', action='store_true', help='also verify projected motion across five MapKit snapshots')
    parser.add_argument('--deep-compute', action='store_true', help='check standalone 3D dispatches through 4096 layers')
    parser.add_argument('--web-frames', action='store_true', help='compare flat and composited WebKit scroll snapshots')
    parser.add_argument('--array-views', action='store_true', help='verify independent 2D layer selection and attachment writes')
    parser.add_argument('--array-transfers', action='store_true', help='check layer selection in clear-only passes and copies')
    parser.add_argument('--two-plane-video', action='store_true', help='compare separate padded textures and a two-plane P010 IOSurface')
    parser.add_argument('--plane-uploads', action='store_true', help='inspect both P010 planes after each Metal replaceRegion call')
    parser.add_argument('--plane-rows', action='store_true', help='verify pitched subregion writes through locked IOSurface planes')
    parser.add_argument('--plane-blits', action='store_true', help='verify Metal buffer copies into both planes of a P010 surface')
    parser.add_argument('--plane-readback', action='store_true', help='check both plane reads against direct IOSurface writes')
    parser.add_argument('--plane-system-readback', action='store_true', help='diagnose native Metal getBytes on the same independent inputs')
    parser.add_argument('--wake-fps', type=float, metavar='MIN',
                        help='also wake the locked display and require this many actual presentations per second')
    parser.add_argument('--wake-minute', action='store_true',
                        help='require --wake-fps over a full minute and in each of six 10-second windows')
    args = parser.parse_args()
    if args.wake_minute and args.wake_fps is None:
        parser.error('--wake-minute requires --wake-fps MIN')
    if args.wake_fps is not None and not 0 < args.wake_fps <= 240:
        parser.error('choose a rate above zero through 240 FPS')
    if os.geteuid() == 0 or os.stat('/dev/console').st_uid != os.geteuid():
        parser.error('run as the logged-in console user')
    if not locked():
        parser.error('no locked GUI session; refusing to put a test window on an active desktop')
    bins = args.bin.resolve()
    for name in ('compositor', 'layer-scroll', 'web-surfaces', 'atlas'):
        if not os.access(bins / ('verify-' + name), os.X_OK):
            parser.error('missing executable: verify-' + name)
    directory = args.output.resolve()
    directory.mkdir(mode=0o700)
    sample = runpy.run_path(str(Path(__file__).with_name('sample-native.py')))
    names = sample['COUNTERS']
    read = sample['sample']
    failures = 0
    with (directory / 'results.csv').open('x', encoding='ascii', newline='') as report:
        writer = csv.writer(report)
        writer.writerow(('epoch', 'test', 'exit', 'seconds', *(name for _, name in METRICS)))

        def run(label, program, *cmd):
            nonlocal failures
            if not locked():
                raise SystemExit('console unlocked; stopped before next test')
            before = dict(zip(names, read()))
            t0 = time.monotonic()
            # The minute probe waits for its 61-second caffeinate assertion.
            long_wake = cmd[0] == '--wake-minute'
            timeout = 115 if cmd[0] == '--map-frames' else (80 if long_wake else 60)
            log = directory / (label + '.log')
            with log.open('x') as capture:
                try:
                    status = subprocess.run([bins / ('verify-' + program), *cmd], cwd=directory,
                                            stdout=capture, stderr=subprocess.STDOUT, timeout=timeout).returncode
                except subprocess.TimeoutExpired:
                    status = 124
            seconds = round(time.monotonic() - t0, 3)
            after = dict(zip(names, read()))
            paired = cmd in (('--two-plane-video',), ('--plane-rows',), ('--plane-blits',),
                             ('--plane-readback',), ('--plane-system-readback',))
            delta, changed = changes(before, after, paired=paired)
            if status == 0 and cmd[0] in ('--plane-readback', '--plane-system-readback'):
                evidence = log.read_text(errors='replace')
                expected = 'Checked' if cmd[0] == '--plane-readback' else 'System'
                if (f'{expected} plane readback: 66 checked regions' not in evidence or
                        '33177600 exact pixels' not in evidence):
                    print(label, 'missing plane readback or rendered pixel evidence', flush=True)
                    status = 7
            if long_wake and status == 0 and not sustained_minute(log.read_text(errors='replace'), args.wake_fps):
                print(label, 'incomplete presentation evidence or a 10-second window below target', flush=True)
                status = 9
            writer.writerow((round(time.time(), 3), label, status, seconds, *delta.values()))
            report.flush()
            os.fsync(report.fileno())
            print(label, 'exit', status, 'seconds', seconds, 'system deltas', delta, flush=True)
            if cmd[0] in ('--wake-active', '--wake-minute'):
                if not delta['DisplayPipePresented']:
                    changed = True
                timed = delta['DisplayPipeTimed']
                # The driver publishes cumulative timing samples in batches.
                # A live presentation counter may include a partial batch.
                if timed and timed > 0:
                    ms = {key: round(delta[key] / timed / 1e6, 3) for key in delta
                          if key.endswith('Ticks') and delta[key] is not None}
                    print(label, timed, 'timed presentations, mean ms:', ms, flush=True)
            if status < 0 or status == 124:
                raise SystemExit('test crashed or timed out; stopped before retrying')
            if status or changed:
                failures += 1
            return status

        for i in range(args.rounds):
            name = f'{i:02d}-'
            if args.wake_fps is not None:
                run(name + 'wake', 'compositor', '--wake-minute' if args.wake_minute else '--wake-active', str(args.wake_fps))
            image = directory / (name + 'web.png')
            mode = '--scroll-flat' if i % 2 else '--scroll'
            if run(name + 'web', 'compositor', mode, image) == 0:
                run(name + 'layers', 'layer-scroll', image)
            if args.web_frames:
                run(name + 'web-frames', 'compositor', '--web-frames')
            run(name + 'surface', 'web-surfaces', '180')
            run(name + 'planes', 'atlas', '--planes')
            if args.array_views:
                run(name + 'array-views', 'atlas', '--array-views')
            if args.array_transfers:
                run(name + 'array-transfers', 'atlas', '--array-transfers')
            if args.two_plane_video:
                run(name + 'padded-video', 'web-surfaces', '--padded-video')
                run(name + 'two-plane-video', 'web-surfaces', '--two-plane-video')
            if args.plane_uploads:
                run(name + 'plane-uploads', 'web-surfaces', '--plane-uploads')
            if args.plane_rows:
                run(name + 'plane-rows', 'web-surfaces', '--plane-rows')
            if args.plane_blits:
                run(name + 'plane-blits', 'web-surfaces', '--plane-blits')
            if args.plane_readback:
                run(name + 'plane-readback', 'web-surfaces', '--plane-readback')
            if args.plane_system_readback:
                run(name + 'plane-system-readback', 'web-surfaces', '--plane-system-readback')
            if args.deep_compute:
                run(name + 'depth', 'atlas', '--deep-compute')
            if not args.skip_map:
                run(name + 'map', 'compositor', '--map-snapshot', directory / (name + 'map.png'))
            if args.map_frames:
                run(name + 'map-frames', 'compositor', '--map-frames')
    print('Checks with errors or system counter changes:', failures)
    return int(failures > 0)


if __name__ == '__main__':
    sys.exit(main())
