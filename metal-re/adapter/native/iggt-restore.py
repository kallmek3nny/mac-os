#!/usr/bin/env python3
"""Restore the original OpenCore configuration before a one-boot driver test.

Called as root from the early boot watchdog, before its display checks. The
original signed bundle stays in place. The request is local to the test host,
never part of the EFI, and is consumed only after a verified read-back.
"""
import hashlib
import os
from pathlib import Path
import plistlib
import re
import stat
import subprocess
import tempfile


ROOT = Path('/var/db/iggt-recovery')
PENDING = ROOT / 'driver-trial.plist'
MOUNT = Path('/Volumes/OPENCORE')
BASE = 'IntelGtAccelNativeTest.kext'
BINARY = 'Contents/MacOS/IntelGtAccel'
NVRAM = '7C436110-AB2A-4BBB-A880-FE41995C9F82'
DESKTOP = ('iggt-agdc=1', 'iggt-ws-sandbox=1')


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def trial_plist(original, name, desktop):
    require(re.fullmatch(r'IntelGtTrial[A-Za-z0-9]{1,16}\.kext', name), 'invalid trial name')
    require(type(desktop) is bool, 'invalid desktop selection')
    data = plistlib.loads(original)
    entries = data['Kernel']['Add']
    driver, = [e for e in entries if e['BundlePath'] == BASE]
    require(driver['Enabled'] is True and driver['ExecutablePath'] == BINARY and
            driver['PlistPath'] == 'Contents/Info.plist', 'unexpected native driver entry')
    require(all(e['BundlePath'].casefold() != name.casefold() for e in entries), 'duplicate trial')
    nvram = data['NVRAM']['Add'][NVRAM]
    args = nvram['boot-args'].split()
    require('iggt-native-test=1' in args and '-v' in args and
            not any(x.startswith(('iggt-ws-sandbox=', 'iggt-agdc=', 'iggt-panel-trial='))
                    for x in args), 'expected disarmed configuration')
    driver['BundlePath'] = name
    if desktop:
        nvram['boot-args'] += ' ' + ' '.join(DESKTOP)
    return plistlib.dumps(data)


def put_config(path, expected, replacement, archive):
    """Retain a verified copy first. Never edit a live plist in place."""
    require(path.is_file() and not path.is_symlink(), 'invalid configuration path')
    require(path.read_bytes() == expected, 'configuration changed')
    with archive.open('xb') as backup:
        backup.write(expected)
        backup.flush()
        os.fsync(backup.fileno())
    require(archive.read_bytes() == expected, 'backup mismatch')
    print('backup:', archive, flush=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, prefix='iggt-', delete=False) as tmp:
        tmp.write(replacement)
        tmp.flush()
        os.fsync(tmp.fileno())
    staged = Path(tmp.name)
    require(staged.read_bytes() == replacement and path.read_bytes() == expected,
            'staging mismatch or concurrent configuration change')
    os.replace(staged, path)
    require(path.read_bytes() == replacement, 'configuration read-back failed')


def restore_config(request, oc, archive):
    safe = request['safe']
    require(digest(safe) == request['safeSHA'], 'baseline digest mismatch')
    trial = trial_plist(safe, request['name'], request['desktop'])
    require(digest(trial) == request['trialSHA'], 'trial digest mismatch')
    binary = oc / 'Kexts' / BASE / BINARY
    require(digest(binary.read_bytes()) == request['driverSHA'], 'original driver changed')
    path = oc / 'config.plist'
    if path.read_bytes() == safe:
        return 'already-safe'
    put_config(path, trial, safe, archive)
    return 'restored'


def checked_info(request, info):
    require(info['DeviceIdentifier'] == request['disk'] and
            info['DiskUUID'] == request['partition'] and info['VolumeName'] == 'OPENCORE',
            'wrong partition')
    point = info.get('MountPoint') or ''
    require(point in ('', str(MOUNT)), 'unexpected mount point')
    return bool(point)


def disk_info(disk):
    return plistlib.loads(subprocess.check_output(
        ['/usr/sbin/diskutil', 'info', '-plist', disk], timeout=10))


def recover(request, boot):
    require(re.fullmatch(r'[0-9A-Fa-f-]{36}', boot) and
            re.fullmatch(r'[0-9A-Fa-f-]{36}', request['from']), 'bad session')
    require(boot != request['from'], 'still on staging boot')
    disk = request['disk']
    require(re.fullmatch(r'disk[0-9]+s[0-9]+', disk), 'invalid disk')
    mounted = checked_info(request, disk_info(disk))
    if not mounted:
        subprocess.run(['/usr/sbin/diskutil', 'mount', disk], check=True, timeout=15)
    try:
        require(checked_info(request, disk_info(disk)) and MOUNT.is_mount(), 'volume unavailable')
        oc = MOUNT / 'EFI/OC'
        require(oc.resolve() == oc, 'invalid OpenCore path')
        archive = Path(tempfile.mkdtemp(prefix='restore-', dir=ROOT))
        result = restore_config(request, oc, archive / 'before.plist')
        os.sync()
        require((oc / 'config.plist').read_bytes() == request['safe'], 'post-sync mismatch')
    finally:
        if not mounted:
            subprocess.run(['/usr/sbin/diskutil', 'unmount', disk], check=True, timeout=15)
    PENDING.rename(archive / 'request.plist')
    print('driver trial', result, 'boot', boot, flush=True)


def main():
    require(os.geteuid() == 0, 'root only')
    directory = ROOT.lstat()
    require(stat.S_ISDIR(directory.st_mode) and directory.st_uid == 0 and
            not directory.st_mode & 0o022, 'unsafe state directory')
    if not os.path.lexists(PENDING):
        return
    st = PENDING.lstat()
    require(stat.S_ISREG(st.st_mode) and st.st_uid == 0 and st.st_nlink == 1 and
            not st.st_mode & 0o077 and st.st_size <= 2**20, 'unsafe request')
    boot = subprocess.check_output(['/usr/sbin/sysctl', '-n', 'kern.bootsessionuuid'],
                                   text=True, timeout=5).strip()
    recover(plistlib.loads(PENDING.read_bytes()), boot)


if __name__ == '__main__':
    main()
