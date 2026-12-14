#!/usr/bin/env python3
"""Check, select or restore the GA107 capture trial on the MSI GF63."""
import argparse
import datetime
import hashlib
import os
from pathlib import Path
import plistlib
import subprocess
import sys
import tempfile


DISK = '37CB4B3C-8707-4643-BD84-0560461E24B0'
BASE = '2be84c872362a52f6692d561624491a95ae2c6a10bedfe3ad201a565e41de8b7'
TRIAL = '45488e310d3a456489df19d796d06ea732af5ef5fc6cfcb7074c8cd6b76c53d7'
PROFILE = 'config.ga107-capture.plist'
RECOVERY = 'config.before-ga107.plist'
FILES = {
    'NVGa107Probe.kext/Contents/Info.plist': '30c91225f46583beae84598f2031b6d93b749464890acc4b5fc634fe2f75981c',
    'NVGa107Probe.kext/Contents/MacOS/NVGa107Probe': '0cf00f1beed2982ed3b766504b8f6f2355cca73a692a407eb8c6f465994f9ddb',
    'NVVbiosCapture.kext/Contents/Info.plist': 'bc0d73ddc260bfff8799a987f7aa5d2fad6c869cab465a4c842d4430214541eb',
    'NVVbiosCapture.kext/Contents/MacOS/NVVbiosCapture': '77bb2941da70b37f69c681cc711b2d752dcccdfda237ef506ab170a955804b73',
}


def verified(path, expected):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != expected:
        raise ValueError(f'Unexpected contents of {path}')
    return data


def create(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('xb') as stream:
        stream.write(data)
        stream.flush()
        os.fsync(stream.fileno())
    verified(path, hashlib.sha256(data).hexdigest())


def check_kit(kit):
    data = verified(kit / PROFILE, TRIAL)
    for path, digest in FILES.items():
        verified(kit / 'Kexts' / path, digest)
    return data


def prepare(oc, kit):
    base = verified(oc / 'config.plist', BASE)
    trial = check_kit(kit)
    for entry in plistlib.loads(base)['Kernel']['Add']:
        if entry['Enabled']:
            for field in ('PlistPath', 'ExecutablePath'):
                path = oc / 'Kexts' / entry['BundlePath'] / entry[field]
                if entry[field] and not path.is_file():
                    raise ValueError(f'Missing existing driver file {path}')
    # Reject conflicting files before copying any part of either bundle.
    files = {RECOVERY: base, PROFILE: trial}
    for path, digest in FILES.items():
        files['Kexts/' + path] = verified(kit / 'Kexts' / path, digest)
    for path, data in files.items():
        if (oc / path).exists():
            verified(oc / path, hashlib.sha256(data).hexdigest())
    for path, data in files.items():
        if not (oc / path).exists():
            create(oc / path, data)
    check_kit(oc)
    verified(oc / RECOVERY, BASE)
    verified(oc / 'config.plist', BASE)


def switch(oc, restore):
    active = oc / 'config.plist'
    before, after = (TRIAL, BASE) if restore else (BASE, TRIAL)
    current = verified(active, before)
    recovery = verified(oc / RECOVERY, BASE)
    # Recovery remains available if a trial bundle is damaged or missing.
    replacement = recovery if restore else check_kit(oc)
    stamp = datetime.datetime.now().strftime('%Y%m%d-%H%M%S')
    backup = oc / ('config.plist.bak-' + stamp)
    if backup.exists():
        backup = oc / ('config.plist.bak-' + stamp + '-' + before[:8])
    create(backup, current)
    print(f'Backup at {backup}', flush=True)
    with tempfile.NamedTemporaryFile(dir=oc, prefix='ga107-', delete=False) as stream:
        staged = Path(stream.name)
        stream.write(replacement)
        stream.flush()
        os.fsync(stream.fileno())
    try:
        verified(staged, after)
        verified(active, before)
        os.replace(staged, active)
        verified(active, after)
    finally:
        staged.unlink(missing_ok=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=('check', 'prepare', 'select', 'restore'))
    action = parser.parse_args().action
    kit = Path(__file__).resolve().parent
    if action == 'check':
        check_kit(kit)
        print('Verified the capture profile and both observer bundles')
        return
    volume = Path('/Volumes/OPENCORE')
    info = plistlib.loads(subprocess.check_output(['/usr/sbin/diskutil', 'info', '-plist', DISK]))
    if info.get('DiskUUID') != DISK or info.get('MountPoint') != str(volume):
        raise ValueError(f'Mount the OPENCORE partition {DISK} first')
    oc = volume / 'EFI/OC'
    if action != 'restore':
        prepare(oc, kit)
    if action != 'prepare':
        switch(oc, action == 'restore')
    print(f'Completed {action}. Active SHA-256 {hashlib.sha256((oc / "config.plist").read_bytes()).hexdigest()}')


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError, subprocess.SubprocessError) as exc:
        sys.exit(str(exc))
