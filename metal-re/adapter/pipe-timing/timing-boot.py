#!/usr/bin/python3
"""Stage the verified Tahoe timing observer and restore the previous Stage 4 profile."""
import argparse
import datetime
import hashlib
import os
from pathlib import Path
import plistlib
import subprocess
import tempfile


HERE = Path(__file__).resolve().parent
OC = Path('/Volumes/OPENCORE/EFI/OC')
DISK = '37CB4B3C-8707-4643-BD84-0560461E24B0'
BASE = 'config.windowserver-metal.plist'
TRIAL = 'config.pipe-timing.plist'
NAME = 'IntelGtPipeTiming'
BUNDLE = NAME + '.kext'
PROFILES = {
    BASE: '060843131fbf3b822e3c033438a86bb93d0b11326a14306f3874097bbf67935d',
    TRIAL: '545b1bed7729b812a2750ae5d5bbcd25a89f449acf502d4c0ec65fd9076b9014',
}
FILES = {
    'Contents/MacOS/' + NAME: '5264b88031cc66e7dd62473ae91152e6fd47671bff582c72eb7a6386a099113b',
    'Contents/Info.plist': '9cc9a7a82edffc806e0f0f4716a8715ac38e242dddafaef26240407820283995',
}


def check(condition, message):
    if not condition:
        raise SystemExit(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def verified(path, expected):
    check(path.is_file() and not path.is_symlink(), f'Missing or unexpected file {path}')
    data = path.read_bytes()
    check(digest(data) == expected, f'Unexpected SHA-256 for {path}')
    return data


def create(path, data):
    with path.open('xb') as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    verified(path, digest(data))


def volume():
    if not OC.is_dir():
        subprocess.run(['/usr/sbin/diskutil', 'mount', DISK], check=True, timeout=20)
    info = plistlib.loads(subprocess.check_output(['/usr/sbin/diskutil', 'info', '-plist', str(OC.parents[1])]))
    check(info.get('DiskUUID') == DISK and info.get('MountPoint') == str(OC.parents[1]),
          'Unexpected OpenCore partition')


def candidate(base):
    check(digest(base) == PROFILES[BASE], 'Unexpected source profile')
    config = plistlib.loads(base)
    entries = config['Kernel']['Add']
    entries.append(dict(entries[-1], BundlePath=BUNDLE, ExecutablePath='Contents/MacOS/' + NAME,
                        Comment='Read-only Tiger Lake pipe A timing observation'))
    data = plistlib.dumps(config, sort_keys=False)
    check(digest(data) == PROFILES[TRIAL], 'Generated profile differs from the ocvalidate-checked copy')
    return data


def check_bundle(bundle):
    for name, expected in FILES.items():
        verified(bundle / name, expected)


def check_stage(oc):
    base = verified(oc / BASE, PROFILES[BASE])
    data = verified(oc / TRIAL, PROFILES[TRIAL])
    check(data == candidate(base), 'Profile mismatch')
    check_bundle(oc / 'Kexts' / BUNDLE)
    verified(oc / 'Kexts/IntelGtAccelFullMetal.kext/Contents/MacOS/IntelGtAccel',
             'bb11a99010f761a9180aceac6a8a48ae8754ea9ffe01726ef52dcceb58d91006')
    verified(oc / 'Kexts/IntelGtDisplayLink.kext/Contents/MacOS/IntelGtDisplayLink',
             'b9291ce3b909ca18b9db1ec84994368d21eec1cbd05c9ed431923593ad5630de')
    for entry in plistlib.loads(data)['Kernel']['Add']:
        if entry['Enabled']:
            for key in ('PlistPath', 'ExecutablePath'):
                path = oc / 'Kexts' / entry['BundlePath'] / entry[key]
                check(not entry[key] or path.is_file(), f'Missing enabled extension file {path}')


def prepare(oc, source):
    base = verified(oc / BASE, PROFILES[BASE])
    verified(oc / 'config.plist', PROFILES[BASE])
    data = candidate(base)
    check_bundle(source)
    dest = oc / 'Kexts' / BUNDLE
    if not dest.exists():
        with tempfile.TemporaryDirectory(dir=oc / 'Kexts', prefix='pending-') as tmp:
            staged = Path(tmp) / BUNDLE
            for name, expected in FILES.items():
                (staged / name).parent.mkdir(parents=True, exist_ok=True)
                create(staged / name, verified(source / name, expected))
            check_bundle(staged)
            staged.rename(dest)
    if not (oc / TRIAL).exists():
        create(oc / TRIAL, data)
    check_stage(oc)
    print('Verified staged timing observer and profile', PROFILES[TRIAL])


def switch(oc, target):
    old = BASE if target == TRIAL else TRIAL
    active = oc / 'config.plist'
    before = verified(active, PROFILES[old])
    after = verified(oc / target, PROFILES[target])
    if target == TRIAL:
        check_stage(oc)
    saved = oc / ('config.plist.bak-' + datetime.datetime.now().strftime('%Y%m%d-%H%M%S'))
    create(saved, before)
    print('backup', saved, flush=True)
    with tempfile.TemporaryDirectory(dir=oc, prefix='switch-') as tmp:
        pending = Path(tmp) / 'config.plist'
        create(pending, after)
        verified(saved, PROFILES[old])
        verified(active, PROFILES[old])
        os.replace(pending, active)
    os.sync()
    verified(active, PROFILES[target])
    print('Selected', target, PROFILES[target])


def scanline_rate(entry, frames, elapsed, vblank_start):
    # Linux v6.12 intel_vblank.c lines 25-42 and 193-229. On TGL DP the
    # frame counter increments at vblank start, where PIPEDSL reads start-1.
    # Express both endpoints relative to that boundary before subtracting.
    check(entry.get('PipeTimingClockVerdict') == 0, 'Unconfirmed DP clock and scanline convention')
    total = entry.get('PipeTimingVTotal')
    first, last = entry.get('PipeTimingFirstLine'), entry.get('PipeTimingLastLine')
    check(type(total) is int and type(vblank_start) is int and 1080 <= vblank_start < total <= 65536,
          'Invalid vblank start for the 1080-line observer')
    check(all(type(line) is int and 0 <= line < total for line in (first, last)), 'Missing or invalid scanline')
    start_phase = (first + 1 - vblank_start) % total
    end_phase = (last + 1 - vblank_start) % total
    lines = frames * total + end_phase - start_phase
    return lines * 10**9 / (elapsed * total)


def report(raw, vblank_start=None):
    entries = plistlib.loads(raw) if raw.strip() else []
    check(len(entries) == 1, 'No unique timing observer on this boot')
    entry = entries[0]
    for key in sorted(entry):
        if key.startswith('PipeTiming'):
            print(key, entry[key])
    check(entry.get('PipeTimingState') == 'sampled' and entry.get('PipeTimingSamples') == 9,
          'No complete advancing frame count')
    first, last = entry.get('PipeTimingFirstFrame'), entry.get('PipeTimingLastFrame')
    check(all(type(n) is int and -(1 << 31) <= n < (1 << 32) for n in (first, last)),
          'Missing or invalid frame counter')
    frames = (last - first) & 0xffffffff
    elapsed = entry.get('PipeTimingElapsedNS')
    check(type(elapsed) is int and 400000000 <= elapsed <= 8000000000 and 0 < frames <= 8 * 512,
          'Invalid counter interval')
    rate = (frames * 10**12 + elapsed // 2) // elapsed
    check(entry.get('PipeTimingCounterMilliHz') == rate, 'Frame count and published rate disagree')
    print('Whole-frame counter %.3f Hz (one frame spans %.3f Hz)' % (rate / 1000, 10**9 / elapsed))
    if 'PipeTimingModeHz16_16' in entry:
        h, v, clock = (entry.get('PipeTiming' + k) for k in ('HTotal', 'VTotal', 'PixelKHz'))
        check(entry.get('PipeTimingClockVerdict') == 0 and all(type(x) is int and x > 0 for x in (h, v, clock)),
              'Incomplete mode clock data')
        mode = (clock * 1000 * 65536 + h * v // 2) // (h * v)
        check(entry['PipeTimingModeHz16_16'] == mode, 'Mode clock and published rate disagree')
        print('Calculated mode rate %.3f Hz' % (mode / 65536))
    if vblank_start is not None:
        hz = scanline_rate(entry, frames, elapsed, vblank_start)
        print('Scanline-adjusted estimate %.3f Hz assuming vblank starts at line %d' % (hz, vblank_start))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    actions = parser.add_subparsers(dest='action', required=True)
    for name in ('prepare', 'select', 'restore'):
        actions.add_parser(name)
    reading = actions.add_parser('report')
    reading.add_argument('--record', type=Path, help='Read a saved ioreg -ar -c IntelGtPipeTiming -d1 plist')
    reading.add_argument('--vblank-start', type=int, help='Assumed start in lines for optional DP scanline correction')
    args = parser.parse_args()
    if args.action == 'report':
        data = args.record.read_bytes() if args.record else subprocess.check_output(
            ['/usr/sbin/ioreg', '-ar', '-c', NAME, '-d', '1'])
        report(data, args.vblank_start)
    else:
        volume()
        if args.action == 'prepare':
            prepare(OC, HERE / 'build' / BUNDLE)
        else:
            switch(OC, TRIAL if args.action == 'select' else BASE)
