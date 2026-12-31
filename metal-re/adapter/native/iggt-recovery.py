#!/usr/bin/env python3
"""Boot-scoped recovery for unattended, locked Intel GT hardware tests."""
import argparse
import json
import os
from pathlib import Path
import plistlib
import re
import stat
import subprocess
import sys
import threading
import time


ROOT = Path('/var/db/iggt-recovery')
SHADER = 'system/local.nv3050.iggt-shaderd'
INTERVAL = 5
LINK_TIMEOUT = 120
STARTUP_GRACE = 240
MAX_SESSION = 3 * 3600
READ_ERRORS = (OSError, ValueError, subprocess.SubprocessError, plistlib.InvalidFileException)


def output(*args):
    return subprocess.check_output(args, timeout=4, stderr=subprocess.DEVNULL)


def boot_id():
    value = output('/usr/sbin/sysctl', '-n', 'kern.bootsessionuuid').decode().strip()
    if not re.fullmatch(r'[0-9a-fA-F-]{36}', value):
        raise ValueError('boot identity unavailable')
    return value


def signed_in_locked(root):
    sessions = [s for s in root.get('IOConsoleUsers', []) if s.get('kCGSessionLoginDoneKey')]
    return bool(sessions) and all(s.get('CGSSessionScreenIsLocked') is True for s in sessions)


def locked():
    root = plistlib.loads(output('/usr/sbin/ioreg', '-a', '-n', 'Root', '-d1'))
    return signed_in_locked(root)


def service(name):
    data = plistlib.loads(output('/usr/sbin/ioreg', '-ar', '-c', name, '-d1'))
    return data[0] if len(data) == 1 else {}


def display_sample(native):
    # Flips also include transactions with no presentable surface. Only the
    # driver's explicit failure counter can establish a failed presentation.
    values = tuple(native.get('NativeDisplayPipe' + key) for key in ('Presented', 'PresentFails', 'Flips'))
    if not all(type(v) is int and v >= 0 for v in values):
        return None
    presented, failed, flips = values
    if not presented or presented + failed > flips:
        return None
    return values


class DeviceSampler:
    """Do not let a stuck GPU registry read block lost-link handling."""
    def __init__(self):
        self.worker = None
        self.result = None

    def _sample(self):
        try:
            gt = service('IntelGtBringup')
            native = service('IntelGtNativeTest')
            self.result = (gt.get('GTRcsComputeTimeoutQuarantined'),
                           native.get('NativeTranslatorConnected'),
                           native.get('NativeDisplayPipePresented'), native.get('NativeExecFails'),
                           display_sample(native))
        except READ_ERRORS:
            self.result = None

    def take(self):
        # At most one worker can be blocked. Each completed observation can
        # contribute at most one count to a fault threshold.
        if self.worker is not None and self.worker.is_alive():
            return None
        result = self.result
        self.result = None
        self.worker = threading.Thread(target=self._sample, daemon=True)
        self.worker.start()
        return result

    def confirm_display_failure(self, previous):
        # take() has already launched the next query. Give that one worker a
        # bounded chance to disprove the failure before requesting a restart.
        if self.worker is None or previous is None:
            return False
        self.worker.join(timeout=1)
        if self.worker.is_alive() or self.result is None:
            return False
        _, translator, _, _, current = self.result
        return (translator is True and current is not None and current[0] == previous[0] and
                current[1] >= previous[1] and current[2] >= previous[2])


class Recovery:
    """Count consecutive bad observations; a quiet display is healthy."""
    def __init__(self):
        self.gpu_bad = self.shader_bad = self.link_bad = 0
        self.display_bad = 0
        self.display = None
        self.restarted = False

    def step(self, *, locked, age, silence, quarantine, translator, display=None):
        if not locked or age < 0 or age > MAX_SESSION:
            self.gpu_bad = self.shader_bad = self.link_bad = 0
            self.display_bad = 0
            self.display = None
            return None
        previous, self.display = self.display, display
        # Require new failed requests in each interval. Missing data, a quiet
        # panel, counter reset or any successful frame breaks the sequence.
        if (previous and display and display[0] == previous[0] and
                0 < display[1] - previous[1] <= display[2] - previous[2]):
            self.display_bad += 1
        else:
            self.display_bad = 0
        self.link_bad = self.link_bad + 1 if silence >= LINK_TIMEOUT else 0
        self.gpu_bad = self.gpu_bad + 1 if quarantine is True else 0
        self.shader_bad = self.shader_bad + 1 if translator is False else 0
        if translator is True:
            self.restarted = False
        if self.gpu_bad >= 3:
            return 'quarantined'
        if self.link_bad >= 3:
            return 'lost-link'
        if self.display_bad >= 3 and translator is True:
            return 'display-failed'
        if self.shader_bad >= 6 and not self.restarted:
            self.restarted = True
            return 'restart-translator'
        if self.shader_bad >= 15 and self.restarted:
            return 'translator-offline'
        return None


def check_root():
    s = ROOT.lstat()
    if not stat.S_ISDIR(s.st_mode) or s.st_uid != 0 or s.st_mode & 0o022:
        raise PermissionError('unsafe recovery directory')


def event(name, **values):
    print(json.dumps(dict(time=int(time.time()), event=name, **values)), flush=True)
    if name in ('return-to-default', 'shutdown-failed', 'health'):
        try:
            os.fsync(sys.stdout.fileno())
        except (OSError, ValueError):
            pass


def pulse_path(session):
    return ROOT / ('pulse-' + session)


def arm(session, uid):
    if uid < 501 or uid > 65535:
        raise ValueError('expected a console user')
    path = pulse_path(session)
    with path.open('xb') as f:
        os.fchmod(f.fileno(), 0o600)
        os.fchown(f.fileno(), uid, -1)
    with (ROOT / ('armed-' + session)).open('x') as f:
        f.write(str(uid))
    event('armed', boot=session)


def disarm(session):
    state = ROOT / ('armed-' + session)
    if state.is_file():
        state.rename(ROOT / ('ended-' + session))
        event('disarmed', boot=session)


def queue_next(session, uid):
    if uid < 501 or uid > 65535:
        raise ValueError('expected a console user')
    with (ROOT / 'next').open('x') as f:
        json.dump({'from': session, 'uid': uid, 'at': int(time.time())}, f)
    event('next-boot-requested', boot=session)


def consume_next(session):
    path = ROOT / 'next'
    if not path.is_file():
        return
    spec = json.loads(path.read_text())
    if spec['from'] == session:
        return
    path.rename(ROOT / ('consumed-' + session))
    if 0 <= time.time() - spec['at'] <= 1200:
        arm(session, spec['uid'])
    else:
        event('next-boot-expired', boot=session)


def feed(session):
    # Runs as the console user. Only mtime is used. The directory and every
    # file authorizing a restart are writable exclusively by root.
    path = pulse_path(session)
    if path.lstat().st_uid != os.geteuid():
        raise PermissionError('heartbeat owner mismatch')
    for line in sys.stdin:
        if line.strip() != 'alive':
            return
        os.utime(path, follow_symlinks=False)


def return_to_default(session, decision, stamp, presented, errors, *, sampler=None, display=None):
    # The last session check can race a reconnect. Recheck the pulse last.
    if decision == 'display-failed' and (sampler is None or not sampler.confirm_display_failure(display)):
        return False
    if os.path.lexists('/var/tmp/iggt-ws-oneshot') or not locked():
        return False
    if not (ROOT / ('armed-' + session)).is_file() or boot_id() != session:
        return False
    if decision == 'lost-link' and pulse_path(session).lstat().st_mtime != stamp:
        return False
    event('return-to-default', reason=decision, boot=session, presented=presented, errors=errors,
          display=display)
    try:
        subprocess.run(['/sbin/shutdown', '-r', 'now'], check=True, timeout=10)
    except (OSError, subprocess.SubprocessError) as error:
        # Keep the arm in place so a failed request can be retried after a
        # fresh interval. Do not force a restart over an active desktop.
        event('shutdown-failed', kind=type(error).__name__)
        return False
    disarm(session)
    return True


def monitor(session):
    args = output('/usr/sbin/sysctl', '-n', 'kern.bootargs').decode().split()
    if 'iggt-native-test=1' not in args:
        return
    consume_next(session)
    state = ROOT / ('armed-' + session)
    pulse = pulse_path(session)
    guard = Recovery()
    sampler = DeviceSampler()
    next_log = next_attempt = 0
    wake = None
    event('ready', boot=session)
    try:
        while True:
            time.sleep(INTERVAL)
            try:
                if not state.is_file():
                    if wake is not None:
                        return
                    continue
                start = state.stat().st_mtime
                now = time.time()
                age = now - start
                if age > MAX_SESSION or age < -30:
                    disarm(session)
                    return
                if wake is None:
                    wake = subprocess.Popen(['/usr/bin/caffeinate', '-i', '-w', str(os.getpid())])
                stamp = pulse.lstat().st_mtime
                # Allow networking and SSH to finish starting at boot.
                silence = now - stamp if stamp > start else age - (STARTUP_GRACE - LINK_TIMEOUT)
                is_locked = locked()
                sample = sampler.take()
                quarantine, translator, presented, errors, display = sample or (None,) * 5
                tick = time.monotonic()
                if tick >= next_log:
                    event('health', boot=session, locked=is_locked, pulse_age=round(now-stamp),
                          sampled=sample is not None, quarantine=quarantine, translator=translator,
                          presented=presented, errors=errors, display=display)
                    next_log = tick + 30
                decision = guard.step(locked=is_locked, age=age, silence=silence,
                                      quarantine=quarantine, translator=translator, display=display)
                if not decision or not state.is_file() or not locked():
                    continue
                if decision == 'restart-translator':
                    event(decision)
                    subprocess.run(['/bin/launchctl', 'kickstart', '-k', SHADER], timeout=8, check=False)
                    continue
                if tick < next_attempt:
                    continue
                if return_to_default(session, decision, stamp, presented, errors, sampler=sampler, display=display):
                    return
                next_attempt = tick + 30
            except READ_ERRORS as e:
                # Failed diagnostics are not a positive reason to reboot.
                guard = Recovery()
                event('observation-failed', kind=type(e).__name__)
    finally:
        if wake and wake.poll() is None:
            wake.terminate()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=('arm', 'next', 'disarm', 'monitor', 'feed'))
    parser.add_argument('--uid', type=int)
    args = parser.parse_args()
    check_root()
    session = boot_id()
    if args.action == 'feed':
        return feed(session)
    if os.geteuid() != 0:
        parser.error('root required')
    if args.action in ('arm', 'next'):
        if args.uid is None or os.stat('/dev/console').st_uid != args.uid or not locked():
            parser.error('must specify the locked console owner')
        return (arm if args.action == 'arm' else queue_next)(session, args.uid)
    if args.action == 'disarm':
        return disarm(session)
    monitor(session)


if __name__ == '__main__':
    main()
