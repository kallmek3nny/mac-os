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


def report():
    raw = subprocess.check_output(['/usr/sbin/ioreg', '-ar', '-c', NAME, '-d', '1'])
    entries = plistlib.loads(raw) if raw.strip() else []
    check(len(entries) == 1, 'No unique timing observer on this boot')
    entry = entries[0]
    for key in sorted(entry):
        if key.startswith('PipeTiming'):
            print(key, entry[key])
    if 'PipeTimingModeHz16_16' in entry:
        print('Calculated mode rate %.3f Hz' % (entry['PipeTimingModeHz16_16'] / 65536))
    check(entry.get('PipeTimingState') == 'sampled' and entry.get('PipeTimingSamples') == 9,
          'No complete advancing frame count')
    frames = (entry['PipeTimingLastFrame'] - entry['PipeTimingFirstFrame']) & 0xffffffff
    elapsed = entry['PipeTimingElapsedNS']
    check(elapsed > 0 and frames > 0, 'Invalid counter interval')
    rate = (frames * 10**12 + elapsed // 2) // elapsed
    check(entry.get('PipeTimingCounterMilliHz') == rate, 'Frame count and published rate disagree')
    print('Measured pipe A frame rate %.3f Hz' % (rate / 1000))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=('prepare', 'select', 'restore', 'report'))
    action = parser.parse_args().action
    if action == 'report':
        report()
    else:
        volume()
        if action == 'prepare':
            prepare(OC, HERE / 'build' / BUNDLE)
        else:
            switch(OC, TRIAL if action == 'select' else BASE)
