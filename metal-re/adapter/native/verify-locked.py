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
import runpy
import subprocess
import sys
import time


def locked():
    data = subprocess.check_output(['ioreg', '-a', '-n', 'Root', '-d', '1'], timeout=5)
    users = plistlib.loads(data).get('IOConsoleUsers', [])
    return any(u.get('CGSSessionScreenIsLocked') and u.get('kCGSessionLoginDoneKey')
               for u in users)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path, help='new private directory for this run')
    parser.add_argument('--bin', type=Path, default=Path('build'), help='directory with the four verify-* executables')
    parser.add_argument('--rounds', type=int, default=1, choices=range(1, 61), metavar='1..60')
    parser.add_argument('--skip-map', action='store_true', help='omit the map request for offline testing')
    parser.add_argument('--deep-compute', action='store_true', help='check standalone 3D dispatches through 4096 layers')
    parser.add_argument('--web-frames', action='store_true', help='compare flat and composited WebKit scroll snapshots')
    parser.add_argument('--wake-fps', type=float, metavar='MIN',
                        help='also wake the locked display and require this many actual presentations per second')
    args = parser.parse_args()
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
        writer.writerow(('epoch', 'test', 'exit', 'seconds', 'presentations', 'render_passes',
                         'compute_shaders', 'rejects', 'execution_failures', 'allocation_failures'))

        def run(label, program, *cmd):
            nonlocal failures
            if not locked():
                raise SystemExit('console unlocked; stopped before next test')
            before = dict(zip(names, read()))
            t0 = time.monotonic()
            with (directory / (label + '.log')).open('x') as capture:
                try:
                    status = subprocess.run([bins / ('verify-' + program), *cmd], cwd=directory,
                                            stdout=capture, stderr=subprocess.STDOUT, timeout=60).returncode
                except subprocess.TimeoutExpired:
                    status = 124
            seconds = round(time.monotonic() - t0, 3)
            after = dict(zip(names, read()))
            keys = ('DisplayPipePresented', 'Render3DPasses', 'ComputeShaders', 'SubmitRejects',
                    'ExecFails', 'AllocFails')
            delta = [after[k] - before[k] if None not in (before[k], after[k]) else None for k in keys]
            writer.writerow((round(time.time(), 3), label, status, seconds, *delta))
            report.flush()
            os.fsync(report.fileno())
            print(label, 'exit', status, 'seconds', seconds, 'system deltas', dict(zip(keys, delta)), flush=True)
            if status < 0 or status == 124:
                raise SystemExit('test crashed or timed out; stopped before retrying')
            if status or any(v is None or v < 0 for v in delta) or any(delta[-3:]):
                failures += 1
            return status

        for i in range(args.rounds):
            name = f'{i:02d}-'
            if args.wake_fps is not None:
                run(name + 'wake', 'compositor', '--wake-active', str(args.wake_fps))
            image = directory / (name + 'web.png')
            mode = '--scroll-flat' if i % 2 else '--scroll'
            if run(name + 'web', 'compositor', mode, image) == 0:
                run(name + 'layers', 'layer-scroll', image)
            if args.web_frames:
                run(name + 'web-frames', 'compositor', '--web-frames')
            run(name + 'surface', 'web-surfaces', '180')
            run(name + 'planes', 'atlas', '--planes')
            if args.deep_compute:
                run(name + 'depth', 'atlas', '--deep-compute')
            if not args.skip_map:
                run(name + 'map', 'compositor', '--map-snapshot', directory / (name + 'map.png'))
    print('Checks with errors or system counter changes:', failures)
    return int(failures > 0)


if __name__ == '__main__':
    sys.exit(main())
