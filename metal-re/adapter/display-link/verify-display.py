#!/usr/bin/python3
"""Capture display discovery and observe the live Tiger Lake backend between probes."""
import argparse
import hashlib
from pathlib import Path
import plistlib
import subprocess
import sys


HERE = Path(__file__).resolve().parent
PLUGIN = Path.home() / 'rcs-experiments/intel-metal-3d-suite-20261209/plugin/build'
TESTS = {
    'system-metal-suite': 'e90676489ee6a60ec411f3e6fea8e4451001c6dccbf7bc91bd57fb527d53a85c',
    'probe-metallib-air': '3d9e6dd801bb144aa6f78220386e5f2619501c98e1e544334e8c4f7781c2248c',
    'test_air_compute.metallib': '7cded23b8dade8e4c2fca6ddcf6cf83ce79d67ed18aa9ce4061a9ab52926e941',
    'probe-quartzcore-metal': '526de5e8a3523d2b770c537001ed8ce137acaaca5e2a719707fb02aa3edb11ba',
    'macbook-glass-demo': '96299508804cb65ccafb6645225828499131a159b3746b84d7b08659ec960570',
}


def registry(name):
    data = subprocess.check_output(['/usr/sbin/ioreg', '-a', '-l', '-r', '-c', name, '-d', '1'], timeout=10)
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exercise', action='store_true', help='Run non-root Metal and QuartzCore checks')
    parser.add_argument('--glass', action='store_true', help='Also show the 180-frame demo during exercise')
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
        subprocess.run([PLUGIN / name, *arguments], check=True, timeout=45)
        after = snapshot()
        if after is None or after <= before:
            raise SystemExit(f'No healthy, advancing submission counter for {name}')
        before = after
    print('Application exercises passed. Initial display probe exit', status, flush=True)
    return subprocess.run([probe], timeout=20).returncode


if __name__ == '__main__':
    sys.exit(main())
