#!/usr/bin/env python3
"""Check the app's XPC renderer, GPU connection and frame results on a live IntelGT boot."""
import argparse
from collections import Counter
from pathlib import Path
import plistlib
import re
import subprocess
import time


APP = Path(__file__).resolve().parent / 'build/SurfaceApp.app'
CLIENT = APP / 'Contents/MacOS/SurfaceApp'
RESULT = re.compile(r'client=(\d+) renderer=(\d+) GPU=(0x[0-9a-f]+) (\d+)x(\d+) '
                    r'frames=3 exact=(\d+) retained=1 window=([01])')


def entries(name):
    data = subprocess.check_output(['/usr/sbin/ioreg', '-arc', name, '-d', '1'], timeout=5)
    return plistlib.loads(data) if data else []


def single(name):
    services = entries(name)
    if len(services) != 1:
        raise SystemExit(f'Expected one {name}, found {len(services)}')
    return services[0]


def owners(name):
    return {entry.get('IOUserClientCreator', '') for entry in entries(name)}


def snapshot():
    gt = single('IntelGtBringup')
    bridge = single('IntelGtAcceleratorBridge')
    ws = [owner for owner in owners('IOFramebufferUserClient') if re.fullmatch(r'pid \d+, WindowServer', owner)]
    counter = gt.get('GTExperimentalRuntimeSubmissions')
    if (len(ws) != 1 or bridge.get('MetalPluginName') != 'IntelGtMetalDevice' or
            gt.get('GTBringupStage') != 4 or gt.get('GTRcsFullMetalMultiClient') is not True or
            gt.get('GTScanoutMappingCurrent') is not True or 'GTBringupError' in gt or
            gt.get('GTExperimentalRuntimeState') not in ('open', 'render-idle') or type(counter) is not int):
        raise SystemExit('Missing WindowServer framebuffer owner or unhealthy IntelGT runtime')
    boot = subprocess.check_output(['/usr/sbin/sysctl', '-n', 'kern.bootsessionuuid'], text=True, timeout=5).strip()
    return (boot, gt['IORegistryEntryID'], bridge['IORegistryEntryID'], ws[0]), counter


def check_results(output, pid, bridge_id, window):
    sizes = [(384, 216)] if window else [(1920, 1080), (1365, 767)]
    lines = output.splitlines()
    if len(lines) != len(sizes):
        raise SystemExit('Incomplete compositor output')
    renderer = None
    for line, (width, height) in zip(lines, sizes):
        match = RESULT.fullmatch(line)
        if not match:
            raise SystemExit('Unexpected compositor result')
        client, service, gpu, w, h, pixels, shown = (int(v, 0) for v in match.groups())
        if (client != pid or service <= 0 or service == pid or renderer not in (None, service) or
                not gpu or gpu != bridge_id or (w, h) != (width, height) or
                pixels != 3 * width * height or shown != int(window)):
            raise SystemExit('Compositor identity, surface or pixel check failed')
        renderer = service
    return renderer


def run(window):
    if window and single('IODisplayWrangler').get('IOPowerManagement', {}).get('CurrentPowerState') != 4:
        raise SystemExit('Wake the display to verify window contents')
    identity, before = snapshot()
    samples = 0
    counts = Counter()
    with subprocess.Popen([CLIENT] + (['--window'] if window else []), stdout=subprocess.PIPE, text=True) as proc:
        deadline = time.monotonic() + 40
        try:
            while proc.poll() is None:
                if time.monotonic() >= deadline:
                    raise SystemExit('Compositor exceeded the observation interval')
                clients = owners('IntelGtBlitUserClient')
                if proc.poll() is not None:
                    break
                counts.update(clients)
                samples += 1
                try:
                    proc.wait(timeout=0.025)
                except subprocess.TimeoutExpired:
                    pass
        finally:
            if proc.poll() is None:
                proc.kill()
        output, _ = proc.communicate(timeout=5)
        if proc.returncode:
            raise SystemExit(f'SurfaceApp exited {proc.returncode}')
    end_identity, after = snapshot()
    if end_identity != identity or after <= before:
        raise SystemExit('GPU, boot or framebuffer owner changed, or submission counter did not advance')
    renderer = check_results(output, proc.pid, identity[2], window)
    service_hits = counts[f'pid {renderer}, Compositor']
    client_hits = sum(n for owner, n in counts.items() if owner.startswith(f'pid {proc.pid}, '))
    print(output, end='')
    print(f'GPU client samples={samples} renderer={service_hits} app={client_hits} '
          f'WindowServer={counts[identity[3]]} device-wide submissions={after-before}')
    if not service_hits or client_hits:
        raise SystemExit('Could not isolate the XPC renderer as a GPU client')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--window', action='store_true', help='Also verify three images of the app’s own window')
    args = parser.parse_args()
    subprocess.run(['/usr/bin/codesign', '--verify', '--deep', '--strict', APP], check=True)
    signature = subprocess.run(['/usr/bin/codesign', '-dv', APP], text=True, capture_output=True, check=True)
    flags = re.search(r'\bflags=(0x[\da-f]+)\(', signature.stderr)
    if not flags or not (int(flags[1], 16) & 0x2000):  # CS_REQUIRE_LV
        raise SystemExit('SurfaceApp does not require library validation')
    run(False)
    if args.window:
        run(True)


if __name__ == '__main__':
    main()
