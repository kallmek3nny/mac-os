#!/usr/bin/python3
"""Check display discovery, GPU submissions and client ownership during the glass demo."""
import argparse
from collections import Counter
import hashlib
from pathlib import Path
import plistlib
import subprocess
import sys
import time


HERE = Path(__file__).resolve().parent
PLUGIN = Path.home() / 'rcs-experiments/intel-metal-3d-suite-20261209/plugin/build'
TESTS = {
    'system-metal-suite': 'e90676489ee6a60ec411f3e6fea8e4451001c6dccbf7bc91bd57fb527d53a85c',
    'probe-metallib-air': '3d9e6dd801bb144aa6f78220386e5f2619501c98e1e544334e8c4f7781c2248c',
    'test_air_compute.metallib': '7cded23b8dade8e4c2fca6ddcf6cf83ce79d67ed18aa9ce4061a9ab52926e941',
    'probe-quartzcore-metal': '526de5e8a3523d2b770c537001ed8ce137acaaca5e2a719707fb02aa3edb11ba',
    'macbook-glass-demo': '96299508804cb65ccafb6645225828499131a159b3746b84d7b08659ec960570',
}


def registry(name, timeout=10):
    data = subprocess.check_output(['/usr/sbin/ioreg', '-a', '-l', '-r', '-c', name, '-d', '1'], timeout=timeout)
    return plistlib.loads(data) if data else []


def snapshot():
    services = registry('IntelGtBringup')
    if len(services) != 1:
        raise SystemExit(f'Expected one GT service, got {len(services)}')
    gt = services[0]
    state = gt.get('GTExperimentalRuntimeState')
    count = gt.get('GTExperimentalRuntimeSubmissions')
    print('GT stage', gt.get('GTBringupStage'), 'state', state, 'submissions', count,
          'error', gt.get('GTBringupError'), flush=True)
    for name in ('IOFramebufferUserClient', 'IntelGtBlitUserClient'):
        owners = [client.get('IOUserClientCreator', 'unknown') for client in registry(name)]
        print(name, 'total', len(owners), 'WindowServer', [x for x in owners if x.endswith(', WindowServer')], flush=True)
    if (gt.get('GTBringupStage') != 4 or gt.get('GTRcsFullMetalMultiClient') is not True or
            gt.get('GTRcsFullMetalSupported') is not True or gt.get('GTExperimentalRuntimePersistent') is not True or
            state not in ('open', 'render-idle') or 'GTBringupError' in gt or type(count) is not int):
        return None
    return count


def observe_glass(command):
    # The owner name may be truncated to 16 characters. The PID survives.
    # Count at most one observation per process per sample, even with N queues.
    samples = 0
    owners = Counter()
    deadline = time.monotonic() + 45
    with subprocess.Popen(command) as proc:
        try:
            while proc.poll() is None:
                remaining = deadline - time.monotonic()
                if remaining <= 0:
                    raise subprocess.TimeoutExpired(command, 45)
                clients = registry('IntelGtBlitUserClient', timeout=min(10, remaining))
                if proc.poll() is not None:
                    break
                samples += 1
                owners.update({c.get('IOUserClientCreator', 'unknown') for c in clients})
                try:
                    proc.wait(timeout=0.10)
                except subprocess.TimeoutExpired:
                    pass
        finally:
            if proc.poll() is None:
                proc.kill()
        if proc.returncode:
            raise subprocess.CalledProcessError(proc.returncode, command)
    demo = sum(n for owner, n in owners.items() if owner.startswith(f'pid {proc.pid}, '))
    ws = sum(n for owner, n in owners.items() if owner.endswith(', WindowServer'))
    print(f'IntelGtBlitUserClient samples={samples} demoPid={proc.pid} demo={demo} '
          f'WindowServer={ws} owners={dict(owners)}', flush=True)
    if not demo:
        raise SystemExit('Inconclusive GPU ownership sample, demo client never observed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exercise', action='store_true', help='Run non-root Metal and QuartzCore checks')
    parser.add_argument('--glass', action='store_true', help='Show the 180-frame demo and sample GPU client owners')
    args = parser.parse_args()
    if args.glass and not args.exercise:
        parser.error('--glass requires --exercise')
    before = snapshot()
    probe = HERE / 'build/probe-display-metal'
    status = subprocess.run([probe], timeout=20).returncode
    if not args.exercise:
        return status
    if before is None or status not in (0, 2, 4):
        raise SystemExit('No healthy Stage 4 Metal runtime or default device mismatch')
    if len(registry('IntelGtAcceleratorBridge')) != 1:
        raise SystemExit('No unique IntelGtAcceleratorBridge')
    for name, digest in TESTS.items():
        if hashlib.sha256((PLUGIN / name).read_bytes()).hexdigest() != digest:
            raise SystemExit(f'Unexpected test binary or library {name}')
    tests = [('system-metal-suite',), ('probe-metallib-air', PLUGIN / 'test_air_compute.metallib'),
             ('probe-quartzcore-metal',)]
    if args.glass:
        tests.append(('macbook-glass-demo', '--frames', '180'))
    for name, *arguments in tests:
        print('Running', name, flush=True)
        command = [PLUGIN / name, *arguments]
        if name == 'macbook-glass-demo':
            observe_glass(command)
        else:
            subprocess.run(command, check=True, timeout=45)
        after = snapshot()
        if after is None or after <= before:
            raise SystemExit(f'No healthy, advancing submission counter for {name}')
        print('Device-wide submission delta', after - before, flush=True)
        before = after
    print('Application exercises passed. Initial display probe exit', status, flush=True)
    return subprocess.run([probe], timeout=20).returncode


if __name__ == '__main__':
    sys.exit(main())
